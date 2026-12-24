#![allow(dead_code, unused_imports, unused_unsafe, unexpected_cfgs)]
mod device;
#[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
mod native_rdp;
mod rdp;
mod savestates;
#[cfg(target_arch = "wasm32")]
mod simd;
mod ui;
mod netplay {
    pub struct Netplay {
        pub connected: [bool; 4],
        pub inputs: [super::ui::input::InputData; 4],
        pub player_number: usize,
    }
}
#[cfg(target_arch = "wasm32")]
use wasm_bindgen::prelude::*;

#[cfg_attr(target_arch = "wasm32", wasm_bindgen)]
pub struct Core {
    #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
    native_rdp: Option<native_rdp::NativeRenderer>,
    d: Box<device::Device>,
}

#[cfg_attr(target_arch = "wasm32", wasm_bindgen)]
impl Core {
    #[cfg_attr(target_arch = "wasm32", wasm_bindgen(constructor))]
    pub fn new(rom: &[u8]) -> Result<Core, String> {
        if !(4096..=64 * 1024 * 1024).contains(&rom.len())
            || !rom.len().is_multiple_of(4)
            || !rom.starts_with(&[0x80, 0x37, 0x12, 0x40])
            || std::str::from_utf8(&rom[0x3b..0x3e]).is_err()
        {
            return Err("Expected a normalized N64 cartridge in z64 byte order".into());
        }
        if &rom[0x3c..0x3e] == b"ED" && rom[0x3f] >> 4 > 6 {
            return Err("Unsupported save type".into());
        }
        let mut d = device::Device::new(true);
        device::cart::rom::init(&mut d, rom);
        device::rdram::init(&mut d);
        device::mi::init(&mut d);
        device::pif::init(&mut d);
        device::memory::init(&mut d);
        device::cache::init(&mut d);
        device::rsp_interface::init(&mut d);
        device::rdp::init(&mut d);
        device::cpu::init(&mut d);
        device::vi::init(&mut d);
        d.ui.storage.save_type = ui::storage::get_save_type(rom, &d.ui.game_id);
        ui::storage::format_saves(&mut d);
        Ok(Core {
            #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
            native_rdp: None,
            d,
        })
    }
    pub fn set_input(&mut self, port: usize, word: u32) {
        if let Some(p) = self.d.ui.inputs.get_mut(port) {
            p.data = word;
        }
    }
    pub fn run_frame(&mut self) -> Result<(), String> {
        self.d.ui.budget = 8_000_000;
        self.d.ui.fault = None;
        self.d.ui.presented = false;
        self.d.ui.pcm.clear();
        device::cpu::run(&mut self.d);
        if let Some(error) = self.d.ui.fault.take() {
            return Err(error);
        }
        if !self.d.ui.presented {
            return Err("No VI event within CPU/RSP instruction budget".into());
        }
        #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
        if let Some(renderer) = self.native_rdp.as_mut() {
            let mut regs = self.d.vi.regs;
            regs[4] = self.d.vi.scanout_field_for_renderer();
            renderer.scanout(&regs)?;
        }
        Ok(())
    }
    pub fn pc(&self) -> u32 {
        self.d.cpu.pc as u32
    }
    pub fn pal(&self) -> bool {
        self.d.cart.pal
    }
    pub fn sample_rate(&self) -> u32 {
        self.d.ai.freq as u32
    }
    pub fn audio_samples(&mut self) -> Vec<i16> {
        std::mem::take(&mut self.d.ui.pcm)
    }
    pub fn width(&self) -> u32 {
        #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
        if let Some(renderer) = self.native_rdp.as_ref() {
            return renderer.width();
        }
        match self.d.vi.regs[2] & 0xfff {
            n @ 1..=1024 => n,
            _ => 320,
        }
    }
    pub fn height(&self) -> u32 {
        #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
        if let Some(renderer) = self.native_rdp.as_ref() {
            return renderer.height();
        }
        let r = &self.d.vi.regs;
        let half_lines = (r[10] & 0x3ff).saturating_sub((r[10] >> 16) & 0x3ff);
        match half_lines * (r[13] & 0xfff) / 2048 {
            235..=240 => 240,
            470..=480 => 480,
            n @ 1..=768 => n,
            _ => 240,
        }
    }
    pub fn video_frame(&self) -> Vec<u8> {
        #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
        if let Some(renderer) = self.native_rdp.as_ref() {
            return renderer.video_frame();
        }
        let regs = &self.d.vi.regs;
        let base = (regs[1] & 0xff_ffff) as usize;
        let format = regs[0] & 3;
        let mem = &self.d.rdram.mem;
        let mut pixels = vec![0; (self.width() * self.height() * 4) as usize];
        for (i, pixel) in pixels.chunks_exact_mut(4).enumerate() {
            let [r, g, b] = match format {
                2 => {
                    let addr = (base + 2 * i) ^ 2;
                    let Some(pair) = mem.get(addr..addr + 2) else {
                        break;
                    };
                    let c = u16::from_le_bytes([pair[0], pair[1]]);
                    let expand = |v: u16| {
                        let x = (v & 31) as u8;
                        (x << 3) | (x >> 2)
                    };
                    [expand(c >> 11), expand(c >> 6), expand(c >> 1)]
                }
                3 => {
                    let addr = base + 4 * i;
                    let Some(word) = mem.get(addr..addr + 4) else {
                        break;
                    };
                    [word[3], word[2], word[1]]
                }
                _ => [0; 3],
            };
            pixel.copy_from_slice(&[r, g, b, 255]);
        }
        pixels
    }
    pub fn unsupported_primitives(&self) -> u32 {
        self.d.ui.rdp.unsupported
    }
    pub fn save_dirty(&self) -> bool {
        self.d.ui.dirty
    }
    pub fn export_save(&mut self) -> Vec<u8> {
        self.d.ui.dirty = false;
        let s = &self.d.ui.storage.saves;
        let mut out = b"GS64\x01".to_vec();
        out.extend(self.d.ui.game_hash.as_bytes());
        for bank in [&s.eeprom, &s.sram, &s.flash, &s.mempak] {
            out.extend(&bank.data);
        }
        out
    }
    pub fn import_save(&mut self, data: &[u8]) -> Result<(), String> {
        let s = &mut self.d.ui.storage.saves;
        let header = format!("GS64\x01{}", self.d.ui.game_hash);
        if !data.starts_with(header.as_bytes())
            || data.len()
                != header.len()
                    + s.eeprom.data.len()
                    + s.sram.data.len()
                    + s.flash.data.len()
                    + s.mempak.data.len()
        {
            return Err("Invalid save for this cartridge".into());
        }
        let mut offset = header.len();
        for bank in [&mut s.eeprom, &mut s.sram, &mut s.flash, &mut s.mempak] {
            let end = offset + bank.data.len();
            bank.data.copy_from_slice(&data[offset..end]);
            offset = end;
        }
        self.d.ui.dirty = false;
        Ok(())
    }
}

#[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
impl Core {
    pub fn new_native(rom: &[u8]) -> Result<Self, String> {
        let mut core = Self::new(rom)?;
        core.native_rdp = Some(native_rdp::NativeRenderer::new(&mut core.d)?);
        Ok(core)
    }
}
