// SPDX-License-Identifier: GPL-3.0-only
//! Isolated Gopher64 v1.2.6 components. This module cannot boot a cartridge.
//! Integer exports use the same values in host and wasm32 differential tests.
pub mod rdp;
use rdp::Scissor;

// src/device/cpu_instructions.rs, ADDIU sign extends the wrapped low word.
#[unsafe(no_mangle)]
pub extern "C" fn addiu(rs: u64, imm: u16) -> u64 {
    (rs as i32).wrapping_add(imm as i16 as i32) as u64
}

// src/device/rsp_vu_instructions.rs. Assumes the lane selector has been applied.
pub fn vmulf_lane(a: i16, b: i16) -> (i64, i16) {
    let acc = 2 * i64::from(a) * i64::from(b) + 0x8000;
    (acc, (acc >> 16).clamp(-32768, 32767) as i16)
}
#[unsafe(no_mangle)]
pub extern "C" fn vmulf(a: i16, b: i16) -> i16 {
    vmulf_lane(a, b).1
}

// src/device/rsp_interface.rs. 'read' transfers SP memory into RDRAM.
#[unsafe(no_mangle)]
pub extern "C" fn dma_cycles(read: bool, count: u32, length: u32) -> u64 {
    if count == 0 {
        return 0;
    }
    let n = u64::from(length);
    let (row, min) = if read {
        (n * 217 / 1000, 15)
    } else {
        (n * 23 / 100, 22)
    };
    37 + row + u64::from(count - 1) * row.max(min)
}

// src/ui/audio.rs
#[unsafe(no_mangle)]
pub extern "C" fn frequency_ratio(current: f64, frames: f64, seconds: f64) -> f64 {
    let target = (1.0 + (frames - 2.) * 0.001).clamp(0.995, 1.005);
    let step = seconds.max(0.) * 0.0005;
    (current + (target - current).clamp(-step, step)).clamp(0.995, 1.005)
}

// src/device/controller.rs
pub fn pak_crc(block: &[u8; 32]) -> u8 {
    let mut crc = 0u8;
    for byte in block.iter().copied().chain([0]) {
        for i in (0..8).rev() {
            let feedback = if crc & 128 == 0 { 0 } else { 0x85 };
            crc = ((crc << 1) | ((byte >> i) & 1)) ^ feedback;
        }
    }
    crc
}
#[unsafe(no_mangle)]
pub extern "C" fn controller_word(buttons: u16, x: i8, y: i8) -> u32 {
    u32::from(buttons) | ((x as u8 as u32) << 16) | ((y as u8 as u32) << 24)
}

#[unsafe(no_mangle)]
pub extern "C" fn rectangle(mode: u32, lower: u32, upper: u32, size: u32) -> u64 {
    let s = Scissor {
        left: 0,
        top: 0,
        right: 320,
        bottom: 240,
        odd: None,
    };
    let pixels = s.pixels(mode, lower, upper);
    (pixels << 32) | rdp::rectangle_sync_cycles(mode, pixels, size)
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn sample_vectors() {
        assert_eq!(vmulf_lane(-32768, -32768), (2147516416, 32767));
        assert_eq!(addiu(0x7fffffff, 1), 0xffffffff80000000);
        assert_eq!(pak_crc(&std::array::from_fn(|i| i as u8)), 0x33);
        assert_eq!(dma_cycles(true, 2, 4096), 1813);
        assert_eq!(dma_cycles(false, 4, 8), 104);
        assert_eq!(controller_word(64, -85, 0), 0x00ab0040);
    }
    #[test]
    fn scissor_fields() {
        for odd in [false, true] {
            let s = Scissor {
                left: 0,
                top: 1,
                right: 320,
                bottom: 240,
                odd: Some(odd),
            };
            assert_eq!(
                s.pixels(3, 0x36000000 | (319 << 14) | (239 << 2), 0),
                320 * if odd { 120 } else { 119 }
            );
        }
    }
}
