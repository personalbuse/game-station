//! Versioned Game-Station machine-state format. Derived from Gopher64 v1.2.6.
//! GPLv3; helper definitions follow upstream src/savestates.rs.
#[cfg(target_arch = "wasm32")]
use crate::simd::__m128i;
use crate::{Core, device};
use serde::de::{Deserialize, Deserializer, SeqAccess, Visitor};
use serde::ser::{Serialize, SerializeSeq, Serializer};
#[cfg(target_arch = "x86_64")]
use std::arch::x86_64::*;

struct M128iArrayVisitor<const N: usize>;

impl<'de, const N: usize> Visitor<'de> for M128iArrayVisitor<N> {
    type Value = [__m128i; N];

    fn expecting(&self, formatter: &mut std::fmt::Formatter) -> std::fmt::Result {
        formatter.write_str(&format!("an array of {N} 128-bit integers"))
    }

    fn visit_seq<A>(self, mut seq: A) -> Result<Self::Value, A::Error>
    where
        A: SeqAccess<'de>,
    {
        let mut arr: [__m128i; N] = [device::zero_m128i(); N];
        for (index, item) in arr.iter_mut().enumerate() {
            match seq.next_element::<u128>()? {
                Some(value) => *item = unsafe { std::mem::transmute::<u128, __m128i>(value) },
                None => return Err(serde::de::Error::invalid_length(index, &self)),
            }
        }
        Ok(arr)
    }
}

pub fn deserialize_m128i_array<'de, D, const N: usize>(
    deserializer: D,
) -> Result<[__m128i; N], D::Error>
where
    D: serde::Deserializer<'de>,
{
    deserializer.deserialize_seq(M128iArrayVisitor)
}

pub fn serialize_m128i<S>(data: &__m128i, serializer: S) -> Result<S::Ok, S::Error>
where
    S: Serializer,
{
    let bytes: u128 = unsafe { std::mem::transmute(*data) };
    bytes.serialize(serializer)
}

pub fn deserialize_m128i<'de, D>(deserializer: D) -> Result<__m128i, D::Error>
where
    D: Deserializer<'de>,
{
    let bytes = u128::deserialize(deserializer)?;
    Ok(unsafe { std::mem::transmute::<u128, __m128i>(bytes) })
}

/// Serialize an `FxHashMap` in sorted-key order so the output is deterministic regardless
/// of insertion history. Without this, two logically-identical maps (e.g. the TLB lookup
/// tables after a savestate round-trip) can serialize to different bytes, which would make
/// the serialized device state — and any hash of it — non-canonical.
pub fn serialize_sorted_map<S, K, V>(
    map: &rustc_hash::FxHashMap<K, V>,
    serializer: S,
) -> Result<S::Ok, S::Error>
where
    S: serde::Serializer,
    K: serde::Serialize + Ord,
    V: serde::Serialize,
{
    use serde::ser::SerializeMap;
    let mut entries: Vec<(&K, &V)> = map.iter().collect();
    entries.sort_by(|a, b| a.0.cmp(b.0));
    let mut map_ser = serializer.serialize_map(Some(entries.len()))?;
    for (k, v) in entries {
        map_ser.serialize_entry(k, v)?;
    }
    map_ser.end()
}

pub fn serialize_m128i_array<S>(value: &[__m128i], serializer: S) -> Result<S::Ok, S::Error>
where
    S: serde::Serializer,
{
    let mut seq = serializer.serialize_seq(Some(value.len()))?;

    for item in value {
        let bytes: u128 = unsafe { std::mem::transmute(*item) };
        seq.serialize_element(&bytes)?;
    }

    seq.end()
}

pub fn default_instruction() -> fn(&mut device::Device, u32) {
    device::cop0::reserved
}

pub fn default_instructions<const N: usize>() -> [fn(&mut device::Device, u32); N]
where
    [fn(&mut device::Device, u32); N]: Sized,
{
    [device::cop0::reserved; N]
}

pub fn default_memory_read_fast()
-> [fn(&device::Device, u64, device::memory::AccessSize) -> u32; 0x2000] {
    [device::unmapped::read_mem_fast; 0x2000]
}

pub fn default_memory_read()
-> [fn(&mut device::Device, u64, device::memory::AccessSize) -> u32; 0x2000] {
    [device::unmapped::read_mem; 0x2000]
}

pub fn default_memory_write() -> [fn(&mut device::Device, u64, u32, u32); 0x2000] {
    [device::unmapped::write_mem; 0x2000]
}

use sha2::{Digest, Sha256};
#[cfg(target_arch = "wasm32")]
use wasm_bindgen::prelude::*;

// magic + version + renderer mode + ROM hash + device size + renderer size + checksum
const MAGIC: &[u8; 9] = b"GS64STATE";
const VERSION: u16 = 1;
const HASH_SIZE: usize = 64;
const ENVELOPE_PREFIX: usize = 9 + 2 + 1 + HASH_SIZE + 4 + 4;
const HEADER_SIZE: usize = ENVELOPE_PREFIX + 32;
const MAX_SIZE: usize = 64 * 1024 * 1024;
const MAX_DECODED_SIZE: usize = 96 * 1024 * 1024;

#[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
#[derive(serde::Serialize, serde::Deserialize)]
struct NativeState {
    rdp: Vec<u8>,
    width: u32,
    height: u32,
    rgba: Vec<u8>,
}

impl Core {
    fn state_renderer_mode(&self) -> u8 {
        #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
        if self.native_rdp.is_some() {
            return 1;
        }
        0
    }
}

#[cfg_attr(target_arch = "wasm32", wasm_bindgen)]
impl Core {
    /// Snapshot the current machine at a paused instruction/frame boundary.
    /// The ROM and native executable addresses are omitted.
    pub fn save_state(&mut self) -> Result<Vec<u8>, String> {
        let mode = self.state_renderer_mode();
        #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
        let renderer = if let Some(renderer) = self.native_rdp.as_ref() {
            crate::native_rdp::idle();
            let snapshot = NativeState {
                rdp: crate::native_rdp::snapshot()?,
                width: renderer.width(),
                height: renderer.height(),
                rgba: renderer.video_frame(),
            };
            postcard::to_stdvec(&snapshot).map_err(|e| e.to_string())?
        } else {
            Vec::new()
        };
        #[cfg(not(all(feature = "native-rdp", not(target_arch = "wasm32"))))]
        let renderer: Vec<u8> = Vec::new();
        let data = postcard::to_stdvec(&self.d).map_err(|e| e.to_string())?;
        if data.len() + renderer.len() > MAX_DECODED_SIZE || self.d.ui.game_hash.len() != HASH_SIZE
        {
            return Err(
                "Machine state exceeds size limit or has an invalid cartridge identity".into(),
            );
        }
        let data = miniz_oxide::deflate::compress_to_vec_zlib(&data, 1);
        let renderer = if renderer.is_empty() {
            renderer
        } else {
            miniz_oxide::deflate::compress_to_vec_zlib(&renderer, 1)
        };
        if data.len() + renderer.len() + HEADER_SIZE > MAX_SIZE {
            return Err("Compressed machine state exceeds size limit".into());
        }
        let mut prefix = Vec::with_capacity(ENVELOPE_PREFIX);
        prefix.extend_from_slice(MAGIC);
        prefix.extend_from_slice(&VERSION.to_le_bytes());
        prefix.push(mode);
        prefix.extend_from_slice(self.d.ui.game_hash.as_bytes());
        prefix.extend_from_slice(&(data.len() as u32).to_le_bytes());
        prefix.extend_from_slice(&(renderer.len() as u32).to_le_bytes());
        let mut hash = Sha256::new();
        hash.update(&prefix);
        hash.update(&data);
        hash.update(&renderer);
        let mut out = prefix;
        out.extend_from_slice(&hash.finalize());
        out.extend_from_slice(&data);
        out.extend_from_slice(&renderer);
        Ok(out)
    }

    /// Restore transactionally after checking format, version, ROM, renderer and data.
    /// Dispatch tables and other host addresses are reconstructed from the source.
    pub fn load_state(&mut self, bytes: &[u8]) -> Result<(), String> {
        if bytes.len() < HEADER_SIZE || bytes.len() > MAX_SIZE || !bytes.starts_with(MAGIC) {
            return Err("Invalid machine-state envelope".into());
        }
        let version = u16::from_le_bytes(bytes[9..11].try_into().unwrap());
        if version != VERSION {
            return Err("Unsupported machine-state version".into());
        }
        let mode = bytes[11];
        if mode != self.state_renderer_mode() {
            return Err("Machine state requires a different renderer".into());
        }
        if bytes[12..12 + HASH_SIZE] != *self.d.ui.game_hash.as_bytes() {
            return Err("Machine state belongs to another cartridge".into());
        }
        let lengths = 12 + HASH_SIZE;
        let len = u32::from_le_bytes(bytes[lengths..lengths + 4].try_into().unwrap()) as usize;
        let renderer_len =
            u32::from_le_bytes(bytes[lengths + 4..lengths + 8].try_into().unwrap()) as usize;
        if len > MAX_SIZE
            || renderer_len > MAX_SIZE
            || HEADER_SIZE + len + renderer_len != bytes.len()
            || (mode == 0 && renderer_len != 0)
        {
            return Err("Invalid machine-state lengths".into());
        }
        let (payload, renderer) = bytes[HEADER_SIZE..].split_at(len);
        let mut hash = Sha256::new();
        hash.update(&bytes[..ENVELOPE_PREFIX]);
        hash.update(payload);
        hash.update(renderer);
        if hash.finalize().as_slice() != &bytes[ENVELOPE_PREFIX..HEADER_SIZE] {
            return Err("Machine-state checksum mismatch".into());
        }
        let payload =
            miniz_oxide::inflate::decompress_to_vec_zlib_with_limit(payload, MAX_DECODED_SIZE)
                .map_err(|e| format!("Invalid compressed machine state: {e:?}"))?;
        let renderer = if renderer.is_empty() {
            Vec::new()
        } else {
            miniz_oxide::inflate::decompress_to_vec_zlib_with_limit(
                renderer,
                MAX_DECODED_SIZE - payload.len(),
            )
            .map_err(|e| format!("Invalid compressed renderer state: {e:?}"))?
        };
        #[cfg(not(all(feature = "native-rdp", not(target_arch = "wasm32"))))]
        let _ = renderer;
        let (mut restored, rest): (Box<device::Device>, &[u8]) =
            postcard::take_from_bytes(&payload)
                .map_err(|e| format!("Invalid machine state: {e}"))?;
        if !rest.is_empty() || !valid_machine(&self.d, &restored) {
            return Err("Invalid machine-state contents".into());
        }
        #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
        let renderer = if mode == 1 {
            let (state, rest): (NativeState, &[u8]) = postcard::take_from_bytes(&renderer)
                .map_err(|e| format!("Invalid renderer state: {e}"))?;
            if !rest.is_empty()
                || state.width == 0
                || state.height == 0
                || state.width > 2048
                || state.height > 2048
                || state.rgba.len() != (state.width * state.height * 4) as usize
            {
                return Err("Invalid cached VI frame".into());
            }
            crate::native_rdp::validate_snapshot(&state.rdp)?;
            Some(state)
        } else {
            None
        };
        #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
        let previous_renderer = if renderer.is_some() {
            crate::native_rdp::idle();
            crate::native_rdp::snapshot()?
        } else {
            Vec::new()
        };
        let current = &mut *self.d;
        // The native command processor can hold a pointer into the original RDRAM
        // allocation. Keep its address, and leave the old contents in restored.
        swap_machine(current, &mut restored);
        rebuild_tables(current);
        #[cfg(all(feature = "native-rdp", not(target_arch = "wasm32")))]
        if let Some(renderer) = renderer {
            if let Err(error) = crate::native_rdp::restore(&renderer.rdp, current) {
                swap_machine(current, &mut restored);
                rebuild_tables(current);
                crate::native_rdp::restore(&previous_renderer, current).map_err(|rollback| {
                    format!("{error}; native renderer rollback failed: {rollback}")
                })?;
                return Err(error);
            }
            self.native_rdp.as_mut().unwrap().restore_cached_frame(
                renderer.width,
                renderer.height,
                renderer.rgba,
            );
        }
        if battery_changed(current, &restored) {
            current.ui.dirty = true;
        }
        Ok(())
    }
}

fn valid_machine(current: &device::Device, restored: &device::Device) -> bool {
    let cart = &restored.cart;
    let ui = &restored.ui;
    let saves = &ui.storage.saves;
    let current_saves = &current.ui.storage.saves;
    restored.byte_swap == current.byte_swap
        && ui.game_hash == current.ui.game_hash
        && ui.game_id == current.ui.game_id
        && cart.pal == current.cart.pal
        && restored.rdram.size == current.rdram.size
        && restored.rdram.mem.len() == current.rdram.mem.len()
        && cart.is_viewer_buffer.len() == current.cart.is_viewer_buffer.len()
        && cart.sc64.buffer.len() == current.cart.sc64.buffer.len()
        && cart.sc64.writeback_sector.len() == current.cart.sc64.writeback_sector.len()
        && restored.cpu.next_event < device::events::EVENT_TYPE_COUNT
        && restored.pif.channels.iter().all(|p| p.header.is_none_or(|h| h < 63))
        && saves.eeprom.data.len() == current_saves.eeprom.data.len()
        && saves.flash.data.len() == current_saves.flash.data.len()
        && saves.mempak.data.len() == current_saves.mempak.data.len()
        // SC64 can change SRAM type at runtime; allow the defined capacities.
        && matches!(saves.sram.data.len(), 32768 | 98304 | 131072)
        && saves.sram.data.len() >= device::cart::sram::sram_size(restored)
        && matches!(saves.sdcard.data.len(), 0 | device::cart::sc64::SDCARD_SIZE)
        && ui.rdp.validate_state()
        && ui.pcm.len().is_multiple_of(2)
}

fn battery_changed(a: &device::Device, b: &device::Device) -> bool {
    let a = &a.ui.storage.saves;
    let b = &b.ui.storage.saves;
    a.eeprom.data != b.eeprom.data
        || a.sram.data != b.sram.data
        || a.flash.data != b.flash.data
        || a.mempak.data != b.mempak.data
}

fn swap_machine(a: &mut device::Device, b: &mut device::Device) {
    a.rdram.mem.swap_with_slice(&mut b.rdram.mem);
    std::mem::swap(&mut a.rdram.mem, &mut b.rdram.mem);
    std::mem::swap(&mut a.cart.rom, &mut b.cart.rom);
    for (a, b) in a.transferpaks.iter_mut().zip(&mut b.transferpaks) {
        std::mem::swap(&mut a.cart.rom, &mut b.cart.rom);
    }
    std::mem::swap(a, b);
}

fn rebuild_tables(device: &mut device::Device) {
    device::memory::init(device);
    if device.mi.regs[device::mi::MI_INIT_MODE_REG] & device::mi::MI_INIT_MODE != 0 {
        device::rdram::set_write_handler(device, device::rdram::write_mem_repeat);
    }
    device::cpu::map_instructions(device);
    device::cop0::map_instructions(device);
    device::cop1::map_instructions(device);
    device::cop1::set_host_flush_mode(device);
    device::cop2::map_instructions(device);
    device::rsp_cpu::map_instructions(device);
    for address in (0x1000..0x2000).step_by(4) {
        let opcode = u32::from_be_bytes(device.rsp.mem[address..address + 4].try_into().unwrap());
        device.rsp.cpu.instructions[(address & 0xfff) / 4] =
            device::rsp_cpu::decode_opcode(device, opcode);
    }
    for line in 0..512 {
        for word in 0..8 {
            device.memory.icache[line].instruction[word] =
                device::cpu::decode_opcode(device, device.memory.icache[line].words[word]);
        }
    }
    device::pif::connect_pif_channels(device);
}
