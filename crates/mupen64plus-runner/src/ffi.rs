//! Minimal Mupen64Plus front-end loaded dynamically at runtime.
//! Only the stable public front-end, config, plugin and video-extension ABI is used.
use std::{
    env,
    ffi::{CStr, CString, c_char, c_int, c_uint, c_void},
    fs,
    os::unix::ffi::OsStrExt,
    path::{Path, PathBuf},
    ptr::null_mut,
    sync::Arc,
};

pub const M64ERR_SUCCESS: c_int = 0;
pub const M64ERR_SYSTEM_FAIL: c_int = 12;
pub const M64ERR_UNSUPPORTED: c_int = 13;

pub const M64PLUGIN_RSP: c_int = 1;
pub const M64PLUGIN_GFX: c_int = 2;
pub const M64PLUGIN_AUDIO: c_int = 3;
pub const M64PLUGIN_INPUT: c_int = 4;

pub const M64CMD_ROM_OPEN: c_int = 1;
pub const M64CMD_ROM_CLOSE: c_int = 2;
pub const M64CMD_EXECUTE: c_int = 5;
pub const M64CMD_STOP: c_int = 6;
pub const M64CMD_PAUSE: c_int = 7;
pub const M64CMD_RESUME: c_int = 8;
pub const M64CMD_STATE_LOAD: c_int = 10;
pub const M64CMD_STATE_SAVE: c_int = 11;

pub const M64TYPE_INT: c_int = 1;
pub const M64TYPE_BOOL: c_int = 3;
pub const M64TYPE_STRING: c_int = 4;

pub type DebugCallback = unsafe extern "C" fn(*mut c_void, c_int, *const c_char);
pub type StateCallback = unsafe extern "C" fn(*mut c_void, c_int, c_int);
pub type ReadScreenFn = unsafe extern "C" fn(*mut c_void, *mut c_int, *mut c_int, c_int);
pub type InputSetFn = unsafe extern "C" fn(*const u32);
pub type AudioReadFn = unsafe extern "C" fn(*mut c_void, usize, *mut u32) -> usize;
pub type AudioResetFn = unsafe extern "C" fn();
pub type RenderHookFn = unsafe extern "C" fn();
pub type GlProcFn = Option<unsafe extern "C" fn()>;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct M64p2dSize {
    pub ui_width: c_uint,
    pub ui_height: c_uint,
}

#[repr(C)]
pub struct M64pVideoExtensionFunctions {
    pub functions: c_uint,
    pub init: Option<unsafe extern "C" fn() -> c_int>,
    pub quit: Option<unsafe extern "C" fn() -> c_int>,
    pub list_modes: Option<unsafe extern "C" fn(*mut M64p2dSize, *mut c_int) -> c_int>,
    pub list_rates: Option<unsafe extern "C" fn(M64p2dSize, *mut c_int, *mut c_int) -> c_int>,
    pub set_mode: Option<unsafe extern "C" fn(c_int, c_int, c_int, c_int, c_int) -> c_int>,
    pub set_mode_with_rate:
        Option<unsafe extern "C" fn(c_int, c_int, c_int, c_int, c_int, c_int) -> c_int>,
    pub gl_get_proc: Option<unsafe extern "C" fn(*const c_char) -> GlProcFn>,
    pub gl_set_attr: Option<unsafe extern "C" fn(c_int, c_int) -> c_int>,
    pub gl_get_attr: Option<unsafe extern "C" fn(c_int, *mut c_int) -> c_int>,
    pub gl_swap_buffers: Option<unsafe extern "C" fn() -> c_int>,
    pub set_caption: Option<unsafe extern "C" fn(*const c_char) -> c_int>,
    pub toggle_fs: Option<unsafe extern "C" fn() -> c_int>,
    pub resize_window: Option<unsafe extern "C" fn(c_int, c_int) -> c_int>,
    pub gl_get_default_framebuffer: Option<unsafe extern "C" fn() -> u32>,
    pub init_with_render_mode: Option<unsafe extern "C" fn(c_int) -> c_int>,
    pub vk_get_surface: Option<unsafe extern "C" fn(*mut *mut c_void, *mut c_void) -> c_int>,
    pub vk_get_instance_extensions:
        Option<unsafe extern "C" fn(*mut *mut *const c_char, *mut u32) -> c_int>,
}

pub struct Library {
    handle: *mut c_void,
    pub path: String,
}
unsafe impl Send for Library {}

impl Library {
    pub fn open(path: &str) -> Result<Self, String> {
        let c = CString::new(path).map_err(|_| "Ruta de biblioteca inválida".to_string())?;
        // Keep RTLD_LOCAL: global symbol interposition between different plugin builds
        // (notably GLideN64's libOpenGL/GLdispatch bindings) caused version crashes.
        let handle = unsafe { libc::dlopen(c.as_ptr(), libc::RTLD_NOW | libc::RTLD_LOCAL) };
        if handle.is_null() {
            let detail = unsafe {
                let err = libc::dlerror();
                if err.is_null() {
                    "error desconocido".to_string()
                } else {
                    CStr::from_ptr(err).to_string_lossy().into_owned()
                }
            };
            return Err(format!("No se pudo cargar {path}: {detail}"));
        }
        Ok(Self {
            handle,
            path: path.to_string(),
        })
    }
    pub fn raw(&self) -> *mut c_void {
        self.handle
    }
    pub unsafe fn symbol<T: Copy>(&self, name: &str) -> Result<T, String> {
        let c = CString::new(name).map_err(|_| "Símbolo inválido".to_string())?;
        let ptr = unsafe { libc::dlsym(self.handle, c.as_ptr()) };
        if ptr.is_null() {
            return Err(format!("{} no exporta {name}", self.path));
        }
        if std::mem::size_of::<T>() != std::mem::size_of::<*mut c_void>() {
            return Err(format!("Firma incompatible para {name}"));
        }
        Ok(unsafe { std::mem::transmute_copy(&ptr) })
    }
    pub fn close(&mut self) {
        if !self.handle.is_null() {
            unsafe { libc::dlclose(self.handle) };
            self.handle = null_mut();
        }
    }
}

#[derive(Clone, Copy)]
pub struct CoreApi {
    pub do_command: unsafe extern "C" fn(c_int, c_int, *mut c_void) -> c_int,
}

#[derive(Clone, Copy)]
struct CoreFns {
    shutdown: unsafe extern "C" fn() -> c_int,
    attach: unsafe extern "C" fn(c_int, *mut c_void) -> c_int,
    detach: unsafe extern "C" fn(c_int) -> c_int,
    do_command: unsafe extern "C" fn(c_int, c_int, *mut c_void) -> c_int,
    config_open: unsafe extern "C" fn(*const c_char, *mut *mut c_void) -> c_int,
    config_set:
        unsafe extern "C" fn(*mut c_void, *const c_char, c_int, *const c_void) -> c_int,
    config_save: Option<unsafe extern "C" fn() -> c_int>,
}

struct Plugin {
    lib: Library,
    kind: c_int,
    #[allow(dead_code)]
    name: String,
    attached: bool,
    started: bool,
    shutdown: unsafe extern "C" fn() -> c_int,
}

pub struct CoreSession {
    core_lib: Library,
    core_handle: *mut c_void,
    fns: CoreFns,
    core_started: bool,
    rom_open: bool,
    plugins: Vec<Plugin>,
}
unsafe impl Send for CoreSession {}

pub struct RuntimePaths {
    pub core: String,
    pub video: String,
    pub rsp: String,
    pub data: PathBuf,
}

fn env_nonempty(key: &str) -> Option<String> {
    env::var(key).ok().filter(|value| !value.trim().is_empty())
}

fn executable_dir() -> Option<PathBuf> {
    env::current_exe()
        .ok()
        .and_then(|path| path.parent().map(Path::to_path_buf))
}

fn local_runtime_dirs() -> Vec<PathBuf> {
    let mut dirs = Vec::new();
    if let Some(dir) = executable_dir() {
        dirs.push(dir.join("mupen64plus"));
        dirs.push(dir.join("../share/mupen64plus"));
        dirs.push(dir.join("../lib/mupen64plus"));
    }
    dirs
}

fn plugin_search_dirs() -> Vec<PathBuf> {
    let mut dirs = Vec::new();
    if let Some(list) = env_nonempty("GS_MUPEN64PLUS_PLUGIN_DIR") {
        dirs.extend(env::split_paths(&std::ffi::OsString::from(list)));
    }
    dirs.extend(local_runtime_dirs());
    for dir in [
        "/usr/lib/x86_64-linux-gnu/mupen64plus",
        "/usr/lib/aarch64-linux-gnu/mupen64plus",
        "/usr/lib/mupen64plus",
        "/usr/local/lib/mupen64plus",
    ] {
        dirs.push(PathBuf::from(dir));
    }
    dirs
}

fn find_plugin(env_keys: &[&str], names: &[&str]) -> Result<String, String> {
    for key in env_keys {
        if let Some(value) = env_nonempty(key) {
            return Ok(value);
        }
    }
    let dirs = plugin_search_dirs();
    for dir in &dirs {
        for name in names {
            let candidate = dir.join(name);
            if candidate.is_file() {
                return Ok(candidate.to_string_lossy().into_owned());
            }
        }
    }
    Err(format!(
        "No se encontró el plugin Mupen64Plus ({}). Define {} o instala mupen64plus. Directorios buscados: {}",
        names.join(" / "),
        env_keys.join(" / "),
        dirs.iter()
            .map(|dir| dir.display().to_string())
            .collect::<Vec<_>>()
            .join(", ")
    ))
}

fn find_core() -> Result<String, String> {
    if let Some(value) = env_nonempty("GS_MUPEN64PLUS_CORE") {
        return Ok(value);
    }
    for dir in local_runtime_dirs() {
        for name in ["libmupen64plus.so.2", "libmupen64plus.so.2.0.0"] {
            let path = dir.join(name);
            if path.is_file() {
                return Ok(path.to_string_lossy().into_owned());
            }
        }
    }
    let candidates = [
        "/usr/lib/x86_64-linux-gnu/libmupen64plus.so.2",
        "/usr/lib/x86_64-linux-gnu/libmupen64plus.so.2.0.0",
        "/usr/lib/aarch64-linux-gnu/libmupen64plus.so.2",
        "/usr/local/lib/libmupen64plus.so.2",
        "libmupen64plus.so.2",
    ];
    for candidate in candidates {
        if candidate.starts_with('/') {
            if Path::new(candidate).is_file() {
                return Ok(candidate.to_string());
            }
        } else {
            // Let dlopen search the default loader path (including LD_LIBRARY_PATH).
            return Ok(candidate.to_string());
        }
    }
    Err("No se encontró libmupen64plus.so.2. Define GS_MUPEN64PLUS_CORE".into())
}

fn find_data() -> Result<PathBuf, String> {
    if let Some(value) = env_nonempty("GS_MUPEN64PLUS_DATA") {
        let path = PathBuf::from(value);
        if path.is_dir() {
            return Ok(path);
        }
        return Err(format!(
            "GS_MUPEN64PLUS_DATA no es un directorio: {}",
            path.display()
        ));
    }
    let mut searched = Vec::new();
    for path in local_runtime_dirs()
        .into_iter()
        .chain(["/usr/share/games/mupen64plus", "/usr/local/share/mupen64plus", "/usr/share/mupen64plus"].map(PathBuf::from))
    {
        searched.push(path.display().to_string());
        if path.join("mupen64plus.ini").is_file() {
            return Ok(path);
        }
        let data = path.join("data");
        if data.join("mupen64plus.ini").is_file() {
            return Ok(data);
        }
    }
    Err(format!(
        "No se encontró el directorio de datos de Mupen64Plus ({}). Define GS_MUPEN64PLUS_DATA",
        searched.join(", ")
    ))
}

pub fn discover() -> Result<RuntimePaths, String> {
    let core = find_core()?;
    let video = find_plugin(
        &["GS_MUPEN64PLUS_VIDEO", "GS_MUPEN64PLUS_GFX"],
        &[
            "mupen64plus-video-GLideN64.so",
            "mupen64plus-video-GLideN64.so.1",
        ],
    )?;
    let rsp = find_plugin(&["GS_MUPEN64PLUS_RSP"], &["mupen64plus-rsp-hle.so"])?;
    let data = find_data()?;
    Ok(RuntimePaths {
        core,
        video,
        rsp,
        data,
    })
}

fn cstring_path(path: &Path) -> Result<CString, String> {
    CString::new(path.as_os_str().as_bytes())
        .map_err(|_| format!("Ruta con byte nulo: {}", path.display()))
}

fn open_section(
    fns: &CoreFns,
    name: &str,
) -> Result<*mut c_void, String> {
    let cname = CString::new(name).unwrap();
    let mut handle = null_mut();
    let r = unsafe { (fns.config_open)(cname.as_ptr(), &mut handle) };
    if r != M64ERR_SUCCESS || handle.is_null() {
        return Err(format!("No se pudo abrir la sección de configuración {name} ({r})"));
    }
    Ok(handle)
}

fn set_int(fns: &CoreFns, handle: *mut c_void, name: &str, value: c_int) -> Result<(), String> {
    let cname = CString::new(name).unwrap();
    let r = unsafe {
        (fns.config_set)(
            handle,
            cname.as_ptr(),
            M64TYPE_INT,
            &value as *const c_int as *const c_void,
        )
    };
    if r == M64ERR_SUCCESS {
        Ok(())
    } else {
        Err(format!("ConfigSetParameter({name}) falló: {r}"))
    }
}

fn set_bool(fns: &CoreFns, handle: *mut c_void, name: &str, value: bool) -> Result<(), String> {
    let cname = CString::new(name).unwrap();
    let value = c_int::from(value);
    let r = unsafe {
        (fns.config_set)(
            handle,
            cname.as_ptr(),
            M64TYPE_BOOL,
            &value as *const c_int as *const c_void,
        )
    };
    if r == M64ERR_SUCCESS {
        Ok(())
    } else {
        Err(format!("ConfigSetParameter({name}) falló: {r}"))
    }
}

fn set_str(fns: &CoreFns, handle: *mut c_void, name: &str, value: &str) -> Result<(), String> {
    let cname = CString::new(name).unwrap();
    let cvalue = CString::new(value).map_err(|_| "Valor de configuración inválido".to_string())?;
    let r = unsafe {
        (fns.config_set)(
            handle,
            cname.as_ptr(),
            M64TYPE_STRING,
            cvalue.as_ptr() as *const c_void,
        )
    };
    if r == M64ERR_SUCCESS {
        Ok(())
    } else {
        Err(format!("ConfigSetParameter({name}) falló: {r}"))
    }
}

pub struct SetupOptions<'a> {
    pub paths: &'a RuntimePaths,
    pub config_dir: &'a Path,
    pub saves_dir: &'a Path,
    pub states_dir: &'a Path,
    pub audio_plugin: &'a Path,
    pub input_plugin: &'a Path,
    pub rom_path: &'a Path,
    pub width: u32,
    pub height: u32,
    pub emumode: i32,
    pub debug: DebugCallback,
    pub state: StateCallback,
    pub render_hook: RenderHookFn,
    pub engine: &'a Arc<crate::Engine>,
}

impl CoreSession {
    pub fn setup(options: SetupOptions<'_>) -> Result<Self, String> {
        let core_lib = Library::open(&options.paths.core)?;
        let core_handle = core_lib.raw();
        let core_startup: unsafe extern "C" fn(
            c_int,
            *const c_char,
            *const c_char,
            *mut c_void,
            DebugCallback,
            *mut c_void,
            StateCallback,
        ) -> c_int = unsafe { core_lib.symbol("CoreStartup")? };
        let override_vid: unsafe extern "C" fn(*mut M64pVideoExtensionFunctions) -> c_int =
            unsafe { core_lib.symbol("CoreOverrideVidExt")? };
        let fns = CoreFns {
            shutdown: unsafe { core_lib.symbol("CoreShutdown")? },
            attach: unsafe { core_lib.symbol("CoreAttachPlugin")? },
            detach: unsafe { core_lib.symbol("CoreDetachPlugin")? },
            do_command: unsafe { core_lib.symbol("CoreDoCommand")? },
            config_open: unsafe { core_lib.symbol("ConfigOpenSection")? },
            config_set: unsafe { core_lib.symbol("ConfigSetParameter")? },
            config_save: unsafe { core_lib.symbol("ConfigSaveFile").ok() },
        };

        let config_c = cstring_path(options.config_dir)?;
        let data_c = cstring_path(&options.paths.data)?;
        let install = b"Core\0";
        let r = unsafe {
            core_startup(
                0x020106,
                config_c.as_ptr(),
                data_c.as_ptr(),
                install.as_ptr() as *mut c_void,
                options.debug,
                null_mut(),
                options.state,
            )
        };
        if r != M64ERR_SUCCESS {
            return Err(format!("CoreStartup de Mupen64Plus falló ({r})"));
        }

        let mut video_functions = crate::egl::video_extension_functions();
        let r = unsafe { override_vid(&mut video_functions) };
        if r != M64ERR_SUCCESS {
            return Err(format!("CoreOverrideVidExt falló ({r})"));
        }

        let core_section = open_section(&fns, "Core")?;
        let video_general = open_section(&fns, "Video-General")?;
        let video_gliden64 = open_section(&fns, "Video-GLideN64")?;
        set_int(&fns, core_section, "R4300Emulator", options.emumode)?;
        set_bool(&fns, core_section, "OnScreenDisplay", false)?;
        set_int(&fns, core_section, "SaveFilenameFormat", 1)?;
        set_str(&fns, core_section, "SaveSRAMPath", &options.saves_dir.to_string_lossy())?;
        set_str(&fns, core_section, "SaveStatePath", &options.states_dir.to_string_lossy())?;
        set_int(&fns, video_general, "ScreenWidth", options.width as c_int)?;
        set_int(&fns, video_general, "ScreenHeight", options.height as c_int)?;
        set_bool(&fns, video_general, "Fullscreen", false)?;
        set_bool(&fns, video_gliden64, "ThreadedVideo", false)?;
        set_bool(&fns, video_gliden64, "EnableFBEmulation", true)?;
        set_int(&fns, video_gliden64, "AspectRatio", 0)?;

        // Open and validate the normalized ROM before loading the plugins, as the
        // official console front-end does.
        let mut rom = fs::read(options.rom_path).map_err(|err| {
            format!(
                "No se pudo leer la ROM {}: {err}",
                options.rom_path.display()
            )
        })?;
        let r = unsafe {
            (fns.do_command)(
                M64CMD_ROM_OPEN,
                rom.len() as c_int,
                rom.as_mut_ptr() as *mut c_void,
            )
        };
        if r != M64ERR_SUCCESS {
            return Err(format!("Mupen64Plus no pudo abrir la ROM ({r})"));
        }

        // Some bundled video plugins link against libOpenGL.so.0, which may
        // live next to the plugin instead of in the system loader path.
        if let Some(dir) = Path::new(&options.paths.video).parent() {
            for name in ["libOpenGL.so.0"] {
                let candidate = dir.join(name);
                if candidate.is_file() {
                    if let Ok(path) = CString::new(candidate.to_string_lossy().as_bytes()) {
                        unsafe {
                            libc::dlopen(path.as_ptr(), libc::RTLD_NOW | libc::RTLD_GLOBAL);
                        }
                    }
                }
            }
        }

        let debug = options.debug;
        let mut plugins = Vec::new();
        let mut read_screen: Option<ReadScreenFn> = None;
        let mut input_set: Option<InputSetFn> = None;
        let mut input_hook: Option<unsafe extern "C" fn(Option<RenderHookFn>)> = None;
        let mut audio_read: Option<AudioReadFn> = None;
        let mut audio_reset: Option<AudioResetFn> = None;

        let specs: [(&Path, c_int, &str); 4] = [
            (Path::new(&options.paths.video), M64PLUGIN_GFX, "Video"),
            (options.audio_plugin, M64PLUGIN_AUDIO, "Audio"),
            (options.input_plugin, M64PLUGIN_INPUT, "Input"),
            (Path::new(&options.paths.rsp), M64PLUGIN_RSP, "RSP"),
        ];
        for (path, kind, label) in specs {
            let lib = Library::open(&path.to_string_lossy())?;
            let get_version: unsafe extern "C" fn(
                *mut c_int,
                *mut c_int,
                *mut c_int,
                *mut *const c_char,
                *mut c_int,
            ) -> c_int = unsafe { lib.symbol("PluginGetVersion")? };
            let mut actual_kind = 0;
            let mut version = 0;
            let mut api = 0;
            let mut name_ptr: *const c_char = std::ptr::null();
            let mut caps = 0;
            let r = unsafe {
                get_version(
                    &mut actual_kind,
                    &mut version,
                    &mut api,
                    &mut name_ptr,
                    &mut caps,
                )
            };
            if r != M64ERR_SUCCESS || actual_kind != kind {
                return Err(format!(
                    "Plugin {label} incompatible en {} (tipo {actual_kind}, esperado {kind})",
                    path.display()
                ));
            }
            if (api >> 16) != 2 {
                return Err(format!(
                    "API de plugin {label} incompatible: 0x{api:08x}"
                ));
            }
            let name = if name_ptr.is_null() {
                label.to_string()
            } else {
                unsafe { CStr::from_ptr(name_ptr) }
                    .to_string_lossy()
                    .into_owned()
            };
            let startup: unsafe extern "C" fn(
                *mut c_void,
                *mut c_void,
                DebugCallback,
            ) -> c_int = unsafe { lib.symbol("PluginStartup")? };
            let shutdown: unsafe extern "C" fn() -> c_int =
                unsafe { lib.symbol("PluginShutdown")? };
            let r = unsafe { startup(core_handle, null_mut(), debug) };
            if r != M64ERR_SUCCESS {
                return Err(format!("PluginStartup {label} ({name}) falló ({r})"));
            }
            match kind {
                M64PLUGIN_GFX => {
                    read_screen = Some(unsafe { lib.symbol("ReadScreen2")? });
                }
                M64PLUGIN_AUDIO => {
                    audio_read = Some(unsafe { lib.symbol("gs_audio_read")? });
                    audio_reset = unsafe { lib.symbol("gs_audio_reset").ok() };
                }
                M64PLUGIN_INPUT => {
                    input_set = Some(unsafe { lib.symbol("gs_set_inputs")? });
                    input_hook = Some(unsafe { lib.symbol("gs_set_render_hook")? });
                }
                _ => {}
            }
            eprintln!("Mupen64Plus: plugin {label} {name} v{version:x} API {api:x}");
            plugins.push(Plugin {
                lib,
                kind,
                name,
                attached: false,
                started: true,
                shutdown,
            });
        }

        let read_screen = read_screen.ok_or("El plugin de vídeo no exporta ReadScreen2")?;
        let input_set = input_set.ok_or("El plugin de entrada interno no exporta gs_set_inputs")?;
        let input_hook = input_hook.ok_or("El plugin de entrada interno no exporta gs_set_render_hook")?;
        let audio_read = audio_read.ok_or("El plugin de audio interno no exporta gs_audio_read")?;
        options.engine.install_symbols(
            read_screen,
            input_set,
            audio_read,
            audio_reset,
        );
        unsafe { input_hook(Some(options.render_hook)) };

        for plugin in &mut plugins {
            let r = unsafe { (fns.attach)(plugin.kind, plugin.lib.raw()) };
            if r != M64ERR_SUCCESS {
                return Err(format!(
                    "CoreAttachPlugin falló para {} (error {r})",
                    plugin.name
                ));
            }
            plugin.attached = true;
        }

        Ok(Self {
            core_lib,
            core_handle,
            fns,
            core_started: true,
            rom_open: true,
            plugins,
        })
    }

    pub fn api(&self) -> CoreApi {
        CoreApi {
            do_command: self.fns.do_command,
        }
    }

    pub fn execute(&self) -> Result<(), String> {
        let r = unsafe { (self.fns.do_command)(M64CMD_EXECUTE, 0, null_mut()) };
        if r == M64ERR_SUCCESS {
            Ok(())
        } else {
            Err(format!("Mupen64Plus terminó la emulación con error {r}"))
        }
    }

    pub fn shutdown(&mut self) {
        let fns = self.fns;
        for plugin in &mut self.plugins {
            if plugin.attached {
                unsafe { (fns.detach)(plugin.kind) };
                plugin.attached = false;
            }
            if plugin.started {
                unsafe { (plugin.shutdown)() };
                plugin.started = false;
            }
            plugin.lib.close();
        }
        if self.rom_open {
            unsafe { (fns.do_command)(M64CMD_ROM_CLOSE, 0, null_mut()) };
            self.rom_open = false;
        }
        if self.core_started {
            if let Some(save) = fns.config_save {
                unsafe { save() };
            }
            unsafe { (fns.shutdown)() };
            self.core_started = false;
        }
        crate::egl::cleanup_video();
        // Keep the core handle until after all plugin callbacks have returned.
        let _ = self.core_handle;
        self.core_lib.close();
        self.plugins.clear();
    }
}

impl Drop for CoreSession {
    fn drop(&mut self) {
        if self.core_started || self.rom_open || !self.plugins.is_empty() {
            self.shutdown();
        }
    }
}
