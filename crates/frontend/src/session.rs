//! Thin television client. Emulation, cartridge saves and input arbitration
//! are owned by the local server; this module receives JPEG and PCM only.
use emulator_api::PlayerInput;
use input::Mapping;
use js_sys::{Array, Uint8Array};
use leptos::{prelude::*, task::spawn_local};
use serde::Deserialize;
use serde_json::{Value, json};
use std::{cell::RefCell, collections::VecDeque};
use wasm_bindgen::{JsCast, JsValue, closure::Closure};
use wasm_bindgen_futures::JsFuture;
use web_sys::{
    AudioBufferSourceNode, AudioContext, BinaryType, Blob, CloseEvent, Event, GainNode,
    HtmlImageElement, MessageEvent, RequestInit, Response, Url, WebSocket,
};

type Notice = RwSignal<String>;
type Flag = RwSignal<bool>;

fn core_name(core: Option<&str>) -> String {
    let Some(id) = core else {
        return "Núcleo desconocido".into();
    };
    emulator_api::REGISTRY
        .iter()
        .find(|item| item.id == id)
        .map(|item| item.name.to_string())
        .unwrap_or_else(|| id.to_string())
}
fn running_label(core: Option<&str>) -> String {
    match core {
        Some(id) => format!("{} en ejecución", core_name(Some(id))),
        None => "Partida en ejecución".into(),
    }
}

#[derive(Clone, Deserialize, Default)]
struct Status {
    active: bool,
    paused: bool,
    #[serde(default)]
    game_id: Option<String>,
    #[serde(default)]
    error: Option<String>,
    #[serde(default)]
    fps: f64,
    #[serde(default)]
    frame_ms: f64,
    #[serde(default)]
    backend: Option<String>,
    #[serde(default)]
    core: Option<String>,
    #[serde(default)]
    unsupported: u32,
    #[serde(default)]
    input_words: [u32; 4],
    #[serde(default)]
    disc_index: u32,
    #[serde(default)]
    disc_count: u32,
}
struct Audio {
    context: AudioContext,
    gain: GainNode,
    next: f64,
    nodes: VecDeque<(f64, AudioBufferSourceNode)>,
}
impl Audio {
    fn new(volume: f32) -> Result<Self, JsValue> {
        let context = AudioContext::new()?;
        let gain = context.create_gain()?;
        gain.gain().set_value(volume);
        gain.connect_with_audio_node(&context.destination())?;
        let _ = context.resume();
        Ok(Self {
            context,
            gain,
            next: 0.,
            nodes: VecDeque::new(),
        })
    }
    fn flush(&mut self) {
        for (_, node) in self.nodes.drain(..) {
            let _ = node
                .unchecked_ref::<web_sys::AudioScheduledSourceNode>()
                .stop();
        }
        self.next = 0.;
    }
    fn push(&mut self, rate: u32, pcm: &[u8]) -> Result<(), JsValue> {
        if !(8000..=192000).contains(&rate)
            || pcm.is_empty()
            || pcm.len() % 4 != 0
            || pcm.len() > rate as usize * 4
        {
            return Ok(());
        }
        let now = self.context.current_time();
        while self.nodes.front().is_some_and(|(end, _)| *end <= now) {
            self.nodes.pop_front();
        }
        if self.context.state() != web_sys::AudioContextState::Running {
            return Ok(());
        }
        if self.next - now > 0.18 {
            return Ok(());
        }
        let frames = (pcm.len() / 4) as u32;
        let buffer = self.context.create_buffer(2, frames, rate as f32)?;
        let mut channels = [
            Vec::with_capacity(frames as usize),
            Vec::with_capacity(frames as usize),
        ];
        for sample in pcm.chunks_exact(4) {
            for channel in 0..2 {
                channels[channel].push(
                    i16::from_le_bytes([sample[channel * 2], sample[channel * 2 + 1]]) as f32
                        / 32768.,
                );
            }
        }
        for (i, channel) in channels.iter().enumerate() {
            buffer.copy_to_channel(channel, i as i32)?;
        }
        let node = self.context.create_buffer_source()?;
        node.set_buffer(Some(&buffer));
        node.connect_with_audio_node(&self.gain)?;
        if self.next < now {
            self.next = now + 0.035;
        }
        node.start_with_when(self.next)?;
        self.next += frames as f64 / rate as f64;
        self.nodes.push_back((self.next, node));
        Ok(())
    }
}
struct Socket {
    ws: WebSocket,
    _message: Closure<dyn FnMut(MessageEvent)>,
    _close: Closure<dyn FnMut(CloseEvent)>,
    _error: Closure<dyn FnMut(Event)>,
}
impl Drop for Socket {
    fn drop(&mut self) {
        self.ws.set_onmessage(None);
        self.ws.set_onclose(None);
        self.ws.set_onerror(None);
        let _ = self.ws.close();
    }
}
struct Client {
    socket: Option<Socket>,
    status: Notice,
    stats: Notice,
    diagnostics: Notice,
    audio_blocked: Flag,
    active: Flag,
    paused: Flag,
    busy: Flag,
    game_id: RwSignal<Option<String>>,
    disc_index: RwSignal<u32>,
    disc_count: RwSignal<u32>,
    last: Status,
    retry_at: f64,
    last_input: [u32; 4],
    last_right: [u16; 4],
    last_input_time: f64,
    audio: Option<Audio>,
    decoded_frames: u32,
    last_sample: f64,
    decoded_fps: f64,
    pending_input: Option<([u32; 4], [bool; 4], f64)>,
    input_rtt: Option<f64>,
    volume: f32,
    image: Option<HtmlImageElement>,
    url: Option<String>,
    pending_image: Option<Vec<u8>>,
    loading_image: bool,
    image_generation: u64,
    loading_generation: u64,
    _loaded: Option<Closure<dyn FnMut(Event)>>,
}
impl Client {
    fn update(&mut self, next: Status) {
        if !next.active || next.paused || next.game_id != self.last.game_id {
            if let Some(audio) = self.audio.as_mut() {
                audio.flush();
            }
        }
        if !next.active || next.game_id != self.last.game_id {
            self.pending_image = None;
            if let Some(image) = self.image.as_ref() {
                let _ = image.remove_attribute("src");
            }
            if let Some(url) = self.url.take() {
                let _ = Url::revoke_object_url(&url);
            }
            self.image_generation = self.image_generation.wrapping_add(1);
            self.loading_image = false;
            self.last_input = [0; 4];
            self.last_right = [0; 4];
            self.last_input_time = 0.;
            self.pending_input = None;
            self.input_rtt = None;
            self.decoded_frames = 0;
            self.decoded_fps = 0.;
            self.last_sample = now();
        }
        self.active.set(next.active);
        self.paused.set(next.paused);
        self.game_id.set(next.game_id.clone());
        self.disc_index.set(next.disc_index);
        self.disc_count.set(next.disc_count);
        if next.active {
            self.stats.set(format!(
                "{:.1} FPS · {:.2} ms/núcleo · {}",
                next.fps,
                next.frame_ms,
                next.backend.as_deref().unwrap_or("Servidor")
            ));
            if !self.last.active || next.game_id != self.last.game_id {
                self.status
                    .set(running_label(next.core.as_deref().or(self.last.core.as_deref())));
            }
        } else {
            self.stats.set("Sin partida".into());
        }
        if next.error != self.last.error {
            if let Some(error) = next.error.as_ref() {
                self.status.set(error.clone());
            }
        }
        let time = now();
        if let Some((expected, changed, sent)) = self.pending_input {
            if time - sent > 1000. {
                self.pending_input = None;
            } else if (0..4).all(|i| !changed[i] || expected[i] == next.input_words[i]) {
                self.input_rtt = Some(time - sent);
                self.pending_input = None;
            }
        }
        if time - self.last_sample >= 1000. {
            self.decoded_fps = self.decoded_frames as f64 * 1000. / (time - self.last_sample);
            self.decoded_frames = 0;
            self.last_sample = time;
        }
        let audio = self
            .audio
            .as_ref()
            .filter(|audio| audio.context.state() == web_sys::AudioContextState::Running)
            .map(|audio| {
                format!(
                    "Audio PCM · cola {:.0} ms",
                    ((audio.next - audio.context.current_time()) * 1000.).max(0.)
                )
            })
            .unwrap_or_else(|| "Audio sin activar".into());
        self.audio_blocked.set(
            next.active
                && self.audio.as_ref().is_none_or(|audio| {
                    audio.context.state() != web_sys::AudioContextState::Running
                }),
        );
        let latency = self
            .input_rtt
            .map(|ms| format!("{ms:.1} ms"))
            .unwrap_or_else(|| "sin muestra".into());
        self.diagnostics.set(if next.active {
            format!("Vídeo {:.1} FPS · {audio} · RTT de entrada al servidor {latency} · primitivas sin soporte {}",
                self.decoded_fps,next.unsupported)
        }else{"Sin transmisión activa".into()});
        self.last = next;
    }
    fn show_image(&mut self, jpeg: Vec<u8>) {
        if self.loading_image {
            self.pending_image = Some(jpeg);
            return;
        }
        if self.image.is_none() {
            let Some(image) = document()
                .get_element_by_id("screen")
                .and_then(|v| v.dyn_into::<HtmlImageElement>().ok())
            else {
                return;
            };
            let loaded = Closure::<dyn FnMut(Event)>::new(move |event: Event| {
                CLIENT.with(|cell| {
                    if let Some(client) = cell.borrow_mut().as_mut() {
                        if client.loading_generation != client.image_generation {
                            return;
                        }
                        client.loading_image = false;
                        if event.type_() == "load" {
                            client.decoded_frames = client.decoded_frames.saturating_add(1);
                        } else if let Some(url) = client.url.take() {
                            let _ = Url::revoke_object_url(&url);
                        }
                        if let Some(jpeg) = client.pending_image.take() {
                            client.show_image(jpeg);
                        }
                    }
                })
            });
            image.set_onload(Some(loaded.as_ref().unchecked_ref()));
            image.set_onerror(Some(loaded.as_ref().unchecked_ref()));
            self._loaded = Some(loaded);
            self.image = Some(image);
        }
        let array = Array::new();
        array.push(&Uint8Array::from(jpeg.as_slice()));
        let options = web_sys::BlobPropertyBag::new();
        options.set_type("image/jpeg");
        if let Ok(blob) = Blob::new_with_u8_array_sequence_and_options(&array, &options) {
            if let Ok(url) = Url::create_object_url_with_blob(&blob) {
                self.loading_image = true;
                self.loading_generation = self.image_generation;
                self.image.as_ref().unwrap().set_src(&url);
                if let Some(old) = self.url.replace(url) {
                    let _ = Url::revoke_object_url(&old);
                }
            }
        }
    }
}

thread_local! {static CLIENT:RefCell<Option<Client>>=const{RefCell::new(None)};}
fn now() -> f64 {
    window().performance().map_or(0., |p| p.now())
}

pub fn attach(
    active: Flag,
    paused: Flag,
    busy: Flag,
    game_id: RwSignal<Option<String>>,
    status: Notice,
    stats: Notice,
    diagnostics: Notice,
    audio_blocked: Flag,
    disc_index: RwSignal<u32>,
    disc_count: RwSignal<u32>,
) {
    CLIENT.with(|cell| {
        *cell.borrow_mut() = Some(Client {
            socket: None,
            status,
            stats,
            diagnostics,
            audio_blocked,
            active,
            paused,
            busy,
            game_id,
            disc_index,
            disc_count,
            last: Status::default(),
            retry_at: 0.,
            last_input: [0; 4],
            last_right: [0; 4],
            last_input_time: 0.,
            audio: None,
            decoded_frames: 0,
            last_sample: now(),
            decoded_fps: 0.,
            pending_input: None,
            input_rtt: None,
            volume: 0.75,
            image: None,
            url: None,
            pending_image: None,
            loading_image: false,
            image_generation: 0,
            loading_generation: 0,
            _loaded: None,
        })
    });
    ensure_socket();
}

fn ensure_socket() {
    CLIENT.with(|cell| {
        let mut client = cell.borrow_mut();
        let Some(client) = client.as_mut() else {
            return;
        };
        if client
            .socket
            .as_ref()
            .is_some_and(|s| s.ws.ready_state() <= WebSocket::OPEN)
            || now() < client.retry_at
        {
            return;
        }
        client.socket.take();
        client.retry_at = now() + 1000.;
        let location = window().location();
        let protocol = if location.protocol().unwrap_or_default() == "https:" {
            "wss"
        } else {
            "ws"
        };
        let address = format!(
            "{protocol}://{}/api/stream",
            location.host().unwrap_or_default()
        );
        let Ok(ws) = WebSocket::new(&address) else {
            return;
        };
        ws.set_binary_type(BinaryType::Arraybuffer);
        let receive = Closure::<dyn FnMut(MessageEvent)>::new(move |event: MessageEvent| {
            CLIENT.with(|cell| {
                let mut client = cell.borrow_mut();
                let Some(client) = client.as_mut() else {
                    return;
                };
                let data = event.data();
                if let Some(text) = data.as_string() {
                    if let Ok(state) = serde_json::from_str::<Status>(&text) {
                        client.update(state);
                    }
                    return;
                }
                if !client.last.active || !data.is_instance_of::<js_sys::ArrayBuffer>() {
                    return;
                }
                let bytes = Uint8Array::new(&data).to_vec();
                if bytes.len() < 9 {
                    return;
                }
                match bytes[0] {
                    1 => client.show_image(bytes[9..].to_vec()),
                    2 => {
                        let rate = u32::from_le_bytes(bytes[5..9].try_into().unwrap());
                        if !client.last.paused {
                            if let Some(audio) = client.audio.as_mut() {
                                let _ = audio.push(rate, &bytes[9..]);
                            }
                        }
                    }
                    _ => (),
                }
            });
        });
        let closed = Closure::<dyn FnMut(CloseEvent)>::new(move |_| {
            CLIENT.with(|cell| {
                if let Some(client) = cell.borrow_mut().as_mut() {
                    client.active.set(false);
                    client.busy.set(false);
                    if let Some(audio) = client.audio.as_mut() {
                        audio.flush();
                    }
                    client
                        .status
                        .set("Conexión interrumpida. Reconectando…".into());
                    client.retry_at = now() + 500.;
                }
            });
        });
        let error = Closure::<dyn FnMut(Event)>::new(move |_| {
            CLIENT.with(|cell| {
                if let Some(client) = cell.borrow_mut().as_mut() {
                    client.status.set("Conexión con el servidor…".into());
                }
            });
        });
        ws.set_onmessage(Some(receive.as_ref().unchecked_ref()));
        ws.set_onclose(Some(closed.as_ref().unchecked_ref()));
        ws.set_onerror(Some(error.as_ref().unchecked_ref()));
        client.socket = Some(Socket {
            ws,
            _message: receive,
            _close: closed,
            _error: error,
        });
        client.last_input_time = 0.;
    });
}
pub fn controls(inputs: [PlayerInput; 4]) {
    ensure_socket();
    CLIENT.with(|cell| {
        let mut state = cell.borrow_mut();
        let Some(client) = state.as_mut() else { return };
        if !client.last.active || client.last.paused {
            return;
        }
        let Some(socket) = client
            .socket
            .as_ref()
            .filter(|s| s.ws.ready_state() == WebSocket::OPEN)
        else {
            return;
        };
        if socket.ws.buffered_amount() > 1024 {
            return;
        }
        let words = inputs.map(|p| {
            u32::from(p.buttons) | ((p.x as u8 as u32) << 16) | ((p.y as u8 as u32) << 24)
        });
        // Right analog sticks travel in four extra bytes (x/y per player).
        let right = inputs.map(|p| {
            u16::from_le_bytes([p.rx as u8, p.ry as u8])
        });
        let time = now();
        if client.last_input == words
            && client.last_right == right
            && time - client.last_input_time < 250.
        {
            return;
        }
        let mut bytes: Vec<_> = words.iter().flat_map(|w| w.to_le_bytes()).collect();
        bytes.extend(right.iter().flat_map(|r| r.to_le_bytes()));
        if socket.ws.send_with_u8_array(&bytes).is_ok() {
            if client.last_input != words {
                let changed = std::array::from_fn(|i| client.last_input[i] != words[i]);
                client.pending_input = Some((words, changed, time));
            }
            client.last_input = words;
            client.last_right = right;
            client.last_input_time = time;
        }
    });
}

fn activate_audio() {
    CLIENT.with(|cell| {
        if let Some(client) = cell.borrow_mut().as_mut() {
            if let Some(audio) = client.audio.as_ref() {
                let _ = audio.context.resume();
            } else {
                match Audio::new(client.volume) {
                    Ok(audio) => client.audio = Some(audio),
                    Err(_) => client
                        .status
                        .set("El navegador no puede reproducir audio".into()),
                }
            }
        }
    });
}
pub fn volume(value: f32) {
    activate_audio();
    CLIENT.with(|cell| {
        if let Some(client) = cell.borrow_mut().as_mut() {
            client.volume = value.clamp(0., 1.);
            if let Some(audio) = client.audio.as_ref() {
                audio.gain.gain().set_value(client.volume);
            }
        }
    });
}
async fn post(path: &str, body: Option<Value>) -> Result<Status, String> {
    let init = RequestInit::new();
    init.set_method("POST");
    let headers = web_sys::Headers::new().map_err(|_| "Cabeceras")?;
    if let Some(body) = body {
        headers
            .set("Content-Type", "application/json")
            .map_err(|_| "Cabeceras")?;
        init.set_body(&body.to_string().into());
    }
    init.set_headers(&headers);
    let response: Response = JsFuture::from(window().fetch_with_str_and_init(path, &init))
        .await
        .map_err(|_| "Sin conexión")?
        .dyn_into()
        .map_err(|_| "Respuesta inválida")?;
    let text = JsFuture::from(response.text().map_err(|_| "Respuesta inválida")?)
        .await
        .map_err(|_| "Respuesta inválida")?
        .as_string()
        .unwrap_or_default();
    if !response.ok() {
        return Err(format!("{} · {}", response.status(), text));
    }
    serde_json::from_str(&text).map_err(|_| "Estado inválido del servidor".into())
}
fn command(path: &str, body: Option<Value>, label: &'static str, done: impl Into<String>) {
    command_then(path, body, label, done, || {});
}
fn command_then(
    path: &str,
    body: Option<Value>,
    label: &'static str,
    done: impl Into<String>,
    success: impl FnOnce() + 'static,
) {
    let done = done.into();
    let path = path.to_owned();
    let allowed = CLIENT.with(|cell| {
        if let Some(client) = cell.borrow().as_ref() {
            if client.busy.get_untracked() {
                return false;
            }
            client.busy.set(true);
            client.status.set(label.into());
            true
        } else {
            false
        }
    });
    if !allowed {
        return;
    }
    spawn_local(async move {
        let result = post(&path, body).await;
        CLIENT.with(|cell| {
            if let Some(client) = cell.borrow_mut().as_mut() {
                client.busy.set(false);
                match result {
                    Ok(status) => {
                        let error = status.error.clone();
                        client.update(status);
                        if let Some(error) = error {
                            client.status.set(error);
                        } else {
                            client.status.set(done);
                            success();
                        }
                    }
                    Err(error) => client.status.set(error),
                }
            }
        });
    });
}
pub fn start(game_id: String, core: String, ports: [Mapping; 4]) {
    activate_audio();
    ensure_socket();
    let running = running_label(Some(&core));
    command(
        "/api/session/start",
        Some(json!({"game_id":game_id,"core":core,"ports":ports})),
        "Cargando en el servidor…",
        running,
    );
}
pub fn pause(value: bool) {
    pause_then(value, || {});
}
pub fn pause_then(value: bool, success: impl FnOnce() + 'static) {
    if !value {
        activate_audio()
    }
    let running = CLIENT.with(|cell| {
        let core = cell
            .borrow()
            .as_ref()
            .and_then(|client| client.last.core.clone());
        running_label(core.as_deref())
    });
    command_then(
        "/api/session/pause",
        Some(json!({"paused":value})),
        "Cambiando estado…",
        if value {
            "Partida en pausa".to_string()
        } else {
            running
        },
        success,
    );
}
pub fn save() {
    command(
        "/api/session/save",
        None,
        "Guardando…",
        "Guardado de cartucho completado",
    )
}
pub fn close() {
    command(
        "/api/session/stop",
        None,
        "Guardando y cerrando…",
        "Partida cerrada",
    )
}
pub fn swap_disc(index: u32) {
    command(
        "/api/session/disc",
        Some(json!({"index":index})),
        "Cambiando disco…",
        "Disco cambiado",
    )
}
pub fn quick_state(slot: u8, save: bool) {
    command(
        &format!("/api/session/state/{slot}"),
        Some(json!({"action":if save{"save"}else{"load"}})),
        if save {
            "Guardando estado…"
        } else {
            "Cargando estado…"
        },
        if save {
            "Estado guardado"
        } else {
            "Estado recuperado"
        },
    );
}
pub fn mapping(ports: [Mapping; 4]) {
    if CLIENT.with(|cell| {
        cell.borrow()
            .as_ref()
            .is_some_and(|client| client.last.active)
    }) {
        command(
            "/api/session/mapping",
            Some(json!({"ports":ports})),
            "Asignando mandos…",
            "Mandos actualizados",
        );
    }
}
