// SPDX-License-Identifier: GPL-3.0-only
// Adapted from Gopher64 v1.2.6 src/device/rdp.rs and parallel-rdp/interface.cpp.
// See research/decompilation/1d81c90.c and 1d81d70.c for the stripped build.
const START_VALID: u32 = 0x400;
const FROZEN: u32 = 2;
const BUSY: u32 = 0x60;

pub struct Dpc {
    pub regs: [u32; 8],
    last_busy: u32,
    waiting: bool,
    pub sync_point: bool,
}
impl Default for Dpc {
    fn default() -> Self {
        Self {
            regs: [0, 0, 0, 0xa8, 0, 0, 0xffffff, 0],
            last_busy: 0,
            waiting: false,
            sync_point: false,
        }
    }
}
impl Dpc {
    pub fn read(&mut self, address: u32, rsp_running: bool, count: &mut u64) -> Option<u32> {
        if !rsp_running {
            *count += 20
        }
        let reg = ((address & 0xffff) >> 2) as usize;
        match reg {
            2 => self.sync_point |= self.waiting,
            3 => {
                let busy = self.regs[3] & BUSY;
                self.sync_point |= busy != 0 && self.last_busy == busy;
                self.last_busy = busy;
            }
            4 => return Some(0xffffff),
            _ => (),
        }
        self.regs.get(reg).copied()
    }
    /// True requests processing of the pending command range.
    pub fn write(&mut self, address: u32, value: u32, mask: u32) -> bool {
        let reg = ((address & 0xffff) >> 2) as usize;
        let word = value & mask;
        match reg {
            0 => {
                if self.regs[3] & START_VALID == 0 {
                    self.regs[0] = (self.regs[0] & !mask) | (word & 0xfffff8);
                }
                self.regs[3] |= START_VALID;
            }
            1 => {
                self.regs[1] = (self.regs[1] & !mask) | (word & 0xfffff8);
                if self.regs[3] & START_VALID != 0 {
                    self.regs[2] = self.regs[0];
                    self.regs[3] &= !START_VALID;
                }
                self.waiting = self.regs[3] & FROZEN != 0;
                return !self.waiting;
            }
            3 => {
                let resume = word & 4 != 0 && self.waiting;
                if resume {
                    self.waiting = false
                }
                for i in 0..3 {
                    if word & (1 << (i * 2)) != 0 {
                        self.regs[3] &= !(1 << i)
                    }
                    if word & (2 << (i * 2)) != 0 {
                        self.regs[3] |= 1 << i
                    }
                }
                for (flag, index, bit) in [(64, 7, 16), (128, 6, 32), (256, 5, 64), (512, 4, 0)] {
                    if word & flag != 0 {
                        self.regs[index] = 0;
                        self.regs[3] &= !bit
                    }
                }
                return resume;
            }
            _ => (),
        }
        false
    }
    pub fn submit(&mut self, timer: u64, rsp_cycles: u64) -> Option<u64> {
        self.regs[3] |= 0x28;
        self.regs[6] = 0xffffff;
        if timer == 0 {
            return None;
        }
        self.regs[3] |= 0x40;
        Some(rsp_cycles + timer)
    }
    pub fn interrupt(&mut self) {
        self.regs[3] &= !0x68
    }
}

#[derive(Clone, Copy)]
pub struct Scissor {
    pub left: u32,
    pub top: u32,
    pub right: u32,
    pub bottom: u32,
    pub odd: Option<bool>,
}
impl Scissor {
    pub fn pixels(self, mode: u32, lower: u32, upper: u32) -> u64 {
        let last = u32::from(mode >= 2);
        let x0 = ((upper >> 14) & 1023).max(self.left);
        let y0 = ((upper >> 2) & 1023).max(self.top);
        let x1 = (((lower >> 14) & 1023) + last).min(self.right);
        let y1 = (((lower >> 2) & 1023) + last).min(self.bottom);
        let rows = |y: u32| match self.odd {
            Some(false) => y.div_ceil(2),
            Some(true) => y / 2,
            None => y,
        };
        u64::from(x1.saturating_sub(x0)) * u64::from(rows(y1).saturating_sub(rows(y0)))
    }
}
pub fn rectangle_sync_cycles(mode: u32, pixels: u64, pixel_size: u32) -> u64 {
    let clocks = match mode {
        0 => pixels,
        1 => pixels * 2,
        _ => (pixels * (4 << (pixel_size & 3))).div_ceil(64),
    };
    (16 + clocks) * 3 / 2 + 50 * 3 / 2
}
#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn freeze_and_release() {
        let mut d = Dpc::default();
        d.write(12, 8, !0);
        d.write(0, 0xabcdef, !0);
        d.write(0, 0, !0);
        assert!(!d.write(4, 0xabefff, !0));
        let mut count = 0;
        assert_eq!(d.read(8, false, &mut count), Some(0xabcde8));
        assert_eq!(count, 20);
        assert!(d.sync_point);
        assert!(d.write(12, 4, !0));
        assert!(!d.write(12, 4, !0));
        assert_eq!(d.submit(12, 3), Some(15));
        d.interrupt();
        assert_eq!(d.regs[3] & BUSY, 0);
    }
}
