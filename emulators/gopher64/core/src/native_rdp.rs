// SPDX-License-Identifier: GPL-3.0-only
//! Host-only adapter for the pinned Vulkan renderer. One active renderer
//! per isolated process. The device and RDRAM allocations stay stable while
//! paraLLEl-RDP uses their pointers.
use crate::device::{
    Device,
    rdp::{DPC_CURRENT_REG, DPC_END_REG, DPC_START_REG, DPC_STATUS_REG},
};
use game_station_native_rdp as ffi;
use std::{
    cell::Cell,
    marker::PhantomData,
    rc::Rc,
    sync::atomic::{AtomicBool, Ordering},
};

static OWNED: AtomicBool = AtomicBool::new(false);
thread_local! {static ACTIVE:Cell<bool>=const{Cell::new(false)};}
pub struct NativeRenderer {
    width: u32,
    height: u32,
    rgba: Vec<u8>,
    // The C++ context belongs to the runner's thread.
    _thread: PhantomData<Rc<()>>,
}
fn info(d: &mut Device) -> ffi::GfxInfo {
    let regs = d.rdp.regs_dpc.as_mut_ptr();
    ffi::GfxInfo {
        rdram: d.rdram.mem.as_mut_ptr(),
        dmem: d.rsp.mem.as_mut_ptr(),
        rdram_size: d.rdram.mem.len() as u32,
        dpc_current: regs.wrapping_add(DPC_CURRENT_REG),
        dpc_end: regs.wrapping_add(DPC_END_REG),
        dpc_start: regs.wrapping_add(DPC_START_REG),
        dpc_status: regs.wrapping_add(DPC_STATUS_REG),
        pal: d.cart.pal,
        widescreen: false,
        fullscreen: false,
        vsync: false,
        integer_scaling: false,
        upscale: 1,
        ssaa: false,
        crt: false,
    }
}
impl NativeRenderer {
    pub fn new(d: &mut Device) -> Result<Self, String> {
        if OWNED.swap(true, Ordering::AcqRel) {
            return Err("Only one Vulkan RDP per runner process".into());
        }
        if !unsafe { ffi::gs_rdp_init(info(d)) } {
            OWNED.store(false, Ordering::Release);
            return Err("Headless Vulkan paraLLEl-RDP initialization failed".into());
        }
        ACTIVE.set(true);
        Ok(Self {
            width: 320,
            height: 240,
            rgba: vec![0; 320 * 240 * 4],
            _thread: PhantomData,
        })
    }
    pub fn scanout(&mut self, regs: &[u32; 14]) -> Result<(), String> {
        if !unsafe { ffi::gs_rdp_scanout(regs.as_ptr()) } {
            return Err("Native VI scanout failed".into());
        }
        let (mut width, mut height) = (0, 0);
        let ptr = unsafe { ffi::gs_rdp_frame(&mut width, &mut height) };
        if width == 0 || height == 0 {
            self.rgba.fill(0);
            return Ok(());
        }
        if ptr.is_null() || width > 2048 || height > 2048 {
            return Err("Invalid native VI size".into());
        }
        self.width = width;
        self.height = height;
        self.rgba =
            unsafe { std::slice::from_raw_parts(ptr, (width * height * 4) as usize) }.to_vec();
        // Canvas/stream clients treat the VI output as opaque.
        for alpha in self.rgba[3..].iter_mut().step_by(4) {
            *alpha = 255
        }
        Ok(())
    }
    // Restore the UI scanout cache after validating dimensions and bytes.
    // The guest VI state is restored independently.
    pub fn restore_cached_frame(&mut self, width:u32,height:u32,rgba:Vec<u8>) {
        self.width=width;
        self.height=height;
        self.rgba=rgba;
    }
    pub fn width(&self) -> u32 {
        self.width
    }
    pub fn height(&self) -> u32 {
        self.height
    }
    pub fn video_frame(&self) -> Vec<u8> {
        self.rgba.clone()
    }
}
impl Drop for NativeRenderer {
    fn drop(&mut self) {
        ACTIVE.set(false);
        unsafe { ffi::gs_rdp_close() }
        OWNED.store(false, Ordering::Release);
    }
}
pub fn is_active() -> bool {
    ACTIVE.get()
}
pub fn check_rdram(address: u32, length: u32, write: bool) {
    if is_active() {
        unsafe { ffi::rdp_check_rdram(address, length, write) }
    }
}
pub fn process_commands(now: u64) -> u64 {
    assert!(is_active());
    unsafe { ffi::rdp_process_commands(now) }
}
pub fn translate_busy_until(old: u64, new: u64) {
    if is_active() {
        unsafe { ffi::rdp_translate_busy_until(old, new) }
    }
}
pub fn idle() {
    if is_active() {
        unsafe { ffi::gs_rdp_idle() }
    }
}
pub fn snapshot() -> Result<Vec<u8>, String> {
    if !is_active() {
        return Err("Native renderer unavailable".into());
    }
    idle();
    let mut bytes = vec![0; unsafe { ffi::rdp_state_size() }];
    unsafe { ffi::rdp_save_state(bytes.as_mut_ptr()) }
    Ok(bytes)
}
pub fn validate_snapshot(bytes: &[u8]) -> Result<(), String> {
    if !is_active() || !unsafe { ffi::gs_rdp_validate(bytes.as_ptr(), bytes.len()) } {
        return Err("Invalid native RDP state".into());
    }
    Ok(())
}
pub fn restore(bytes: &[u8], d: &mut Device) -> Result<(), String> {
    validate_snapshot(bytes)?;
    if !unsafe { ffi::gs_rdp_restore(info(d), bytes.as_ptr(), bytes.len()) } {
        return Err("Native RDP restore failed".into());
    }
    Ok(())
}
