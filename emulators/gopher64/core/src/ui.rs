pub mod input_profile;
pub mod storage;
#[derive(Default, serde::Serialize, serde::Deserialize)]
pub struct Ui {
    pub game_hash: String,
    pub game_id: String,
    pub config: Config,
    pub storage: storage::Storage,
    pub budget: u32,
    #[serde(skip)]
    pub fault: Option<String>,
    pub presented: bool,
    pub dirty: bool,
    pub pcm: Vec<i16>,
    pub inputs: [input::InputData; 4],
    pub rdp: crate::rdp::Renderer,
}
impl Ui {
    pub fn fail(&mut self, message: &str) {
        self.fault = Some(message.to_owned());
        self.budget = 0;
    }
    pub fn new() -> Self {
        let mut u = Self::default();
        u.config.input.controller_enabled = [true; 4];
        u
    }
}
#[derive(Default, serde::Serialize, serde::Deserialize)]
pub struct Config {
    pub input: InputConfig,
}
#[derive(Default, serde::Serialize, serde::Deserialize)]
pub struct InputConfig {
    pub controller_enabled: [bool; 4],
    pub emulate_vru: bool,
}
pub mod input {
    #[derive(Default, Clone, Copy, serde::Serialize, serde::Deserialize)]
    pub struct InputData {
        pub data: u32,
        pub pak_change_pressed: bool,
    }
    pub fn get(ui: &mut super::Ui, i: usize) -> InputData {
        ui.inputs[i]
    }
    pub fn set_rumble(_: &super::Ui, _: usize, _: u8) {}
}
pub mod audio {
    use crate::device::Device;
    pub fn update_freq(_: &mut Device) {}
    pub fn play_audio(d: &mut Device, addr: usize, len: u64) {
        super::video::check_rdram_read(addr as u32, len as u32);
        for i in (addr..addr + len as usize).step_by(4) {
            let bytes = d.rdram.mem.get(i..i + 4).unwrap_or(&[0; 4]);
            d.ui.pcm.extend([
                i16::from_le_bytes([bytes[2], bytes[3]]),
                i16::from_le_bytes([bytes[0], bytes[1]]),
            ]);
        }
    }
}
pub mod video {
    // This renderer writes synchronously to RDRAM, so no host GPU fences are needed.
    pub fn check_rdram_read(address: u32, len: u32) {
        #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
        crate::native_rdp::check_rdram(address, len, false);
    }
    pub fn check_rdram_write(address: u32, len: u32) {
        #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
        crate::native_rdp::check_rdram(address, len, true);
    }

    pub const MESSAGE_LENGTH_MESSAGE_SHORT: u32 = 0;
    pub fn onscreen_message(_: &str, _: u32) {}
}
