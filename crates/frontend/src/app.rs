use emulator_api::{InputLayout, PlayerInput, REGISTRY};
use input::Mapping;
use leptos::{prelude::*, task::spawn_local};
use serde::{Deserialize, Serialize};
use serde_json::json;
use std::{cell::RefCell, collections::BTreeMap, rc::Rc};
use wasm_bindgen::{JsCast, prelude::*};
use wasm_bindgen_futures::JsFuture;
use web_sys::{
    FileList, Gamepad, GamepadButton, KeyboardEvent, MessageEvent, RequestInit, Response,
};

#[derive(Clone, Deserialize, PartialEq)]
struct Game {
    id: String,
    name: String,
    bytes: usize,
    region: String,
    system: String,
    core: String,
    aspect_ratio: (u32, u32),
    cover: bool,
    #[serde(default)]
    input_layout: InputLayout,
    #[serde(default = "default_players")]
    players: usize,
    #[serde(default)]
    core_name: String,
}
fn default_players() -> usize {
    4
}
fn system_label(system: &str) -> &'static str {
    match system {
        "n64" => "N64",
        "nes" => "NES",
        "snes" => "SNES",
        "gb" => "GB",
        "gbc" => "GBC",
        "gba" => "GBA",
        "genesis" => "Mega Drive",
        "sms" => "Master System",
        "gg" => "Game Gear",
        "pce" => "PC Engine",
        "ngp" => "Neo Geo Pocket",
        "ngpc" => "Neo Geo Pocket Color",
        "ws" => "WonderSwan",
        "wsc" => "WonderSwan Color",
        "ps1" => "PlayStation",
        _ => "Consola",
    }
}
fn accepted_extensions() -> String {
    let mut extensions: Vec<&str> = REGISTRY
        .iter()
        .filter(|core| core.playable)
        .flat_map(|core| core.extensions.iter().copied())
        .collect();
    extensions.sort_unstable();
    extensions.dedup();
    extensions
        .into_iter()
        .map(|ext| format!(".{ext}"))
        .chain(std::iter::once(".zip".to_string()))
        .collect::<Vec<_>>()
        .join(",")
}
fn max_upload_for(name: &str) -> f64 {
    let ext = name.rsplit_once('.').map(|(_, e)| e.to_ascii_lowercase());
    if ext.as_deref() == Some("zip") {
        return 4_294_967_295.0;
    }
    ext.and_then(|ext| {
        REGISTRY.iter().find(|core| {
            core.playable && core.extensions.iter().any(|e| ext.eq_ignore_ascii_case(e))
        })
    })
    .map(|core| core.max_rom_bytes as f64)
    .unwrap_or(64.0 * 1024.0 * 1024.0)
}
#[derive(Clone, Deserialize, Default)]
struct Phones {
    running: bool,
    #[serde(default)]
    home_request: u64,
    #[serde(default)]
    escape_request: u64,
    connected: [bool; 4],
    controls: [Vec<String>; 4],
    #[serde(default)]
    qr: Vec<String>,
}

fn read<T: serde::de::DeserializeOwned>(key: &str) -> Option<T> {
    let s = window().local_storage().ok()??.get_item(key).ok()??;
    serde_json::from_str(&s).ok()
}
fn write<T: Serialize>(key: &str, v: &T) {
    if let Ok(Some(store)) = window().local_storage() {
        let _ = store.set_item(key, &serde_json::to_string(v).unwrap());
    }
}
async fn api<T: serde::de::DeserializeOwned>(
    method: &str,
    url: &str,
    body: Option<&web_sys::File>,
) -> Result<T, String> {
    let init = RequestInit::new();
    init.set_method(method);
    if let Some(file) = body {
        init.set_body(file)
    }
    let net = |_| String::from("Sin conexión con Game-Station");
    let r: Response = JsFuture::from(window().fetch_with_str_and_init(url, &init))
        .await
        .map_err(net)?
        .unchecked_into();
    let text = JsFuture::from(r.text().map_err(net)?)
        .await
        .map_err(net)?
        .as_string()
        .unwrap_or_default();
    if !r.ok() {
        return Err(text);
    }
    serde_json::from_str(&text).map_err(|e| e.to_string())
}
#[derive(Clone, Debug, Default, Deserialize, Serialize)]
struct BackendSettings {
    #[serde(default)]
    backends: BTreeMap<String, String>,
}
async fn json_api<T: serde::de::DeserializeOwned>(
    method: &str,
    url: &str,
    body: Option<&serde_json::Value>,
) -> Result<T, String> {
    let init = RequestInit::new();
    init.set_method(method);
    let headers = web_sys::Headers::new().map_err(|_| "Cabeceras".to_string())?;
    if let Some(body) = body {
        headers
            .set("Content-Type", "application/json")
            .map_err(|_| "Cabeceras".to_string())?;
        let payload: JsValue = body.to_string().into();
        init.set_body(&payload);
    }
    init.set_headers(&headers);
    let response: Response = JsFuture::from(window().fetch_with_str_and_init(url, &init))
        .await
        .map_err(|_| "Sin conexión con Game-Station".to_string())?
        .dyn_into()
        .map_err(|_| "Respuesta inválida".to_string())?;
    let text = JsFuture::from(response.text().map_err(|_| "Respuesta inválida".to_string())?)
        .await
        .map_err(|_| "Respuesta inválida".to_string())?
        .as_string()
        .unwrap_or_default();
    if !response.ok() {
        return Err(text);
    }
    serde_json::from_str(&text).map_err(|error| error.to_string())
}
fn selected_core(backends: &BTreeMap<String, String>, system: &str, fallback: &str) -> String {
    backends
        .get(system)
        .filter(|id| {
            emulator_api::REGISTRY.iter().any(|core| {
                core.playable && core.system == system && core.id == id.as_str()
            })
        })
        .cloned()
        .unwrap_or_else(|| fallback.to_string())
}
fn backend_options(
    backends: RwSignal<BTreeMap<String, String>>,
    status: Notice,
) -> impl IntoView {
    let mut systems: Vec<&'static str> = Vec::new();
    for core in emulator_api::REGISTRY.iter().filter(|core| core.playable) {
        if !systems.contains(&core.system) {
            systems.push(core.system);
        }
    }
    systems
        .into_iter()
        .filter_map(move |system| {
            let cores: Vec<_> = emulator_api::REGISTRY
                .iter()
                .filter(|core| core.playable && core.system == system)
                .collect();
            if cores.len() <= 1 {
                return None;
            }
            let default_id = cores[0].id;
            let field_label = format!("Backend {}", system.to_uppercase());
            let text_label = field_label.clone();
            let options: Vec<_> = cores.iter().map(|core| (core.id, core.name)).collect();
            Some(view! {
                <label>{text_label}" "
                    <select aria-label=field_label
                        prop:value=move|| backends.with(|map| {
                            map.get(system).cloned().unwrap_or_else(|| default_id.to_string())
                        })
                        on:change=move |ev| {
                            let value = event_target_value(&ev);
                            let next = backends.with_untracked(|current| {
                                let mut next = current.clone();
                                next.insert(system.to_string(), value);
                                next
                            });
                            backends.set(next.clone());
                            spawn_local(async move {
                                status.set("Guardando backend…".into());
                                match json_api::<BackendSettings>(
                                    "PUT",
                                    "/api/settings",
                                    Some(&json!({"backends":next})),
                                ).await {
                                    Ok(saved) => {
                                        backends.set(saved.backends);
                                        status.set("Backend guardado".into());
                                    }
                                    Err(error) => status.set(error),
                                }
                            });
                        }>
                        {options.into_iter().map(|(id, name)| view!{
                            <option value=id selected=move|| backends.with(|map| {
                                map.get(system).map(String::as_str).unwrap_or(default_id) == id
                            })>{name}</option>
                        }).collect_view()}
                    </select>
                </label>
            })
        })
        .collect_view()
}
type Games = RwSignal<Vec<Game>>;
type Notice = RwSignal<String>;
type Ports = RwSignal<[Mapping; 4]>;
fn refresh(games: Games, status: Notice) {
    spawn_local(async move {
        match api("GET", "/api/games", None).await {
            Ok(list) => {
                if games.with_untracked(|old| old != &list) {
                    games.set(list);
                }
            }
            Err(msg) => status.set(msg),
        }
    });
}
fn system_choices() -> Vec<(&'static str, &'static str)> {
    let mut list: Vec<(&'static str, &'static str)> = Vec::new();
    for core in REGISTRY.iter().filter(|core| core.playable) {
        if !list.iter().any(|(system, _)| *system == core.system) {
            list.push((core.system, core.directory));
        }
    }
    list
}
fn refresh_covers(status: Notice) {
    spawn_local(async move {
        status.set("Buscando portadas en Libretro Thumbnails…".into());
        let init = RequestInit::new();
        init.set_method("POST");
        match JsFuture::from(window().fetch_with_str_and_init("/api/covers/refresh", &init)).await {
            Ok(value) => {
                let response: Response = value.unchecked_into();
                if response.ok() {
                    status.set("Buscando portadas en segundo plano. La biblioteca se actualizará al terminar.".into());
                } else {
                    status.set("No se pudieron iniciar las portadas.".into());
                }
            }
            Err(_) => status.set("Sin conexión con Game-Station".into()),
        }
    });
}
fn upload(files: FileList, games: Games, status: Notice) {
    let files: Vec<_> = (0..files.length()).filter_map(|i| files.get(i)).collect();
    spawn_local(async move {
        let (mut added, mut duplicates, mut failed) = (0usize, 0usize, vec![]);
        for file in files {
            let name = file.name();
            if file.size() > max_upload_for(&name) {
                failed.push(format!("{name} (demasiado grande)"));
                continue;
            }
            status.set(format!("Importando {name}…"));
            let encoded = js_sys::encode_uri_component(&name);
            if name.to_ascii_lowercase().ends_with(".zip") {
                let url = format!("/api/import-archive/{encoded}");
                match api::<serde_json::Value>("POST", &url, Some(&file)).await {
                    Ok(v) => {
                        added += v["imported"].as_array().map_or(0, Vec::len);
                        duplicates += v["duplicates"].as_array().map_or(0, Vec::len);
                        if let Some(list) = v["failed"].as_array() {
                            for item in list {
                                let entry = item["name"].as_str().unwrap_or("archivo");
                                failed.push(entry.to_string());
                            }
                        }
                    }
                    Err(msg) => failed.push(format!("{name}: {msg}")),
                }
            } else {
                let url = format!("/api/import/{encoded}");
                match api::<serde_json::Value>("POST", &url, Some(&file)).await {
                    Ok(v) if v["duplicate"] == true => duplicates += 1,
                    Ok(_) => added += 1,
                    Err(msg) => failed.push(format!("{name}: {msg}")),
                }
            }
        }
        let errors = if failed.is_empty() {
            String::new()
        } else {
            format!(" · Error en {}", failed.join(", "))
        };
        status.set(format!(
            "Importados {added} · Duplicados {duplicates}{errors}"
        ));
        refresh(games, status);
    });
}

#[wasm_bindgen]
extern "C" {
    #[wasm_bindgen(js_namespace = stationNavigation, js_name = menuAction)]
    fn menu_action(action: &str);
    #[wasm_bindgen(js_namespace = stationNavigation, js_name = focusPage)]
    fn focus_page(first: bool);
    #[wasm_bindgen(js_namespace = stationNavigation, js_name = showDialog)]
    fn show_dialog(id: &str);
    #[wasm_bindgen(js_namespace = stationNavigation, js_name = dismissDialog)]
    fn dismiss_dialog() -> bool;
    #[wasm_bindgen(js_namespace = stationNavigation, js_name = pauseDialog)]
    fn pause_dialog(open: bool);
    #[wasm_bindgen(js_namespace = stationNavigation)]
    fn fullscreen();
}

fn watch_catalog(games: Games, status: Notice) {
    let Ok(events) = web_sys::EventSource::new("/api/catalog-events") else {
        refresh(games, status);
        return;
    };
    let receive = Closure::<dyn FnMut()>::new(move || refresh(games, status));
    events.set_onmessage(Some(receive.as_ref().unchecked_ref()));
    receive.forget();
    std::mem::forget(events);
}

#[derive(Clone, Copy)]
struct Menu {
    page: RwSignal<usize>,
    active: RwSignal<bool>,
    paused: RwSignal<bool>,
    busy: RwSignal<bool>,
}
impl Menu {
    fn playing(self) -> bool {
        self.page.get_untracked() == 3
            && self.active.get_untracked()
            && !self.paused.get_untracked()
    }
    fn visit(self, page: usize) {
        self.page.set(page);
        request_animation_frame(move || focus_page(false));
    }
    fn back(self) {
        if dismiss_dialog() || self.busy.get_untracked() {
            return;
        }
        if self.page.get_untracked() == 3 && self.active.get_untracked() {
            super::session::pause(!self.paused.get_untracked());
        } else {
            self.visit(if self.page.get_untracked() == 3 { 1 } else { 0 });
        }
    }
    fn press(self, button: &str) {
        if self.busy.get_untracked() {
            return;
        }
        if self.playing() {
            if button == "pause" {
                super::session::pause(true);
            }
        } else if button == "B" {
            self.back();
        } else {
            menu_action(button);
        }
    }
}
fn start_phones(qr: RwSignal<Vec<String>>, error: Notice) {
    error.set(String::new());
    spawn_local(async move {
        match api::<Phones>("POST", "/api/phones", None).await {
            Ok(p) => qr.set(p.qr),
            Err(msg) => error.set(msg),
        }
    });
}
fn listen(
    phones: RwSignal<Phones>,
    qr: RwSignal<Vec<String>>,
    error: Notice,
    menu: Menu,
    ports: Ports,
    custom: RwSignal<bool>,
) {
    let Ok(events) = web_sys::EventSource::new("/api/inputs") else {
        error.set("No se pudo abrir el canal de entrada.".into());
        return;
    };
    let home_requested = RwSignal::new(false);
    Effect::new(move |_| {
        if home_requested.get() && !menu.busy.get() {
            home_requested.set(false);
            let home = move || {
                while dismiss_dialog() {}
                if document().fullscreen_element().is_some() {
                    document().exit_fullscreen();
                }
                menu.visit(0);
            };
            if menu.active.get_untracked() && !menu.paused.get_untracked() {
                super::session::pause_then(true, home);
            } else {
                home();
            }
        }
    });
    let escape_requested = RwSignal::new(false);
    Effect::new(move |_| {
        if escape_requested.get() && !menu.busy.get() {
            escape_requested.set(false);
            if menu.active.get_untracked() && !menu.paused.get_untracked() {
                super::session::pause(true);
            }
        }
    });
    // Treat the first SSE snapshot as a baseline, including after a TV reload.
    let mut last_home_request = None;
    let mut last_escape_request = None;
    let mut wait_release = false;
    let receive = Closure::<dyn FnMut(MessageEvent)>::new(move |event: MessageEvent| {
        let Some(next) = event
            .data()
            .as_string()
            .and_then(|s| serde_json::from_str::<Phones>(&s).ok())
        else {
            return;
        };
        let previous = phones.get_untracked();
        if next.running && last_home_request.is_some_and(|last| next.home_request > last) {
            home_requested.set(true);
            wait_release = true;
        }
        last_home_request = next.running.then_some(next.home_request);
        if next.running && last_escape_request.is_some_and(|last| next.escape_request > last) {
            escape_requested.set(true);
        }
        last_escape_request = next.running.then_some(next.escape_request);
        let connected = next.connected[0];
        let held = &next.controls[0];
        if connected && !previous.connected[0] {
            wait_release = true;
            if !custom.get_untracked() && ports.with_untracked(|p| p[0].source != "phone0") {
                ports.update(|p| p[0].source = "phone0".into());
                super::session::mapping(ports.get_untracked());
            }
            if menu.page.get_untracked() == 0 {
                request_animation_frame(|| focus_page(true));
            }
        }
        if next.running && !previous.running {
            error.set(String::new());
        }
        if previous.running && !next.running {
            qr.set(vec![]);
            error.set("Se perdió la conexión con Controller.".into());
        }
        let contains = |button: &str| held.iter().any(|s| s == button);
        if connected && !wait_release {
            if contains("Start") && contains("Select") && menu.playing() {
                wait_release = true;
                menu.press("pause");
            } else if !menu.playing() {
                for button in ["up", "down", "left", "right", "A", "B"] {
                    if contains(button) && !previous.controls[0].iter().any(|s| s == button) {
                        menu.press(button);
                        if menu.busy.get_untracked() {
                            wait_release = true;
                        }
                        break;
                    }
                }
            }
        }
        if held.is_empty() {
            wait_release = false;
        }
        phones.set(next);
    });
    events.set_onmessage(Some(receive.as_ref().unchecked_ref()));
    receive.forget();
    let lost = Closure::<dyn FnMut()>::new(move || {
        phones.set(Phones::default());
        error.set("Canal de mandos interrumpido. Reconectando…".into());
    });
    events.set_onerror(Some(lost.as_ref().unchecked_ref()));
    lost.forget();
    std::mem::forget(events);
}
fn input_loop(
    phones: RwSignal<Phones>,
    ports: Ports,
    display: RwSignal<[String; 4]>,
    timing: Notice,
    menu: Menu,
    layout: Memo<InputLayout>,
    players: Memo<usize>,
) {
    let keys = Rc::new(RefCell::new(Vec::<String>::new()));
    for (name, down) in [("keydown", true), ("keyup", false)] {
        let keys = keys.clone();
        let listener = Closure::<dyn FnMut(KeyboardEvent)>::new(move |e: KeyboardEvent| {
            let code = e.code();
            let playing = menu.playing();
            if down
                && matches!(
                    e.key().as_str(),
                    "Escape" | "Backspace" | "GoBack" | "BrowserBack" | "ContextMenu"
                )
            {
                if !e
                    .target()
                    .is_some_and(|t| t.is_instance_of::<web_sys::HtmlInputElement>())
                {
                    e.prevent_default();
                    if !e.repeat() {
                        menu.back();
                    }
                    return;
                }
            }
            let field = e.target().is_some_and(|t| {
                t.is_instance_of::<web_sys::HtmlInputElement>()
                    || t.is_instance_of::<web_sys::HtmlSelectElement>()
            });
            if !playing && down && !field {
                let dir = match e.key().as_str() {
                    "ArrowLeft" => Some("left"),
                    "ArrowRight" => Some("right"),
                    "ArrowUp" => Some("up"),
                    "ArrowDown" => Some("down"),
                    _ => None,
                };
                if let Some(action) = dir {
                    e.prevent_default();
                    menu_action(action);
                    return;
                }
            }
            if playing
                && !field
                && matches!(
                    code.as_str(),
                    "ArrowUp" | "ArrowDown" | "ArrowLeft" | "ArrowRight" | "Space" | "Enter"
                )
            {
                e.prevent_default();
            }
            if e.repeat() {
                return;
            }

            let mut v = keys.borrow_mut();
            v.retain(|s| s != &code);
            if down
                && !e.target().is_some_and(|t| {
                    t.is_instance_of::<web_sys::HtmlInputElement>()
                        || t.is_instance_of::<web_sys::HtmlSelectElement>()
                })
            {
                v.push(code);
            }
        });
        window()
            .add_event_listener_with_callback(name, listener.as_ref().unchecked_ref())
            .unwrap();
        listener.forget();
    }
    let release = keys.clone();
    window_event_listener(leptos::ev::blur, move |_| release.borrow_mut().clear());
    let mut last = 0.;
    let mut count = 0;
    let mut previous = [false; 6];
    let mut combo_down = false;
    let mut was_playing = false;
    let mut await_release = [false; 4];
    request_animation_frame_loop(move || {
        let now = window().performance().unwrap().now();
        if last == 0. {
            last = now
        }
        count += 1;
        if now - last >= 1000. {
            timing.set(format!(
                "{:.1} Hz · {:.2} ms",
                (count as f64) * 1000. / (now - last),
                (now - last) / count as f64
            ));
            last = now;
            count = 0;
        }
        let pads = window().navigator().get_gamepads().unwrap_or_default();
        let current_layout = layout.get_untracked();
        let current_players = players.get_untracked();
        let playing = menu.playing();
        let mut nav = [false; 6];
        let mut combo = false;
        let host_pad = ports.with_untracked(|p| {
            p[0].source
                .strip_prefix("pad")
                .and_then(|n| n.parse::<u32>().ok())
                .or_else(|| (!p[1..].iter().any(|m| m.source == "pad0")).then_some(0))
        });
        if let Some(pad) = host_pad.and_then(|n| pads.get(n).dyn_into::<Gamepad>().ok()) {
            let buttons = pad.buttons();
            let pressed = |n| {
                buttons
                    .get(n)
                    .dyn_into::<GamepadButton>()
                    .is_ok_and(|b| b.pressed())
            };
            combo = pressed(8) && pressed(9);
            for (i, n) in [14, 15, 12, 13, 0, 1].into_iter().enumerate() {
                nav[i] = pressed(n);
            }
        }
        if combo && !combo_down && playing {
            menu.press("pause");
        }
        combo_down = combo;
        if !playing && !combo {
            for (i, button) in ["left", "right", "up", "down", "A", "B"]
                .into_iter()
                .enumerate()
            {
                if nav[i] && !previous[i] {
                    menu.press(button);
                }
            }
        }
        previous = nav;
        let mut words = [PlayerInput::default(); 4];
        let next = ports.with_untracked(|maps| {
            std::array::from_fn(|i| {
                let map = &maps[i];
                let src = map.source.as_str();
                if i >= current_players {
                    return "No usado en esta consola".into();
                }
                let input = if src == "keyboard" {
                    map.keys_for(current_layout, &keys.borrow())
                } else if let Some(n) = src
                    .strip_prefix("phone")
                    .and_then(|n| n.parse::<usize>().ok())
                    .filter(|n| *n < 4)
                {
                    let Some(v) = phones.with_untracked(|p| {
                        p.connected[n].then(|| map.digital_for(current_layout, &p.controls[n]))
                    }) else {
                        return "Esperando celular".into();
                    };
                    v
                } else if let Some(n) = src.strip_prefix("pad").and_then(|n| n.parse().ok()) {
                    let Ok(pad) = pads.get(n).dyn_into::<Gamepad>() else {
                        return "Pulsa un botón del mando".into();
                    };
                    let axes: Vec<_> = pad
                        .axes()
                        .iter()
                        .map(|v| v.as_f64().unwrap_or_default() as f32)
                        .collect();
                    let buttons: Vec<_> = pad
                        .buttons()
                        .iter()
                        .map(|v| v.unchecked_into::<GamepadButton>().pressed())
                        .collect();
                    map.gamepad_for(current_layout, &buttons, &axes)
                } else {
                    return "Sin asignar".into();
                };
                if playing && !src.starts_with("phone") {
                    words[i] = input;
                }
                format!(
                    "X {:+}   Y {:+}   RX {:+}   RY {:+}   ·   {:04X}",
                    input.x, input.y, input.rx, input.ry, input.buttons
                )
            })
        });
        if playing && !was_playing {
            await_release = [true; 4];
        }
        was_playing = playing;
        for (word, blocked) in words.iter_mut().zip(&mut await_release) {
            if *blocked {
                *blocked = *word != PlayerInput::default();
                *word = PlayerInput::default();
            }
        }
        super::session::controls(words);
        if display.with_untracked(|d| d != &next) {
            display.set(next)
        }
    });
}
fn request_animation_frame_loop(mut f: impl FnMut() + 'static) {
    fn step(mut f: impl FnMut() + 'static) {
        request_animation_frame(move || {
            f();
            step(f)
        });
    }
    f();
    step(f);
}

#[wasm_bindgen(start)]
pub fn start() {
    if window().location().pathname().as_deref() == Ok("/importar") {
        leptos::mount::mount_to_body(import_page);
    } else {
        leptos::mount::mount_to_body(app);
    }
}
fn file_picker(games: Games, status: Notice) -> impl IntoView {
    let accept = accepted_extensions();
    view! {<label class="drop">"Elegir archivos"<input type="file" multiple accept=accept on:change=move|ev|{
        let el=event_target::<web_sys::HtmlInputElement>(&ev);
        if let Some(files)=el.files(){upload(files,games,status)} el.set_value("");
    }/></label>}
}
fn import_page() -> impl IntoView {
    let status = Notice::new(String::new());
    let games = Games::new(vec![]);
    let formats = accepted_extensions().replace(',', ", ");
    view! {<main class="mobile-import"><div class="brand"><b>"✚"</b>"Game-Station"</div>
    <h1>"Importar juegos"</h1><p>{format!("Formatos admitidos: {formats}. Para importar muchos juegos o discos PS1 CUE/BIN/M3U, sube un único archivo .zip; se validan y aparecen en la biblioteca de la TV y las portadas se buscan automáticamente.")}</p>
    <p>"PlayStation 1 necesita tu propia BIOS (scph5501.bin, scph5500.bin o scph5502.bin) en la carpeta bios/ del servidor."</p>
    {file_picker(games,status)}<p role="status">{move||status.get()}</p></main>}
}

fn app() -> impl IntoView {
    let page = RwSignal::new(0usize);
    let active = RwSignal::new(false);
    let paused = RwSignal::new(false);
    let stats = Notice::new("Sin partida".into());
    let diagnostics = Notice::new("Sin transmisión activa".into());
    let volume = RwSignal::new(0.75f32);
    let audio_blocked = RwSignal::new(false);
    let disc_index = RwSignal::new(0u32);
    let disc_count = RwSignal::new(0u32);
    let games = Games::new(vec![]);
    let backends = RwSignal::new(BTreeMap::<String, String>::new());
    spawn_local(async move {
        if let Ok(settings) =
            json_api::<BackendSettings>("GET", "/api/settings", None).await
        {
            backends.set(settings.backends);
        }
    });
    let favorites = RwSignal::new(read::<Vec<String>>("favorites").unwrap_or_default());
    let recent = RwSignal::new(read::<Vec<String>>("recent").unwrap_or_default());
    let query = RwSignal::new(String::new());
    let filter = RwSignal::new(String::new());
    let status = Notice::new(String::new());
    let timing = Notice::new("Midiendo…".into());
    let busy = RwSignal::new(false);
    let running = RwSignal::new(None::<String>);
    let slot = RwSignal::new(1u8);
    let selected = RwSignal::new(None::<Game>);
    let saved: Option<[Mapping; 4]> = read("n64.ports");
    let custom = RwSignal::new(read("n64.custom").unwrap_or_else(|| {
        saved
            .as_ref()
            .is_some_and(|maps| maps.iter().enumerate().any(|(i, m)| *m != Mapping::port(i)))
    }));
    let ports = Ports::new(saved.unwrap_or_else(|| std::array::from_fn(Mapping::port)));
    let display = RwSignal::new(std::array::from_fn(|_| String::new()));
    let phones = RwSignal::new(Phones::default());
    let connected = Memo::new(move |_| phones.with(|p| p.connected));
    let service_on = Memo::new(move |_| phones.with(|p| p.running));
    let qr = RwSignal::new(Vec::new());
    let phone_error = Notice::new(String::new());
    let menu = Menu {
        page,
        active,
        paused,
        busy,
    };
    watch_catalog(games, status);
    listen(phones, qr, phone_error, menu, ports, custom);
    start_phones(qr, phone_error);
    super::session::attach(
        active,
        paused,
        busy,
        running,
        status,
        stats,
        diagnostics,
        audio_blocked,
        disc_index,
        disc_count,
    );
    let profile = Memo::new(move |_| {
        let current = running.get().or_else(|| selected.with(|g| g.as_ref().map(|g| g.id.clone())));
        games.with(|list| {
            list.iter()
                .find(|g| Some(&g.id) == current.as_ref())
                .map(|g| (g.input_layout, g.players))
                .unwrap_or((InputLayout::N64, 4))
        })
    });
    let layout = Memo::new(move |_| profile.get().0);
    let players = Memo::new(move |_| profile.get().1);
    input_loop(phones, ports, display, timing, menu, layout, players);
    let in_pause = Memo::new(move |_| page.get() == 3 && active.get() && paused.get());
    Effect::new(move |_| pause_dialog(in_pause.get()));
    let game_on = Memo::new(move |_| active.get());
    Effect::new(move |was_active: Option<bool>| {
        let is_active = game_on.get();
        if is_active {
            page.set(3);
        } else if was_active == Some(true) && page.get_untracked() == 3 {
            if document().fullscreen_element().is_some() {
                document().exit_fullscreen();
            }
            menu.visit(1);
        }
        is_active
    });
    // The catalog and the Controller stream can arrive in either order on reload.
    Effect::new(move |_| {
        let has_games = !games.with(Vec::is_empty);
        if has_games && connected.get_untracked()[0] && page.get_untracked() == 0 {
            request_animation_frame(|| {
                if document()
                    .active_element()
                    .is_some_and(|e| e.tag_name() == "BODY" || e.id() == "import-games")
                {
                    focus_page(true);
                }
            });
        }
    });
    let set_volume = move |ev| {
        let value = event_target_value(&ev).parse::<f32>().unwrap_or(75.) / 100.;
        volume.set(value);
        super::session::volume(value);
    };
    let card = move |g: Game, library: bool| {
        let game = g.clone();
        let id = g.id.clone();
        let star_id = id.clone();
        let star = move || favorites.with(|v| v.contains(&star_id));
        let hue = u32::from_str_radix(g.id.get(..6).unwrap_or("0"), 16).unwrap_or(0) % 360;
        let players_label = if g.players > 1 { format!(" · {}J", g.players) } else { String::new() };
        let meta = if g.region == "AUTO" {
            format!("{}{}", system_label(&g.system), players_label)
        } else {
            format!("{} · {}{}", system_label(&g.system), g.region, players_label)
        };
        view! {<article class="game">
            <button class="open" data-game=id.clone() aria-label=format!("Jugar {}",g.name) title=g.name.clone() disabled=move||busy.get() on:click=move |_|{
                selected.set(Some(game.clone()));page.set(3);
                if active.get_untracked() && running.with_untracked(|id|id.as_ref()==Some(&game.id)) {
                    super::session::pause(false);
                } else {
                    let core = backends.with_untracked(|map| selected_core(map, &game.system, &game.core));
                    super::session::start(game.id.clone(),core,ports.get_untracked());
                }
            }>
            {if g.cover{view!{<img class="cover" alt="" loading="lazy" src=format!("/api/cover/{}",g.id)/>}.into_any()}
              else{view!{<div class="placeholder" aria-hidden="true" style=format!("--hue:{hue}")><span>{g.name.clone()}</span><small>{system_label(&g.system)}</small></div>}.into_any()}}
            <strong>{g.name.clone()}</strong><small>{meta}</small>
            </button>
            {library.then(||{
                let mark=star.clone();
                view!{<button class="star" aria-label=format!("Favorito · {}",g.name) aria-pressed=move||mark().to_string() on:click=move |_|{
                    favorites.update(|v|{if v.contains(&id){v.retain(|f|f!=&id)}else{v.push(id.clone())}write("favorites",v)});
                    request_animation_frame(||focus_page(false));
                }>{move||if star(){"★"}else{"☆"}}</button>}
            })}
        </article>}
    };
    let shelf = move |title: &'static str, items: Vec<Game>, library: bool, grid: bool| {
        (!items.is_empty()).then(||view!{<section class="shelf" data-shelf=title data-grid=grid><h2>{title}</h2>
            <div class=if grid{"catalog-grid"}else{"rail"}>{items.into_iter().map(|g|card(g,library)).collect_view()}</div></section>})
    };
    let sorted = Memo::new(move |_| {
        let mut list = games.get();
        list.sort_by_key(|g| g.name.to_lowercase());
        list
    });
    let record_game = Memo::new(move |_| running.get().filter(|_| active.get()));
    Effect::new(move |_| {
        if let Some(id) = record_game.get() {
            recent.update(|r| {
                r.retain(|x| *x != id);
                r.insert(0, id);
                r.truncate(12);
                write("recent", r)
            });
        }
    });
    let change = move |n: usize, field: usize, value: String| {
        custom.set(true);
        write("n64.custom", &true);
        ports.update(|p| {
            match field {
                0 => p[n].source = value,
                1 => p[n].strength = value.parse().unwrap_or(80),
                _ => p[n].deadzone = value.parse().unwrap_or(5),
            }
            write("n64.ports", p)
        });
        super::session::mapping(ports.get_untracked());
    };
    view! {
        <header><span class="brand"><b>"✚"</b>"Game-Station"</span>
        <nav>{["Inicio","Biblioteca","Jugadores"].into_iter().enumerate().map(move |(i,title)|view!{
            <button class:active=move||page.get()==i on:click=move |_|menu.visit(i)>{title}</button>
        }).collect_view()}
        <button hidden=move||!active.get() on:click=move |_|menu.visit(3)>"Partida"</button>
        <button aria-label="Más opciones" on:click=move |_|show_dialog("more")>"Más ⋯"</button></nav></header>
        <main on:dragover=|ev:web_sys::DragEvent|ev.prevent_default() on:drop=move |ev:web_sys::DragEvent|{
            ev.prevent_default();
            if let Some(files)=ev.data_transfer().and_then(|d|d.files()){upload(files,games,status);menu.visit(1)}
        }>
        <p class="notice" role="status">{move||status.get()}</p>
        <section hidden=move||{page.get()>1}>
          <div hidden=move||page.get()!=0>
            {move|| if connected.get()[0] {
                view!{<p class="connected">"Jugador 1 conectado"</p>}.into_any()
            } else {
                view!{<div class="hero">
                    <div><small>"MANDO DE JUGADOR 1"</small><h1>"Escanea para usar tu celular como mando"</h1>
                    <p>{move||if phone_error.get().is_empty(){"Conecta tu celular a la misma red que la TV.".to_owned()}else{phone_error.get()}}</p>
                    <button hidden=move||phone_error.get().is_empty() on:click=move |_|start_phones(qr,phone_error)>"Reintentar"</button></div>
                    {move|| qr.with(|v|v.first().cloned()).map(|src|view!{<img class="pair-qr" alt="QR del jugador 1" src=src/>})}
                </div>}.into_any()
            }}
            {move||shelf("Recientes",recent.with(|r|games.with(|list|r.iter().filter_map(|id|list.iter().find(|g|&g.id==id).cloned()).collect())),false,false)}
            {move||shelf("Favoritos",sorted.get().into_iter().filter(|g|favorites.with(|v|v.contains(&g.id))).collect(),false,false)}
            {move||shelf("Biblioteca",sorted.get(),false,false)}
          </div>
          <div hidden=move||page.get()!=1><h1>"Biblioteca"</h1>
            <div class="row">
                <button on:click=move |_|show_dialog("search")>{move||query.with(|q|if q.is_empty(){"Buscar por nombre".into()}else{format!("Buscar · {q}")})}</button>
                <select aria-label="Filtrar" on:change=move|ev|filter.set(event_target_value(&ev))>
                    <option value="">"Todos"</option><option value="fav">"Favoritos"</option>{system_choices().into_iter().map(|(system,label)|view!{<option value=system>{label}</option>}).collect_view()}<option value="PAL">"PAL"</option><option value="NTSC">"NTSC"</option>
                </select>
                <button on:click=move |_|refresh(games,status)>"Actualizar"</button>
                <button on:click=move |_|refresh_covers(status)>"Buscar portadas"</button>
            </div>
            {move||{
                let q=query.get().to_lowercase();
                let f=filter.get();
                let items:Vec<_>=sorted.get().into_iter().filter(|g|g.name.to_lowercase().contains(&q) && match f.as_str() {
                    ""=>true,"fav"=>favorites.with(|v|v.contains(&g.id)),s=>g.region==s||g.system==s
                }).collect();
                if items.is_empty(){view!{<p>"No hay juegos en esta selección."</p>}.into_any()}
                else{shelf("Catálogo",items,true,true).into_any()}
            }}
          </div>
          <p hidden=move||page.get()!=0||!games.with(Vec::is_empty)>"La biblioteca está vacía."</p>
          <button id="import-games" on:click=move |_|show_dialog("import")>"Importar juegos"</button>
        </section>
        <section hidden=move||!matches!(page.get(),2|4)>
            <h1>{move||if page.get()==2{"Sala de jugadores"}else{"Ajustes"}}</h1>
            <p>"Asigna un dispositivo a cada jugador."</p>
            <div hidden=move||page.get()!=4>{backend_options(backends,status)}</div>
            <label hidden=move||page.get()!=4>"Volumen " <input aria-label="Volumen" type="range" min="0" max="100" step="5" prop:value=move||(volume.get()*100.).to_string() on:input=set_volume/></label>
            <div class="grid">{(0..4).map(move |n|view!{
                <article>
                    <small>{format!("JUGADOR 0{}",n+1)}</small>
                    <select disabled=move||busy.get() aria-label=format!("Dispositivo J{}",n+1) prop:value=move||ports.with(|p|p[n].source.clone())
                        on:change=move |ev|change(n,0,event_target_value(&ev))>
                        <option value="off">"Sin asignar"</option><option value="keyboard">"Teclado"</option>
                        {(0..4).map(|i|view!{<option value=format!("phone{i}")>{format!("Celular {}",i+1)}</option>}).collect_view()}
                        {(0..4).map(|i|view!{<option value=format!("pad{i}")>{format!("Mando {}",i+1)}</option>}).collect_view()}
                    </select>
                    <output>{move||display.with(|d|d[n].clone())}</output>
                    <div hidden=move||page.get()!=2>
                        <p>{move||format!("Celular {} · {}",n+1,if connected.get()[n]{"Conectado"}else{"Disponible"})}</p>
                        {move||qr.with(|v|v.get(n).cloned()).map(|src|view!{<img class="qr" alt=format!("Invitación J{}",n+1) src=src/>})}
                    </div>
                    <div hidden=move||page.get()!=4>
                    <label>"Palanca digital " {move||ports.with(|p|p[n].strength)}
                        <input disabled=move||busy.get() type="range" min="1" max="85" prop:value=move||ports.with(|p|p[n].strength.to_string()) on:change=move |ev|change(n,1,event_target_value(&ev))/>
                    </label>
                    <label>"Zona muerta (%) " {move||ports.with(|p|p[n].deadzone)}
                        <input disabled=move||busy.get() type="range" min="0" max="50" prop:value=move||ports.with(|p|p[n].deadzone.to_string()) on:change=move |ev|change(n,2,event_target_value(&ev))/>
                    </label></div>
                </article>}).collect_view()}</div>
            <button hidden=move||page.get()!=2 on:click=move |_|{
                if service_on.get_untracked(){
                    spawn_local(async move {
                        let init=RequestInit::new(); init.set_method("DELETE");
                        let response=JsFuture::from(window().fetch_with_str_and_init("/api/phones",&init)).await;
                        if !response.ok().and_then(|r|r.dyn_into::<Response>().ok()).is_some_and(|r|r.ok()){
                            status.set("No se pudieron desconectar los celulares.".into());
                        }
                    });
                } else {start_phones(qr,phone_error);}
            }>{move||if service_on.get(){"Desconectar celulares"}else{"Conectar celulares"}}</button>
            <details><summary>"Controles por consola"</summary>
                <p>"Teclado general · Flechas para dirección · Z = B, X = A · Q y E = L y R · A y S = Y y X · Intro = Start · Shift derecho = Select. En N64 se conserva WASD, IJKL, Espacio y Q/E."</p>
                <p>"PlayStation añade las palancas izquierda y derecha del mando físico como analógicas."</p>
                {system_choices().into_iter().filter_map(|(system,_)| REGISTRY.iter().find(|c| c.playable && c.system == system)).map(|core| view!{<p><b>{system_label(core.system)}</b>" · "{core.controls.join(" · ")}</p>}).collect_view()}
            </details>
            <p>{move||format!("Jugadores disponibles en la selección actual: {}", if players.get() > 1 { format!("{}", players.get()) } else { "1".into() })}</p>
        </section>
        <section hidden=move||page.get()!=3>
            <h1>{move||{
                let current=running.get();
                games.with(|list|list.iter().find(|g|Some(&g.id)==current.as_ref()).map(|g|g.name.clone()))
                    .or_else(||selected.with(|g|g.as_ref().map(|g|g.name.clone()))).unwrap_or_else(||"Partida".into())
            }}</h1>
            <div id="game-stage" hidden=move||!active.get() style=move||{
                let id=running.get();
                let ratio=games.with(|list|list.iter().find(|g|Some(&g.id)==id.as_ref()).map(|g|g.aspect_ratio)).unwrap_or((4,3));
                format!("--ratio:{}",ratio.0 as f64/ratio.1.max(1) as f64)
            }>
                <img id="screen" alt="Vídeo de la partida"/>
                <dialog id="pause-menu" aria-labelledby="pause-title" on:cancel=move|ev:web_sys::Event|{ev.prevent_default();menu.back();}>
                  <div class="game-menu"><h2 id="pause-title">"Partida en pausa"</h2>
                    <button class="primary" on:click=move |_|super::session::pause(false)>"Continuar"</button>
                    <button on:click=move |_|super::session::save()>"Guardar"</button>
                    <select aria-label="Ranura de estado" prop:value=move||slot.get().to_string() on:change=move|ev|slot.set(event_target_value(&ev).parse().unwrap_or(1))>
                        {(1..=4).map(|n|view!{<option value=n.to_string()>{format!("Ranura {n}")}</option>}).collect_view()}
                    </select>
                    <button on:click=move |_|super::session::quick_state(slot.get_untracked(),true)>"Guardar estado"</button>
                    <button on:click=move |_|super::session::quick_state(slot.get_untracked(),false)>"Cargar estado"</button>
                    <div hidden=move||disc_count.get()<=1>
                        <p>{move||format!("Disco {} de {}", disc_index.get()+1, disc_count.get())}</p>
                        <button disabled=move||disc_index.get()==0 on:click=move |_|super::session::swap_disc(disc_index.get_untracked().saturating_sub(1))>"Disco anterior"</button>
                        <button disabled=move||disc_index.get()+1>=disc_count.get() on:click=move |_|super::session::swap_disc(disc_index.get_untracked()+1)>"Disco siguiente"</button>
                    </div>
                    <label>"Volumen " <input aria-label="Volumen de la partida" type="range" min="0" max="100" step="5" prop:value=move||(volume.get()*100.).to_string() on:input=set_volume/></label>
                    <button on:click=move |_|super::session::volume(volume.get_untracked())>"Activar audio"</button>
                    <button on:click=move |_|fullscreen()>"Pantalla completa"</button>
                    <button on:click=move |_|{if active.get_untracked(){super::session::close()}}>"Cerrar partida"</button>
                    <p hidden=move||!audio_blocked.get()>"Para habilitar el sonido, pulsa Activar audio en la TV."</p>
                    <p role="status">{move||status.get()}</p>
                  </div>
                </dialog>
                <button class="stage-pause" aria-label="Pausa" on:click=move |_|super::session::pause(true)>"Ⅱ"</button>
            </div>
            <button hidden=move||active.get() on:click=move |_|menu.visit(1)>"Volver a la biblioteca"</button>
        </section>
        <section hidden=move||page.get()!=5>
            <h1>"Diagnóstico"</h1>
            <article><small>"REFRESCO DE LA INTERFAZ"</small><h2>{move||timing.get()}</h2>
            <p>{move||stats.get()}</p>
            <p>{move||diagnostics.get()}</p>
            <p>"Emulación y renderizado en el servidor · vídeo JPEG y audio PCM por WebSocket"</p>
            </article>
        </section>
        <dialog id="more" aria-label="Más opciones"><div class="choices">
            {[(4,"Ajustes"),(5,"Diagnóstico")].into_iter().map(move|(i,title)|view!{
                <button on:click=move |_|{dismiss_dialog();menu.visit(i)}>{title}</button>
            }).collect_view()}<button on:click=move |_|{dismiss_dialog();}>"Volver"</button></div></dialog>
        <dialog id="import" aria-labelledby="import-title"><h2 id="import-title">"Importar juegos"</h2>
            <img class="pair-qr" alt="QR de carga móvil" src="/api/import-qr"/>
            <p>"Escanea para elegir archivos en tu celular."</p>{file_picker(games,status)}
            <button autofocus on:click=move |_|{dismiss_dialog();focus_page(false);}>"Listo"</button>
        </dialog>
        <dialog id="search" aria-labelledby="search-title"><h2 id="search-title">"Buscar por nombre"</h2>
            <input type="search" aria-label="Nombre del juego" prop:value=move||query.get() on:input=move|ev|query.set(event_target_value(&ev))/>
            <div class="keyboard">{ "ABCDEFGHIJKLMNÑOPQRSTUVWXYZ0123456789".chars().map(move|letter|view!{
                <button on:click=move |_|query.update(|s|s.push(letter))>{letter.to_string()}</button>
            }).collect_view()}</div><div class="row">
            <button on:click=move |_|query.update(|s|s.push(' '))>"Espacio"</button>
            <button on:click=move |_|query.update(|s|{s.pop();})>"Borrar"</button>
            <button on:click=move |_|{dismiss_dialog();focus_page(false);}>"Listo"</button></div>
        </dialog>
        </main>
    }
}
