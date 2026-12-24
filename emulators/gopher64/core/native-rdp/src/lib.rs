// SPDX-License-Identifier: GPL-3.0-only
//! Private C ABI for the headless native renderer. Caller owns the emulated
//! memory and register allocations, keeping their pointers stable until close.
#[repr(C)]
#[derive(Clone, Copy)]
pub struct GfxInfo {
    pub rdram: *mut u8,
    pub dmem: *mut u8,
    pub rdram_size: u32,
    pub dpc_current: *mut u32,
    pub dpc_start: *mut u32,
    pub dpc_end: *mut u32,
    pub dpc_status: *mut u32,
    pub pal: bool,
    pub widescreen: bool,
    pub fullscreen: bool,
    pub vsync: bool,
    pub integer_scaling: bool,
    pub upscale: u32,
    pub ssaa: bool,
    pub crt: bool,
}
unsafe extern "C" {
    pub fn gs_rdp_init(info: GfxInfo) -> bool;
    pub fn gs_rdp_close();
    pub fn gs_rdp_scanout(vi: *const u32) -> bool;
    pub fn gs_rdp_frame(width: *mut u32, height: *mut u32) -> *const u8;
    pub fn gs_rdp_idle();
    pub fn gs_rdp_validate(data: *const u8, len: usize) -> bool;
    pub fn gs_rdp_restore(info: GfxInfo, data: *const u8, len: usize) -> bool;
    pub fn rdp_check_rdram(addr: u32, len: u32, write: bool);
    pub fn rdp_process_commands(now: u64) -> u64;
    pub fn rdp_translate_busy_until(old: u64, new: u64);
    pub fn rdp_state_size() -> usize;
    pub fn rdp_save_state(data: *mut u8);
}
