//! Native Mupen64Plus process for Game-Station N64 on OpenGL/EGL hardware.
//! The server supplies a private Unix socket, a normalized ROM and an optional
//! backend-private battery container. Media and control packets use the same
//! framed IPC protocol as native-runner.
mod battery;
mod egl;
mod ffi;

use emulator_api::protocol::{
    self, TAG_ACK, TAG_AUDIO, TAG_BATTERY, TAG_BATTERY_PERIODIC, TAG_ERROR, TAG_FATAL, TAG_INPUT,
    TAG_LOAD_STATE, TAG_PAUSE, TAG_READY, TAG_RIGHT, TAG_STATE, TAG_STATS, TAG_STOP, TAG_VIDEO,
};
use ffi::{
    CoreApi, CoreSession, M64CMD_PAUSE, M64CMD_RESUME, M64CMD_STATE_LOAD, M64CMD_STATE_SAVE,
    M64CMD_STOP, M64ERR_SUCCESS, SetupOptions,
};
use jpeg_encoder::{ColorType, Encoder};
use std::{
    env,
    ffi::{CStr, CString, c_char, c_int, c_void},
    fs,
    io::{self, Write},
    os::unix::net::UnixStream,
    path::{Path, PathBuf},
    ptr::null_mut,
    sync::{
        Arc, Condvar, Mutex, OnceLock,
        atomic::{AtomicBool, AtomicU32, AtomicU64, AtomicUsize, Ordering},
        mpsc,
    },
    thread,
    time::{Duration, Instant},
};

static ENGINE: OnceLock<Arc<Engine>> = OnceLock::new();

fn lock<T>(mutex: &Mutex<T>) -> std::sync::MutexGuard<'_, T> {
    mutex.lock().unwrap_or_else(|poisoned| poisoned.into_inner())
}

struct FrameJob {
    width: u16,
    height: u16,
    rgb: Vec<u8>,
}

struct StateStatus {
    save: Option<bool>,
    load: Option<bool>,
}
struct StateSignal {
    inner: Mutex<StateStatus>,
    cv: Condvar,
}
impl StateSignal {
    fn new() -> Self {
        Self {
            inner: Mutex::new(StateStatus {
                save: None,
                load: None,
            }),
            cv: Condvar::new(),
        }
    }
    fn clear_save(&self) {
        lock(&self.inner).save = None;
    }
    fn clear_load(&self) {
        lock(&self.inner).load = None;
    }
    fn notify(&self, param: c_int, value: c_int) {
        let mut inner = lock(&self.inner);
        match param {
            10 => inner.load = Some(value != 0), // M64CORE_STATE_LOADCOMPLETE
            11 => inner.save = Some(value != 0), // M64CORE_STATE_SAVECOMPLETE
            _ => return,
        }
        self.cv.notify_all();
    }
    fn wait_save(&self, timeout: Duration) -> Option<bool> {
        self.wait(timeout, true)
    }
    fn wait_load(&self, timeout: Duration) -> Option<bool> {
        self.wait(timeout, false)
    }
    fn wait(&self, timeout: Duration, save: bool) -> Option<bool> {
        let deadline = Instant::now() + timeout;
        let mut inner = lock(&self.inner);
        loop {
            let ready = if save { inner.save } else { inner.load };
            if let Some(value) = ready {
                if save {
                    inner.save = None;
                } else {
                    inner.load = None;
                }
                return Some(value);
            }
            let now = Instant::now();
            if now >= deadline {
                return None;
            }
            let remaining = (deadline - now).min(Duration::from_millis(100));
            let (guard, _) = self
                .cv
                .wait_timeout(inner, remaining)
                .unwrap_or_else(|poisoned| poisoned.into_inner());
            inner = guard;
        }
    }
}

struct Engine {
    read_screen: OnceLock<ffi::ReadScreenFn>,
    input_set: OnceLock<ffi::InputSetFn>,
    audio_read: OnceLock<ffi::AudioReadFn>,
    #[allow(dead_code)]
    audio_reset: OnceLock<ffi::AudioResetFn>,
    frame_tx: mpsc::SyncSender<FrameJob>,
    ready: AtomicBool,
    frame_seen: Mutex<bool>,
    frame_cv: Condvar,
    state: StateSignal,
    frames: AtomicU32,
    frame_total: AtomicU64,
    shutdown: AtomicBool,
}
impl Engine {
    fn new(frame_tx: mpsc::SyncSender<FrameJob>) -> Self {
        Self {
            read_screen: OnceLock::new(),
            input_set: OnceLock::new(),
            audio_read: OnceLock::new(),
            audio_reset: OnceLock::new(),
            frame_tx,
            ready: AtomicBool::new(false),
            frame_seen: Mutex::new(false),
            frame_cv: Condvar::new(),
            state: StateSignal::new(),
            frames: AtomicU32::new(0),
            frame_total: AtomicU64::new(0),
            shutdown: AtomicBool::new(false),
        }
    }
    /// Wait until the emulation thread renders a frame after the call. This
    /// ensures a resumed core is executing before issuing a state job.
    fn wait_next_frame(&self, timeout: Duration) -> bool {
        let start = self.frame_total.load(Ordering::Acquire);
        let deadline = Instant::now() + timeout;
        while Instant::now() < deadline {
            if self.frame_total.load(Ordering::Acquire) != start {
                return true;
            }
            thread::sleep(Duration::from_millis(2));
        }
        false
    }
    fn install_symbols(
        &self,
        read_screen: ffi::ReadScreenFn,
        input_set: ffi::InputSetFn,
        audio_read: ffi::AudioReadFn,
        audio_reset: Option<ffi::AudioResetFn>,
    ) {
        let _ = self.read_screen.set(read_screen);
        let _ = self.input_set.set(input_set);
        let _ = self.audio_read.set(audio_read);
        if let Some(reset) = audio_reset {
            let _ = self.audio_reset.set(reset);
        }
    }
    fn set_inputs(&self, words: &[u32; 4]) {
        if let Some(set) = self.input_set.get() {
            unsafe { set(words.as_ptr()) };
        }
    }
    fn on_frame(&self) {
        {
            let mut seen = lock(&self.frame_seen);
            if !*seen {
                *seen = true;
                self.frame_cv.notify_all();
            }
        }
        self.frames.fetch_add(1, Ordering::Relaxed);
        self.frame_total.fetch_add(1, Ordering::Release);
        if !self.ready.load(Ordering::Acquire) {
            return;
        }
        let Some(read) = self.read_screen.get() else {
            return;
        };
        let mut width: c_int = 0;
        let mut height: c_int = 0;
        unsafe { read(null_mut(), &mut width, &mut height, 0) };
        if width <= 0 || height <= 0 || width > 2048 || height > 2048 {
            return;
        }
        let width = width as usize;
        let height = height as usize;
        let Some(size) = width
            .checked_mul(height)
            .and_then(|value| value.checked_mul(3))
            .filter(|value| *value <= 12 * 1024 * 1024)
        else {
            return;
        };
        let mut raw = vec![0u8; size];
        let mut actual_w = width as c_int;
        let mut actual_h = height as c_int;
        unsafe {
            read(
                raw.as_mut_ptr() as *mut c_void,
                &mut actual_w,
                &mut actual_h,
                0,
            )
        };
        if actual_w as usize != width || actual_h as usize != height {
            return;
        }
        // The framebuffer rows are bottom-up; the JPEG worker flips them
        // without blocking the emulation thread.
        let _ = self.frame_tx.try_send(FrameJob {
            width: width as u16,
            height: height as u16,
            rgb: raw,
        });
    }
}

unsafe extern "C" fn debug_callback(_ctx: *mut c_void, level: c_int, message: *const c_char) {
    if message.is_null() || level > 4 {
        return;
    }
    let text = unsafe { CStr::from_ptr(message) }.to_string_lossy();
    eprintln!("[mupen64plus {level}] {text}");
}

unsafe extern "C" fn state_callback(_ctx: *mut c_void, param: c_int, value: c_int) {
    if let Some(engine) = ENGINE.get() {
        engine.state.notify(param, value);
    }
}

unsafe extern "C" fn render_hook() {
    if let Some(engine) = ENGINE.get() {
        engine.on_frame();
    }
}

const MEDIA_BACKLOG: usize = 24;

struct OutPacket {
    tag: u8,
    payload: Vec<u8>,
    ack: Option<mpsc::SyncSender<io::Result<()>>>,
}

fn write_frame(stream: &mut UnixStream, tag: u8, payload: &[u8]) -> io::Result<()> {
    protocol::write_packet(stream, tag, payload)?;
    stream.flush()
}

struct SocketSender {
    control: mpsc::Sender<OutPacket>,
    media: mpsc::Sender<OutPacket>,
    pending_media: Arc<AtomicUsize>,
    failed: Arc<AtomicBool>,
}
impl SocketSender {
    fn start(mut stream: UnixStream) -> Self {
        let (control, control_rx) = mpsc::channel::<OutPacket>();
        let (media, media_rx) = mpsc::channel::<OutPacket>();
        let pending_media = Arc::new(AtomicUsize::new(0));
        let failed = Arc::new(AtomicBool::new(false));
        let pending_thread = pending_media.clone();
        let failed_thread = failed.clone();
        let _ = thread::Builder::new()
            .name("mupen64plus-ipc-writer".into())
            .spawn(move || {
                let _ = stream.set_write_timeout(Some(Duration::from_secs(3)));
                let mut control_open = true;
                let mut media_open = true;
                while control_open || media_open {
                    let mut control_work = true;
                    let mut media_work = true;
                    while control_work {
                        match control_rx.try_recv() {
                            Ok(packet) => {
                                let result = write_frame(&mut stream, packet.tag, &packet.payload);
                                if let Some(ack) = packet.ack {
                                    let _ = ack.send(result.as_ref().map(|_| ()).map_err(|error| {
                                        io::Error::new(error.kind(), error.to_string())
                                    }));
                                }
                                if result.is_err() {
                                    failed_thread.store(true, Ordering::Release);
                                    return;
                                }
                            }
                            Err(mpsc::TryRecvError::Empty) => control_work = false,
                            Err(mpsc::TryRecvError::Disconnected) => {
                                control_open = false;
                                control_work = false;
                            }
                        }
                    }
                    while media_work {
                        match media_rx.try_recv() {
                            Ok(packet) => {
                                let result = write_frame(&mut stream, packet.tag, &packet.payload);
                                pending_thread.fetch_sub(1, Ordering::Relaxed);
                                if result.is_err() {
                                    failed_thread.store(true, Ordering::Release);
                                    return;
                                }
                            }
                            Err(mpsc::TryRecvError::Empty) => media_work = false,
                            Err(mpsc::TryRecvError::Disconnected) => {
                                media_open = false;
                                media_work = false;
                            }
                        }
                    }
                    if !control_open && !media_open {
                        break;
                    }
                    // Control gets priority; when idle, wait briefly for either
                    // stream so media is written with low latency as well.
                    if control_open {
                        match control_rx.recv_timeout(Duration::from_millis(5)) {
                            Ok(packet) => {
                                let result = write_frame(&mut stream, packet.tag, &packet.payload);
                                if let Some(ack) = packet.ack {
                                    let _ = ack.send(result.as_ref().map(|_| ()).map_err(|error| {
                                        io::Error::new(error.kind(), error.to_string())
                                    }));
                                }
                                if result.is_err() {
                                    failed_thread.store(true, Ordering::Release);
                                    return;
                                }
                            }
                            Err(mpsc::RecvTimeoutError::Timeout) => {}
                            Err(mpsc::RecvTimeoutError::Disconnected) => control_open = false,
                        }
                    } else {
                        match media_rx.recv_timeout(Duration::from_millis(5)) {
                            Ok(packet) => {
                                let result = write_frame(&mut stream, packet.tag, &packet.payload);
                                pending_thread.fetch_sub(1, Ordering::Relaxed);
                                if result.is_err() {
                                    failed_thread.store(true, Ordering::Release);
                                    return;
                                }
                            }
                            Err(mpsc::RecvTimeoutError::Timeout) => {}
                            Err(mpsc::RecvTimeoutError::Disconnected) => media_open = false,
                        }
                    }
                }
                failed_thread.store(true, Ordering::Release);
            });
        Self {
            control,
            media,
            pending_media,
            failed,
        }
    }
    fn failed(&self) -> bool {
        self.failed.load(Ordering::Acquire)
    }
    fn send_blocking(&self, tag: u8, payload: &[u8]) -> io::Result<()> {
        if payload.len() > protocol::MAX_PACKET {
            return Err(io::Error::new(
                io::ErrorKind::InvalidData,
                "Oversized IPC packet",
            ));
        }
        if self.failed() {
            return Err(io::Error::new(
                io::ErrorKind::BrokenPipe,
                "IPC writer stopped",
            ));
        }
        let (ack_tx, ack_rx) = mpsc::sync_channel(1);
        self.control
            .send(OutPacket {
                tag,
                payload: payload.to_vec(),
                ack: Some(ack_tx),
            })
            .map_err(|_| io::Error::new(io::ErrorKind::BrokenPipe, "IPC writer stopped"))?;
        match ack_rx.recv_timeout(Duration::from_secs(8)) {
            Ok(result) => result,
            Err(_) => Err(io::Error::new(
                io::ErrorKind::TimedOut,
                "IPC write timed out",
            )),
        }
    }
    fn send_media(&self, tag: u8, payload: &[u8]) -> io::Result<()> {
        if payload.len() > protocol::MAX_PACKET {
            return Err(io::Error::new(
                io::ErrorKind::InvalidData,
                "Oversized IPC packet",
            ));
        }
        if self.failed() {
            return Err(io::Error::new(
                io::ErrorKind::BrokenPipe,
                "IPC writer stopped",
            ));
        }
        // Drop media instead of blocking the renderer or growing memory when
        // the supervisor is temporarily behind.
        if self.pending_media.load(Ordering::Relaxed) >= MEDIA_BACKLOG {
            return Ok(());
        }
        self.pending_media.fetch_add(1, Ordering::Relaxed);
        if self
            .media
            .send(OutPacket {
                tag,
                payload: payload.to_vec(),
                ack: None,
            })
            .is_err()
        {
            self.pending_media.fetch_sub(1, Ordering::Relaxed);
            return Err(io::Error::new(
                io::ErrorKind::BrokenPipe,
                "IPC writer stopped",
            ));
        }
        Ok(())
    }
}



fn resolution() -> (u32, u32) {
    if let Ok(value) = env::var("GS_MUPEN64PLUS_RESOLUTION") {
        let mut parts = value
            .trim()
            .split(['x', 'X', ','])
            .filter_map(|part| part.trim().parse::<u32>().ok());
        if let (Some(width), Some(height)) = (parts.next(), parts.next()) {
            return (width.clamp(64, 2048), height.clamp(64, 2048));
        }
    }
    let width = env::var("GS_MUPEN64PLUS_WIDTH")
        .ok()
        .and_then(|v| v.parse::<u32>().ok())
        .unwrap_or(640)
        .clamp(64, 2048);
    let height = env::var("GS_MUPEN64PLUS_HEIGHT")
        .ok()
        .and_then(|v| v.parse::<u32>().ok())
        .unwrap_or(480)
        .clamp(64, 2048);
    (width, height)
}

fn extract_plugins(directory: &Path) -> Result<(PathBuf, PathBuf), String> {
    let audio = directory.join("libgs_audio.so");
    let input = directory.join("libgs_input.so");
    fs::write(&audio, include_bytes!(concat!(env!("OUT_DIR"), "/libgs_audio.so")))
        .map_err(|error| format!("No se pudo extraer el plugin de audio: {error}"))?;
    fs::write(&input, include_bytes!(concat!(env!("OUT_DIR"), "/libgs_input.so")))
        .map_err(|error| format!("No se pudo extraer el plugin de entrada: {error}"))?;
    Ok((audio, input))
}

fn encode_backend() -> String {
    let info = egl::current_gl_info();
    let mut text = if info.renderer.is_empty() || info.renderer == "desconocido" {
        "OpenGL GLideN64".to_string()
    } else {
        format!(
            "OpenGL GLideN64 · {} · {}",
            info.renderer.trim(),
            info.version.trim()
        )
    };
    if text.len() > 1800 {
        let mut end = 1800;
        while !text.is_char_boundary(end) {
            end -= 1;
        }
        text.truncate(end);
    }
    text
}

fn wait_done(done: &mpsc::Receiver<Result<(), String>>, timeout: Duration) -> Option<Result<(), String>> {
    match done.recv_timeout(timeout) {
        Ok(result) => Some(result),
        Err(mpsc::RecvTimeoutError::Timeout) => None,
        Err(mpsc::RecvTimeoutError::Disconnected) => Some(Ok(())),
    }
}

fn execute_stop(api: CoreApi, done: &mpsc::Receiver<Result<(), String>>) -> Option<Result<(), String>> {
    unsafe { (api.do_command)(M64CMD_STOP, 0, null_mut()) };
    wait_done(done, Duration::from_secs(8))
}

struct Workers {
    frame: Option<thread::JoinHandle<()>>,
    audio: Option<thread::JoinHandle<()>>,
    stats: Option<thread::JoinHandle<()>>,
}
impl Workers {
    /// Stop every thread that can call into the video/audio plugins before the
    /// emulation thread unloads those libraries.
    fn stop(&mut self, engine: &Engine) {
        engine.shutdown.store(true, Ordering::Release);
        for handle in [
            self.frame.take(),
            self.audio.take(),
            self.stats.take(),
        ]
        .into_iter()
        .flatten()
        {
            let _ = handle.join();
        }
    }
}

fn state_save(
    api: CoreApi,
    states_dir: &Path,
    engine: &Engine,
    paused: &mut bool,
    counter: &mut u64,
) -> Result<Vec<u8>, String> {
    engine.state.clear_save();
    let was_paused = *paused;
    if was_paused {
        let result = unsafe { (api.do_command)(M64CMD_RESUME, 0, null_mut()) };
        if result != M64ERR_SUCCESS {
            return Err(format!("No se pudo reanudar para guardar el estado ({result})"));
        }
        let _ = engine.wait_next_frame(Duration::from_millis(1000));
    }
    let result = (|| -> Result<Vec<u8>, String> {
        let path = states_dir.join(format!("save-{}.m64p", *counter));
        *counter = counter.wrapping_add(1);
        let _ = fs::remove_file(&path);
        let cpath = CString::new(path.to_string_lossy().as_bytes())
            .map_err(|_| "Ruta de estado inválida".to_string())?;
        let result = unsafe {
            (api.do_command)(
                M64CMD_STATE_SAVE,
                1, // savestates_type_m64p
                cpath.as_ptr() as *mut c_void,
            )
        };
        if result != M64ERR_SUCCESS {
            return Err(format!("Mupen64Plus rechazó guardar el estado ({result})"));
        }
        let completed = engine
            .state
            .wait_save(Duration::from_secs(8))
            .ok_or_else(|| "Tiempo agotado al guardar el estado".to_string())?;
        if !completed {
            let _ = fs::remove_file(&path);
            return Err("Mupen64Plus no pudo guardar el estado".into());
        }
        let data = fs::read(&path)
            .map_err(|error| format!("No se pudo leer el estado guardado: {error}"))?;
        let _ = fs::remove_file(&path);
        if data.is_empty() {
            return Err("El estado guardado está vacío".into());
        }
        Ok(data)
    })();
    if was_paused {
        let pause_result = unsafe { (api.do_command)(M64CMD_PAUSE, 0, null_mut()) };
        if pause_result != M64ERR_SUCCESS && result.is_ok() {
            return Err(format!(
                "No se pudo repausar tras guardar el estado ({pause_result})"
            ));
        }
    }
    result
}

fn state_load(
    api: CoreApi,
    states_dir: &Path,
    engine: &Engine,
    bytes: &[u8],
    paused: &mut bool,
    counter: &mut u64,
) -> Result<(), String> {
    engine.state.clear_load();
    let path = states_dir.join(format!("load-{}.m64p", *counter));
    *counter = counter.wrapping_add(1);
    fs::write(&path, bytes)
        .map_err(|error| format!("No se pudo preparar el estado: {error}"))?;
    let was_paused = *paused;
    let mut resumed = false;
    if was_paused {
        let result = unsafe { (api.do_command)(M64CMD_RESUME, 0, null_mut()) };
        if result != M64ERR_SUCCESS {
            let _ = fs::remove_file(&path);
            return Err(format!("No se pudo reanudar para cargar el estado ({result})"));
        }
        let _ = engine.wait_next_frame(Duration::from_millis(1000));
        resumed = true;
    }
    let result = (|| -> Result<(), String> {
        let cpath = CString::new(path.to_string_lossy().as_bytes())
            .map_err(|_| "Ruta de estado inválida".to_string())?;
        let result = unsafe {
            (api.do_command)(M64CMD_STATE_LOAD, 0, cpath.as_ptr() as *mut c_void)
        };
        if result != M64ERR_SUCCESS {
            return Err(format!("Mupen64Plus rechazó cargar el estado ({result})"));
        }
        let completed = engine
            .state
            .wait_load(Duration::from_secs(8))
            .ok_or_else(|| "Tiempo agotado al cargar el estado".to_string())?;
        if !completed {
            return Err("Mupen64Plus no pudo cargar el estado".into());
        }
        Ok(())
    })();
    let _ = fs::remove_file(&path);
    if resumed {
        let pause_result = unsafe { (api.do_command)(M64CMD_PAUSE, 0, null_mut()) };
        if pause_result != M64ERR_SUCCESS && result.is_ok() {
            return Err(format!(
                "No se pudo repausar tras cargar el estado ({pause_result})"
            ));
        }
    }
    result
}

fn spawn_frame_worker(
    receiver: mpsc::Receiver<FrameJob>,
    sender: Arc<SocketSender>,
    engine: Arc<Engine>,
    quality: u8,
) -> Option<thread::JoinHandle<()>> {
    thread::Builder::new()
        .name("mupen64plus-jpeg".into())
        .spawn(move || {
            let mut sequence = 0u32;
            let mut frame = Vec::with_capacity(64 * 1024);
            loop {
                match receiver.recv_timeout(Duration::from_millis(100)) {
                    Ok(mut job) => {
                        if engine.shutdown.load(Ordering::Acquire) {
                            break;
                        }
                        sequence = sequence.wrapping_add(1);
                        // Flip bottom-up OpenGL rows to top-down in place.
                        let stride = job.width as usize * 3;
                        for y in 0..job.height as usize / 2 {
                            let top = y * stride;
                            let bottom = (job.height as usize - 1 - y) * stride;
                            for i in 0..stride {
                                job.rgb.swap(top + i, bottom + i);
                            }
                        }
                        frame.clear();
                        if frame.capacity() < job.rgb.len() / 8 + 1024 {
                            frame.reserve(job.rgb.len() / 8 + 1024);
                        }
                        frame.extend_from_slice(&protocol::video_header(
                            sequence,
                            job.width,
                            job.height,
                        ));
                        if Encoder::new(&mut frame, quality)
                            .encode(&job.rgb, job.width, job.height, ColorType::Rgb)
                            .is_ok()
                            && sender.send_media(TAG_VIDEO, &frame).is_err()
                        {
                            break;
                        }
                    }
                    Err(mpsc::RecvTimeoutError::Timeout) => {
                        if engine.shutdown.load(Ordering::Acquire) {
                            break;
                        }
                    }
                    Err(mpsc::RecvTimeoutError::Disconnected) => break,
                }
            }
        })
        .ok()
}

fn spawn_audio_worker(
    sender: Arc<SocketSender>,
    engine: Arc<Engine>,
) -> Option<thread::JoinHandle<()>> {
    let read = engine.audio_read.get().copied()?;
    thread::Builder::new()
        .name("mupen64plus-audio".into())
        .spawn(move || {
            let mut buf = vec![0u8; 8192];
            let mut pending: Vec<u8> = Vec::with_capacity(8192);
            let mut sequence = 0u32;
            let mut current_rate = 0u32;
            let mut last_sent = Instant::now();
            let mut packet = Vec::with_capacity(8192);
            while !engine.shutdown.load(Ordering::Acquire) {
                if !engine.ready.load(Ordering::Acquire) {
                    thread::sleep(Duration::from_millis(5));
                    continue;
                }
                let mut rate = 0u32;
                let bytes = unsafe {
                    read(
                        buf.as_mut_ptr() as *mut c_void,
                        buf.len(),
                        &mut rate as *mut u32,
                    )
                };
                if engine.shutdown.load(Ordering::Acquire) {
                    break;
                }
                if bytes >= 4
                    && bytes % 4 == 0
                    && (protocol::AUDIO_RATE_MIN..=protocol::AUDIO_RATE_MAX).contains(&rate)
                {
                    pending.extend_from_slice(&buf[..bytes]);
                    current_rate = rate;
                }
                // Batch small ring reads into ~20 ms PCM packets so the IPC
                // writer and the browser audio scheduler are not flooded.
                if !pending.is_empty()
                    && (pending.len() >= 4096
                        || last_sent.elapsed() >= Duration::from_millis(25))
                {
                    if current_rate != 0 {
                        sequence = sequence.wrapping_add(1);
                        packet.clear();
                        packet.extend_from_slice(&protocol::audio_header(sequence, current_rate));
                        packet.extend_from_slice(&pending);
                        if sender.send_media(TAG_AUDIO, &packet).is_err() {
                            break;
                        }
                    }
                    pending.clear();
                    last_sent = Instant::now();
                }
                thread::sleep(Duration::from_millis(2));
            }
        })
        .ok()
}

fn spawn_stats_worker(
    sender: Arc<SocketSender>,
    engine: Arc<Engine>,
) -> Option<thread::JoinHandle<()>> {
    thread::Builder::new()
        .name("mupen64plus-stats".into())
        .spawn(move || {
            let mut last = Instant::now();
            while !engine.shutdown.load(Ordering::Acquire) {
                thread::sleep(Duration::from_millis(100));
                if engine.shutdown.load(Ordering::Acquire) {
                    break;
                }
                let elapsed = last.elapsed();
                if elapsed < Duration::from_secs(1) {
                    continue;
                }
                let frames = engine.frames.swap(0, Ordering::Relaxed);
                let seconds = elapsed.as_secs_f64().max(0.001);
                let fps = frames as f64 / seconds;
                let frame_ms = if frames > 0 {
                    seconds * 1000.0 / frames as f64
                } else {
                    0.0
                };
                let mut payload = Vec::with_capacity(20);
                payload.extend_from_slice(&fps.to_le_bytes());
                payload.extend_from_slice(&frame_ms.to_le_bytes());
                payload.extend_from_slice(&0u32.to_le_bytes());
                if sender.send_media(TAG_STATS, &payload).is_err() {
                    break;
                }
                last = Instant::now();
            }
        })
        .ok()
}

fn run(
    mut reader_stream: UnixStream,
    sender: Arc<SocketSender>,
    rom_path: &Path,
    battery_path: &Path,
) -> Result<(), String> {
    let paths = ffi::discover()?;
    let workdir = tempfile::Builder::new()
        .prefix("gs-m64p-")
        .tempdir()
        .map_err(|error| format!("No se pudo crear el directorio temporal: {error}"))?;
    let saves_dir = workdir.path().join("saves");
    let states_dir = workdir.path().join("states");
    let config_dir = match env::var_os("GS_MUPEN64PLUS_CONFIG") {
        Some(path) if !path.is_empty() => PathBuf::from(path),
        _ => workdir.path().join("config"),
    };
    for dir in [&saves_dir, &states_dir, &config_dir] {
        fs::create_dir_all(dir)
            .map_err(|error| format!("No se pudo crear {}: {error}", dir.display()))?;
    }
    let saved = battery::read_archive(battery_path)?;
    battery::extract_archive(&saved, &saves_dir)?;
    let (audio_plugin, input_plugin) = extract_plugins(workdir.path())?;
    let (width, height) = resolution();
    let emumode = env::var("GS_MUPEN64PLUS_EMUMODE")
        .ok()
        .and_then(|value| value.parse::<i32>().ok())
        .unwrap_or(2)
        .clamp(0, 2);
    let jpeg_quality = protocol::env_jpeg_quality();

    let (frame_tx, frame_rx) = mpsc::sync_channel::<FrameJob>(2);
    let engine = Arc::new(Engine::new(frame_tx));
    ENGINE
        .set(engine.clone())
        .map_err(|_| "El motor Mupen64Plus ya estaba inicializado".to_string())?;

    let options = SetupOptions {
        paths: &paths,
        config_dir: &config_dir,
        saves_dir: &saves_dir,
        states_dir: &states_dir,
        audio_plugin: &audio_plugin,
        input_plugin: &input_plugin,
        rom_path,
        width,
        height,
        emumode,
        debug: debug_callback,
        state: state_callback,
        render_hook,
        engine: &engine,
    };
    let mut session = CoreSession::setup(options)?;
    let api = session.api();
    let (done_tx, done_rx) = mpsc::channel::<Result<(), String>>();
    let (release_tx, release_rx) = mpsc::channel::<()>();
    let emulation = thread::Builder::new()
        .name("mupen64plus-emulation".into())
        .spawn(move || {
            let result = session.execute();
            let _ = done_tx.send(result);
            // Keep plugins loaded until the main thread has stopped the media
            // threads, which call into the audio and video plugin libraries.
            let _ = release_rx.recv();
            session.shutdown();
            drop(session);
        })
        .map_err(|error| format!("No se pudo iniciar el hilo de emulación: {error}"))?;

    // Wait until the core has initialized OpenGL and produced a first render
    // callback. The server only marks the session ready after this point.
    let deadline = Instant::now() + Duration::from_secs(120);
    let mut first_frame = false;
    loop {
        {
            let mut seen = lock(&engine.frame_seen);
            while !*seen {
                let now = Instant::now();
                if now >= deadline {
                    break;
                }
                let wait = (deadline - now).min(Duration::from_millis(100));
                let (guard, _) = engine
                    .frame_cv
                    .wait_timeout(seen, wait)
                    .unwrap_or_else(|poisoned| poisoned.into_inner());
                seen = guard;
            }
            if *seen {
                first_frame = true;
            }
        }
        if first_frame {
            break;
        }
        match done_rx.try_recv() {
            Ok(Err(error)) => return Err(error),
            Ok(Ok(())) => return Err("La emulación terminó antes del primer fotograma".into()),
            Err(mpsc::TryRecvError::Disconnected) => {
                return Err("El hilo de emulación terminó inesperadamente".into())
            }
            Err(mpsc::TryRecvError::Empty) => {}
        }
        if Instant::now() >= deadline {
            unsafe { (api.do_command)(M64CMD_STOP, 0, null_mut()) };
            return Err("Tiempo agotado esperando el primer fotograma de Mupen64Plus".into());
        }
    }

    let ready = encode_backend();
    sender
        .send_blocking(TAG_READY, ready.as_bytes())
        .map_err(|error| format!("No se pudo anunciar el backend: {error}"))?;
    engine.ready.store(true, Ordering::Release);

    let mut workers = Workers {
        frame: spawn_frame_worker(frame_rx, sender.clone(), engine.clone(), jpeg_quality),
        audio: spawn_audio_worker(sender.clone(), engine.clone()),
        stats: spawn_stats_worker(sender.clone(), engine.clone()),
    };

    let (command_tx, command_rx) = mpsc::sync_channel::<(u8, Vec<u8>)>(8);
    let _ = thread::Builder::new()
        .name("mupen64plus-ipc-reader".into())
        .spawn(move || loop {
            match protocol::read_packet(&mut reader_stream, protocol::MAX_PACKET) {
                Ok(packet) => {
                    if command_tx.send(packet).is_err() {
                        break;
                    }
                }
                Err(_) => break,
            }
        });

    let mut paused = false;
    let mut last_battery = Instant::now();
    let mut battery_signature = battery::signature(&saves_dir);
    let mut state_counter = 0u64;
    let mut emulation = Some(emulation);

    loop {
        if sender.failed() {
            return Err("Conexión IPC cerrada".into());
        }
        match done_rx.try_recv() {
            Ok(result) => {
                // The emulation thread is waiting for permission to unload its
                // plugins; stop media workers first.
                workers.stop(&engine);
                let _ = release_tx.send(());
                if let Some(handle) = emulation.take() {
                    let _ = handle.join();
                }
                return Err(match result {
                    Ok(()) => "La emulación se detuvo inesperadamente".into(),
                    Err(error) => error,
                });
            }
            Err(mpsc::TryRecvError::Disconnected) => {
                workers.stop(&engine);
                return Err("El proceso de emulación terminó inesperadamente".into());
            }
            Err(mpsc::TryRecvError::Empty) => {}
        }
        match command_rx.recv_timeout(Duration::from_millis(250)) {
            Ok((tag, bytes)) => match tag {
                TAG_INPUT => {
                    if let Some(words) = protocol::decode_four_words(&bytes) {
                        engine.set_inputs(&words);
                    }
                }
                TAG_RIGHT if bytes.len() == 8 => {}
                TAG_PAUSE if bytes.len() == 1 => {
                    let requested = bytes[0] != 0;
                    if requested == paused {
                        let _ = sender.send_blocking(TAG_ACK, &[]);
                        continue;
                    }
                    if requested {
                        // Release every controller before asking the core to pause.
                        engine.set_inputs(&[0; 4]);
                        let result = unsafe { (api.do_command)(M64CMD_PAUSE, 0, null_mut()) };
                        if result != M64ERR_SUCCESS {
                            let _ = sender.send_blocking(
                                TAG_ERROR,
                                format!("Mupen64Plus no pudo pausar ({result})").as_bytes(),
                            );
                        } else {
                            paused = true;
                            let _ = sender.send_blocking(TAG_ACK, &[]);
                        }
                    } else {
                        let result = unsafe { (api.do_command)(M64CMD_RESUME, 0, null_mut()) };
                        if result != M64ERR_SUCCESS {
                            let _ = sender.send_blocking(
                                TAG_ERROR,
                                format!("Mupen64Plus no pudo reanudar ({result})").as_bytes(),
                            );
                        } else {
                            paused = false;
                            let _ = sender.send_blocking(TAG_ACK, &[]);
                        }
                    }
                }
                TAG_BATTERY => match battery::export_archive(&saves_dir) {
                    Ok(bytes) => {
                        if sender.send_blocking(TAG_BATTERY, &bytes).is_err() {
                            return Err("Conexión IPC cerrada al guardar la batería".into());
                        }
                        battery_signature = battery::signature(&saves_dir);
                    }
                    Err(error) => {
                        let _ = sender.send_blocking(TAG_ERROR, error.as_bytes());
                    }
                },
                TAG_STATE => match state_save(
                    api,
                    &states_dir,
                    engine.as_ref(),
                    &mut paused,
                    &mut state_counter,
                ) {
                    Ok(bytes) => {
                        if sender.send_blocking(TAG_STATE, &bytes).is_err() {
                            return Err("Conexión IPC cerrada al guardar el estado".into());
                        }
                    }
                    Err(error) => {
                        let _ = sender.send_blocking(TAG_ERROR, error.as_bytes());
                    }
                },
                TAG_LOAD_STATE => match state_load(
                    api,
                    &states_dir,
                    engine.as_ref(),
                    &bytes,
                    &mut paused,
                    &mut state_counter,
                ) {
                    Ok(()) => {
                        if sender.send_blocking(TAG_ACK, &[]).is_err() {
                            return Err("Conexión IPC cerrada al cargar el estado".into());
                        }
                    }
                    Err(error) => {
                        let _ = sender.send_blocking(TAG_ERROR, error.as_bytes());
                    }
                },
                TAG_STOP => {
                    engine.set_inputs(&[0; 4]);
                    let stopped = execute_stop(api, &done_rx);
                    let Some(result) = stopped else {
                        return Err("Tiempo agotado al detener Mupen64Plus".into());
                    };
                    workers.stop(&engine);
                    let _ = release_tx.send(());
                    if let Some(handle) = emulation.take() {
                        let _ = handle.join();
                    }
                    if let Err(error) = result {
                        return Err(error);
                    }
                    let bytes = match battery::export_archive(&saves_dir) {
                        Ok(bytes) => bytes,
                        Err(error) => {
                            let _ = sender.send_blocking(TAG_ERROR, error.as_bytes());
                            return Err(error);
                        }
                    };
                    if sender.send_blocking(TAG_BATTERY, &bytes).is_err() {
                        return Err("Conexión IPC cerrada al cerrar la partida".into());
                    }
                    return Ok(());
                }
                _ => {
                    let _ = sender.send_blocking(TAG_ERROR, b"Comando de emulacion desconocido");
                }
            },
            Err(mpsc::RecvTimeoutError::Timeout) => {}
            Err(mpsc::RecvTimeoutError::Disconnected) => {
                // The server closed the pipe (shutdown or crash): stop the core
                // and exit without trying to send a fatal packet.
                engine.set_inputs(&[0; 4]);
                let stopped = execute_stop(api, &done_rx);
                if stopped.is_some() {
                    workers.stop(&engine);
                    let _ = release_tx.send(());
                    if let Some(handle) = emulation.take() {
                        let _ = handle.join();
                    }
                } else {
                    engine.shutdown.store(true, Ordering::Release);
                }
                return Ok(());
            }
        }
        if last_battery.elapsed() >= Duration::from_secs(3) {
            last_battery = Instant::now();
            let signature = battery::signature(&saves_dir);
            if signature != battery_signature {
                match battery::export_archive(&saves_dir) {
                    Ok(bytes) => {
                        if sender.send_blocking(TAG_BATTERY_PERIODIC, &bytes).is_err() {
                            return Err("Conexión IPC cerrada al guardar la batería".into());
                        }
                        battery_signature = signature;
                    }
                    Err(error) => eprintln!("Mupen64Plus: no se pudo exportar la batería: {error}"),
                }
            }
        }
    }
}

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let args: Vec<_> = env::args_os().collect();
    if args.len() != 4 {
        return Err("Usage: mupen64plus-runner SOCKET ROM BATTERY".into());
    }
    let stream = UnixStream::connect(Path::new(&args[1]))?;
    stream.set_write_timeout(Some(Duration::from_secs(3)))?;
    let writer_stream = stream.try_clone()?;
    let sender = Arc::new(SocketSender::start(writer_stream));
    let rom = Path::new(&args[2]);
    let battery = Path::new(&args[3]);
    match run(stream, sender.clone(), rom, battery) {
        Ok(()) => Ok(()),
        Err(error) => {
            let _ = sender.send_blocking(TAG_FATAL, error.as_bytes());
            Err(error.into())
        }
    }
}
