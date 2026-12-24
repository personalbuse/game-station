//! Partial synchronous port of Gopher64 parallel-rdp/interface.cpp v1.2.6.
//! DMA combines incomplete commands, and SyncFull schedules the DP interrupt.
//! This does not implement triangle rasterization, coverage, Z or a full blender.
use crate::device::{Device, rdp::*};
#[derive(Default, Clone, Copy, serde::Serialize, serde::Deserialize)]
struct Tile {
    base: usize,
    stride: usize,
    format: u32,
    size: u32,
    palette: usize,
    s: i32,
    t: i32,
}
#[derive(Default, serde::Serialize, serde::Deserialize)]
pub struct Renderer {
    tiles: [Tile; 8],
    tmem: Vec<u8>,
    palette: Vec<u16>,
    source: usize,
    source_width: usize,
    source_size: u32,
    ia: bool,
    prim: u32,
    env: u32,

    pub busy_until: u64,
    pending: Vec<u32>,
    image: usize,
    width: usize,
    size: u32,
    mode: u32,
    fill: u32,
    clip: [usize; 4],
    pub unsupported: u32,
    trace: u32,
}
pub fn process(d: &mut Device, now: u64) -> u64 {
    #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
    if crate::native_rdp::is_active() {
        return crate::native_rdp::process_commands(now);
    }

    let regs = &mut d.rdp.regs_dpc;
    let start = regs[DPC_CURRENT_REG] as usize & 0xfffff8;
    let end = regs[DPC_END_REG] as usize & 0xfffff8;
    if end <= start {
        return 0;
    }
    let r = &mut d.ui.rdp;
    let mem = &mut d.rdram.mem;
    r.busy_until = r.busy_until.max(now);
    let mut delay = 0;
    for off in (start..end).step_by(4) {
        let word = if regs[DPC_STATUS_REG] & 1 != 0 {
            let a = off & 0xffc;
            u32::from_be_bytes(d.rsp.mem[a..a + 4].try_into().unwrap())
        } else {
            let a = off & (mem.len() - 1);
            u32::from_le_bytes(mem[a..a + 4].try_into().unwrap())
        };
        r.pending.push(word);
        let a = r.pending[0];
        let op = (a >> 24) & 63;
        let words = match op {
            8..=15 => [4, 6, 12, 14, 12, 14, 20, 22][op as usize - 8],
            0x24 | 0x25 => 2,
            _ => 1,
        };
        if r.pending.len() < words * 2 {
            continue;
        }
        let b = r.pending[1];
        #[cfg(not(target_arch = "wasm32"))]
        if r.trace < 100 && std::env::var_os("TRACE_RDP").is_some() {
            eprintln!("{:08x?}", r.pending);
            r.trace += 1;
        }
        match op {
            0x3f => {
                r.image = (b & 0xffffff) as usize;
                r.width = 1 + (a & 1023) as usize;
                r.size = (a >> 19) & 3;
            }
            0x37 => r.fill = b,
            0x2d => r.clip = [x(a), y(a), x(b), y(b)],
            0x2f => {
                r.mode = (a >> 20) & 3;
                r.ia = a & 0x4000 != 0;
            }
            0x3d => {
                r.source = (b & 0xffffff) as usize;
                r.source_size = (a >> 19) & 3;
                r.source_width = (a & 1023) as usize + 1;
            }
            0x3a => r.prim = b,
            0x3b => r.env = b,
            0x35 => {
                let t = &mut r.tiles[((b >> 24) & 7) as usize];
                t.base = (a as usize & 511) * 8;
                t.stride = ((a as usize >> 9) & 511) * 8;
                t.format = (a >> 21) & 7;
                t.size = (a >> 19) & 3;
                t.palette = ((b >> 20) & 15) as usize;
            }
            0x32 => {
                let t = &mut r.tiles[((b >> 24) & 7) as usize];
                t.s = x(a) as i32;
                t.t = y(a) as i32;
            }
            0x30 => {
                let tile = r.tiles[((b >> 24) & 7) as usize];
                let first = tile.base.saturating_sub(2048) / 8;
                let entries = (x(b) + 1).saturating_sub(x(a));
                r.palette.resize(256, 0);
                for i in 0..entries.min(256 - first) {
                    let o = r.source + (x(a) + i) * 2;
                    r.palette[first + i] = u16::from_be_bytes([byte(mem, o), byte(mem, o + 1)]);
                }
                r.busy_until += (32 + entries as u64) * 3 / 2;
            }
            0x33 | 0x34 => r.load(op, a, b, mem),
            0x24 | 0x25 => r.texture_rect(op == 0x25, a, b, mem),

            0x26..=0x29 => {
                r.busy_until += 75;
                if op == 0x29 {
                    delay = r.busy_until - now;
                }
            }
            0x36 => {
                let [x0, y0, x1, y1] = r.bounds(a, b);
                let pixels = (x1.saturating_sub(x0) * y1.saturating_sub(y0)) as u64;
                let clocks = match r.mode {
                    0 => pixels,
                    1 => pixels * 2,
                    _ => (pixels * (4 << r.size)).div_ceil(64),
                };
                r.busy_until += (16 + clocks) * 3 / 2;
                for row in y0..y1 {
                    for col in x0..x1 {
                        let address = r.image + (row * r.width + col) * (1 << r.size) / 2;
                        if r.size == 2 {
                            let shift = if address & 2 == 0 { 16 } else { 0 };
                            let off = address ^ 2;
                            if let Some(dst) = mem.get_mut(off..off + 2) {
                                dst.copy_from_slice(&((r.fill >> shift) as u16).to_le_bytes());
                            }
                        } else if r.size == 3 {
                            if let Some(dst) = mem.get_mut(address..address + 4) {
                                dst.copy_from_slice(&r.fill.to_le_bytes());
                            }
                        }
                    }
                }
            }
            0x08..=0x0f => r.unsupported = r.unsupported.saturating_add(1),
            _ => {}
        }
        r.pending.clear();
    }
    if !r.pending.is_empty() {
        regs[DPC_START_REG] = end as u32;
    }
    regs[DPC_CURRENT_REG] = end as u32;
    delay
}
fn x(word: u32) -> usize {
    ((word >> 14) & 1023) as usize
}
fn y(word: u32) -> usize {
    ((word >> 2) & 1023) as usize
}
impl Renderer {
    fn bounds(&self, a: u32, b: u32) -> [usize; 4] {
        let extra = usize::from(self.mode >= 2);
        [
            x(b).max(self.clip[0]),
            y(b).max(self.clip[1]),
            (x(a) + extra).min(self.clip[2] + extra).min(self.width),
            (y(a) + extra).min(self.clip[3]),
        ]
    }
}

// RDRAM stores each 32-bit word in little endian. Texture memory is kept
// linear here, so that odd-line swapping cancels between load and read.
fn byte(mem: &[u8], addr: usize) -> u8 {
    mem.get(addr ^ 3).copied().unwrap_or_default()
}
impl Renderer {
    fn load(&mut self, op: u32, a: u32, b: u32, mem: &[u8]) {
        let tile = self.tiles[((b >> 24) & 7) as usize];
        let block = op == 0x33;
        let rows = if block {
            1
        } else {
            (y(b) + 1).saturating_sub(y(a))
        };
        let pixels = if block {
            ((b >> 12) & 4095) as usize + 1
        } else {
            (x(b) + 1).saturating_sub(x(a))
        };
        let bits = 4usize << self.source_size;
        let bytes = (pixels * bits).div_ceil(8);
        self.tmem.resize(4096, 0);
        for j in 0..rows {
            let dst = tile.base + j * tile.stride;
            if dst >= 4096 {
                break;
            }
            let src = self.source + ((y(a) + j) * self.source_width + x(a)) * bits / 8;
            for i in 0..bytes.min(4096 - dst) {
                self.tmem[dst + i] = byte(mem, src + i);
            }
        }
        self.busy_until += (16 + rows as u64 * (16 + bytes.div_ceil(8) as u64)) * 3 / 2;
    }
    fn texel(&self, t: Tile, u: usize, v: usize) -> Option<u16> {
        let line = t.base + v * t.stride;
        match (t.format, t.size) {
            (2, 0 | 1) => {
                let idx = if t.size == 0 {
                    let b = *self.tmem.get(line + u / 2)?;
                    16 * t.palette + usize::from(if u & 1 == 0 { b >> 4 } else { b & 15 })
                } else {
                    *self.tmem.get(line + u)? as usize
                };
                let color = *self.palette.get(idx)?;
                if self.ia {
                    let intensity = u32::from(color >> 8);
                    let alpha = u32::from(color & 255);
                    let col = |shift: u32| {
                        let p = (self.prim >> shift) & 255;
                        let e = (self.env >> shift) & 255;
                        (((p * intensity + e * (255 - intensity)) * alpha / 65025) >> 3) as u16
                    };
                    Some(col(24) << 11 | col(16) << 6 | col(8) << 1 | u16::from(alpha > 0))
                } else {
                    Some(color)
                }
            }
            (0, 2) => {
                let offset = line + u * 2;
                Some(u16::from_be_bytes(
                    self.tmem.get(offset..offset + 2)?.try_into().ok()?,
                ))
            }
            _ => None,
        }
    }
    fn texture_rect(&mut self, flip: bool, a: u32, b: u32, mem: &mut [u8]) {
        let [x0, y0, x1, y1] = self.bounds(a, b);
        let tile = self.tiles[((b >> 24) & 7) as usize];
        let st = self.pending[2];
        let delta = self.pending[3];
        let s0 = (st as i32 >> 16) * 32;
        let t0 = (st as i16 as i32) * 32;
        let ds = (delta as i32 >> 16) / if self.mode == 2 { 4 } else { 1 };
        let dt = delta as i16 as i32;
        let rows = y1.saturating_sub(y0);
        let pixels = rows * x1.saturating_sub(x0);
        self.busy_until += (16 + 16 * rows as u64 + pixels as u64) * 3 / 2;
        if self.size != 2 || !matches!((tile.format, tile.size), (2, 0 | 1) | (0, 2)) {
            self.unsupported = self.unsupported.saturating_add(1);
            return;
        }
        for row in y0..y1 {
            for col in x0..x1 {
                let (dx, dy) = ((col - x(b)) as i32, (row - y(b)) as i32);
                let u = ((s0 + ds * if flip { dy } else { dx }) >> 10) - tile.s;
                let v = ((t0 + dt * if flip { dx } else { dy }) >> 10) - tile.t;
                if u < 0 || v < 0 {
                    continue;
                }
                let Some(color) = self.texel(tile, u as usize, v as usize) else {
                    continue;
                };
                if color & 1 == 0 {
                    continue;
                }
                let off = (self.image + 2 * (row * self.width + col)) ^ 2;
                if let Some(pair) = mem.get_mut(off..off + 2) {
                    pair.copy_from_slice(&color.to_le_bytes());
                }
            }
        }
    }
}
impl Renderer {
    pub(crate) fn validate_state(&self) -> bool {
        self.pending.len() < 44
            && (self.tmem.is_empty() || self.tmem.len() == 4096)
            && (self.palette.is_empty() || self.palette.len() == 256)
            && self.image <= 0xffffff
            && self.source <= 0xffffff
            && self.width <= 1024
            && self.source_width <= 1024
            && self.size <= 3
            && self.source_size <= 3
            && self.mode <= 3
            && self.clip.iter().all(|&v| v <= 1023)
            && self.tiles.iter().all(|t| {
                t.base <= 4088
                    && t.stride <= 4088
                    && t.format <= 7
                    && t.size <= 3
                    && t.palette <= 15
                    && (0..=1023).contains(&t.s)
                    && (0..=1023).contains(&t.t)
            })
    }
}
