//! Headless OpenGL for Mupen64Plus through CoreOverrideVidExt + Mesa EGL.
//! A surfaceless display with a pbuffer gives GLideN64 a real GPU context
//! without Xorg/Xvfb. The plugin-requested context profile is honored first,
//! with safe compatibility fallbacks for older Intel drivers.
use crate::ffi::{
    GlProcFn, M64ERR_SYSTEM_FAIL, M64ERR_SUCCESS, M64ERR_UNSUPPORTED, M64p2dSize,
    M64pVideoExtensionFunctions,
};
use std::{
    ffi::{CStr, CString, c_char, c_int, c_void},
    ptr::null_mut,
    sync::{Mutex, OnceLock},
};

type EglDisplay = *mut c_void;
type EglConfig = *mut c_void;
type EglSurface = *mut c_void;
type EglContext = *mut c_void;
type EglInt = i32;
type EglBoolean = u32;
type EglEnum = u32;

const EGL_TRUE: EglBoolean = 1;
const EGL_NONE: EglInt = 0x3038;
const EGL_PBUFFER_BIT: EglInt = 0x0001;
const EGL_OPENGL_BIT: EglInt = 0x0008;
const EGL_SURFACE_TYPE: EglInt = 0x3033;
const EGL_RENDERABLE_TYPE: EglInt = 0x3040;
const EGL_RED_SIZE: EglInt = 0x3024;
const EGL_GREEN_SIZE: EglInt = 0x3023;
const EGL_BLUE_SIZE: EglInt = 0x3022;
const EGL_ALPHA_SIZE: EglInt = 0x3021;
const EGL_DEPTH_SIZE: EglInt = 0x3025;
const EGL_WIDTH: EglInt = 0x3057;
const EGL_HEIGHT: EglInt = 0x3056;
const EGL_CONTEXT_MAJOR_VERSION: EglInt = 0x3098;
const EGL_CONTEXT_MINOR_VERSION: EglInt = 0x30FB;
const EGL_CONTEXT_OPENGL_PROFILE_MASK: EglInt = 0x30FD;
const EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT: EglInt = 0x0001;
const EGL_CONTEXT_OPENGL_COMPATIBILITY_PROFILE_BIT: EglInt = 0x0002;
const EGL_OPENGL_API: EglEnum = 0x30A2;
const EGL_PLATFORM_SURFACELESS_MESA: EglEnum = 0x31DD;

const GL_VENDOR: u32 = 0x1F00;
const GL_RENDERER: u32 = 0x1F01;
const GL_VERSION: u32 = 0x1F02;

type EglGetPlatformDisplay =
    unsafe extern "C" fn(EglEnum, *mut c_void, *const EglInt) -> EglDisplay;
type EglGetDisplay = unsafe extern "C" fn(EglDisplay) -> EglDisplay;
type EglInitialize = unsafe extern "C" fn(EglDisplay, *mut EglInt, *mut EglInt) -> EglBoolean;
type EglChooseConfig = unsafe extern "C" fn(
    EglDisplay,
    *const EglInt,
    *mut EglConfig,
    EglInt,
    *mut EglInt,
) -> EglBoolean;
type EglCreatePbufferSurface =
    unsafe extern "C" fn(EglDisplay, EglConfig, *const EglInt) -> EglSurface;
type EglCreateContext =
    unsafe extern "C" fn(EglDisplay, EglConfig, EglContext, *const EglInt) -> EglContext;
type EglMakeCurrent =
    unsafe extern "C" fn(EglDisplay, EglSurface, EglSurface, EglContext) -> EglBoolean;
type EglBindApi = unsafe extern "C" fn(EglEnum) -> EglBoolean;
type EglGetProcAddress = unsafe extern "C" fn(*const c_char) -> *mut c_void;
type EglSwapBuffers = unsafe extern "C" fn(EglDisplay, EglSurface) -> EglBoolean;
type EglGetError = unsafe extern "C" fn() -> EglInt;
type EglDestroyContext = unsafe extern "C" fn(EglDisplay, EglContext) -> EglBoolean;
type EglDestroySurface = unsafe extern "C" fn(EglDisplay, EglSurface) -> EglBoolean;

#[derive(Clone)]
struct EglFns {
    get_platform_display: Option<EglGetPlatformDisplay>,
    get_platform_display_ext: Option<EglGetPlatformDisplay>,
    get_display: Option<EglGetDisplay>,
    initialize: EglInitialize,
    choose_config: EglChooseConfig,
    create_pbuffer_surface: EglCreatePbufferSurface,
    create_context: EglCreateContext,
    make_current: EglMakeCurrent,
    bind_api: Option<EglBindApi>,
    get_proc_address: EglGetProcAddress,
    swap_buffers: EglSwapBuffers,
    get_error: EglGetError,
    destroy_context: EglDestroyContext,
    destroy_surface: EglDestroySurface,
}

#[derive(Clone, Default)]
pub struct GlInfo {
    #[allow(dead_code)]
    pub vendor: String,
    pub renderer: String,
    pub version: String,
    pub major: i32,
    pub minor: i32,
    pub profile: i32,
}

struct EglGlobal {
    fns: Option<EglFns>,
    egl_handle: *mut c_void,
    gl_handle: *mut c_void,
    display: EglDisplay,
    config: EglConfig,
    surface: EglSurface,
    context: EglContext,
    attrs: [i32; 16],
    width: i32,
    height: i32,
}
unsafe impl Send for EglGlobal {}

impl EglGlobal {
    fn new() -> Self {
        let mut attrs = [0i32; 16];
        // Mupen64Plus GL attributes: 1=DOUBLEBUFFER, 2=BUFFER_SIZE,
        // 3=DEPTH_SIZE, 4..7=RGBA, 8=SWAP_CONTROL, 11..13=context.
        attrs[1] = 1;
        attrs[2] = 32;
        attrs[3] = 24;
        attrs[4] = 8;
        attrs[5] = 8;
        attrs[6] = 8;
        attrs[7] = 8;
        attrs[11] = 3;
        attrs[12] = 3;
        attrs[13] = 1; // compatibility until a plugin requests a profile
        Self {
            fns: None,
            egl_handle: null_mut(),
            gl_handle: null_mut(),
            display: null_mut(),
            config: null_mut(),
            surface: null_mut(),
            context: null_mut(),
            attrs,
            width: 0,
            height: 0,
        }
    }
}

static EGL_GLOBAL: OnceLock<Mutex<EglGlobal>> = OnceLock::new();
static GL_INFO: OnceLock<Mutex<GlInfo>> = OnceLock::new();

fn egl_global() -> &'static Mutex<EglGlobal> {
    EGL_GLOBAL.get_or_init(|| Mutex::new(EglGlobal::new()))
}
fn gl_info_lock() -> &'static Mutex<GlInfo> {
    GL_INFO.get_or_init(|| Mutex::new(GlInfo::default()))
}
fn lock<T>(mutex: &Mutex<T>) -> std::sync::MutexGuard<'_, T> {
    mutex.lock().unwrap_or_else(|poisoned| poisoned.into_inner())
}

pub fn current_gl_info() -> GlInfo {
    lock(gl_info_lock()).clone()
}

unsafe fn symbol_ptr<T: Copy>(handle: *mut c_void, name: &str) -> Option<T> {
    let c = CString::new(name).ok()?;
    let ptr = unsafe { libc::dlsym(handle, c.as_ptr()) };
    if ptr.is_null() || std::mem::size_of::<T>() != std::mem::size_of::<*mut c_void>() {
        return None;
    }
    Some(unsafe { std::mem::transmute_copy(&ptr) })
}

fn dlopen(name: &str) -> Option<*mut c_void> {
    let c = CString::new(name).ok()?;
    let handle = unsafe { libc::dlopen(c.as_ptr(), libc::RTLD_NOW | libc::RTLD_LOCAL) };
    (!handle.is_null()).then_some(handle)
}

impl EglGlobal {
    unsafe fn load_fns(&mut self) -> Result<EglFns, String> {
        let handle = dlopen("libEGL.so.1")
            .or_else(|| dlopen("/usr/lib/x86_64-linux-gnu/libEGL.so.1"))
            .ok_or_else(|| "No se pudo cargar libEGL.so.1".to_string())?;
        self.egl_handle = handle;
        self.gl_handle = dlopen("libGL.so.1")
            .or_else(|| dlopen("libOpenGL.so.0"))
            .unwrap_or(null_mut());
        let required = |name: &str| -> Result<*mut c_void, String> {
            let c = CString::new(name).unwrap();
            let ptr = unsafe { libc::dlsym(handle, c.as_ptr()) };
            if ptr.is_null() {
                Err(format!("libEGL no exporta {name}"))
            } else {
                Ok(ptr)
            }
        };
        macro_rules! req {
            ($name:literal, $ty:ty) => {{
                let ptr = required($name)?;
                let mut value: $ty = unsafe { std::mem::transmute_copy(&ptr) };
                let _ = &mut value;
                value
            }};
        }
        let fns = EglFns {
            get_platform_display: unsafe { symbol_ptr(handle, "eglGetPlatformDisplay") },
            get_platform_display_ext: None,
            get_display: unsafe { symbol_ptr(handle, "eglGetDisplay") },
            initialize: req!("eglInitialize", EglInitialize),
            choose_config: req!("eglChooseConfig", EglChooseConfig),
            create_pbuffer_surface: req!("eglCreatePbufferSurface", EglCreatePbufferSurface),
            create_context: req!("eglCreateContext", EglCreateContext),
            make_current: req!("eglMakeCurrent", EglMakeCurrent),
            bind_api: unsafe { symbol_ptr(handle, "eglBindAPI") },
            get_proc_address: req!("eglGetProcAddress", EglGetProcAddress),
            swap_buffers: req!("eglSwapBuffers", EglSwapBuffers),
            get_error: req!("eglGetError", EglGetError),
            destroy_context: req!("eglDestroyContext", EglDestroyContext),
            destroy_surface: req!("eglDestroySurface", EglDestroySurface),
        };
        let mut fns = fns;
        if fns.get_platform_display.is_none() {
            let c = CString::new("eglGetPlatformDisplayEXT").unwrap();
            let ptr = unsafe { (fns.get_proc_address)(c.as_ptr()) };
            if !ptr.is_null() {
                fns.get_platform_display_ext = Some(unsafe { std::mem::transmute_copy(&ptr) });
            }
        }
        self.fns = Some(fns.clone());
        Ok(fns)
    }

    unsafe fn initialize_display(&mut self) -> Result<(), String> {
        let fns = match self.fns.clone() {
            Some(fns) => fns,
            None => unsafe { self.load_fns()? },
        };
        if !self.display.is_null() {
            return Ok(());
        }
        let mut last_error = 0;
        let mut try_display = |dpy: EglDisplay, fns: &EglFns| -> bool {
            if dpy.is_null() {
                return false;
            }
            let mut major = 0;
            let mut minor = 0;
            let ok = unsafe { (fns.initialize)(dpy, &mut major, &mut minor) };
            if ok == EGL_TRUE {
                eprintln!("Mupen64Plus EGL: display initialized ({major}.{minor})");
                true
            } else {
                last_error = unsafe { (fns.get_error)() };
                false
            }
        };
        let mut chosen = null_mut();
        if let Some(get_platform) = fns
            .get_platform_display
            .or(fns.get_platform_display_ext)
        {
            let dpy = unsafe { get_platform(EGL_PLATFORM_SURFACELESS_MESA, null_mut(), std::ptr::null()) };
            if try_display(dpy, &fns) {
                chosen = dpy;
            }
        }
        if chosen.is_null() {
            if let Some(get_display) = fns.get_display {
                let dpy = unsafe { get_display(null_mut()) };
                if try_display(dpy, &fns) {
                    chosen = dpy;
                }
            }
        }
        if chosen.is_null() {
            return Err(format!(
                "No se pudo inicializar una pantalla EGL headless (error 0x{last_error:x})"
            ));
        }
        let attributes = [
            EGL_SURFACE_TYPE,
            EGL_PBUFFER_BIT,
            EGL_RENDERABLE_TYPE,
            EGL_OPENGL_BIT,
            EGL_RED_SIZE,
            8,
            EGL_GREEN_SIZE,
            8,
            EGL_BLUE_SIZE,
            8,
            EGL_ALPHA_SIZE,
            8,
            EGL_DEPTH_SIZE,
            24,
            EGL_NONE,
        ];
        let mut config: EglConfig = null_mut();
        let mut count: EglInt = 0;
        let ok = unsafe {
            (fns.choose_config)(
                chosen,
                attributes.as_ptr(),
                &mut config,
                1,
                &mut count,
            )
        };
        if ok != EGL_TRUE || count < 1 || config.is_null() {
            let minimal = [
                EGL_SURFACE_TYPE,
                EGL_PBUFFER_BIT,
                EGL_RENDERABLE_TYPE,
                EGL_OPENGL_BIT,
                EGL_RED_SIZE,
                8,
                EGL_GREEN_SIZE,
                8,
                EGL_BLUE_SIZE,
                8,
                EGL_NONE,
            ];
            config = null_mut();
            count = 0;
            let ok = unsafe {
                (fns.choose_config)(
                    chosen,
                    minimal.as_ptr(),
                    &mut config,
                    1,
                    &mut count,
                )
            };
            if ok != EGL_TRUE || count < 1 || config.is_null() {
                let err = unsafe { (fns.get_error)() };
                return Err(format!("eglChooseConfig falló (error 0x{err:x})"));
            }
        }
        if let Some(bind_api) = fns.bind_api {
            let ok = unsafe { bind_api(EGL_OPENGL_API) };
            if ok != EGL_TRUE {
                let err = unsafe { (fns.get_error)() };
                return Err(format!("eglBindAPI(OpenGL) falló (error 0x{err:x})"));
            }
        }
        self.display = chosen;
        self.config = config;
        Ok(())
    }

    unsafe fn destroy_surface_context(&mut self) {
        let Some(fns) = self.fns.clone() else {
            return;
        };
        if !self.display.is_null() {
            unsafe { (fns.make_current)(self.display, null_mut(), null_mut(), null_mut()) };
            if !self.context.is_null() {
                unsafe { (fns.destroy_context)(self.display, self.context) };
            }
            if !self.surface.is_null() {
                unsafe { (fns.destroy_surface)(self.display, self.surface) };
            }
        }
        self.context = null_mut();
        self.surface = null_mut();
    }

    unsafe fn create_context(&mut self, width: i32, height: i32) -> Result<(), String> {
        unsafe { self.initialize_display()? };
        let fns = self.fns.clone().ok_or("EGL no inicializado")?;
        unsafe { self.destroy_surface_context() };
        let width = width.clamp(16, 2048);
        let height = height.clamp(16, 2048);
        let pbuffer_attrs = [EGL_WIDTH, width, EGL_HEIGHT, height, EGL_NONE];
        let surface = unsafe {
            (fns.create_pbuffer_surface)(self.display, self.config, pbuffer_attrs.as_ptr())
        };
        if surface.is_null() {
            let err = unsafe { (fns.get_error)() };
            return Err(format!("eglCreatePbufferSurface falló (error 0x{err:x})"));
        }
        let requested_major = self.attrs[11].clamp(2, 4);
        let requested_minor = self.attrs[12].clamp(0, 5);
        let requested_profile = self.attrs[13].clamp(0, 1);
        let mut candidates = vec![(requested_major, requested_minor, requested_profile)];
        for fallback in [(4, 2, 1), (3, 3, 0), (3, 3, 1), (3, 0, 1), (2, 1, 1)] {
            if !candidates.contains(&fallback) {
                candidates.push(fallback);
            }
        }
        let mut context: EglContext = null_mut();
        let mut selected = candidates[0];
        for (major, minor, profile) in candidates {
            let mut attributes = Vec::with_capacity(9);
            attributes.extend([EGL_CONTEXT_MAJOR_VERSION, major]);
            attributes.extend([EGL_CONTEXT_MINOR_VERSION, minor]);
            if major >= 4 || (major == 3 && minor >= 2) {
                let bit = if profile == 0 {
                    EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT
                } else {
                    EGL_CONTEXT_OPENGL_COMPATIBILITY_PROFILE_BIT
                };
                attributes.extend([EGL_CONTEXT_OPENGL_PROFILE_MASK, bit]);
            }
            attributes.push(EGL_NONE);
            let candidate = unsafe {
                (fns.create_context)(self.display, self.config, null_mut(), attributes.as_ptr())
            };
            if !candidate.is_null() {
                context = candidate;
                selected = (major, minor, profile);
                break;
            }
        }
        if context.is_null() {
            let err = unsafe { (fns.get_error)() };
            unsafe { (fns.destroy_surface)(self.display, surface) };
            return Err(format!(
                "No se pudo crear un contexto OpenGL {requested_major}.{requested_minor} (error EGL 0x{err:x})"
            ));
        }
        let ok = unsafe { (fns.make_current)(self.display, surface, surface, context) };
        if ok != EGL_TRUE {
            let err = unsafe { (fns.get_error)() };
            unsafe {
                (fns.destroy_context)(self.display, context);
                (fns.destroy_surface)(self.display, surface);
            }
            return Err(format!("eglMakeCurrent falló (error 0x{err:x})"));
        }
        self.surface = surface;
        self.context = context;
        self.width = width;
        self.height = height;

        let gl_get_string: Option<unsafe extern "C" fn(u32) -> *const u8> = unsafe {
            let gl_name = CString::new("glGetString").unwrap();
            let mut ptr = (fns.get_proc_address)(gl_name.as_ptr());
            if ptr.is_null() && !self.gl_handle.is_null() {
                ptr = libc::dlsym(self.gl_handle, gl_name.as_ptr());
            }
            if ptr.is_null() {
                None
            } else {
                Some(std::mem::transmute_copy(&ptr))
            }
        };
        let query = |name: u32| -> String {
            match gl_get_string {
                Some(get) => unsafe {
                    let ptr = get(name);
                    if ptr.is_null() {
                        "desconocido".to_string()
                    } else {
                        CStr::from_ptr(ptr as *const c_char)
                            .to_string_lossy()
                            .into_owned()
                    }
                },
                None => "desconocido".to_string(),
            }
        };
        let vendor = query(GL_VENDOR);
        let renderer = query(GL_RENDERER);
        let version = query(GL_VERSION);
        let (major, minor, profile) = parse_gl_version(&version)
            .unwrap_or((selected.0, selected.1, selected.2));
        eprintln!(
            "Mupen64Plus GL: vendor={vendor} renderer={renderer} version={version}"
        );
        *lock(gl_info_lock()) = GlInfo {
            vendor,
            renderer,
            version,
            major,
            minor,
            profile,
        };
        Ok(())
    }

    unsafe fn gl_proc(&mut self, name: *const c_char) -> GlProcFn {
        if self.fns.is_none() {
            if let Err(error) = unsafe { self.initialize_display() } {
                eprintln!("Mupen64Plus GL: {error}");
                return None;
            }
        }
        let Some(fns) = self.fns.as_ref() else {
            return None;
        };
        let mut ptr = unsafe { (fns.get_proc_address)(name) };
        if ptr.is_null() && !self.gl_handle.is_null() {
            ptr = unsafe { libc::dlsym(self.gl_handle, name) };
        }
        if ptr.is_null() {
            ptr = unsafe { libc::dlsym(libc::RTLD_DEFAULT, name) };
        }
        if ptr.is_null() {
            None
        } else {
            Some(unsafe { std::mem::transmute_copy(&ptr) })
        }
    }
}

fn parse_gl_version(version: &str) -> Option<(i32, i32, i32)> {
    let first = version.split_whitespace().next()?;
    let mut parts = first.split('.');
    let major = parts.next()?.parse::<i32>().ok()?;
    let minor = parts
        .next()
        .and_then(|part| part.parse::<i32>().ok())
        .unwrap_or(0);
    let lower = version.to_ascii_lowercase();
    let profile = if lower.contains("core profile") {
        0
    } else if lower.contains("compatibility") {
        1
    } else {
        1
    };
    Some((major, minor, profile))
}

unsafe extern "C" fn vid_init() -> c_int {
    let mut state = lock(egl_global());
    match unsafe { state.initialize_display() } {
        Ok(()) => M64ERR_SUCCESS,
        Err(error) => {
            eprintln!("Mupen64Plus EGL: {error}");
            M64ERR_SYSTEM_FAIL
        }
    }
}

unsafe extern "C" fn vid_quit() -> c_int {
    let mut state = lock(egl_global());
    unsafe { state.destroy_surface_context() };
    M64ERR_SUCCESS
}

unsafe extern "C" fn vid_list_modes(sizes: *mut M64p2dSize, count: *mut c_int) -> c_int {
    if count.is_null() {
        return M64ERR_SUCCESS;
    }
    let capacity = unsafe { *count };
    if !sizes.is_null() && capacity > 0 {
        unsafe {
            *sizes = M64p2dSize {
                ui_width: 640,
                ui_height: 480,
            };
        }
        unsafe { *count = 1 };
    } else {
        unsafe { *count = 0 };
    }
    M64ERR_SUCCESS
}

unsafe extern "C" fn vid_list_rates(
    _size: M64p2dSize,
    rates: *mut c_int,
    count: *mut c_int,
) -> c_int {
    if count.is_null() {
        return M64ERR_SUCCESS;
    }
    let capacity = unsafe { *count };
    if !rates.is_null() && capacity > 0 {
        unsafe {
            *rates = 60;
            *count = 1;
        }
    } else {
        unsafe { *count = 0 };
    }
    M64ERR_SUCCESS
}

unsafe extern "C" fn vid_set_mode(
    width: c_int,
    height: c_int,
    _bpp: c_int,
    _flags: c_int,
    _mode: c_int,
) -> c_int {
    let mut state = lock(egl_global());
    match unsafe { state.create_context(width, height) } {
        Ok(()) => M64ERR_SUCCESS,
        Err(error) => {
            eprintln!("Mupen64Plus video: {error}");
            M64ERR_SYSTEM_FAIL
        }
    }
}

unsafe extern "C" fn vid_set_mode_with_rate(
    width: c_int,
    height: c_int,
    _refresh: c_int,
    bpp: c_int,
    flags: c_int,
    mode: c_int,
) -> c_int {
    unsafe { vid_set_mode(width, height, bpp, flags, mode) }
}

unsafe extern "C" fn vid_set_caption(_caption: *const c_char) -> c_int {
    M64ERR_SUCCESS
}
unsafe extern "C" fn vid_toggle_fs() -> c_int {
    M64ERR_SUCCESS
}
unsafe extern "C" fn vid_resize_window(_width: c_int, _height: c_int) -> c_int {
    M64ERR_SUCCESS
}

unsafe extern "C" fn vid_gl_set_attr(attribute: c_int, value: c_int) -> c_int {
    if !(1..=13).contains(&attribute) {
        return 5; // M64ERR_INPUT_INVALID
    }
    let mut state = lock(egl_global());
    state.attrs[attribute as usize] = value;
    M64ERR_SUCCESS
}

unsafe extern "C" fn vid_gl_get_attr(attribute: c_int, value: *mut c_int) -> c_int {
    if value.is_null() {
        return 4; // M64ERR_INPUT_ASSERT
    }
    let state = lock(egl_global());
    let info = lock(gl_info_lock()).clone();
    let result = match attribute {
        11 => {
            if info.major > 0 {
                info.major
            } else {
                state.attrs[11]
            }
        }
        12 => {
            if info.major > 0 {
                info.minor
            } else {
                state.attrs[12]
            }
        }
        13 => {
            if info.major > 0 {
                info.profile
            } else {
                state.attrs[13]
            }
        }
        1..=13 => state.attrs[attribute as usize],
        _ => 0,
    };
    unsafe { *value = result };
    M64ERR_SUCCESS
}

unsafe extern "C" fn vid_gl_swap_buffers() -> c_int {
    let state = lock(egl_global());
    if let Some(fns) = state.fns.as_ref() {
        if !state.display.is_null() && !state.surface.is_null() {
            unsafe { (fns.swap_buffers)(state.display, state.surface) };
        }
    }
    M64ERR_SUCCESS
}

unsafe extern "C" fn vid_gl_get_default_framebuffer() -> u32 {
    0
}

unsafe extern "C" fn vid_gl_get_proc(name: *const c_char) -> GlProcFn {
    if name.is_null() {
        return None;
    }
    let mut state = lock(egl_global());
    unsafe { state.gl_proc(name) }
}

unsafe extern "C" fn vid_init_with_render_mode(mode: c_int) -> c_int {
    if mode != 0 {
        return M64ERR_UNSUPPORTED;
    }
    unsafe { vid_init() }
}

unsafe extern "C" fn vid_vk_unsupported(
    _surface: *mut *mut c_void,
    _instance: *mut c_void,
) -> c_int {
    M64ERR_UNSUPPORTED
}
unsafe extern "C" fn vid_vk_ext_unsupported(
    _names: *mut *mut *const c_char,
    _count: *mut u32,
) -> c_int {
    M64ERR_UNSUPPORTED
}

pub fn video_extension_functions() -> M64pVideoExtensionFunctions {
    M64pVideoExtensionFunctions {
        functions: 17,
        init: Some(vid_init),
        quit: Some(vid_quit),
        list_modes: Some(vid_list_modes),
        list_rates: Some(vid_list_rates),
        set_mode: Some(vid_set_mode),
        set_mode_with_rate: Some(vid_set_mode_with_rate),
        gl_get_proc: Some(vid_gl_get_proc),
        gl_set_attr: Some(vid_gl_set_attr),
        gl_get_attr: Some(vid_gl_get_attr),
        gl_swap_buffers: Some(vid_gl_swap_buffers),
        set_caption: Some(vid_set_caption),
        toggle_fs: Some(vid_toggle_fs),
        resize_window: Some(vid_resize_window),
        gl_get_default_framebuffer: Some(vid_gl_get_default_framebuffer),
        init_with_render_mode: Some(vid_init_with_render_mode),
        vk_get_surface: Some(vid_vk_unsupported),
        vk_get_instance_extensions: Some(vid_vk_ext_unsupported),
    }
}

pub fn cleanup_video() {
    let mut state = lock(egl_global());
    unsafe { state.destroy_surface_context() };
}
