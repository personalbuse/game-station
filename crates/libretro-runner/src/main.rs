//! Generic headless libretro frontend for Game-Station.
//!
//! The server passes the core library and directories through environment
//! variables and keeps the same three-argument IPC contract as native-runner:
//! private Unix socket, normalized ROM path and optional battery file.
use emulator_api::InputLayout;
use emulator_api::protocol::{
    self, TAG_ACK, TAG_AUDIO, TAG_BATTERY, TAG_BATTERY_PERIODIC, TAG_DISC, TAG_DISC_INFO,
    TAG_ERROR, TAG_FATAL, TAG_INPUT, TAG_LOAD_STATE, TAG_PAUSE, TAG_READY, TAG_RIGHT, TAG_STATE,
    TAG_STATS, TAG_STOP, TAG_VIDEO,
};
use jpeg_encoder::{ColorType, Encoder};
use std::{
    collections::HashMap,
    env,
    ffi::{CStr, CString, c_char, c_int, c_uint, c_void},
    fs,
    io,
    os::unix::net::UnixStream,
    path::{Path, PathBuf},
    ptr,
    sync::{Mutex, OnceLock, mpsc},
    thread,
    time::{Duration, Instant},
};
const RETRO_ENVIRONMENT_GET_CAN_DUPE: c_uint = 3;
const RETRO_ENVIRONMENT_SET_PIXEL_FORMAT: c_uint = 10;
const RETRO_ENVIRONMENT_SET_DISK_CONTROL_INTERFACE: c_uint = 13;
const RETRO_ENVIRONMENT_GET_VARIABLE: c_uint = 15;
const RETRO_ENVIRONMENT_SET_VARIABLES: c_uint = 16;
const RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE: c_uint = 17;
const RETRO_ENVIRONMENT_SET_SUPPORT_NO_GAME: c_uint = 18;
const RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY: c_uint = 9;
const RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY: c_uint = 31;
const RETRO_ENVIRONMENT_SET_CORE_OPTIONS: c_uint = 53;
const RETRO_ENVIRONMENT_GET_DISK_CONTROL_INTERFACE_VERSION: c_uint = 57;
const RETRO_ENVIRONMENT_SET_DISK_CONTROL_EXT_INTERFACE: c_uint = 58;
const RETRO_ENVIRONMENT_GET_CORE_OPTIONS_VERSION: c_uint = 52;
const RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2: c_uint = 67;
const RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2_INTL: c_uint = 68;
const RETRO_ENVIRONMENT_GET_INPUT_BITMASKS: c_uint = 51;
const RETRO_ENVIRONMENT_GET_LANGUAGE: c_uint = 39;
const RETRO_ENVIRONMENT_SET_GEOMETRY: c_uint = 37;
const RETRO_ENVIRONMENT_SET_CONTROLLER_INFO: c_uint = 35;
const RETRO_ENVIRONMENT_GET_CORE_ASSETS_DIRECTORY: c_uint = 30;
const RETRO_ENVIRONMENT_GET_CONTENT_DIRECTORY: c_uint = 30;
const RETRO_ENVIRONMENT_GET_PERF_INTERFACE: c_uint = 28;
const RETRO_ENVIRONMENT_GET_LOG_INTERFACE: c_uint = 27;
const RETRO_ENVIRONMENT_GET_RUMBLE_INTERFACE: c_uint = 23;
const RETRO_ENVIRONMENT_SET_MESSAGE: c_uint = 6;
const RETRO_ENVIRONMENT_SET_MESSAGE_EXT: c_uint = 60;
const RETRO_ENVIRONMENT_SET_PERFORMANCE_LEVEL: c_uint = 8;
const RETRO_ENVIRONMENT_GET_FASTFORWARDING: c_uint = 49;
const RETRO_ENVIRONMENT_GET_AUDIO_VIDEO_ENABLE: c_uint = 47;
const RETRO_ENVIRONMENT_EXPERIMENTAL: c_uint = 0x10000;

#[repr(C)]
struct RetroGameInfo {
    path: *const c_char,
    data: *const c_void,
    size: usize,
    meta: *const c_char,
}
#[repr(C)]
struct RetroVariable {
    key: *const c_char,
    value: *const c_char,
}
#[repr(C)]
struct RetroCoreOptionValue {
    value: *const c_char,
    label: *const c_char,
}
#[repr(C)]
struct RetroCoreOptionDefinition {
    key: *const c_char,
    desc: *const c_char,
    info: *const c_char,
    values: [RetroCoreOptionValue; 128],
    default_value: *const c_char,
}
#[repr(C)]
struct RetroCoreOptionDefinitionV2 {
    key: *const c_char,
    desc: *const c_char,
    desc_categorized: *const c_char,
    info: *const c_char,
    info_categorized: *const c_char,
    category_key: *const c_char,
    values: [RetroCoreOptionValue; 128],
    default_value: *const c_char,
}
#[repr(C)]
struct RetroCoreOptionsV2 {
    categories: *mut c_void,
    definitions: *const RetroCoreOptionDefinitionV2,
}
#[repr(C)]
struct RetroCoreOptionsV2Intl {
    us: *const RetroCoreOptionsV2,
    local: *const RetroCoreOptionsV2,
}
#[repr(C)]
#[derive(Clone, Copy)]
struct RetroGameGeometry {
    base_width: c_uint,
    base_height: c_uint,
    max_width: c_uint,
    max_height: c_uint,
    aspect_ratio: f32,
}
#[repr(C)]
struct RetroSystemTiming {
    fps: f64,
    sample_rate: f64,
}
#[repr(C)]
struct RetroSystemAvInfo {
    geometry: RetroGameGeometry,
    timing: RetroSystemTiming,
}
#[repr(C)]
struct RetroSystemInfo {
    library_name: *const c_char,
    library_version: *const c_char,
    valid_extensions: *const c_char,
    need_fullpath: bool,
    block_extract: bool,
}
#[repr(C)]
#[derive(Clone, Copy)]
struct RetroDiskControl {
    set_eject_state: Option<unsafe extern "C" fn(bool) -> bool>,
    get_eject_state: Option<unsafe extern "C" fn() -> bool>,
    get_image_index: Option<unsafe extern "C" fn() -> c_uint>,
    set_image_index: Option<unsafe extern "C" fn(c_uint) -> bool>,
    get_num_images: Option<unsafe extern "C" fn() -> c_uint>,
    replace_image_index: Option<unsafe extern "C" fn(c_uint, *const c_char) -> bool>,
    add_image_index: Option<unsafe extern "C" fn() -> bool>,
}

struct DiskState {
    images: Vec<CString>,
    index: usize,
    ejected: bool,
}
impl DiskState {
    fn new() -> Self {
        Self {
            images: Vec::new(),
            index: 0,
            ejected: false,
        }
    }
    fn image_path(&self, index: usize) -> *const c_char {
        self.images
            .get(index)
            .map(|p| p.as_ptr())
            .unwrap_or(ptr::null())
    }
}
struct EngineState {
    inputs: [u32; 4],
    right: [u16; 4],
    layout: InputLayout,
    pixel_format: u32,
    width: u32,
    height: u32,
    rgb: Vec<u8>,
    audio: Vec<i16>,
    options: HashMap<String, String>,
    variable_value: Option<CString>,
    system_dir: CString,
    save_dir: CString,
    core_path: CString,
    disk: DiskState,
    geometry: RetroGameGeometry,
    timing: RetroSystemTiming,
    shutdown: bool,
}

static ENGINE: OnceLock<Mutex<EngineState>> = OnceLock::new();
static DISK_CALLBACKS: Mutex<Option<RetroDiskControl>> = Mutex::new(None);

fn with_engine<R>(default: R, f: impl FnOnce(&mut EngineState) -> R) -> R {
    match ENGINE.get() {
        Some(engine) => {
            let mut guard = engine.lock().unwrap_or_else(|p| p.into_inner());
            f(&mut guard)
        }
        None => default,
    }
}
fn cstr_ptr(ptr: *const c_char) -> Option<String> {
    if ptr.is_null() {
        None
    } else {
        Some(unsafe { CStr::from_ptr(ptr) }.to_string_lossy().into_owned())
    }
}

unsafe extern "C" fn env_callback(cmd: c_uint, data: *mut c_void) -> bool {
    let base = cmd & !RETRO_ENVIRONMENT_EXPERIMENTAL;
    match base {
        RETRO_ENVIRONMENT_GET_CAN_DUPE => {
            if !data.is_null() {
                unsafe { *(data as *mut bool) = true };
            }
            true
        }
        RETRO_ENVIRONMENT_SET_PIXEL_FORMAT => {
            if data.is_null() {
                return false;
            }
            let format = unsafe { *(data as *const c_uint) };
            if format > 2 {
                return false;
            }
            with_engine((), |e| e.pixel_format = format);
            true
        }
        RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY
        | RETRO_ENVIRONMENT_GET_CORE_ASSETS_DIRECTORY
        | RETRO_ENVIRONMENT_GET_CONTENT_DIRECTORY => with_engine(false, |e| {
            if data.is_null() {
                return false;
            }
            unsafe { *(data as *mut *const c_char) = e.system_dir.as_ptr() };
            true
        }),
        RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY => with_engine(false, |e| {
            if data.is_null() {
                return false;
            }
            unsafe { *(data as *mut *const c_char) = e.save_dir.as_ptr() };
            true
        }),
        RETRO_ENVIRONMENT_SET_VARIABLES => {
            if data.is_null() {
                return false;
            }
            let mut current = data as *const RetroVariable;
            with_engine((), |e| unsafe {
                while !(*current).key.is_null() {
                    let key = CStr::from_ptr((*current).key).to_string_lossy().into_owned();
                    let desc = cstr_ptr((*current).value).unwrap_or_default();
                    let first = desc
                        .split_once(';')
                        .map(|(_, values)| values)
                        .unwrap_or(desc.as_str())
                        .split('|')
                        .next()
                        .unwrap_or("")
                        .trim()
                        .to_string();
                    if !first.is_empty() {
                        e.options.entry(key).or_insert(first);
                    }
                    current = current.add(1);
                }
            });
            true
        }
        RETRO_ENVIRONMENT_SET_CORE_OPTIONS => {
            if data.is_null() {
                return false;
            }
            let mut current = data as *const RetroCoreOptionDefinition;
            with_engine((), |e| unsafe {
                while !(*current).key.is_null() {
                    let key = CStr::from_ptr((*current).key).to_string_lossy().into_owned();
                    let default = cstr_ptr((*current).default_value).unwrap_or_default();
                    if !default.is_empty() {
                        e.options.entry(key).or_insert(default);
                    }
                    current = current.add(1);
                }
            });
            true
        }
        RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2 => {
            if data.is_null() {
                return false;
            }
            let options = unsafe { &*(data as *const RetroCoreOptionsV2) };
            unsafe { set_v2_options(options) };
            true
        }
        RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2_INTL => {
            if data.is_null() {
                return false;
            }
            let intl = unsafe { &*(data as *const RetroCoreOptionsV2Intl) };
            let options = if intl.us.is_null() { intl.local } else { intl.us };
            if !options.is_null() {
                unsafe { set_v2_options(&*options) };
            }
            true
        }
        RETRO_ENVIRONMENT_GET_VARIABLE => {
            if data.is_null() {
                return false;
            }
            let var = data as *mut RetroVariable;
            let key = cstr_ptr(unsafe { (*var).key }).unwrap_or_default();
            let value = with_engine(None, |e| {
                e.options.get(&key).cloned().map(|v| {
                    let c = CString::new(v).unwrap_or_default();
                    let ptr = c.as_ptr();
                    e.variable_value = Some(c);
                    ptr
                })
            });
            match value {
                Some(ptr) => {
                    unsafe { (*var).value = ptr };
                    true
                }
                None => {
                    unsafe { (*var).value = ptr::null() };
                    false
                }
            }
        }
        RETRO_ENVIRONMENT_GET_CORE_OPTIONS_VERSION => {
            if !data.is_null() {
                unsafe { *(data as *mut c_uint) = 2 };
            }
            true
        }
        RETRO_ENVIRONMENT_GET_INPUT_BITMASKS => {
            if !data.is_null() {
                unsafe { *(data as *mut bool) = true };
            }
            true
        }
        RETRO_ENVIRONMENT_GET_LANGUAGE => {
            if !data.is_null() {
                unsafe { *(data as *mut c_uint) = 0 };
            }
            true
        }
        RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE => {
            if !data.is_null() {
                unsafe { *(data as *mut bool) = false };
            }
            true
        }
        RETRO_ENVIRONMENT_SET_GEOMETRY => {
            if !data.is_null() {
                let geometry = unsafe { *(data as *const RetroGameGeometry) };
                with_engine((), |e| e.geometry = geometry);
            }
            true
        }
        RETRO_ENVIRONMENT_SET_DISK_CONTROL_INTERFACE => {
            if data.is_null() {
                return false;
            }
            let callbacks = unsafe { *(data as *const RetroDiskControl) };
            *DISK_CALLBACKS.lock().unwrap_or_else(|p| p.into_inner()) = Some(callbacks);
            true
        }
        RETRO_ENVIRONMENT_SET_DISK_CONTROL_EXT_INTERFACE => {
            if data.is_null() {
                return false;
            }
            let callbacks = unsafe { *(data as *const RetroDiskControl) };
            *DISK_CALLBACKS.lock().unwrap_or_else(|p| p.into_inner()) = Some(callbacks);
            true
        }
        RETRO_ENVIRONMENT_GET_DISK_CONTROL_INTERFACE_VERSION => {
            if !data.is_null() {
                unsafe { *(data as *mut c_uint) = 1 };
            }
            true
        }
        RETRO_ENVIRONMENT_SET_SUPPORT_NO_GAME | RETRO_ENVIRONMENT_SET_PERFORMANCE_LEVEL
        | RETRO_ENVIRONMENT_SET_CONTROLLER_INFO | RETRO_ENVIRONMENT_SET_MESSAGE
        | RETRO_ENVIRONMENT_SET_MESSAGE_EXT => true,
        RETRO_ENVIRONMENT_GET_RUMBLE_INTERFACE | RETRO_ENVIRONMENT_GET_LOG_INTERFACE
        | RETRO_ENVIRONMENT_GET_PERF_INTERFACE => false,
        RETRO_ENVIRONMENT_GET_FASTFORWARDING => {
            if !data.is_null() {
                unsafe { *(data as *mut bool) = false };
            }
            true
        }
        RETRO_ENVIRONMENT_GET_AUDIO_VIDEO_ENABLE => {
            if !data.is_null() {
                unsafe { *(data as *mut c_int) = 3 };
            }
            true
        }
        _ => false,
    }
}

unsafe fn set_v2_options(options: &RetroCoreOptionsV2) {
    if options.definitions.is_null() {
        return;
    }
    with_engine((), |e| unsafe {
        let mut current = options.definitions;
        while !(*current).key.is_null() {
            let key = CStr::from_ptr((*current).key).to_string_lossy().into_owned();
            let default = cstr_ptr((*current).default_value).unwrap_or_default();
            if !default.is_empty() {
                e.options.entry(key).or_insert(default);
            }
            current = current.add(1);
        }
    });
}

unsafe extern "C" fn video_refresh(
    data: *const c_void,
    width: c_uint,
    height: c_uint,
    pitch: usize,
) {
    if data.is_null() || width == 0 || height == 0 || width > 2048 || height > 2048 {
        return;
    }
    with_engine((), |e| {
        let (w, h) = (width as usize, height as usize);
        let format = e.pixel_format;
        e.rgb.clear();
        e.rgb.resize(w * h * 3, 0);
        let rgb = &mut e.rgb;
        let bytes = data as *const u8;
        for y in 0..h {
            let row = unsafe { bytes.add(y * pitch) };
            for x in 0..w {
                let out = (y * w + x) * 3;
                match format {
                    1 => unsafe {
                        let p = row.add(x * 4);
                        rgb[out] = *p.add(2);
                        rgb[out + 1] = *p.add(1);
                        rgb[out + 2] = *p;
                    },
                    2 => unsafe {
                        let p = row.add(x * 2);
                        let v = u16::from_le_bytes([*p, *p.add(1)]);
                        let r = ((v >> 11) & 31) as u8;
                        let g = ((v >> 5) & 63) as u8;
                        let b = (v & 31) as u8;
                        rgb[out] = (r << 3) | (r >> 2);
                        rgb[out + 1] = (g << 2) | (g >> 4);
                        rgb[out + 2] = (b << 3) | (b >> 2);
                    },
                    _ => unsafe {
                        let p = row.add(x * 2);
                        let v = u16::from_le_bytes([*p, *p.add(1)]);
                        let r = ((v >> 10) & 31) as u8;
                        let g = ((v >> 5) & 31) as u8;
                        let b = (v & 31) as u8;
                        rgb[out] = (r << 3) | (r >> 2);
                        rgb[out + 1] = (g << 3) | (g >> 2);
                        rgb[out + 2] = (b << 3) | (b >> 2);
                    },
                }
            }
        }
        e.width = width;
        e.height = height;
    });
}
unsafe extern "C" fn audio_sample(left: i16, right: i16) {
    with_engine((), |e| {
        if e.audio.len() + 2 <= 384_000 {
            e.audio.push(left);
            e.audio.push(right);
        }
    });
}
fn audio_frames_accepted(current_samples: usize, frames: usize) -> usize {
    frames
        .min(96_000)
        .min(384_000usize.saturating_sub(current_samples) / 2)
}

unsafe extern "C" fn audio_batch(data: *const i16, frames: usize) -> usize {
    if data.is_null() {
        return 0;
    }
    let mut accepted = 0usize;
    with_engine((), |e| {
        accepted = audio_frames_accepted(e.audio.len(), frames);
        if accepted > 0 {
            let slice = unsafe { std::slice::from_raw_parts(data, accepted * 2) };
            e.audio.extend_from_slice(slice);
        }
    });
    accepted
}
unsafe extern "C" fn input_poll() {}
unsafe extern "C" fn input_state(port: c_uint, device: c_uint, index: c_uint, id: c_uint) -> i16 {
    with_engine(0, |e| {
        let port = port as usize;
        if port >= 4 {
            return 0;
        }
        let word = e.inputs[port];
        let buttons = (word & 0xffff) as u16;
        match device & 0xff {
            1 => {
                if id == 256 {
                    buttons as i16
                } else if id < 16 {
                    ((buttons >> id) & 1) as i16
                } else {
                    0
                }
            }
            5 if e.layout == InputLayout::DualAnalog => {
                let value = if index == 0 {
                    if id == 0 {
                        ((word >> 16) & 0xff) as u8 as i8
                    } else if id == 1 {
                        ((word >> 24) & 0xff) as u8 as i8
                    } else {
                        0
                    }
                } else if index == 1 {
                    let packed = e.right[port];
                    if id == 0 {
                        (packed & 0xff) as u8 as i8
                    } else if id == 1 {
                        (packed >> 8) as u8 as i8
                    } else {
                        0
                    }
                } else {
                    0
                };
                (value as i32 * 320).clamp(-32767, 32767) as i16
            }
            _ => 0,
        }
    })
}
unsafe extern "C" fn disk_set_eject(ejected: bool) -> bool {
    with_engine(false, |e| {
        e.disk.ejected = ejected;
        true
    })
}
unsafe extern "C" fn disk_get_eject() -> bool {
    with_engine(false, |e| e.disk.ejected)
}
unsafe extern "C" fn disk_get_index() -> c_uint {
    with_engine(0, |e| e.disk.index as c_uint)
}
unsafe extern "C" fn disk_set_index(index: c_uint) -> bool {
    with_engine(false, |e| {
        let index = index as usize;
        if index < e.disk.images.len() {
            e.disk.index = index;
            true
        } else {
            false
        }
    })
}
unsafe extern "C" fn disk_get_num() -> c_uint {
    with_engine(0, |e| e.disk.images.len() as c_uint)
}
unsafe extern "C" fn disk_replace(_index: c_uint, _path: *const c_char) -> bool {
    false
}
unsafe extern "C" fn disk_add() -> bool {
    false
}
fn disk_interface() -> RetroDiskControl {
    RetroDiskControl {
        set_eject_state: Some(disk_set_eject),
        get_eject_state: Some(disk_get_eject),
        get_image_index: Some(disk_get_index),
        set_image_index: Some(disk_set_index),
        get_num_images: Some(disk_get_num),
        replace_image_index: Some(disk_replace),
        add_image_index: Some(disk_add),
    }
}

/// Ask the loaded core which disc is active. The core exposes these callbacks
/// through SET_DISK_CONTROL_INTERFACE[_EXT]; non-disc cores leave them unset.
fn disc_state() -> (u32, u32) {
    let callbacks = DISK_CALLBACKS
        .lock()
        .unwrap_or_else(|p| p.into_inner())
        .as_ref()
        .copied();
    let Some(callbacks) = callbacks else {
        return (0, 0);
    };
    let count = callbacks
        .get_num_images
        .map(|f| unsafe { f() })
        .unwrap_or(0);
    if count == 0 {
        return (0, 0);
    }
    let raw = callbacks
        .get_image_index
        .map(|f| unsafe { f() })
        .unwrap_or(0);
    (if raw < count { raw } else { 0 }, count)
}
fn send_disc_info(socket: &mut UnixStream) -> Result<(), String> {
    let (index, count) = disc_state();
    let mut body = Vec::with_capacity(8);
    body.extend(index.to_le_bytes());
    body.extend(count.to_le_bytes());
    send(socket, TAG_DISC_INFO, &body).map_err(|e| e.to_string())
}
fn swap_disc(index: u32) -> Result<(), String> {
    let callbacks = DISK_CALLBACKS
        .lock()
        .unwrap_or_else(|p| p.into_inner())
        .as_ref()
        .copied()
        .ok_or_else(|| "Este núcleo no permite cambiar de disco".to_string())?;
    let count = callbacks
        .get_num_images
        .map(|f| unsafe { f() })
        .unwrap_or(0);
    if index >= count {
        return Err(format!("Disco {index} no disponible (hay {count})"));
    }
    if let Some(current) = callbacks.get_image_index {
        if unsafe { current() } == index {
            return Ok(());
        }
    }
    if let Some(eject) = callbacks.set_eject_state {
        unsafe { eject(true) };
    }
    let accepted = callbacks
        .set_image_index
        .map(|f| unsafe { f(index) })
        .unwrap_or(false);
    if let Some(eject) = callbacks.set_eject_state {
        unsafe { eject(false) };
    }
    if accepted {
        Ok(())
    } else {
        Err("El núcleo rechazó el cambio de disco".into())
    }
}

fn send(socket: &mut UnixStream, tag: u8, payload: &[u8]) -> io::Result<()> {
    protocol::write_packet(socket, tag, payload)
}

fn fnv64(data: &[u8]) -> u64 {
    let mut hash = 0xcbf29ce484222325u64;
    for byte in data {
        hash ^= *byte as u64;
        hash = hash.wrapping_mul(0x100000001b3);
    }
    hash
}
fn pack_envelope(magic: &[u8; 4], core: &str, first: &[u8], second: &[u8]) -> Vec<u8> {
    let mut out = Vec::with_capacity(24 + core.len() + first.len() + second.len());
    out.extend_from_slice(magic);
    out.push(1);
    out.push(core.len().min(255) as u8);
    out.extend_from_slice(core.as_bytes());
    out.extend_from_slice(&(first.len() as u32).to_le_bytes());
    out.extend_from_slice(&(second.len() as u32).to_le_bytes());
    out.extend_from_slice(first);
    out.extend_from_slice(second);
    let check = fnv64(&out);
    out.extend_from_slice(&check.to_le_bytes());
    out
}
fn unpack_envelope(
    magic: &[u8; 4],
    raw: &[u8],
    core: &str,
) -> Result<(Vec<u8>, Vec<u8>), String> {
    if raw.len() < 18 + core.len() || &raw[..4] != magic || raw[4] != 1 {
        return Err("Formato de guardado incompatible o dañado".into());
    }
    if raw[raw.len() - 8..] != fnv64(&raw[..raw.len() - 8]).to_le_bytes() {
        return Err("Suma de comprobación de guardado incorrecta".into());
    }
    let id_len = raw[5] as usize;
    if id_len != core.len() || raw.get(6..6 + id_len) != Some(core.as_bytes()) {
        return Err("El guardado pertenece a otro núcleo".into());
    }
    let mut at = 6 + id_len;
    let take_u32 = |at: &mut usize| -> Result<usize, String> {
        let value = raw
            .get(*at..*at + 4)
            .ok_or_else(|| "Cabecera de guardado truncada".to_string())?;
        *at += 4;
        Ok(u32::from_le_bytes(value.try_into().unwrap()) as usize)
    };
    let first_len = take_u32(&mut at)?;
    let second_len = take_u32(&mut at)?;
    let first = raw
        .get(at..at + first_len)
        .ok_or_else(|| "Guardado truncado".to_string())?
        .to_vec();
    at += first_len;
    let second = raw
        .get(at..at + second_len)
        .ok_or_else(|| "Guardado truncado".to_string())?
        .to_vec();
    Ok((first, second))
}

type EnvironmentFn = unsafe extern "C" fn(c_uint, *mut c_void) -> bool;
type VideoFn = unsafe extern "C" fn(*const c_void, c_uint, c_uint, usize);
type AudioFn = unsafe extern "C" fn(i16, i16);
type AudioBatchFn = unsafe extern "C" fn(*const i16, usize) -> usize;
type InputPollFn = unsafe extern "C" fn();
type InputStateFn = unsafe extern "C" fn(c_uint, c_uint, c_uint, c_uint) -> i16;

struct Core {
    library: *mut c_void,
    set_controller_port_device: unsafe extern "C" fn(c_uint, c_uint),
    run: unsafe extern "C" fn(),
    reset: unsafe extern "C" fn(),
    serialize_size: unsafe extern "C" fn() -> usize,
    serialize: unsafe extern "C" fn(*mut c_void, usize) -> bool,
    unserialize: unsafe extern "C" fn(*const c_void, usize) -> bool,
    unload_game: unsafe extern "C" fn(),
    deinit: unsafe extern "C" fn(),
    memory_data: unsafe extern "C" fn(c_uint) -> *mut c_void,
    memory_size: unsafe extern "C" fn(c_uint) -> usize,
    av_info: unsafe extern "C" fn(*mut RetroSystemAvInfo),
}
impl Core {
    unsafe fn symbol<T: Copy>(library: *mut c_void, name: &[u8]) -> Result<T, String> {
        let ptr = unsafe { libc::dlsym(library, name.as_ptr() as *const c_char) };
        if ptr.is_null() {
            return Err(format!(
                "Símbolo libretro ausente: {}",
                String::from_utf8_lossy(&name[..name.len() - 1])
            ));
        }
        Ok(unsafe { std::mem::transmute_copy(&ptr) })
    }
    unsafe fn load(
        path: &Path,
        rom_path: &Path,
        core_id: &str,
        players: usize,
    ) -> Result<Self, String> {
        let cpath = CString::new(path.to_string_lossy().as_bytes()).map_err(|e| e.to_string())?;
        let library = unsafe {
            libc::dlopen(
                cpath.as_ptr(),
                libc::RTLD_NOW | libc::RTLD_LOCAL,
            )
        };
        if library.is_null() {
            let error = unsafe {
                let e = libc::dlerror();
                if e.is_null() {
                    "no se pudo abrir la biblioteca".to_string()
                } else {
                    CStr::from_ptr(e).to_string_lossy().into_owned()
                }
            };
            return Err(format!("No se pudo cargar el núcleo {}: {error}", path.display()));
        }
        unsafe {
            let set_environment: unsafe extern "C" fn(Option<EnvironmentFn>) =
                Self::symbol(library, b"retro_set_environment\0")?;
            let set_video: unsafe extern "C" fn(Option<VideoFn>) =
                Self::symbol(library, b"retro_set_video_refresh\0")?;
            let set_audio: unsafe extern "C" fn(Option<AudioFn>) =
                Self::symbol(library, b"retro_set_audio_sample\0")?;
            let set_audio_batch: unsafe extern "C" fn(Option<AudioBatchFn>) =
                Self::symbol(library, b"retro_set_audio_sample_batch\0")?;
            let set_input_poll: unsafe extern "C" fn(Option<InputPollFn>) =
                Self::symbol(library, b"retro_set_input_poll\0")?;
            let set_input_state: unsafe extern "C" fn(Option<InputStateFn>) =
                Self::symbol(library, b"retro_set_input_state\0")?;
            let init: unsafe extern "C" fn() = Self::symbol(library, b"retro_init\0")?;
            let load_game: unsafe extern "C" fn(*const RetroGameInfo) -> bool =
                Self::symbol(library, b"retro_load_game\0")?;
            let get_system_info: unsafe extern "C" fn(*mut RetroSystemInfo) =
                Self::symbol(library, b"retro_get_system_info\0")?;
            let set_controller_port_device: unsafe extern "C" fn(c_uint, c_uint) =
                Self::symbol(library, b"retro_set_controller_port_device\0")?;
            let run: unsafe extern "C" fn() = Self::symbol(library, b"retro_run\0")?;
            let reset: unsafe extern "C" fn() = Self::symbol(library, b"retro_reset\0")?;
            let serialize_size: unsafe extern "C" fn() -> usize =
                Self::symbol(library, b"retro_serialize_size\0")?;
            let serialize: unsafe extern "C" fn(*mut c_void, usize) -> bool =
                Self::symbol(library, b"retro_serialize\0")?;
            let unserialize: unsafe extern "C" fn(*const c_void, usize) -> bool =
                Self::symbol(library, b"retro_unserialize\0")?;
            let unload_game: unsafe extern "C" fn() = Self::symbol(library, b"retro_unload_game\0")?;
            let deinit: unsafe extern "C" fn() = Self::symbol(library, b"retro_deinit\0")?;
            let memory_data: unsafe extern "C" fn(c_uint) -> *mut c_void =
                Self::symbol(library, b"retro_get_memory_data\0")?;
            let memory_size: unsafe extern "C" fn(c_uint) -> usize =
                Self::symbol(library, b"retro_get_memory_size\0")?;
            let av_info: unsafe extern "C" fn(*mut RetroSystemAvInfo) =
                Self::symbol(library, b"retro_get_system_av_info\0")?;
            let api_version: unsafe extern "C" fn() -> c_uint = Self::symbol(library, b"retro_api_version\0")?;
            if api_version() != 1 {
                return Err("Versión de API libretro no compatible".into());
            }

            set_environment(Some(env_callback));
            set_video(Some(video_refresh));
            set_audio(Some(audio_sample));
            set_audio_batch(Some(audio_batch));
            set_input_poll(Some(input_poll));
            set_input_state(Some(input_state));
            init();

            let mut info: RetroSystemInfo = std::mem::zeroed();
            get_system_info(&mut info);
            let need_fullpath = info.need_fullpath;
            let rom_c = CString::new(rom_path.to_string_lossy().as_bytes()).map_err(|e| e.to_string())?;
            let rom_bytes = if need_fullpath {
                Vec::new()
            } else {
                fs::read(rom_path).map_err(|e| format!("No se pudo leer la ROM: {e}"))?
            };
            let game = RetroGameInfo {
                path: rom_c.as_ptr(),
                data: if rom_bytes.is_empty() { ptr::null() } else { rom_bytes.as_ptr() as *const c_void },
                size: rom_bytes.len(),
                meta: ptr::null(),
            };
            let loaded = load_game(&game);
            drop(rom_bytes);
            if !loaded {
                deinit();
                return Err("El núcleo no pudo cargar el juego".into());
            }
            // Beetle PSX uses the libretro Analog Controller subclass so games
            // receive both analog sticks; its game database falls back to a
            // digital pad for titles that reject analog controllers. Other
            // cores use the standard RetroPad device.
            let chosen = if core_id == "beetle-psx" { 0x105 } else { 1 };
            for port in 0..players.max(1) {
                set_controller_port_device(port as c_uint, chosen);
            }
            let mut av: RetroSystemAvInfo = std::mem::zeroed();
            av_info(&mut av);
            if av.timing.fps <= 1.0 || av.timing.fps > 240.0 {
                av.timing.fps = 60.0;
            }
            if av.timing.sample_rate <= 0.0 {
                av.timing.sample_rate = 48000.0;
            }
            with_engine((), |e| {
                e.geometry = RetroGameGeometry {
                    base_width: av.geometry.base_width,
                    base_height: av.geometry.base_height,
                    max_width: av.geometry.max_width,
                    max_height: av.geometry.max_height,
                    aspect_ratio: av.geometry.aspect_ratio,
                };
                e.timing = RetroSystemTiming {
                    fps: av.timing.fps,
                    sample_rate: av.timing.sample_rate,
                };
            });
            Ok(Self {
                library,
                set_controller_port_device,
                run,
                reset,
                serialize_size,
                serialize,
                unserialize,
                unload_game,
                deinit,
                memory_data,
                memory_size,
                av_info,
            })
        }
    }
    fn memory(&self, id: c_uint) -> Vec<u8> {
        unsafe {
            let size = (self.memory_size)(id);
            let data = (self.memory_data)(id);
            if size == 0 || data.is_null() || size > 32 * 1024 * 1024 {
                Vec::new()
            } else {
                std::slice::from_raw_parts(data as *const u8, size).to_vec()
            }
        }
    }
    fn write_memory(&self, id: c_uint, data: &[u8]) {
        if data.is_empty() {
            return;
        }
        unsafe {
            let size = (self.memory_size)(id);
            let ptr = (self.memory_data)(id);
            if size > 0 && !ptr.is_null() {
                let n = size.min(data.len());
                ptr::copy_nonoverlapping(data.as_ptr(), ptr as *mut u8, n);
            }
        }
    }
    fn export_battery(&self, core_id: &str) -> Vec<u8> {
        let save = self.memory(0);
        let rtc = self.memory(1);
        pack_envelope(b"GSLB", core_id, &save, &rtc)
    }
    fn import_battery(&self, core_id: &str, raw: &[u8]) -> Result<(), String> {
        let (save, rtc) = unpack_envelope(b"GSLB", raw, core_id)?;
        self.write_memory(0, &save);
        self.write_memory(1, &rtc);
        Ok(())
    }
    fn save_state(&self, core_id: &str) -> Result<Vec<u8>, String> {
        unsafe {
            let size = (self.serialize_size)();
            if size == 0 || size > protocol::MAX_PACKET {
                return Err("El núcleo no permite guardar estados".into());
            }
            let mut data = vec![0u8; size];
            if !(self.serialize)(data.as_mut_ptr() as *mut c_void, size) {
                return Err("No se pudo serializar el estado".into());
            }
            Ok(pack_envelope(b"GSLT", core_id, &data, &[]))
        }
    }
    fn load_state(&self, core_id: &str, raw: &[u8]) -> Result<(), String> {
        let (data, _) = unpack_envelope(b"GSLT", raw, core_id)?;
        if data.is_empty() {
            return Err("Estado vacío".into());
        }
        let ok = unsafe { (self.unserialize)(data.as_ptr() as *const c_void, data.len()) };
        if ok {
            Ok(())
        } else {
            Err("El núcleo rechazó el estado guardado".into())
        }
    }
}
impl Drop for Core {
    fn drop(&mut self) {
        unsafe {
            (self.unload_game)();
            (self.deinit)();
            // Keep the library mapped until the process exits; callbacks may
            // still be referenced by the OS while the socket closes.
        }
    }
}

fn emit_frame(
    socket: &mut UnixStream,
    sequence: u32,
    jpeg_quality: u8,
    frame: &mut Vec<u8>,
    audio_out: &mut Vec<u8>,
) -> Result<(), String> {
    let (width, height, mut rgb, mut audio) =
        with_engine((0, 0, Vec::new(), Vec::new()), |e| {
            (
                e.width,
                e.height,
                std::mem::take(&mut e.rgb),
                std::mem::take(&mut e.audio),
            )
        });
    let result = (|| -> Result<(), String> {
        if width != 0 && height != 0 && rgb.len() == width as usize * height as usize * 3 {
            frame.clear();
            frame.extend_from_slice(&protocol::video_header(
                sequence,
                width as u16,
                height as u16,
            ));
            Encoder::new(&mut *frame, jpeg_quality)
                .encode(&rgb, width as u16, height as u16, ColorType::Rgb)
                .map_err(|err| err.to_string())?;
            protocol::write_packet(socket, TAG_VIDEO, frame).map_err(|err| err.to_string())?;
        }
        let rate = with_engine(0.0, |e| e.timing.sample_rate).round() as u32;
        if protocol::valid_audio(rate, audio.len()) {
            audio_out.clear();
            protocol::append_audio_packet(audio_out, sequence, rate, &audio);
            protocol::write_packet(socket, TAG_AUDIO, audio_out).map_err(|err| err.to_string())?;
        }
        Ok(())
    })();
    audio.clear();
    with_engine((), |e| {
        // A null video callback duplicates the previous picture; keep the
        // converted frame and PCM buffer capacity for the next call.
        e.rgb = rgb;
        e.audio = audio;
    });
    result
}

fn disk_images(rom: &Path, core_id: &str) -> Vec<CString> {
    let mut images: Vec<PathBuf> = Vec::new();
    let ext = rom
        .extension()
        .and_then(|e| e.to_str())
        .unwrap_or("")
        .to_ascii_lowercase();
    if core_id == "beetle-psx" && ext == "m3u" {
        if let Ok(text) = fs::read_to_string(rom) {
            let base = rom.parent().unwrap_or_else(|| Path::new("."));
            for line in text.lines() {
                let line = line.trim();
                if line.is_empty() || line.starts_with('#') {
                    continue;
                }
                let candidate = base.join(line);
                if candidate.is_file() {
                    images.push(candidate);
                }
            }
        }
    }
    if images.is_empty() {
        images.push(rom.to_path_buf());
    }
    images
        .into_iter()
        .filter_map(|p| CString::new(p.to_string_lossy().as_bytes()).ok())
        .collect()
}

fn emulation_loop(
    socket: &mut UnixStream,
    rom: &Path,
    battery: &Path,
    library: &Path,
    core_id: &str,
    layout: InputLayout,
    players: usize,
) -> Result<(), String> {
    let disk = DiskState {
        images: disk_images(rom, core_id),
        index: 0,
        ejected: false,
    };
    let system_dir = PathBuf::from(env::var_os("GS_SYSTEM_DIR").unwrap_or_else(|| "bios".into()));
    let save_dir = PathBuf::from(env::var_os("GS_SAVE_DIR").unwrap_or_else(|| ".".into()));
    let _ = fs::create_dir_all(&system_dir);
    let system_dir = CString::new(system_dir.to_string_lossy().as_bytes()).map_err(|e| e.to_string())?;
    let save_dir = CString::new(save_dir.to_string_lossy().as_bytes()).map_err(|e| e.to_string())?;
    let core_path = CString::new(library.to_string_lossy().as_bytes()).map_err(|e| e.to_string())?;
    let initial = EngineState {
        inputs: [0; 4],
        right: [0; 4],
        layout,
        pixel_format: 0,
        width: 0,
        height: 0,
        rgb: Vec::new(),
        audio: Vec::new(),
        options: HashMap::new(),
        variable_value: None,
        system_dir,
        save_dir,
        core_path,
        disk,
        geometry: RetroGameGeometry {
            base_width: 320,
            base_height: 240,
            max_width: 320,
            max_height: 240,
            aspect_ratio: 4.0 / 3.0,
        },
        timing: RetroSystemTiming {
            fps: 60.0,
            sample_rate: 48000.0,
        },
        shutdown: false,
    };
    let _ = ENGINE.set(Mutex::new(initial));
    *DISK_CALLBACKS.lock().unwrap_or_else(|p| p.into_inner()) = Some(disk_interface());

    // Some cores request disk callbacks before load_game; expose them through
    // a small static shim stored alongside the engine.
    let core = unsafe { Core::load(library, rom, core_id, players)? };
    if battery.exists() {
        let bytes = fs::read(battery).map_err(|e| e.to_string())?;
        core.import_battery(core_id, &bytes)?;
    }
    let mut last_battery = core.export_battery(core_id);

    let mut reader = socket.try_clone().map_err(|err| err.to_string())?;
    let (commands, receiver) = mpsc::sync_channel(32);
    thread::spawn(move || {
        while let Ok(packet) = protocol::read_packet(&mut reader, protocol::MAX_PACKET) {
            if commands.send(packet).is_err() {
                break;
            }
        }
    });
    let backend = format!("{} · libretro", core_id);
    send(socket, TAG_READY, backend.as_bytes()).map_err(|e| e.to_string())?;
    send_disc_info(socket)?;

    let mut fps = with_engine(60.0, |e| e.timing.fps);
    let mut period = Duration::from_secs_f64(1.0 / fps);
    let mut deadline = Instant::now();
    let mut last_report = deadline;
    let mut last_save = deadline;
    let mut frames = 0u32;
    let mut total = 0.0;
    let mut sequence = 0u32;
    let mut paused = false;
    let jpeg_quality = protocol::env_jpeg_quality();
    let mut frame_buf = Vec::with_capacity(16 * 1024);
    let mut audio_buf = Vec::with_capacity(16 * 1024);
    let mut input_burst = 0u8;

    loop {
        let wait = if paused {
            Duration::from_millis(100)
        } else {
            deadline.saturating_duration_since(Instant::now())
        };
        match receiver.recv_timeout(wait) {
            Ok((tag, bytes)) => {
                match tag {
                    TAG_INPUT => {
                        if let Some(inputs) = protocol::decode_four_words(&bytes) {
                            with_engine((), |e| e.inputs = inputs);
                        }
                    }
                    TAG_RIGHT => {
                        if let Some(right) = protocol::decode_right_sticks(&bytes) {
                            with_engine((), |e| e.right = right);
                        }
                    }
                    TAG_PAUSE if bytes.len() == 1 => {
                        paused = bytes[0] != 0;
                        deadline = Instant::now();
                        frames = 0;
                        total = 0.0;
                        last_report = deadline;
                        send(socket, TAG_ACK, &[]).map_err(|e| e.to_string())?;
                    }
                    TAG_BATTERY => {
                        let save = core.export_battery(core_id);
                        send(socket, TAG_BATTERY, &save).map_err(|e| e.to_string())?;
                    }
                    TAG_STATE => match core.save_state(core_id) {
                        Ok(bytes) => send(socket, TAG_STATE, &bytes).map_err(|e| e.to_string())?,
                        Err(error) => {
                            send(socket, TAG_ERROR, error.as_bytes()).map_err(|e| e.to_string())?
                        }
                    },
                    TAG_LOAD_STATE => match core.load_state(core_id, &bytes) {
                        Ok(()) => {
                            send(socket, TAG_ACK, &[]).map_err(|e| e.to_string())?;
                            emit_frame(
                                socket,
                                sequence,
                                jpeg_quality,
                                &mut frame_buf,
                                &mut audio_buf,
                            )?;
                        }
                        Err(error) => {
                            send(socket, TAG_ERROR, error.as_bytes()).map_err(|e| e.to_string())?
                        }
                    },
                    TAG_DISC if bytes.len() == 4 => {
                        let index = u32::from_le_bytes(bytes.try_into().unwrap());
                        match swap_disc(index) {
                            Ok(()) => {
                                // Report the new disc before acknowledging so the
                                // HTTP status already reflects the change.
                                send_disc_info(socket)?;
                                send(socket, TAG_ACK, &[]).map_err(|e| e.to_string())?;
                            }
                            Err(error) => {
                                send(socket, TAG_ERROR, error.as_bytes())
                                    .map_err(|e| e.to_string())?
                            }
                        }
                    }
                    TAG_STOP => {
                        let save = core.export_battery(core_id);
                        send(socket, TAG_BATTERY, &save).map_err(|e| e.to_string())?;
                        return Ok(());
                    }
                    _ => send(socket, TAG_ERROR, b"Unknown emulator command")
                        .map_err(|e| e.to_string())?,
                }
                if tag == TAG_INPUT || tag == TAG_RIGHT {
                    input_burst = input_burst.saturating_add(1);
                    if input_burst < 4 {
                        continue;
                    }
                } else {
                    continue;
                }
            }
            Err(mpsc::RecvTimeoutError::Disconnected) => return Ok(()),
            Err(mpsc::RecvTimeoutError::Timeout) if paused => continue,
            Err(mpsc::RecvTimeoutError::Timeout) => (),
        }
        input_burst = 0;
        let start = Instant::now();
        unsafe { (core.run)() };
        let frame_ms = start.elapsed().as_secs_f64() * 1000.0;
        sequence = sequence.wrapping_add(1);
        emit_frame(
            socket,
            sequence,
            jpeg_quality,
            &mut frame_buf,
            &mut audio_buf,
        )?;
        frames += 1;
        total += frame_ms;
        let now = Instant::now();
        let new_fps = with_engine(fps, |e| e.timing.fps);
        if (new_fps - fps).abs() > 0.001 {
            fps = new_fps;
            period = Duration::from_secs_f64(1.0 / fps);
        }
        let since_report = now.duration_since(last_report);
        if since_report >= Duration::from_secs(1) {
            let mut report = Vec::with_capacity(20);
            report.extend((frames as f64 / since_report.as_secs_f64()).to_le_bytes());
            report.extend((total / frames as f64).to_le_bytes());
            report.extend(0u32.to_le_bytes());
            send(socket, TAG_STATS, &report).map_err(|e| e.to_string())?;
            last_report = now;
            total = 0.0;
            frames = 0;
        }
        if now.duration_since(last_save) >= Duration::from_secs(3) {
            let current = core.export_battery(core_id);
            if current != last_battery {
                send(socket, TAG_BATTERY_PERIODIC, &current).map_err(|e| e.to_string())?;
                last_battery = current;
            }
            last_save = now;
        }
        deadline = (deadline + period).max(now);
    }
}

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let args: Vec<_> = env::args_os().collect();
    if args.len() != 4 {
        return Err("Usage: libretro-runner SOCKET ROM BATTERY".into());
    }
    let library = PathBuf::from(
        env::var_os("GS_CORE_LIBRARY").ok_or("GS_CORE_LIBRARY no está definido")?,
    );
    let core_id = env::var("GS_CORE_ID").unwrap_or_else(|_| "libretro".into());
    let layout = match env::var("GS_INPUT_LAYOUT").unwrap_or_default().as_str() {
        "retropad" => InputLayout::RetroPad,
        "dual-analog" => InputLayout::DualAnalog,
        _ => InputLayout::N64,
    };
    let players = env::var("GS_PLAYERS")
        .ok()
        .and_then(|v| v.parse().ok())
        .unwrap_or(2);
    let mut socket = UnixStream::connect(&args[1])?;
    socket.set_write_timeout(Some(Duration::from_secs(3)))?;
    if let Err(error) = emulation_loop(
        &mut socket,
        Path::new(&args[2]),
        Path::new(&args[3]),
        &library,
        &core_id,
        layout,
        players,
    ) {
        let _ = send(&mut socket, TAG_FATAL, error.as_bytes());
        return Err(error.into());
    }
    Ok(())
}

// Keep the core's disk callback table reachable for linkers/tools that inspect
// exported capabilities. The engine currently owns the live disk list.
#[allow(dead_code)]
fn core_capabilities() -> Option<RetroDiskControl> {
    *DISK_CALLBACKS.lock().ok()?
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn audio_batch_reports_only_accepted_frames() {
        assert_eq!(audio_frames_accepted(0, 480), 480);
        assert_eq!(audio_frames_accepted(383_000, 1000), 500);
        assert_eq!(audio_frames_accepted(384_000, 1000), 0);
        assert_eq!(audio_frames_accepted(0, 200_000), 96_000);
    }

    #[test]
    fn save_envelopes_reject_truncation_and_wrong_core() {
        let packed = pack_envelope(b"GSLB", "mgba", b"save", b"rtc");
        let (first, second) = unpack_envelope(b"GSLB", &packed, "mgba").unwrap();
        assert_eq!((first.as_slice(), second.as_slice()), (&b"save"[..], &b"rtc"[..]));
        assert!(unpack_envelope(b"GSLB", &packed, "bsnes").is_err());
        assert!(unpack_envelope(b"GSLB", &packed[..packed.len() - 1], "mgba").is_err());
        assert!(unpack_envelope(b"GSLB", &[], "mgba").is_err());
        let mut corrupt = packed.clone();
        let last = corrupt.len() - 9;
        corrupt[last] ^= 1;
        assert!(unpack_envelope(b"GSLB", &corrupt, "mgba").is_err());
    }
}
