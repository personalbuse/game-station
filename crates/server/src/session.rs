//! Own and supervise one native emulator process. ROMs, cartridge saves and
//! full states remain on the machine. Only encoded media and control words
//! cross the browser connection.
use super::{
    App, Error,
    library::{Library, SAVE_MAX, session_slot},
};
use axum::{
    Json, Router,
    body::Bytes,
    extract::{
        Path, Query, State,
        ws::{Message, WebSocket, WebSocketUpgrade},
    },
    http::StatusCode,
    response::{IntoResponse, Response},
    routing::{get, post},
};
use controller_bridge::Bridge;
use emulator_api::InputLayout;
use emulator_api::protocol::{
    self, TAG_ACK, TAG_AUDIO, TAG_BATTERY, TAG_BATTERY_PERIODIC, TAG_DISC_INFO, TAG_ERROR,
    TAG_FATAL, TAG_INPUT, TAG_RIGHT, TAG_STATE, TAG_STATS, TAG_VIDEO,
};
use futures_util::{SinkExt, StreamExt};
use input::Mapping;
use serde::{Deserialize, Serialize};
use std::{
    collections::HashMap,
    io,
    path::PathBuf,
    process::Stdio,
    sync::{
        Arc, Mutex as StdMutex,
        atomic::{AtomicU64, Ordering},
    },
    time::{Duration, Instant},
};
use tokio::{
    io::{AsyncRead, AsyncReadExt, AsyncWrite, AsyncWriteExt},
    net::UnixListener,
    process::{Child, Command},
    sync::{Mutex, broadcast, mpsc, oneshot, watch},
    task::JoinHandle,
    time::timeout,
};

const COMMAND_TIMEOUT: Duration = Duration::from_secs(10);
const HEARTBEAT_TIMEOUT: Duration = Duration::from_secs(15);
const STARTUP_TIMEOUT: Duration = Duration::from_secs(150);
const STOP_TIMEOUT: Duration = Duration::from_secs(10);
const IO_TIMEOUT: Duration = Duration::from_secs(2);

type LibraryHandle = Arc<StdMutex<Library>>;
type Reply = std::result::Result<(), String>;
type Api<T> = std::result::Result<T, Response>;

/// Controller phone profile chosen automatically for a running game.
pub(super) fn phone_profile(system: &str, name: &str) -> &'static str {
    match system {
        "nes" => "NES",
        "snes" => "SNES",
        "gb" | "gbc" => "GB/GBC",
        "gba" => "GBA",
        "ps1" => "PS1",
        "n64" => {
            let lower = name.to_lowercase();
            if lower.contains("pokemon stadium") || lower.contains("pokémon stadium") {
                "N64 Pokémon Stadium"
            } else {
                "N64"
            }
        }
        _ => "Game-Station",
    }
}

#[derive(Clone, Serialize, Default)]
pub struct SessionStatus {
    pub active: bool,
    pub game_id: Option<String>,
    pub paused: bool,
    pub error: Option<String>,
    pub fps: f64,
    pub frame_ms: f64,
    pub backend: Option<String>,
    pub core: Option<String>,
    pub unsupported: u32,
    pub input_words: [u32; 4],
    pub input_layout: InputLayout,
    pub players: usize,
    #[serde(default)]
    pub disc_index: u32,
    #[serde(default)]
    pub disc_count: u32,
}
/// Small ROMs are copied to a private temp file; large disc images are passed
/// directly from the validated library so they are never loaded into RAM.
pub enum RomSource {
    Bytes(Vec<u8>),
    File(PathBuf),
}
struct Shared {
    status: watch::Sender<SessionStatus>,
    video: watch::Sender<Option<Bytes>>,
    audio: broadcast::Sender<Bytes>,
    inputs: watch::Sender<[u32; 4]>,
    right: watch::Sender<[u16; 4]>,
    ports: watch::Sender<[Mapping; 4]>,
    input_layout: StdMutex<InputLayout>,
    owner: StdMutex<(u64, Instant)>,
    next_client: AtomicU64,
}

type SaveKey = (String, String);

struct SaveJob {
    seq: u64,
    library: LibraryHandle,
    id: String,
    slot: String,
    data: Vec<u8>,
    reply: Option<mpsc::Sender<Reply>>,
}

struct PendingSave {
    seq: u64,
    library: LibraryHandle,
    id: String,
    slot: String,
    data: Vec<u8>,
    next_at: Instant,
    backoff: Duration,
}

struct SaveCoordinator {
    tx: mpsc::Sender<SaveJob>,
    rx: Arc<StdMutex<Option<mpsc::Receiver<SaveJob>>>>,
    seq: Arc<AtomicU64>,
    status: watch::Sender<SessionStatus>,
    retry: Duration,
}

impl Clone for SaveCoordinator {
    fn clone(&self) -> Self {
        Self {
            tx: self.tx.clone(),
            rx: self.rx.clone(),
            seq: self.seq.clone(),
            status: self.status.clone(),
            retry: self.retry,
        }
    }
}

impl SaveCoordinator {
    fn new(status: watch::Sender<SessionStatus>, retry: Duration) -> Self {
        let (tx, rx) = mpsc::channel(32);
        Self {
            tx,
            rx: Arc::new(StdMutex::new(Some(rx))),
            seq: Arc::new(AtomicU64::new(1)),
            status,
            retry,
        }
    }

    fn ensure_worker(&self) {
        let Ok(mut guard) = self.rx.lock() else {
            return;
        };
        if let Some(rx) = guard.take() {
            match tokio::runtime::Handle::try_current() {
                Ok(handle) => {
                    let status = self.status.clone();
                    let retry = self.retry;
                    handle.spawn(run_save_worker(rx, status, retry));
                }
                Err(_) => {
                    *guard = Some(rx);
                }
            }
        }
    }

    /// Queue an ordered persistence attempt without blocking the caller.
    /// Empty battery payloads mean the core has no persistent storage and are
    /// a successful no-op; state slots still reject empty payloads.
    fn enqueue(
        &self,
        library: LibraryHandle,
        id: String,
        slot: String,
        data: Vec<u8>,
        reply: Option<mpsc::Sender<Reply>>,
    ) -> Reply {
        if data.is_empty() && slot.starts_with("battery") {
            if let Some(reply) = reply {
                let _ = reply.try_send(Ok(()));
            }
            return Ok(());
        }
        if data.is_empty() || data.len() > SAVE_MAX {
            return Err("Tamaño de guardado inválido".into());
        }
        self.ensure_worker();
        let job = SaveJob {
            seq: self.seq.fetch_add(1, Ordering::Relaxed),
            library,
            id,
            slot,
            data,
            reply,
        };
        match self.tx.try_send(job) {
            Ok(()) => Ok(()),
            Err(mpsc::error::TrySendError::Full(_)) => Err("Cola de guardado ocupada".into()),
            Err(mpsc::error::TrySendError::Closed(_)) => Err("Guardado detenido".into()),
        }
    }
}

async fn write_save(library: LibraryHandle, id: String, slot: String, data: Vec<u8>) -> Reply {
    if data.is_empty() {
        return if slot.starts_with("battery") {
            Ok(())
        } else {
            Err("Tamaño de guardado inválido".into())
        };
    }
    if data.len() > SAVE_MAX {
        return Err("Tamaño de guardado inválido".into());
    }
    let label = slot.clone();
    tokio::task::spawn_blocking(move || {
        library
            .lock()
            .map_err(|_| "Biblioteca bloqueada".to_string())?
            .save(&id, &slot, &data)
            .map_err(|err| format!("No se pudo escribir {label}: {err:?}"))
    })
    .await
    .map_err(strerr)?
}

fn report_save_result(status: &watch::Sender<SessionStatus>, result: &Reply, last_error: &mut Option<String>) {
    match result {
        Ok(()) => {
            if let Some(previous) = last_error.take() {
                status.send_modify(|snapshot| {
                    if snapshot.error.as_deref() == Some(previous.as_str()) {
                        snapshot.error = None;
                    }
                });
            }
        }
        Err(error) => {
            *last_error = Some(error.clone());
            status.send_modify(|snapshot| snapshot.error = Some(error.clone()));
        }
    }
}

async fn run_save_worker(
    mut rx: mpsc::Receiver<SaveJob>,
    status: watch::Sender<SessionStatus>,
    retry: Duration,
) {
    let mut pending: HashMap<SaveKey, PendingSave> = HashMap::new();
    let mut last_error: Option<String> = None;
    let mut closed = false;
    loop {
        if closed && pending.is_empty() {
            break;
        }
        let next_due = pending.values().map(|item| item.next_at).min();
        tokio::select! {
            job = rx.recv(), if !closed => {
                let Some(job) = job else {
                    closed = true;
                    continue;
                };
                let key = (job.id.clone(), job.slot.clone());
                // A newer snapshot supersedes an older failed retry and must
                // never be overwritten by that stale retry later.
                if pending.get(&key).is_some_and(|old| old.seq < job.seq) {
                    pending.remove(&key);
                }
                let result = write_save(job.library.clone(), job.id.clone(), job.slot.clone(), job.data.clone()).await;
                match &result {
                    Ok(()) => {
                        let superseded = pending.get(&key).is_none_or(|item| item.seq <= job.seq);
                        if superseded {
                            pending.remove(&key);
                        }
                    }
                    Err(_) => {
                        pending.insert(key, PendingSave {
                            seq: job.seq,
                            library: job.library,
                            id: job.id,
                            slot: job.slot,
                            data: job.data,
                            next_at: Instant::now() + retry,
                            backoff: retry,
                        });
                    }
                }
                report_save_result(&status, &result, &mut last_error);
                if let Some(reply) = job.reply {
                    let _ = reply.send(result).await;
                }
            }
            _ = async {
                if let Some(due) = next_due {
                    tokio::time::sleep_until(tokio::time::Instant::from_std(due)).await;
                } else {
                    std::future::pending::<()>().await;
                }
            }, if next_due.is_some() => {
                let now = Instant::now();
                let due_key = pending
                    .iter()
                    .filter(|(_, item)| item.next_at <= now)
                    .min_by_key(|(_, item)| item.next_at)
                    .map(|(key, _)| key.clone());
                let Some(key) = due_key else { continue; };
                let Some(item) = pending.remove(&key) else { continue; };
                let result = write_save(item.library.clone(), item.id.clone(), item.slot.clone(), item.data.clone()).await;
                match &result {
                    Ok(()) => {}
                    Err(_) => {
                        let backoff = (item.backoff * 2).min(Duration::from_secs(30));
                        pending.insert(key, PendingSave {
                            seq: item.seq,
                            library: item.library,
                            id: item.id,
                            slot: item.slot,
                            data: item.data,
                            next_at: Instant::now() + backoff,
                            backoff,
                        });
                    }
                }
                report_save_result(&status, &result, &mut last_error);
            }
        }
    }
}

#[derive(Clone)]
pub struct SessionManager {
    root: PathBuf,
    bridge: Bridge,
    shared: Arc<Shared>,
    saves: SaveCoordinator,
    process: Arc<Mutex<Option<Owned>>>,
}

#[derive(Clone)]
enum Operation {
    Pause(bool),
    Save,
    SaveState(String),
    LoadState(String),
    SwapDisc(u32),
    Stop,
}
struct Request {
    op: Operation,
    reply: oneshot::Sender<Reply>,
}
struct Owned {
    tx: mpsc::Sender<Request>,
    task: JoinHandle<()>,
}
impl Drop for Owned {
    fn drop(&mut self) {
        self.task.abort();
    }
}
struct Pending {
    operation: Operation,
    reply: oneshot::Sender<Reply>,
    began: Instant,
    awaiting_persist: bool,
}

impl SessionManager {
    pub fn new(root: PathBuf, bridge: Bridge) -> Self {
        let status = watch::channel(SessionStatus::default()).0;
        let saves = SaveCoordinator::new(status.clone(), Duration::from_secs(3));
        Self {
            root,
            bridge,
            saves,
            process: Arc::default(),
            shared: Arc::new(Shared {
                status,
                video: watch::channel(None).0,
                audio: broadcast::channel(12).0,
                inputs: watch::channel([0; 4]).0,
                right: watch::channel([0; 4]).0,
                ports: watch::channel(std::array::from_fn(Mapping::port)).0,
                input_layout: StdMutex::new(InputLayout::N64),
                owner: StdMutex::new((0, Instant::now())),
                next_client: AtomicU64::new(1),
            }),
        }
    }
    pub fn status(&self) -> SessionStatus {
        self.shared.status.borrow().clone()
    }
    fn idle(&self, error: Option<String>) {
        self.shared.status.send_replace(SessionStatus {
            error,
            ..Default::default()
        });
        self.shared.video.send_replace(None);
        self.shared.inputs.send_replace([0; 4]);
        self.shared.right.send_replace([0; 4]);
    }

    async fn start(
        &self,
        id: String,
        descriptor: &'static emulator_api::CoreDescriptor,
        rom: RomSource,
        ports: [Mapping; 4],
        library: LibraryHandle,
    ) -> Reply {
        let mut owned = self.process.lock().await;
        if let Err(error) = self.stop_owned(&mut owned).await {
            return Err(error);
        }
        if let Ok(mut layout) = self.shared.input_layout.lock() {
            *layout = descriptor.input;
        }
        self.shared.ports.send_replace(ports);
        self.shared.inputs.send_replace([0; 4]);
        self.shared.right.send_replace([0; 4]);
        if let Ok(mut owner) = self.shared.owner.lock() {
            owner.0 = 0;
        }
        self.shared.video.send_replace(None);
        match self.launch(id.clone(), descriptor, rom, library).await {
            Ok(process) => {
                *owned = Some(process);
                Ok(())
            }
            Err(error) => {
                self.idle(Some(error.clone()));
                Err(error)
            }
        }
    }

    async fn launch(
        &self,
        id: String,
        descriptor: &'static emulator_api::CoreDescriptor,
        rom: RomSource,
        library: LibraryHandle,
    ) -> std::result::Result<Owned, String> {
        // The normalized ROM came from Library and is rehashed there before
        // it is passed to this process. Temp files are private to the server.
        let folder = tempfile::Builder::new()
            .prefix("gs-native-")
            .tempdir()
            .map_err(strerr)?;
        let battery_path = folder.path().join("battery");
        let socket_path = folder.path().join("socket");
        let rom_path = match rom {
            RomSource::Bytes(bytes) => {
                let path = folder
                    .path()
                    .join(format!("rom.{}", descriptor.extensions[0]));
                tokio::fs::write(&path, bytes).await.map_err(strerr)?;
                path
            }
            RomSource::File(path) => path,
        };
        let battery_slot =
            session_slot(descriptor.id, "battery").map_err(|error| format!("{error:?}"))?;
        if let Some(bytes) =
            read_save(library.clone(), id.clone(), battery_slot.clone(), true).await?
        {
            tokio::fs::write(&battery_path, bytes)
                .await
                .map_err(strerr)?;
        }
        let socket = UnixListener::bind(&socket_path).map_err(strerr)?;
        let runner = std::env::var_os("STATION_RUNNER")
            .map(PathBuf::from)
            .unwrap_or_else(|| {
                let local = self.root.join("bin").join(descriptor.runner);
                if local.is_file() {
                    local
                } else {
                    std::env::current_exe()
                        .ok()
                        .and_then(|path| path.parent().map(|parent| parent.join(descriptor.runner)))
                        .unwrap_or(local)
                }
            });
        let mut command = Command::new(&runner);
        command
            .args([&socket_path, &rom_path, &battery_path])
            .stdin(Stdio::null())
            .stdout(Stdio::null())
            .stderr(Stdio::inherit())
            .kill_on_drop(true);
        // Capture at the N64 native resolution unless the operator overrides it:
        // 320x240 cuts GL readback, row flip and JPEG encoding CPU by 4x, which
        // keeps the 2-core i3 responsive and reduces streaming latency on TVs.
        if descriptor.id == "mupen64plus"
            && std::env::var_os("GS_MUPEN64PLUS_RESOLUTION").is_none()
            && std::env::var_os("GS_MUPEN64PLUS_WIDTH").is_none()
            && std::env::var_os("GS_MUPEN64PLUS_HEIGHT").is_none()
        {
            command.env("GS_MUPEN64PLUS_RESOLUTION", "320x240");
        }
        if let Some(library) = descriptor.library {
            command.env("GS_CORE_LIBRARY", self.root.join("bin/cores").join(library));
            command.env("GS_CORE_ID", descriptor.id);
            command.env("GS_CORE_SYSTEM", descriptor.system);
            command.env("GS_SYSTEM_DIR", self.root.join("bios"));
            command.env("GS_SAVE_DIR", folder.path());
            command.env("GS_PLAYERS", descriptor.players.to_string());
            command.env("GS_INPUT_LAYOUT", descriptor.input.id());
        }
        // A locally bundled Mupen64Plus runtime may carry private libraries
        // (for example libOpenGL.so.0 required by GLideN64).
        let bundle = self.root.join("bin/mupen64plus");
        if bundle.is_dir() {
            let mut dirs = vec![bundle];
            if let Some(existing) = std::env::var_os("LD_LIBRARY_PATH") {
                dirs.extend(std::env::split_paths(&existing));
            }
            if let Ok(paths) = std::env::join_paths(dirs) {
                command.env("LD_LIBRARY_PATH", paths);
            }
        }
        // The kernel also terminates an owned runner if the server is killed
        // without executing its normal async shutdown.
        #[cfg(target_os = "linux")]
        unsafe {
            let parent = libc::getpid();
            command.pre_exec(move || {
                if libc::prctl(libc::PR_SET_PDEATHSIG, libc::SIGKILL) != 0
                    || libc::getppid() != parent
                {
                    return Err(io::Error::last_os_error());
                }
                Ok(())
            });
        }
        let mut child = command
            .spawn()
            .map_err(|err| format!("No se pudo iniciar {}: {err}", runner.display()))?;
        let (mut stream, _) = tokio::select! {
            accepted = timeout(Duration::from_secs(15), socket.accept()) => {
                accepted.map_err(|_| "Tiempo agotado al conectar el emulador")?.map_err(strerr)?
            }
            exit = child.wait() => return Err(format!("El emulador se cerró: {:?}", exit.map_err(strerr)?)),
        };
        let (tag, ready) = timeout(STARTUP_TIMEOUT, read_packet(&mut stream))
            .await
            .map_err(|_| "Tiempo agotado al inicializar el emulador")?
            .map_err(strerr)?;
        if tag != b'R' {
            return Err(if tag == b'F' {
                message(&ready)
            } else {
                "Respuesta de arranque inválida".into()
            });
        }
        self.shared.status.send_replace(SessionStatus {
            active: true,
            game_id: Some(id.clone()),
            backend: Some(message(&ready)),
            core: Some(descriptor.id.to_string()),
            input_layout: descriptor.input,
            players: descriptor.players,
            ..Default::default()
        });
        let (reader, writer) = stream.into_split();
        let (tx, commands) = mpsc::channel(4);
        let shared = self.shared.clone();
        let bridge = self.bridge.clone();
        let saves = self.saves.clone();
        let core_id = descriptor.id;
        let players = descriptor.players;
        let layout = descriptor.input;
        let task = tokio::spawn(async move {
            // Keep the temporary paths alive until the process is reaped.
            let _folder = folder;
            supervise(
                child, reader, writer, commands, shared, bridge, library, saves, id, core_id,
                battery_slot, layout, players,
            )
            .await;
        });
        Ok(Owned { tx, task })
    }

    async fn stop_owned(&self, owned: &mut Option<Owned>) -> Reply {
        let Some(mut old) = owned.take() else {
            return Ok(());
        };
        // A crashing or wedged runner cannot prevent starting another game.
        // A graceful stop persists the final battery packet before replying.
        let result = if old.task.is_finished() {
            Ok(())
        } else {
            request(&old.tx, Operation::Stop).await
        };
        if timeout(IO_TIMEOUT, &mut old.task).await.is_err() {
            old.task.abort();
            let _ = (&mut old.task).await;
        }
        self.idle(result.as_ref().err().cloned());
        if let Err(error) = &result {
            eprintln!("Previous emulator closed with an error: {error}");
        }
        // Even after failure the process is owned and has been terminated.
        // The new game is allowed to start, and any previous persisted save
        // remains intact.
        result
    }

    pub async fn shutdown(&self) {
        let mut owned = self.process.lock().await;
        let _ = self.stop_owned(&mut owned).await;
    }

    async fn operation(&self, operation: Operation) -> Reply {
        let mut owned = self.process.lock().await;
        if matches!(operation, Operation::Stop) {
            return self.stop_owned(&mut owned).await;
        }
        let Some(process) = owned.as_ref().filter(|p| !p.task.is_finished()) else {
            return Err("No hay una partida activa".into());
        };
        request(&process.tx, operation).await
    }

    fn input(&self, client: u64, data: &[u8]) {
        let Some(raw) = protocol::decode_four_words(data.get(..16).unwrap_or_default()) else {
            return;
        };
        if data.len() != 16 && data.len() != 24 {
            return;
        }
        let layout = self
            .shared
            .input_layout
            .lock()
            .map(|v| *v)
            .unwrap_or(InputLayout::N64);
        let values = std::array::from_fn(|i| {
            let word = raw[i];
            match layout {
                InputLayout::N64 => {
                    let x = ((word >> 16) as i8).clamp(-85, 85);
                    let y = ((word >> 24) as i8).clamp(-85, 85);
                    (word & 0x3fff) | ((x as u8 as u32) << 16) | ((y as u8 as u32) << 24)
                }
                InputLayout::RetroPad => word & 0xffff,
                InputLayout::DualAnalog => {
                    let x = ((word >> 16) as i8).clamp(-100, 100);
                    let y = ((word >> 24) as i8).clamp(-100, 100);
                    (word & 0xffff) | ((x as u8 as u32) << 16) | ((y as u8 as u32) << 24)
                }
            }
        });
        let right: [u16; 4] = if layout == InputLayout::DualAnalog && data.len() == 24 {
            data.get(16..24)
                .and_then(protocol::decode_right_sticks)
                .unwrap_or([0; 4])
        } else {
            [0; 4]
        };
        let active = values != [0; 4] || right != [0; 4];
        if let Ok(mut owner) = self.shared.owner.lock() {
            // Active local controls own the keyboard/gamepad words until
            // release or heartbeat expiry. Silent viewers cannot take over.
            if owner.0 != client && !active {
                return;
            }
            if owner.0 != 0 && owner.0 != client && owner.1.elapsed() < Duration::from_secs(1) {
                return;
            }
            *owner = (if active { client } else { 0 }, Instant::now());
            self.shared.inputs.send_if_modified(|previous| {
                if *previous == values {
                    false
                } else {
                    *previous = values;
                    true
                }
            });
            self.shared.right.send_if_modified(|previous| {
                if *previous == right {
                    false
                } else {
                    *previous = right;
                    true
                }
            });
        }
    }

    fn disconnect(&self, client: u64) {
        if let Ok(mut owner) = self.shared.owner.lock() {
            if owner.0 == client {
                owner.0 = 0;
                self.shared.inputs.send_replace([0; 4]);
                self.shared.right.send_replace([0; 4]);
            }
        }
    }
}

fn strerr(error: impl std::fmt::Display) -> String {
    error.to_string()
}
fn message(bytes: &[u8]) -> String {
    String::from_utf8_lossy(&bytes[..bytes.len().min(2048)]).into_owned()
}

async fn request(tx: &mpsc::Sender<Request>, op: Operation) -> Reply {
    let (reply, receive) = oneshot::channel();
    timeout(IO_TIMEOUT, tx.send(Request { op, reply }))
        .await
        .map_err(|_| "El emulador no responde")?
        .map_err(|_| "El emulador se cerró")?;
    timeout(COMMAND_TIMEOUT + IO_TIMEOUT, receive)
        .await
        .map_err(|_| "El emulador no responde")?
        .map_err(|_| "El emulador se cerró")?
}

async fn read_packet(reader: &mut (impl AsyncRead + Unpin)) -> io::Result<(u8, Vec<u8>)> {
    let mut header = [0u8; protocol::HEADER_LEN];
    reader.read_exact(&mut header).await?;
    let (tag, len) = protocol::decode_header(&header)?;
    if len > protocol::receiver_bound(tag) {
        return Err(io::Error::new(
            io::ErrorKind::InvalidData,
            "Oversized emulator packet",
        ));
    }
    let mut bytes = vec![0; len];
    reader.read_exact(&mut bytes).await?;
    Ok((tag, bytes))
}
async fn write_packet(writer: &mut (impl AsyncWrite + Unpin), tag: u8, body: &[u8]) -> Reply {
    let header = protocol::encode_header(tag, body.len()).map_err(|_| "Mensaje demasiado grande")?;
    timeout(IO_TIMEOUT, async {
        writer.write_all(&header).await?;
        writer.write_all(body).await
    })
    .await
    .map_err(|_| "El emulador no responde")?
    .map_err(strerr)
}

async fn read_save(
    library: LibraryHandle,
    id: String,
    slot: String,
    optional: bool,
) -> std::result::Result<Option<Vec<u8>>, String> {
    tokio::task::spawn_blocking(move || {
        let lock = library.lock().map_err(|_| "Biblioteca bloqueada")?;
        match lock.load(&id, &slot) {
            Ok(bytes) => Ok(Some(bytes)),
            Err(Error::Missing) if optional => Ok(None),
            Err(err) => Err(format!("No se pudo leer {slot}: {err:?}")),
        }
    })
    .await
    .map_err(strerr)?
}
fn local_source(source: &str) -> bool {
    source == "keyboard"
        || source
            .strip_prefix("pad")
            .and_then(|s| s.parse::<usize>().ok())
            .is_some()
}

/// Phone controls are converted once per Controller/port/layout change instead
/// of allocating strings and vectors for every media frame.
struct CompiledPorts {
    local: [bool; 4],
    phone: [u32; 4],
}
impl CompiledPorts {
    fn compile(ports: &[Mapping; 4], bridge: &serde_json::Value, layout: InputLayout) -> Self {
        let mut compiled = Self {
            local: [false; 4],
            phone: [0; 4],
        };
        for (i, port) in ports.iter().enumerate() {
            if local_source(&port.source) {
                compiled.local[i] = true;
                continue;
            }
            let Some(n) = port
                .source
                .strip_prefix("phone")
                .and_then(|s| s.parse::<usize>().ok())
                .filter(|n| *n < 4)
            else {
                continue;
            };
            if bridge["connected"][n] != true {
                continue;
            }
            let controls: Vec<String> = bridge["controls"][n]
                .as_array()
                .into_iter()
                .flatten()
                .filter_map(|value| value.as_str().map(str::to_owned))
                .collect();
            let input = port.digital_for(layout, &controls);
            compiled.phone[i] = u32::from(input.buttons)
                | ((input.x as u8 as u32) << 16)
                | ((input.y as u8 as u32) << 24);
        }
        compiled
    }
    fn words(&self, inputs: [u32; 4]) -> [u32; 4] {
        std::array::from_fn(|i| if self.local[i] { inputs[i] } else { self.phone[i] })
    }
}

#[cfg(test)]
fn player_words(
    ports: &[Mapping; 4],
    inputs: [u32; 4],
    bridge: &serde_json::Value,
    layout: InputLayout,
) -> [u32; 4] {
    CompiledPorts::compile(ports, bridge, layout).words(inputs)
}

async fn finish_request(
    operation: Operation,
    mut result: Reply,
    reply: oneshot::Sender<Reply>,
    child: &mut Child,
    shared: &Shared,
    stopping: &mut bool,
) -> Option<String> {
    let stop = matches!(operation, Operation::Stop);
    if stop {
        *stopping = true;
        // Await actual child exit before acknowledging a stop.
        if timeout(STOP_TIMEOUT, child.wait()).await.is_err() {
            let _ = child.kill().await;
            if result.is_ok() {
                result = Err("Tiempo agotado al cerrar el emulador".into());
            }
        }
    }
    let reason = result.as_ref().err().cloned();
    shared.status.send_modify(|status| {
        status.error = reason.clone();
        if stop {
            status.active = false;
            status.paused = false;
            status.fps = 0.0;
            status.core = None;
            status.disc_index = 0;
            status.disc_count = 0;
        }
    });
    let _ = reply.send(result);
    if stop {
        reason
    } else {
        None
    }
}

fn player_right(
    ports: &[Mapping; 4],
    right: [u16; 4],
    layout: InputLayout,
) -> [u16; 4] {
    if layout != InputLayout::DualAnalog {
        return [0; 4];
    }
    std::array::from_fn(|i| {
        if ports[i].source.starts_with("pad") {
            right[i]
        } else {
            0
        }
    })
}

struct ReaderGuard(JoinHandle<()>);
impl Drop for ReaderGuard {
    fn drop(&mut self) {
        self.0.abort();
    }
}

async fn supervise(
    mut child: Child,
    mut reader: tokio::net::unix::OwnedReadHalf,
    mut writer: tokio::net::unix::OwnedWriteHalf,
    mut commands: mpsc::Receiver<Request>,
    shared: Arc<Shared>,
    bridge: Bridge,
    library: LibraryHandle,
    saves: SaveCoordinator,
    id: String,
    core_id: &'static str,
    battery_slot: String,
    layout: InputLayout,
    players: usize,
) {
    // Dedicated read task avoids cancellation in the middle of a length-
    // framed packet while selecting between media, commands and input changes.
    let (packets, mut incoming) = mpsc::channel(64);
    let _reader = ReaderGuard(tokio::spawn(async move {
        while let Ok(packet) = read_packet(&mut reader).await {
            if packets.send(packet).await.is_err() {
                break;
            }
        }
    }));
    let mut inputs = shared.inputs.subscribe();
    let mut right = shared.right.subscribe();
    let mut ports = shared.ports.subscribe();
    let mut phones = bridge.subscribe();
    let mut compiled = CompiledPorts::compile(
        &ports.borrow_and_update(),
        &phones.borrow_and_update(),
        layout,
    );
    let mut ports_dirty = false;
    let mut phones_dirty = false;
    let mut current = [u32::MAX; 4];
    let mut current_right = [0u16; 4];
    let mut await_release = [true; 4];
    let mut pending: Option<Pending> = None;
    let mut heartbeat = Instant::now();
    let mut watchdog = tokio::time::interval(Duration::from_millis(250));
    let mut stopping = false;
    let mut incoming_open = true;
    let (persist_done_tx, mut persist_done) = mpsc::channel::<Reply>(4);
    let error = loop {
        if !incoming_open && pending.as_ref().is_none_or(|p| !p.awaiting_persist) {
            break Some("El proceso de emulación se cerró".into());
        }
        if ports_dirty || phones_dirty {
            let port_snapshot = ports.borrow_and_update();
            let phone_snapshot = phones.borrow_and_update();
            compiled = CompiledPorts::compile(&port_snapshot, &phone_snapshot, layout);
            ports_dirty = false;
            phones_dirty = false;
        }
        let mut next = compiled.words(*inputs.borrow_and_update());
        let mut next_right =
            player_right(&ports.borrow(), *right.borrow_and_update(), layout);
        // The button that launched or resumed a game belongs to the TV menu.
        for (i, word) in next.iter_mut().enumerate() {
            if i >= players || shared.status.borrow().paused {
                await_release[i] = true;
                *word = 0;
                next_right[i] = 0;
            } else if await_release[i] {
                await_release[i] = *word != 0 || next_right[i] != 0;
                *word = 0;
                next_right[i] = 0;
            }
        }
        if next != current {
            let bytes = protocol::encode_words(&next);
            if let Err(err) = write_packet(&mut writer, TAG_INPUT, &bytes).await {
                break Some(err);
            }
            current = next;
            shared.status.send_modify(|status| status.input_words = next);
        }
        if next_right != current_right {
            let bytes = protocol::encode_right_sticks(&next_right);
            if let Err(err) = write_packet(&mut writer, TAG_RIGHT, &bytes).await {
                break Some(err);
            }
            current_right = next_right;
        }
        tokio::select! {
            // Drain media first: the runner writes video/audio to the same
            // socket before reading input, so blocking this channel can stall
            // both directions under a burst of control changes.
            biased;
            packet=incoming.recv(), if incoming_open=>{
                let Some((tag,body))=packet else {
                    incoming_open = false;
                    if pending.as_ref().is_some_and(|p| p.awaiting_persist && matches!(p.operation, Operation::Stop)) {
                        continue;
                    }
                    break Some("El proceso de emulación se cerró".into());
                };
                heartbeat=Instant::now();
                match tag {
                    TAG_VIDEO => { shared.video.send_replace(Some(Bytes::from(body))); }
                    TAG_AUDIO => { let _=shared.audio.send(Bytes::from(body)); }
                    TAG_STATS if body.len()==20 => {
                        let fps=f64::from_le_bytes(body[..8].try_into().unwrap());
                        let frame_ms=f64::from_le_bytes(body[8..16].try_into().unwrap());
                        let unsupported=u32::from_le_bytes(body[16..].try_into().unwrap());
                        if fps.is_finite()&&frame_ms.is_finite(){
                            shared.status.send_modify(|status|{
                                status.fps=fps;status.frame_ms=frame_ms;status.unsupported=unsupported;
                            });
                        }
                    }
                    TAG_BATTERY_PERIODIC => {
                        if !body.is_empty() {
                            if let Err(error)=saves.enqueue(
                                library.clone(), id.clone(), battery_slot.clone(), body, None
                            ) {
                                shared.status.send_modify(|status| status.error=Some(error));
                            }
                        }
                    }
                    TAG_DISC_INFO if body.len()==8 => {
                        let disc_index=u32::from_le_bytes(body[..4].try_into().unwrap());
                        let disc_count=u32::from_le_bytes(body[4..].try_into().unwrap());
                        shared.status.send_modify(|status|{
                            status.disc_index=disc_index;status.disc_count=disc_count;
                        });
                    }
                    TAG_FATAL => break Some(message(&body)),
                    TAG_BATTERY|TAG_STATE|TAG_ACK|TAG_ERROR => {
                        let Some(request)=pending.take() else { continue; };
                        let operation = request.operation.clone();
                        let stop = matches!(operation, Operation::Stop);
                        match (&operation, tag) {
                            (_, TAG_ERROR) => {
                                let reason = finish_request(
                                    operation, Err(message(&body)), request.reply,
                                    &mut child, &shared, &mut stopping,
                                ).await;
                                if stop { break reason; }
                            }
                            (Operation::Stop|Operation::Save, TAG_BATTERY) => {
                                if body.is_empty() {
                                    let reason = finish_request(
                                        operation, Ok(()), request.reply,
                                        &mut child, &shared, &mut stopping,
                                    ).await;
                                    if stop { break reason; }
                                } else {
                                    let queued = saves.enqueue(
                                        library.clone(), id.clone(), battery_slot.clone(),
                                        body, Some(persist_done_tx.clone()),
                                    );
                                    if queued.is_ok() {
                                        pending = Some(Pending {
                                            operation,
                                            reply: request.reply,
                                            began: request.began,
                                            awaiting_persist: true,
                                        });
                                    } else {
                                        let reason = finish_request(
                                            operation, queued, request.reply,
                                            &mut child, &shared, &mut stopping,
                                        ).await;
                                        if stop { break reason; }
                                    }
                                }
                            }
                            (Operation::SaveState(slot), TAG_STATE) => {
                                let queued = match session_slot(core_id, slot) {
                                    Ok(target) => saves.enqueue(
                                        library.clone(), id.clone(), target, body,
                                        Some(persist_done_tx.clone()),
                                    ),
                                    Err(err) => Err(format!("{err:?}")),
                                };
                                if queued.is_ok() {
                                    pending = Some(Pending {
                                        operation,
                                        reply: request.reply,
                                        began: request.began,
                                        awaiting_persist: true,
                                    });
                                } else {
                                    let reason = finish_request(
                                        operation, queued, request.reply,
                                        &mut child, &shared, &mut stopping,
                                    ).await;
                                    if stop { break reason; }
                                }
                            }
                            (Operation::Pause(paused), TAG_ACK) => {
                                shared.status.send_modify(|status|{
                                    status.paused=*paused;
                                    status.error=None;
                                    if *paused { status.fps=0.0; }
                                });
                                let _=request.reply.send(Ok(()));
                            }
                            (Operation::LoadState(_)|Operation::SwapDisc(_), TAG_ACK) => {
                                shared.status.send_modify(|status| status.error=None);
                                let _=request.reply.send(Ok(()));
                            }
                            _ => {
                                let reason = finish_request(
                                    operation,
                                    Err("Respuesta de emulación inesperada".into()),
                                    request.reply, &mut child, &shared, &mut stopping,
                                ).await;
                                if stop { break reason; }
                            }
                        }
                    }
                    _ => ()
                }
            }
            done=persist_done.recv(), if pending.as_ref().is_some_and(|p| p.awaiting_persist) => {
                let result = done.unwrap_or_else(|| Err("Guardado interrumpido".into()));
                let Some(request)=pending.take() else { continue; };
                let stop = matches!(request.operation, Operation::Stop);
                let reason = finish_request(
                    request.operation, result, request.reply,
                    &mut child, &shared, &mut stopping,
                ).await;
                if stop { break reason; }
            }
            request=commands.recv(), if pending.is_none()=>{
                let Some(request)=request else { break None; };
                let output=match &request.op{
                    Operation::Pause(value)=>write_packet(&mut writer, protocol::TAG_PAUSE, &[u8::from(*value)]).await,
                    Operation::Save=>write_packet(&mut writer, TAG_BATTERY, &[]).await,
                    Operation::SaveState(_)=>write_packet(&mut writer, TAG_STATE, &[]).await,
                    Operation::LoadState(slot)=> {
                        let target=match session_slot(core_id,slot) {
                            Ok(slot)=>slot,
                            Err(err)=>{let _=request.reply.send(Err(format!("{err:?}")));continue;}
                        };
                        match read_save(library.clone(),id.clone(),target,true).await {
                            Ok(Some(bytes))=>write_packet(&mut writer, protocol::TAG_LOAD_STATE, &bytes).await,
                            Ok(None)=>{let _=request.reply.send(Err("No hay estado guardado".into()));continue;}
                            Err(error)=>{let _=request.reply.send(Err(error));continue;}
                        }
                    },
                    Operation::SwapDisc(index)=>write_packet(&mut writer, protocol::TAG_DISC, &index.to_le_bytes()).await,
                    Operation::Stop=>write_packet(&mut writer, protocol::TAG_STOP, &[]).await,
                };
                if let Err(error)=output{
                    let _=request.reply.send(Err(error.clone()));
                    break Some(error);
                }
                pending=Some(Pending{
                    operation:request.op,
                    reply:request.reply,
                    began:Instant::now(),
                    awaiting_persist:false,
                });
            }
            _=inputs.changed()=>(),
            _=right.changed()=>(),
            _=ports.changed()=>{ ports_dirty=true; },
            _=phones.changed()=>{ phones_dirty=true; },
            _=watchdog.tick()=>{
                if let Ok(mut owner)=shared.owner.lock(){
                    if owner.0!=0&&owner.1.elapsed()>Duration::from_secs(1){
                        owner.0=0;
                        shared.inputs.send_replace([0;4]);
                        shared.right.send_replace([0;4]);
                    }
                }
                if pending.as_ref().is_some_and(|p|p.began.elapsed()>COMMAND_TIMEOUT){
                    break Some("Tiempo agotado al ejecutar un comando".into())
                }
                if !shared.status.borrow().paused && heartbeat.elapsed()>HEARTBEAT_TIMEOUT{
                    break Some("El emulador dejó de producir fotogramas".into())
                }
            }
        }
    };
    if !stopping {
        let _ = child.kill().await;
    }
    if let Some(pending) = pending {
        let _ = pending.reply.send(Err(error
            .clone()
            .unwrap_or_else(|| "El emulador terminó".into())));
    }
    shared.video.send_replace(None);
    shared.right.send_replace([0; 4]);
    shared.status.send_modify(|status| {
        status.active = false;
        status.paused = false;
        status.fps = 0.0;
        status.core = None;
        status.error = error;
        status.input_words = [0; 4];
    });
}

#[derive(Deserialize)]
struct Start {
    game_id: String,
    #[serde(default)]
    core: Option<String>,
    #[serde(default = "default_ports")]
    ports: [Mapping; 4],
}
fn default_ports() -> [Mapping; 4] {
    std::array::from_fn(Mapping::port)
}
#[derive(Deserialize)]
struct Pause {
    paused: bool,
}
#[derive(Deserialize)]
struct Mappings {
    ports: [Mapping; 4],
}
#[derive(Deserialize)]
struct StateAction {
    action: String,
}
#[derive(Deserialize)]
struct DiscAction {
    index: u32,
}
fn api_error(error: String) -> Response {
    (StatusCode::CONFLICT, error).into_response()
}

pub(super) fn router() -> Router<App> {
    Router::new()
        .route("/api/session", get(status))
        .route("/api/session/start", post(start))
        .route("/api/session/pause", post(pause))
        .route("/api/session/save", post(save))
        .route("/api/session/stop", post(stop))
        .route("/api/session/mapping", post(mapping))
        .route("/api/session/disc", post(disc_action))
        .route("/api/session/state/{slot}", post(state_action))
        .route("/api/stream", get(stream))
}
async fn status(State(app): State<App>) -> Json<SessionStatus> {
    Json(app.sessions.status())
}
async fn start(State(app): State<App>, Json(args): Json<Start>) -> Api<Json<SessionStatus>> {
    if let Some(core) = args.core.as_deref() {
        if !emulator_api::REGISTRY
            .iter()
            .any(|item| item.playable && item.id == core)
        {
            return Err((StatusCode::BAD_REQUEST, "Núcleo no disponible").into_response());
        }
    }
    let id = args.game_id.clone();
    let requested = args.core.clone();
    let (descriptor, rom, profile) = app
        .run(move |library| {
            library.scan()?;
            let game = library.game(&id)?;
            let descriptor = library
                .descriptor(game.system, requested.as_deref())
                .ok_or(Error::Invalid)?;
            let rom = if descriptor.system == "ps1" {
                RomSource::File(library.game_file(&id)?.0)
            } else {
                RomSource::Bytes(library.rom(&id)?)
            };
            Ok((descriptor, rom, phone_profile(descriptor.system, &game.name)))
        })
        .await
        .map_err(IntoResponse::into_response)?;
    // Permit recovery even if the preceding process stopped with an error.
    if let Err(error) = app
        .sessions
        .start(
            args.game_id,
            descriptor,
            rom,
            args.ports,
            app.library.clone(),
        )
        .await
    {
        let _ = app.bridge.set_profile("Game-Station").await;
        return Err(api_error(error));
    }
    let _ = app.bridge.set_profile(profile).await;
    Ok(Json(app.sessions.status()))
}
async fn pause(State(app): State<App>, Json(args): Json<Pause>) -> Api<Json<SessionStatus>> {
    app.sessions
        .operation(Operation::Pause(args.paused))
        .await
        .map_err(api_error)?;
    Ok(Json(app.sessions.status()))
}
async fn save(State(app): State<App>) -> Api<Json<SessionStatus>> {
    app.sessions
        .operation(Operation::Save)
        .await
        .map_err(api_error)?;
    Ok(Json(app.sessions.status()))
}
async fn stop(State(app): State<App>) -> Api<Json<SessionStatus>> {
    app.sessions
        .operation(Operation::Stop)
        .await
        .map_err(api_error)?;
    let _ = app.bridge.set_profile("Game-Station").await;
    Ok(Json(app.sessions.status()))
}
async fn mapping(State(app): State<App>, Json(args): Json<Mappings>) -> Json<SessionStatus> {
    app.sessions.shared.ports.send_replace(args.ports);
    Json(app.sessions.status())
}
async fn state_action(
    State(app): State<App>,
    Path(slot): Path<u8>,
    Json(args): Json<StateAction>,
) -> Api<Json<SessionStatus>> {
    if !(1..=4).contains(&slot) {
        return Err(StatusCode::BAD_REQUEST.into_response());
    }
    let slot = format!("state{slot}");
    let operation = match args.action.as_str() {
        "save" => Operation::SaveState(slot),
        "load" => Operation::LoadState(slot),
        _ => return Err(StatusCode::BAD_REQUEST.into_response()),
    };
    app.sessions.operation(operation).await.map_err(api_error)?;
    Ok(Json(app.sessions.status()))
}
async fn disc_action(
    State(app): State<App>,
    Json(args): Json<DiscAction>,
) -> Api<Json<SessionStatus>> {
    app.sessions
        .operation(Operation::SwapDisc(args.index))
        .await
        .map_err(api_error)?;
    Ok(Json(app.sessions.status()))
}
#[derive(Deserialize, Default)]
struct StreamQuery {
    #[serde(default)]
    fps: Option<u32>,
}
async fn stream(
    State(app): State<App>,
    Query(query): Query<StreamQuery>,
    ws: WebSocketUpgrade,
) -> Response {
    let default_fps = std::env::var("GS_STREAM_FPS")
        .ok()
        .and_then(|value| value.parse::<u32>().ok())
        .unwrap_or(60);
    let fps = query.fps.unwrap_or(default_fps).clamp(5, 60);
    ws.max_message_size(1024)
        .max_frame_size(1024)
        .on_upgrade(move |socket| websocket(app.sessions, socket, fps))
}
/// Per-viewer FPS pacing based on cumulative deadlines. Frames that arrive
/// early wait for the next deadline while newer frames replace them, and a
/// late sender advances to the next slot instead of emitting a catch-up burst.
#[derive(Debug)]
struct FramePacer {
    interval: Option<Duration>,
    next: Option<Instant>,
}
impl FramePacer {
    fn new(fps: u32) -> Self {
        Self {
            interval: (fps < 60).then(|| Duration::from_secs_f64(1.0 / fps as f64)),
            next: None,
        }
    }
    fn advance(&mut self, deadline: Instant, interval: Duration, now: Instant) {
        let mut next = deadline + interval;
        if next <= now {
            let step = interval.as_nanos().max(1);
            let missed = (now.duration_since(deadline).as_nanos() / step) as u32 + 1;
            next = deadline + interval.saturating_mul(missed);
        }
        self.next = Some(next);
    }
    /// `None` means send immediately; `Some(deadline)` asks the writer to wait
    /// for the deadline and send the latest available frame then.
    fn frame_arrived(&mut self, now: Instant) -> Option<Instant> {
        let Some(interval) = self.interval else {
            return None;
        };
        match self.next {
            None => {
                self.next = Some(now + interval);
                None
            }
            Some(deadline) if now >= deadline => {
                self.advance(deadline, interval, now);
                None
            }
            Some(deadline) => Some(deadline),
        }
    }
    fn sent_on_deadline(&mut self, now: Instant) {
        if let (Some(interval), Some(deadline)) = (self.interval, self.next) {
            self.advance(deadline, interval, now);
        }
    }
    fn deadline(&self) -> Option<Instant> {
        self.next
    }
}

enum WsOut {
    None,
    Send(Message),
    Stop,
}

async fn websocket(manager: SessionManager, socket: WebSocket, fps: u32) {
    let client = manager.shared.next_client.fetch_add(1, Ordering::Relaxed);
    let (mut sink, mut source) = socket.split();
    let mut status = manager.shared.status.subscribe();
    let mut video = manager.shared.video.subscribe();
    let mut audio = manager.shared.audio.subscribe();
    let (stop_tx, mut stop_rx) = watch::channel(false);
    let mut writer_stop = stop_rx.clone();
    let writer_stop_tx = stop_tx.clone();
    let mut writer = tokio::spawn(async move {
        let initial = serde_json::to_string(&*status.borrow_and_update()).unwrap_or_default();
        let latest = video.borrow_and_update().clone();
        if !matches!(
            timeout(IO_TIMEOUT, sink.send(Message::Text(initial.into()))).await,
            Ok(Ok(()))
        ) {
            let _ = writer_stop_tx.send(true);
            return;
        }
        if let Some(frame) = latest {
            if !matches!(
                timeout(IO_TIMEOUT, sink.send(Message::Binary(frame))).await,
                Ok(Ok(()))
            ) {
                let _ = writer_stop_tx.send(true);
                return;
            }
        }
        let mut pacer = FramePacer::new(fps);
        let mut pending_frame: Option<Bytes> = None;
        let mut lagged_audio = 0u64;
        loop {
            let deadline = if pending_frame.is_some() {
                pacer.deadline()
            } else {
                None
            };
            let out = tokio::select! {
                changed = writer_stop.changed() => {
                    if changed.is_err() || *writer_stop.borrow() {
                        WsOut::Stop
                    } else {
                        WsOut::None
                    }
                }
                changed = status.changed() => {
                    if changed.is_err() {
                        WsOut::Stop
                    } else {
                        let text = serde_json::to_string(&*status.borrow_and_update())
                            .unwrap_or_default();
                        WsOut::Send(Message::Text(text.into()))
                    }
                }
                changed = video.changed() => {
                    if changed.is_err() {
                        WsOut::Stop
                    } else {
                        match video.borrow_and_update().clone() {
                            None => WsOut::None,
                            Some(frame) => match pacer.frame_arrived(Instant::now()) {
                                None => WsOut::Send(Message::Binary(frame)),
                                Some(_) => {
                                    pending_frame = Some(frame);
                                    WsOut::None
                                }
                            },
                        }
                    }
                }
                packet = audio.recv() => {
                    match packet {
                        Ok(data) => WsOut::Send(Message::Binary(data)),
                        Err(broadcast::error::RecvError::Lagged(skipped)) => {
                            lagged_audio = lagged_audio.saturating_add(skipped);
                            WsOut::None
                        }
                        Err(broadcast::error::RecvError::Closed) => WsOut::Stop,
                    }
                }
                _ = async move {
                    match deadline {
                        Some(due) => tokio::time::sleep_until(tokio::time::Instant::from_std(due)).await,
                        None => std::future::pending::<()>().await,
                    }
                }, if deadline.is_some() => {
                    if let Some(frame) = pending_frame.take() {
                        pacer.sent_on_deadline(Instant::now());
                        WsOut::Send(Message::Binary(frame))
                    } else {
                        WsOut::None
                    }
                }
            };
            match out {
                WsOut::Stop => break,
                WsOut::None => {}
                WsOut::Send(message) => {
                    if !matches!(timeout(IO_TIMEOUT, sink.send(message)).await, Ok(Ok(()))) {
                        break;
                    }
                }
            }
        }
        let _ = lagged_audio;
        let _ = writer_stop_tx.send(true);
    });
    loop {
        tokio::select! {
            incoming = source.next() => {
                match incoming {
                    Some(Ok(Message::Binary(data))) => manager.input(client, &data),
                    Some(Ok(Message::Close(_))) | Some(Err(_)) | None => break,
                    _ => {}
                }
            }
            changed = stop_rx.changed() => {
                if changed.is_err() || *stop_rx.borrow() {
                    break;
                }
            }
        }
    }
    let _ = stop_tx.send(true);
    if timeout(IO_TIMEOUT, &mut writer).await.is_err() {
        writer.abort();
        let _ = writer.await;
    }
    manager.disconnect(client);
}

#[cfg(test)]
mod tests {
    use super::*;
    use serde_json::json;

    #[test]
    fn right_stick_only_reaches_pads_in_dual_analog() {
        let mut ports = std::array::from_fn(Mapping::port);
        assert_eq!(player_right(&ports, [0x0102; 4], InputLayout::DualAnalog), [0; 4]);
        ports[0].source = "pad0".into();
        ports[2].source = "pad2".into();
        assert_eq!(
            player_right(&ports, [0x0102, 0x0304, 0x0506, 0x0708], InputLayout::DualAnalog),
            [0x0102, 0, 0x0506, 0]
        );
        assert_eq!(player_right(&ports, [0x0102; 4], InputLayout::RetroPad), [0; 4]);

        let manager = SessionManager::new(std::env::temp_dir(), Bridge::new("unused".into(), std::env::temp_dir().join("gs-test-config"), 0));
        *manager.shared.input_layout.lock().unwrap() = InputLayout::DualAnalog;
        let mut packet = [0u8; 24];
        let word = 0x0101u32 | (0x64u32 << 16) | (0x9cu32 << 24);
        packet[..4].copy_from_slice(&word.to_le_bytes());
        packet[16] = 0x32;
        packet[17] = 0xce;
        manager.input(7, &packet);
        assert_eq!(manager.shared.inputs.borrow()[0], word);
        assert_eq!(manager.shared.right.borrow()[0], 0xce32);
        assert_eq!(manager.shared.right.borrow()[1], 0);
        manager.disconnect(7);
        assert_eq!(*manager.shared.right.borrow(), [0; 4]);
    }

    fn simulate_pacer(fps: u32, seconds: f64) -> Vec<f64> {
        let mut pacer = FramePacer::new(fps);
        let start = Instant::now();
        let total_ms = seconds * 1000.0;
        let frame_period = 1000.0 / 60.0;
        let mut next_frame = 0.0f64;
        let mut pending = false;
        let mut sends = Vec::new();
        loop {
            let deadline_ms = if pending {
                pacer
                    .deadline()
                    .map(|d| d.duration_since(start).as_secs_f64() * 1000.0)
            } else {
                None
            };
            let take_deadline = match deadline_ms {
                Some(deadline) => deadline <= next_frame,
                None => false,
            };
            let (now, is_deadline) = if take_deadline {
                (deadline_ms.unwrap(), true)
            } else if next_frame <= total_ms {
                (next_frame, false)
            } else {
                break;
            };
            if now > total_ms {
                break;
            }
            let now_instant = start + Duration::from_secs_f64(now / 1000.0);
            if is_deadline {
                pending = false;
                pacer.sent_on_deadline(now_instant);
                sends.push(now);
            } else {
                if let Some(_) = pacer.frame_arrived(now_instant) {
                    pending = true;
                } else {
                    sends.push(now);
                }
                next_frame += frame_period;
            }
        }
        sends
    }

    #[test]
    fn pacer_keeps_rate_without_bursts() {
        let sends = simulate_pacer(30, 10.0);
        assert!((295..=305).contains(&sends.len()), "30 fps sent {}", sends.len());
        for pair in sends.windows(2) {
            assert!(pair[1] - pair[0] >= 30.0, "burst {:?}", pair);
            assert!(pair[1] - pair[0] <= 70.0, "gap {:?}", pair);
        }
        let sends24 = simulate_pacer(24, 10.0);
        assert!((236..=244).contains(&sends24.len()), "24 fps sent {}", sends24.len());
        let sends60 = simulate_pacer(60, 10.0);
        assert!((595..=605).contains(&sends60.len()), "60 fps sent {}", sends60.len());
        let mut pacer = FramePacer::new(30);
        let t0 = Instant::now();
        assert!(pacer.frame_arrived(t0).is_none());
        let late = t0 + Duration::from_secs(10);
        assert!(pacer.frame_arrived(late).is_none());
        let next = pacer.deadline().unwrap();
        assert!(next > late && next <= late + Duration::from_millis(40));
    }

    #[tokio::test]
    async fn save_failure_retains_data_and_retry_beats_stale_write() {
        let root = tempfile::tempdir().unwrap();
        let library: LibraryHandle =
            Arc::new(StdMutex::new(Library::new(root.path()).unwrap()));
        let status = watch::channel(SessionStatus::default()).0;
        let saves = SaveCoordinator::new(status.clone(), Duration::from_millis(20));
        let id = "a".repeat(64);
        let saves_dir = root.path().join("saves");
        // A directory at the target path makes the atomic rename fail.
        let target = saves_dir.join(format!("{id}.battery"));
        std::fs::create_dir(&target).unwrap();
        let (tx, mut rx) = mpsc::channel(4);
        assert!(saves
            .enqueue(library.clone(), id.clone(), "battery".into(), b"older".to_vec(), Some(tx))
            .is_ok());
        let result = timeout(Duration::from_secs(2), rx.recv()).await.unwrap().unwrap();
        assert!(result.is_err());
        assert!(status.borrow().error.is_some());
        // A newer snapshot replaces the pending retry; the old one must not win.
        let (tx, mut rx) = mpsc::channel(4);
        assert!(saves
            .enqueue(library.clone(), id.clone(), "battery".into(), b"newer".to_vec(), Some(tx))
            .is_ok());
        assert!(timeout(Duration::from_secs(2), rx.recv()).await.unwrap().unwrap().is_err());
        std::fs::remove_dir(&target).unwrap();
        let deadline = Instant::now() + Duration::from_secs(3);
        let mut expected = None;
        while Instant::now() < deadline {
            if let Ok(bytes) = std::fs::read(&target) {
                if bytes == b"newer" {
                    expected = Some(bytes);
                    break;
                }
            }
            tokio::time::sleep(Duration::from_millis(20)).await;
        }
        assert_eq!(expected.as_deref(), Some(&b"newer"[..]));
        assert_eq!(std::fs::read(&target).unwrap(), b"newer");
        assert_eq!(status.borrow().error, None);
    }

    #[tokio::test]
    async fn failed_save_keeps_last_valid_file_and_recovers() {
        let root = tempfile::tempdir().unwrap();
        let library: LibraryHandle =
            Arc::new(StdMutex::new(Library::new(root.path()).unwrap()));
        let status = watch::channel(SessionStatus::default()).0;
        let saves = SaveCoordinator::new(status.clone(), Duration::from_millis(20));
        let id = "b".repeat(64);
        let saves_dir = root.path().join("saves");
        let target = saves_dir.join(format!("{id}.battery"));
        let (tx, mut rx) = mpsc::channel(4);
        saves
            .enqueue(library.clone(), id.clone(), "battery".into(), b"valid".to_vec(), Some(tx))
            .unwrap();
        assert!(timeout(Duration::from_secs(2), rx.recv()).await.unwrap().unwrap().is_ok());
        assert_eq!(std::fs::read(&target).unwrap(), b"valid");
        // Make the saves directory unavailable while a new snapshot is written.
        let moved = root.path().join("saves-moved");
        std::fs::rename(&saves_dir, &moved).unwrap();
        std::fs::write(&saves_dir, b"blocker").unwrap();
        let (tx, mut rx) = mpsc::channel(4);
        saves
            .enqueue(library.clone(), id.clone(), "battery".into(), b"newer".to_vec(), Some(tx))
            .unwrap();
        assert!(timeout(Duration::from_secs(2), rx.recv()).await.unwrap().unwrap().is_err());
        assert_eq!(std::fs::read(moved.join(format!("{id}.battery"))).unwrap(), b"valid");
        std::fs::remove_file(&saves_dir).unwrap();
        std::fs::rename(&moved, &saves_dir).unwrap();
        let deadline = Instant::now() + Duration::from_secs(3);
        loop {
            if std::fs::read(&target).ok().as_deref() == Some(&b"newer"[..]) {
                break;
            }
            assert!(Instant::now() < deadline, "retry did not persist newer snapshot");
            tokio::time::sleep(Duration::from_millis(20)).await;
        }
        assert_eq!(status.borrow().error, None);
    }

    #[test]
    fn empty_battery_is_noop_but_empty_state_is_rejected() {
        let root = tempfile::tempdir().unwrap();
        let library: LibraryHandle =
            Arc::new(StdMutex::new(Library::new(root.path()).unwrap()));
        let status = watch::channel(SessionStatus::default()).0;
        let saves = SaveCoordinator::new(status, Duration::from_secs(3));
        let id = "c".repeat(64);
        let target = root.path().join("saves").join(format!("{id}.battery"));
        assert!(saves
            .enqueue(library.clone(), id.clone(), "battery".into(), Vec::new(), None)
            .is_ok());
        assert!(!target.exists());
        assert!(saves
            .enqueue(library.clone(), id.clone(), "state1".into(), Vec::new(), None)
            .is_err());
        assert!(!root.path().join("saves").join(format!("{id}.state1")).exists());
    }

    #[test]
    fn automatic_phone_profiles_follow_system_and_stadium() {
        assert_eq!(phone_profile("nes", "Super Mario Bros."), "NES");
        assert_eq!(phone_profile("snes", "Chrono Trigger"), "SNES");
        assert_eq!(phone_profile("gb", "Tetris"), "GB/GBC");
        assert_eq!(phone_profile("gbc", "Link's Awakening"), "GB/GBC");
        assert_eq!(phone_profile("gba", "Pokemon Emerald"), "GBA");
        assert_eq!(phone_profile("ps1", "Gran Turismo 2"), "PS1");
        assert_eq!(phone_profile("n64", "Mario Kart 64"), "N64");
        assert_eq!(phone_profile("n64", "Pokemon Stadium 2 (USA)"), "N64 Pokémon Stadium");
        assert_eq!(phone_profile("n64", "Pokémon Stadium"), "N64 Pokémon Stadium");
        assert_eq!(phone_profile("genesis", "Sonic"), "Game-Station");
    }

    #[test]
    fn phone_slots_override_browser_and_release() {
        let ports = std::array::from_fn(|i| Mapping {
            source: format!("phone{i}"),
            strength: 80,
            deadzone: 5,
        });
        let phone = json!({"connected":[true,true,false,true],"controls":[["A","up","right"],["B"],["Start"],["left"]]});
        let expected = [128 | (70 << 16) | (70 << 24), 64, 0, (176 << 16)];
        assert_eq!(player_words(&ports, [u32::MAX; 4], &phone, InputLayout::N64), expected);
        let mut ports = ports;
        ports[0].source = "keyboard".into();
        ports[1].source = "off".into();
        ports[3].source = "pad0".into();
        assert_eq!(player_words(&ports, [1, 2, 3, 4], &phone, InputLayout::N64), [1, 0, 0, 4]);
        // RetroPad phone input uses the standard libretro bit mask; A=bit 8, Start=bit 3.
        let retro = player_words(&ports, [0; 4], &phone, InputLayout::RetroPad);
        assert_eq!(retro[0], 0);
        assert_eq!(retro[2], 0);
    }
}
