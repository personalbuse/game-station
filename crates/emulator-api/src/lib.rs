//! Host contract. Players use zero-based ports. Audio is interleaved f32 PCM.
//!
//! Native runners receive three arguments: a private Unix socket path, a
//! normalized ROM file and an optional battery file. Every IPC packet has a
//! one-byte command and a little-endian u32 payload length.
//!
//! Server commands: I (four packed input words), P (one-byte pause flag),
//! B (export battery), S (save state), L (load state bytes), X (save and stop).
//! Runner events: R (backend name), V (video), A (audio), T (FPS and frame
//! time as f64 plus unsupported count as u32), K (acknowledgement), B (battery
//! reply), b (periodic battery), S (state bytes), E (command error), F (fatal).
//! Media packets are forwarded unchanged to the browser: V payload is 1,
//! sequence u32, width/height u16, JPEG; A payload is 2, sequence u32, sample
//! rate u32, signed interleaved stereo PCM16. All multibyte fields are LE.
//! The byte-level framing, bounds and media encoding live in [`protocol`].
pub mod protocol;

#[derive(Debug)]
pub struct CoreError(pub String);
#[derive(Default, Clone, Copy, Debug, PartialEq, Eq)]
pub struct PlayerInput {
    pub buttons: u16,
    pub x: i8,
    pub y: i8,
    /// Right analog stick (used by PlayStation Dual Analog controllers).
    pub rx: i8,
    pub ry: i8,
}
pub struct VideoFrame<'a> {
    pub width: u32,
    pub height: u32,
    pub rgba: &'a [u8],
}
pub struct AudioBuffer {
    pub rate: u32,
    pub channels: u8,
    pub samples: Vec<f32>,
}
pub trait EmulatorCore {
    fn load_rom(&mut self, rom: &[u8]) -> Result<(), CoreError>;
    fn reset(&mut self);
    fn set_input(&mut self, player: usize, input: PlayerInput);
    fn run_frame(&mut self) -> Result<(), CoreError>;
    fn video_frame(&self) -> VideoFrame<'_>;
    fn audio_samples(&mut self) -> AudioBuffer;
    fn save_state(&mut self) -> Result<Vec<u8>, CoreError>;
    fn load_state(&mut self, data: &[u8]) -> Result<(), CoreError>;
    fn export_save(&self) -> Vec<u8>;
    fn import_save(&mut self, data: &[u8]) -> Result<(), CoreError>;
}

/// Encoding of the low 16 button bits in each of the four IPC input words.
/// N64 keeps Gopher64's historical 14-bit map and analog axes in the two high
/// bytes. RetroPad systems use the standard libretro joypad bit order. PS1
/// uses the same RetroPad buttons plus the left analog stick in the high bytes.
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq, serde::Serialize, serde::Deserialize)]
#[serde(rename_all = "kebab-case")]
pub enum InputLayout {
    #[default]
    N64,
    RetroPad,
    DualAnalog,
}
impl InputLayout {
    pub const fn id(self) -> &'static str {
        match self {
            Self::N64 => "n64",
            Self::RetroPad => "retropad",
            Self::DualAnalog => "dual-analog",
        }
    }
    pub const fn has_analog(self) -> bool {
        !matches!(self, Self::RetroPad)
    }
}

pub struct CoreDescriptor {
    pub id: &'static str,
    pub name: &'static str,
    pub system: &'static str,
    pub directory: &'static str,
    pub runner: &'static str,
    /// Shared library loaded by `libretro-runner`, relative to `bin/cores`.
    pub library: Option<&'static str>,
    pub input: InputLayout,
    /// Folder used by Libretro Thumbnails for box art.
    pub thumbnail: &'static str,
    pub bios_required: bool,
    pub max_rom_bytes: usize,
    pub aspect_ratio: (u32, u32),
    pub state_slots: u8,
    pub version: &'static str,
    pub extensions: &'static [&'static str],
    pub players: usize,
    pub controls: &'static [&'static str],
    pub graphics: &'static str,
    pub saves: &'static [&'static str],
    pub wasm: Option<&'static str>,
    pub playable: bool,
}
pub const N64: CoreDescriptor = CoreDescriptor {
    id: "gopher64",
    name: "Gopher64",
    system: "n64",
    directory: "N64",
    runner: "native-runner",
    library: None,
    input: InputLayout::N64,
    thumbnail: "Nintendo - Nintendo 64",
    bios_required: false,
    max_rom_bytes: 64 * 1024 * 1024,
    aspect_ratio: (4, 3),
    state_slots: 4,
    version: "1.2.6",
    extensions: &["z64", "v64", "n64"],
    players: 4,
    controls: &[
        "→", "←", "↓", "↑", "Start", "Z", "B", "A", "C→", "C←", "C↓", "C↑", "R", "L",
    ],
    graphics: "Vulkan paraLLEl-RDP",
    saves: &["EEPROM", "SRAM", "FlashRAM", "Controller Pak"],
    wasm: Some("gopher64-1.2.6.wasm"),
    playable: true,
};
/// N64 backend rendered by Mupen64Plus with an OpenGL (EGL) video plugin.
pub const MUPEN64PLUS: CoreDescriptor = CoreDescriptor {
    id: "mupen64plus",
    name: "Mupen64Plus",
    system: "n64",
    directory: "N64",
    runner: "mupen64plus-runner",
    library: None,
    input: InputLayout::N64,
    thumbnail: "Nintendo - Nintendo 64",
    bios_required: false,
    max_rom_bytes: 64 * 1024 * 1024,
    aspect_ratio: (4, 3),
    state_slots: 4,
    version: "2.6.0",
    extensions: &["z64", "v64", "n64"],
    players: 4,
    controls: &[
        "→", "←", "↓", "↑", "Start", "Z", "B", "A", "C→", "C←", "C↓", "C↑", "R", "L",
    ],
    graphics: "OpenGL GLideN64",
    saves: &["EEPROM", "SRAM", "FlashRAM", "Controller Pak"],
    wasm: None,
    playable: true,
};
pub const NES: CoreDescriptor = CoreDescriptor {
    id: "nestopia",
    name: "Nestopia UE",
    system: "nes",
    directory: "NES",
    runner: "libretro-runner",
    library: Some("nestopia_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "Nintendo - Nintendo Entertainment System",
    bios_required: false,
    max_rom_bytes: 16 * 1024 * 1024,
    aspect_ratio: (4, 3),
    state_slots: 4,
    version: "libretro",
    extensions: &["nes"],
    players: 2,
    controls: &["↑", "↓", "←", "→", "A", "B", "Select", "Start"],
    graphics: "Software",
    saves: &["SRAM"],
    wasm: None,
    playable: true,
};
pub const SNES: CoreDescriptor = CoreDescriptor {
    id: "bsnes",
    name: "bsnes",
    system: "snes",
    directory: "SNES",
    runner: "libretro-runner",
    library: Some("bsnes_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "Nintendo - Super Nintendo Entertainment System",
    bios_required: false,
    max_rom_bytes: 32 * 1024 * 1024,
    aspect_ratio: (4, 3),
    state_slots: 4,
    version: "libretro",
    extensions: &["sfc", "smc"],
    players: 2,
    controls: &["↑", "↓", "←", "→", "A", "B", "X", "Y", "L", "R", "Select", "Start"],
    graphics: "Software",
    saves: &["SRAM", "RTC"],
    wasm: None,
    playable: true,
};
pub const GB: CoreDescriptor = CoreDescriptor {
    id: "mgba-gb",
    name: "mGBA",
    system: "gb",
    directory: "GB",
    runner: "libretro-runner",
    library: Some("mgba_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "Nintendo - Game Boy",
    bios_required: false,
    max_rom_bytes: 8 * 1024 * 1024,
    aspect_ratio: (10, 9),
    state_slots: 4,
    version: "libretro",
    extensions: &["gb"],
    players: 1,
    controls: &["↑", "↓", "←", "→", "A", "B", "Select", "Start"],
    graphics: "Software",
    saves: &["SRAM"],
    wasm: None,
    playable: true,
};
pub const GBC: CoreDescriptor = CoreDescriptor {
    id: "mgba-gbc",
    name: "mGBA",
    system: "gbc",
    directory: "GBC",
    runner: "libretro-runner",
    library: Some("mgba_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "Nintendo - Game Boy Color",
    bios_required: false,
    max_rom_bytes: 8 * 1024 * 1024,
    aspect_ratio: (10, 9),
    state_slots: 4,
    version: "libretro",
    extensions: &["gbc"],
    players: 1,
    controls: &["↑", "↓", "←", "→", "A", "B", "Select", "Start"],
    graphics: "Software",
    saves: &["SRAM", "RTC"],
    wasm: None,
    playable: true,
};
pub const GBA: CoreDescriptor = CoreDescriptor {
    id: "mgba",
    name: "mGBA",
    system: "gba",
    directory: "GBA",
    runner: "libretro-runner",
    library: Some("mgba_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "Nintendo - Game Boy Advance",
    bios_required: false,
    max_rom_bytes: 32 * 1024 * 1024,
    aspect_ratio: (3, 2),
    state_slots: 4,
    version: "libretro",
    extensions: &["gba"],
    players: 1,
    controls: &["↑", "↓", "←", "→", "A", "B", "L", "R", "Select", "Start"],
    graphics: "Software",
    saves: &["SRAM", "Flash", "EEPROM", "RTC"],
    wasm: None,
    playable: true,
};
pub const GENESIS: CoreDescriptor = CoreDescriptor {
    id: "blastem",
    name: "BlastEm",
    system: "genesis",
    directory: "Genesis",
    runner: "libretro-runner",
    library: Some("blastem_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "Sega - Mega Drive - Genesis",
    bios_required: false,
    max_rom_bytes: 16 * 1024 * 1024,
    aspect_ratio: (4, 3),
    state_slots: 4,
    version: "libretro",
    extensions: &["md", "gen", "smd"],
    players: 2,
    controls: &["↑", "↓", "←", "→", "A", "B", "C", "X", "Y", "Z", "Start"],
    graphics: "Software",
    saves: &["SRAM"],
    wasm: None,
    playable: true,
};
pub const SMS: CoreDescriptor = CoreDescriptor {
    id: "gearsystem-sms",
    name: "Gearsystem",
    system: "sms",
    directory: "Master System",
    runner: "libretro-runner",
    library: Some("gearsystem_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "Sega - Master System - Mark III",
    bios_required: false,
    max_rom_bytes: 8 * 1024 * 1024,
    aspect_ratio: (4, 3),
    state_slots: 4,
    version: "libretro",
    extensions: &["sms"],
    players: 2,
    controls: &["↑", "↓", "←", "→", "A", "B", "Start"],
    graphics: "Software",
    saves: &["SRAM"],
    wasm: None,
    playable: true,
};
pub const GG: CoreDescriptor = CoreDescriptor {
    id: "gearsystem-gg",
    name: "Gearsystem",
    system: "gg",
    directory: "Game Gear",
    runner: "libretro-runner",
    library: Some("gearsystem_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "Sega - Game Gear",
    bios_required: false,
    max_rom_bytes: 8 * 1024 * 1024,
    aspect_ratio: (10, 9),
    state_slots: 4,
    version: "libretro",
    extensions: &["gg"],
    players: 1,
    controls: &["↑", "↓", "←", "→", "A", "B", "Start"],
    graphics: "Software",
    saves: &["SRAM"],
    wasm: None,
    playable: true,
};
pub const PCE: CoreDescriptor = CoreDescriptor {
    id: "beetle-pce",
    name: "Beetle PCE Fast",
    system: "pce",
    directory: "PC Engine",
    runner: "libretro-runner",
    library: Some("mednafen_pce_fast_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "NEC - PC Engine - TurboGrafx-16",
    bios_required: false,
    max_rom_bytes: 16 * 1024 * 1024,
    aspect_ratio: (4, 3),
    state_slots: 4,
    version: "libretro",
    extensions: &["pce"],
    players: 2,
    controls: &["↑", "↓", "←", "→", "I", "II", "Select", "Run"],
    graphics: "Software",
    saves: &["BRAM"],
    wasm: None,
    playable: true,
};
pub const NGP: CoreDescriptor = CoreDescriptor {
    id: "beetle-ngp",
    name: "Beetle NGP",
    system: "ngp",
    directory: "Neo Geo Pocket",
    runner: "libretro-runner",
    library: Some("mednafen_ngp_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "SNK - Neo Geo Pocket",
    bios_required: false,
    max_rom_bytes: 8 * 1024 * 1024,
    aspect_ratio: (20, 19),
    state_slots: 4,
    version: "libretro",
    extensions: &["ngp"],
    players: 1,
    controls: &["↑", "↓", "←", "→", "A", "B", "Option"],
    graphics: "Software",
    saves: &["Flash", "EEPROM"],
    wasm: None,
    playable: true,
};
pub const NGPC: CoreDescriptor = CoreDescriptor {
    id: "beetle-ngpc",
    name: "Beetle NGP",
    system: "ngpc",
    directory: "Neo Geo Pocket Color",
    runner: "libretro-runner",
    library: Some("mednafen_ngp_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "SNK - Neo Geo Pocket Color",
    bios_required: false,
    max_rom_bytes: 8 * 1024 * 1024,
    aspect_ratio: (20, 19),
    state_slots: 4,
    version: "libretro",
    extensions: &["ngc"],
    players: 1,
    controls: &["↑", "↓", "←", "→", "A", "B", "Option"],
    graphics: "Software",
    saves: &["Flash", "EEPROM"],
    wasm: None,
    playable: true,
};
pub const WS: CoreDescriptor = CoreDescriptor {
    id: "beetle-ws",
    name: "Beetle WonderSwan",
    system: "ws",
    directory: "WonderSwan",
    runner: "libretro-runner",
    library: Some("mednafen_wswan_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "Bandai - WonderSwan",
    bios_required: false,
    max_rom_bytes: 8 * 1024 * 1024,
    aspect_ratio: (14, 9),
    state_slots: 4,
    version: "libretro",
    extensions: &["ws"],
    players: 1,
    controls: &["↑", "↓", "←", "→", "A", "B", "Start", "Rotate"],
    graphics: "Software",
    saves: &["SRAM", "EEPROM"],
    wasm: None,
    playable: true,
};
pub const WSC: CoreDescriptor = CoreDescriptor {
    id: "beetle-wsc",
    name: "Beetle WonderSwan",
    system: "wsc",
    directory: "WonderSwan Color",
    runner: "libretro-runner",
    library: Some("mednafen_wswan_libretro.so"),
    input: InputLayout::RetroPad,
    thumbnail: "Bandai - WonderSwan Color",
    bios_required: false,
    max_rom_bytes: 16 * 1024 * 1024,
    aspect_ratio: (14, 9),
    state_slots: 4,
    version: "libretro",
    extensions: &["wsc"],
    players: 1,
    controls: &["↑", "↓", "←", "→", "A", "B", "Start", "Rotate"],
    graphics: "Software",
    saves: &["SRAM", "EEPROM"],
    wasm: None,
    playable: true,
};
pub const PS1: CoreDescriptor = CoreDescriptor {
    id: "beetle-psx",
    name: "Beetle PSX",
    system: "ps1",
    directory: "PS1",
    runner: "libretro-runner",
    library: Some("mednafen_psx_libretro.so"),
    input: InputLayout::DualAnalog,
    thumbnail: "Sony - PlayStation",
    bios_required: true,
    max_rom_bytes: 4_294_967_295,
    aspect_ratio: (4, 3),
    state_slots: 4,
    version: "libretro",
    extensions: &["chd", "cue", "m3u"],
    players: 2,
    controls: &[
        "↑", "↓", "←", "→", "✕", "○", "□", "△", "L1", "R1", "L2", "R2", "Select", "Start",
    ],
    graphics: "Software",
    saves: &["Memory Card", "RTC"],
    wasm: None,
    playable: true,
};
pub const REGISTRY: &[CoreDescriptor] = &[
    N64,
    MUPEN64PLUS,
    NES,
    SNES,
    GB,
    GBC,
    GBA,
    GENESIS,
    SMS,
    GG,
    PCE,
    NGP,
    NGPC,
    WS,
    WSC,
    PS1,
];
