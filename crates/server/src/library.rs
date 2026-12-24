use super::{Error, Result};
use emulator_api::{CoreDescriptor, InputLayout, REGISTRY};
use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};
use std::{
    collections::{BTreeMap, HashSet},
    fs,
    io::{self, Read, Seek, SeekFrom, Write},
    path::{Path, PathBuf},
};

pub const MAX: usize = 64 * 1024 * 1024;
pub const SAVE_MAX: usize = 64 * 1024 * 1024;
pub const DISC_MAX: usize = 2 * 1024 * 1024 * 1024;
pub const INDEX_VERSION: u32 = 2;

pub const COVER_FORMATS: [(&str, &str); 3] = [
    ("png", "image/png"),
    ("jpg", "image/jpeg"),
    ("webp", "image/webp"),
];

#[derive(Serialize, Clone, Debug)]
pub struct ImportFailure {
    pub name: String,
    pub reason: String,
}
#[derive(Serialize, Default, Debug)]
pub struct ImportReport {
    pub imported: Vec<Game>,
    pub duplicates: Vec<Game>,
    pub failed: Vec<ImportFailure>,
}

#[derive(Serialize, Clone, Debug)]
pub struct Game {
    pub id: String,
    pub system: &'static str,
    pub core: &'static str,
    pub core_name: &'static str,
    pub input_layout: InputLayout,
    pub players: usize,
    pub aspect_ratio: (u32, u32),
    pub name: String,
    pub region: &'static str,
    pub bytes: usize,
    pub cover: bool,
    #[serde(skip)]
    file: PathBuf,
}

fn descriptor(path: &Path) -> Option<&'static CoreDescriptor> {
    let ext = path.extension()?.to_str()?;
    REGISTRY
        .iter()
        .find(|core| core.playable && core.extensions.iter().any(|e| ext.eq_ignore_ascii_case(e)))
}
/// Maximum upload size derived from the registered extension, if supported.
pub fn max_upload(name: &str) -> Option<usize> {
    descriptor(Path::new(name)).map(|core| core.max_rom_bytes)
}
fn core_by_id(id: &str) -> Option<&'static CoreDescriptor> {
    REGISTRY.iter().find(|core| core.playable && core.id == id)
}
fn region_name(region: &str) -> &'static str {
    match region {
        "NTSC" => "NTSC",
        "PAL" => "PAL",
        _ => "AUTO",
    }
}

fn normalize_n64(data: &mut [u8]) -> Result<String> {
    if !(4096..=MAX).contains(&data.len()) || !data.len().is_multiple_of(4) {
        return Err(Error::Invalid);
    }
    match data[..4] {
        [0x80, 0x37, 0x12, 0x40] => (),
        [0x37, 0x80, 0x40, 0x12] => data.chunks_exact_mut(2).for_each(|p| p.reverse()),
        [0x40, 0x12, 0x37, 0x80] => data.chunks_exact_mut(4).for_each(|p| p.reverse()),
        _ => return Err(Error::Invalid),
    }
    Ok(format!("{:x}", Sha256::digest(data)))
}
fn hash(data: &[u8]) -> String {
    format!("{:x}", Sha256::digest(data))
}

fn valid_nes(data: &[u8], region: &mut &'static str) -> Result<()> {
    if data.len() < 16 || &data[..4] != b"NES\x1a" {
        return Err(Error::Invalid);
    }
    let trainer = if data[6] & 4 != 0 { 512 } else { 0 };
    let prg = data[4] as usize * 16384;
    let chr = data[5] as usize * 8192;
    if prg == 0 {
        return Err(Error::Invalid);
    }
    let expected = 16 + trainer + prg + chr;
    // NES 2.0 exponent/multiplier fields are rare; accept ROMs with a small
    // amount of trailing padding, but reject truncated dumps.
    if data.len() < expected || data.len() > expected + 1024 {
        return Err(Error::Invalid);
    }
    if data[7] & 0x0c == 0x08 {
        return Err(Error::Invalid);
    }
    if data.len() >= 16 && data[7] & 0x0c == 0x08 {
        return Err(Error::Invalid);
    }
    // NES 2.0 TV system bits (only meaningful when byte 7 has the NES 2.0 id).
    if ((data[7] >> 2) & 3) == 2 && data.len() >= 12 {
        *region = match data[9] & 3 {
            0 => "NTSC",
            1 => "PAL",
            _ => "AUTO",
        };
    }
    Ok(())
}

fn valid_gb(data: &[u8]) -> bool {
    const LOGO: [u8; 48] = [
        0xce, 0xed, 0x66, 0x66, 0xcc, 0x0d, 0x00, 0x0b, 0x03, 0x73, 0x00, 0x83, 0x00, 0x0c, 0x00,
        0x0d, 0x00, 0x08, 0x11, 0x1f, 0x88, 0x89, 0x00, 0x0e, 0xdc, 0xcc, 0x6e, 0xe6, 0xdd, 0xdd,
        0xd9, 0x99, 0xbb, 0xbb, 0x67, 0x63, 0x6e, 0x0e, 0xec, 0xcc, 0xdd, 0xdc, 0x99, 0x9f, 0xbb,
        0xb9, 0x33, 0x3e,
    ];
    data.len() >= 0x150
        && data.len() <= 8 * 1024 * 1024
        && data.get(0x104..0x134) == Some(&LOGO[..])
}
fn valid_gba(data: &[u8]) -> bool {
    const LOGO: [u8; 16] = [
        0x24, 0xff, 0xae, 0x51, 0x69, 0x9a, 0xa2, 0x21, 0x3d, 0x84, 0x82, 0x0a, 0x84, 0xe4, 0x09,
        0xad,
    ];
    if data.len() < 192 || data.len() > 32 * 1024 * 1024 || data.len() % 4 != 0 {
        return false;
    }
    if data.get(4..20) != Some(&LOGO[..]) || data[3] != 0xea {
        return false;
    }
    let mut sum = 0u8;
    for &b in &data[0xa0..=0xbc] {
        sum = sum.wrapping_add(b);
    }
    data[0xbd] == !sum
}

fn snes_header(data: &[u8]) -> Option<(usize, bool)> {
    // Return (header offset, checksum valid). LoROM and HiROM.
    for offset in [0x7fc0usize, 0xffc0usize] {
        if data.len() < offset + 0x40 {
            continue;
        }
        let check = u16::from_le_bytes([data[offset + 0x1e], data[offset + 0x1f]]);
        let complement = u16::from_le_bytes([data[offset + 0x1c], data[offset + 0x1d]]);
        if check ^ complement == 0xffff && check != 0 && check != 0xffff {
            return Some((offset, true));
        }
        let title = &data[offset..offset + 21];
        let printable = title
            .iter()
            .filter(|b| b.is_ascii_graphic() || **b == b' ')
            .count();
        if printable >= 16 {
            return Some((offset, false));
        }
    }
    None
}
fn snes_prepare(data: &mut Vec<u8>) -> Result<()> {
    if data.len() > 32 * 1024 * 1024 {
        return Err(Error::Invalid);
    }
    // Copier headers (512 bytes) are stripped before hashing and saving.
    if data.len() % 1024 == 512 {
        data.drain(..512);
    }
    if data.len() < 0x8000 || data.len() % 0x8000 != 0 {
        return Err(Error::Invalid);
    }
    if snes_header(data).is_none() {
        return Err(Error::Invalid);
    }
    Ok(())
}
fn snes_region(data: &[u8]) -> &'static str {
    let Some((offset, _)) = snes_header(data) else {
        return "AUTO";
    };
    let code = data[offset + 0x19] & 0x0f;
    if (2..=13).contains(&code) { "PAL" } else { "NTSC" }
}

fn sega_header(data: &[u8]) -> bool {
    data.windows(4).take(0x400).any(|w| w == b"SEGA")
}
fn valid_genesis(data: &[u8], ext: &str) -> bool {
    if ext.eq_ignore_ascii_case("smd") {
        return data.len() > 512
            && (data.len() - 512) % 16384 == 0
            && data.get(8) == Some(&0xaa)
            && data.get(9) == Some(&0xbb);
    }
    data.len() >= 1024
        && data.len() <= 16 * 1024 * 1024
        && data.len() % 2 == 0
        && (sega_header(data) || data.len().is_power_of_two())
}
fn valid_sms(data: &[u8]) -> bool {
    if data.len() < 0x2000 || data.len() > 8 * 1024 * 1024 {
        return false;
    }
    [0x1ff0usize, 0x3ff0, 0x7ff0]
        .iter()
        .any(|offset| data.get(*offset..*offset + 8) == Some(&b"TMR SEGA"[..]))
        || (data.len() % 0x4000 == 0 && data.len() >= 0x8000)
}
fn valid_pce(data: &[u8]) -> bool {
    data.len() >= 0x8000 && data.len() <= 16 * 1024 * 1024 && data.len() % 0x2000 == 0
}
fn valid_ngp(data: &[u8]) -> bool {
    data.len() >= 0x10000
        && data.len() <= 8 * 1024 * 1024
        && data.len().is_multiple_of(0x10000)
        && (data.windows(20).take(0x1000).any(|w| w == b"SNK CORPORATION")
            || data.len() >= 0x40000)
}
fn valid_wswan(data: &[u8]) -> bool {
    if data.len() < 0x10000 || data.len() > 16 * 1024 * 1024 || !data.len().is_multiple_of(0x10000) {
        return false;
    }
    let expected = u16::from_le_bytes([data[0xfffe], data[0xffff]]) as u32;
    let sum = data[..0xfffe]
        .iter()
        .fold(0u32, |acc, b| acc.wrapping_add(*b as u32))
        & 0xffff;
    expected == sum || data.windows(8).any(|w| w == b"BANDAI  ")
}
fn safe_child_name(name: &str) -> bool {
    !name.is_empty()
        && name.len() <= 180
        && !name.contains(['/', '\\', '\0'])
        && name != "."
        && name != ".."
        && !name.starts_with('.')
}
fn parse_cue(text: &str) -> Option<Vec<String>> {
    let mut files: Vec<String> = Vec::new();
    let mut has_track = false;
    for line in text.lines() {
        let line = line.trim();
        if line.is_empty() {
            continue;
        }
        let upper = line.to_ascii_uppercase();
        if upper.starts_with("TRACK ") {
            has_track = true;
        } else if upper.starts_with("FILE ") {
            let rest = line[5..].trim_start();
            let name = if let Some(quoted) = rest.strip_prefix('"') {
                quoted.split('"').next()?
            } else {
                rest.split_whitespace().next()?
            };
            if !safe_child_name(name) {
                return None;
            }
            if !files.iter().any(|f| f == name) {
                files.push(name.to_string());
            }
        }
    }
    (has_track && !files.is_empty()).then_some(files)
}
fn parse_m3u(text: &str) -> Option<Vec<String>> {
    let mut entries = Vec::new();
    for line in text.lines() {
        let line = line.trim();
        if line.is_empty() || line.starts_with('#') {
            continue;
        }
        let lower = line.to_ascii_lowercase();
        if !(lower.ends_with(".chd") || lower.ends_with(".cue")) || !safe_child_name(line) {
            return None;
        }
        entries.push(line.to_string());
    }
    (!entries.is_empty()).then_some(entries)
}
fn valid_ps1(data: &[u8], ext: &str) -> bool {
    if ext.eq_ignore_ascii_case("chd") {
        return data.len() >= 1024 && data.starts_with(b"MComprHD");
    }
    if data.len() > 4 * 1024 * 1024 {
        return false;
    }
    let text = String::from_utf8_lossy(data);
    if ext.eq_ignore_ascii_case("cue") {
        return parse_cue(&text).is_some();
    }
    if ext.eq_ignore_ascii_case("m3u") {
        return parse_m3u(&text).is_some();
    }
    false
}

fn has_chd_magic(path: &Path) -> Result<bool> {
    let mut file = fs::File::open(path)?;
    let mut probe = [0u8; 1024];
    match file.read_exact(&mut probe) {
        Ok(()) => Ok(probe.starts_with(b"MComprHD")),
        Err(error) if error.kind() == io::ErrorKind::UnexpectedEof => Ok(false),
        Err(error) => Err(error.into()),
    }
}

struct PackageFile {
    name: String,
    path: PathBuf,
    size: u64,
}
fn package_push(
    files: &mut Vec<PackageFile>,
    seen: &mut HashSet<String>,
    total: &mut u64,
    limit: usize,
    name: &str,
    path: PathBuf,
) -> Result<()> {
    if !safe_child_name(name) {
        return Err(Error::Invalid);
    }
    let key = name.to_ascii_lowercase();
    if seen.contains(&key) {
        return Ok(());
    }
    let meta = fs::symlink_metadata(&path)?;
    if !meta.is_file() || meta.file_type().is_symlink() {
        return Err(Error::Invalid);
    }
    *total = total.checked_add(meta.len()).ok_or(Error::Invalid)?;
    if *total > limit as u64 {
        return Err(Error::Invalid);
    }
    seen.insert(key);
    files.push(PackageFile {
        name: name.to_string(),
        path,
        size: meta.len(),
    });
    Ok(())
}
fn cue_companions(
    cue_path: &Path,
    cue_name: &str,
    files: &mut Vec<PackageFile>,
    seen: &mut HashSet<String>,
    total: &mut u64,
    limit: usize,
) -> Result<()> {
    let data = read(cue_path, 4 * 1024 * 1024)?;
    let text = String::from_utf8_lossy(&data);
    let tracks = parse_cue(&text).ok_or(Error::Invalid)?;
    package_push(files, seen, total, limit, cue_name, cue_path.to_path_buf())?;
    let dir = cue_path.parent().ok_or(Error::Invalid)?;
    for track in tracks {
        let path = dir.join(&track);
        if !path.is_file() {
            return Err(Error::Invalid);
        }
        package_push(files, seen, total, limit, &track, path)?;
    }
    Ok(())
}
/// Resolve a CUE/M3U/CHD and every file it needs. All paths stay in the same
/// directory and are flattened into one private library package.
fn disc_package(
    main_path: &Path,
    main_name: &str,
    limit: usize,
) -> Result<Vec<PackageFile>> {
    if !safe_child_name(main_name) {
        return Err(Error::Invalid);
    }
    let ext = Path::new(main_name)
        .extension()
        .and_then(|e| e.to_str())
        .unwrap_or("")
        .to_ascii_lowercase();
    let dir = main_path.parent().ok_or(Error::Invalid)?;
    let mut files = Vec::new();
    let mut seen = HashSet::new();
    let mut total = 0u64;
    match ext.as_str() {
        "chd" => {
            if !has_chd_magic(main_path)? {
                return Err(Error::Invalid);
            }
            package_push(
                &mut files,
                &mut seen,
                &mut total,
                limit,
                main_name,
                main_path.to_path_buf(),
            )?;
        }
        "cue" => {
            cue_companions(
                main_path,
                main_name,
                &mut files,
                &mut seen,
                &mut total,
                limit,
            )?;
        }
        "m3u" => {
            let data = read(main_path, 4 * 1024 * 1024)?;
            let text = String::from_utf8_lossy(&data);
            let entries = parse_m3u(&text).ok_or(Error::Invalid)?;
            package_push(
                &mut files,
                &mut seen,
                &mut total,
                limit,
                main_name,
                main_path.to_path_buf(),
            )?;
            for entry in entries {
                let target = dir.join(&entry);
                if !target.is_file() {
                    return Err(Error::Invalid);
                }
                if entry.to_ascii_lowercase().ends_with(".cue") {
                    cue_companions(
                        &target,
                        &entry,
                        &mut files,
                        &mut seen,
                        &mut total,
                        limit,
                    )?;
                } else {
                    if !has_chd_magic(&target)? {
                        return Err(Error::Invalid);
                    }
                    package_push(&mut files, &mut seen, &mut total, limit, &entry, target)?;
                }
            }
        }
        _ => return Err(Error::Invalid),
    }
    Ok(files)
}
fn hash_file(path: &Path) -> Result<String> {
    let mut file = fs::File::open(path)?;
    let mut digest = Sha256::new();
    let mut buf = vec![0u8; 1024 * 1024];
    loop {
        let n = file.read(&mut buf)?;
        if n == 0 {
            break;
        }
        digest.update(&buf[..n]);
    }
    Ok(format!("{:x}", digest.finalize()))
}
fn hash_sample(path: &Path, size: u64) -> Result<[u8; 32]> {
    let mut file = fs::File::open(path)?;
    let mut digest = Sha256::new();
    let mut chunk = vec![0u8; 64 * 1024];
    let head = size.min(chunk.len() as u64) as usize;
    file.read_exact(&mut chunk[..head])?;
    digest.update(&chunk[..head]);
    if size > chunk.len() as u64 {
        file.seek(SeekFrom::Start(size - chunk.len() as u64))?;
        let tail = chunk.len();
        file.read_exact(&mut chunk[..tail])?;
        digest.update(&chunk[..tail]);
    }
    Ok(digest.finalize().into())
}
/// Stable identity of a disc image or multi-disc package. It combines the
/// descriptor content with sampled/full hashes of every referenced image.
fn ps1_identity(path: &Path, ext: &str, limit: usize) -> Result<String> {
    if ext.eq_ignore_ascii_case("chd") {
        return hash_file(path);
    }
    let main_name = path.file_name().and_then(|n| n.to_str()).ok_or(Error::Invalid)?;
    let files = disc_package(path, main_name, limit)?;
    let mut digest = Sha256::new();
    digest.update(ext.to_ascii_lowercase().as_bytes());
    for entry in &files {
        digest.update((entry.name.len() as u64).to_le_bytes());
        digest.update(entry.name.as_bytes());
        digest.update(entry.size.to_le_bytes());
        let lower = entry.name.to_ascii_lowercase();
        if lower.ends_with(".bin")
            || lower.ends_with(".img")
            || lower.ends_with(".iso")
            || lower.ends_with(".wav")
            || lower.ends_with(".mp3")
            || lower.ends_with(".flac")
            || lower.ends_with(".ogg")
            || lower.ends_with(".chd")
        {
            digest.update(hash_sample(&entry.path, entry.size)?);
        } else if entry.size <= 4 * 1024 * 1024 {
            digest.update(read(&entry.path, 4 * 1024 * 1024)?);
        } else {
            digest.update(hash_sample(&entry.path, entry.size)?);
        }
    }
    Ok(format!("{:x}", digest.finalize()))
}

/// Validate and normalize ROM data, returning content identity and region.
fn identify(core: &CoreDescriptor, data: &mut Vec<u8>) -> Result<(String, &'static str)> {
    let mut region = "AUTO";
    match core.system {
        "n64" => {
            let id = normalize_n64(data)?;
            let region = if b"DFIPSUXY".contains(&data[0x3e]) { "PAL" } else { "NTSC" };
            return Ok((id, region));
        }
        "nes" => valid_nes(data, &mut region)?,
        "snes" => {
            snes_prepare(data)?;
            region = snes_region(data);
        }
        "gb" | "gbc" => {
            if !valid_gb(data) {
                return Err(Error::Invalid);
            }
            if core.system == "gbc" && !matches!(data[0x143], 0x80 | 0xc0) {
                return Err(Error::Invalid);
            }
        }
        "gba" => {
            if !valid_gba(data) {
                return Err(Error::Invalid);
            }
        }
        // Genesis extensions and SMD need the original extension; they are
        // validated by identify_path_data before reaching this point.
        "genesis" => {}
        "sms" => {
            if !valid_sms(data) {
                return Err(Error::Invalid);
            }
        }
        "gg" => {
            if data.len() < 0x2000 || data.len() > 8 * 1024 * 1024 || data.len() % 0x4000 != 0 {
                return Err(Error::Invalid);
            }
        }
        "pce" => {
            if !valid_pce(data) {
                return Err(Error::Invalid);
            }
        }
        "ngp" | "ngpc" => {
            if !valid_ngp(data) {
                return Err(Error::Invalid);
            }
        }
        "ws" | "wsc" => {
            if !valid_wswan(data) {
                return Err(Error::Invalid);
            }
        }
        "ps1" => {}
        _ => return Err(Error::Invalid),
    }
    let _ = region;
    Ok((hash(data), region_name(region)))
}

/// `identify` needs the actual extension for ambiguous formats such as PS1.
fn identify_path_data(core: &CoreDescriptor, path: &Path, data: &mut Vec<u8>) -> Result<(String, &'static str)> {
    let ext = path.extension().and_then(|x| x.to_str()).unwrap_or("");
    if core.system == "genesis" && !valid_genesis(data, ext) {
        return Err(Error::Invalid);
    }
    if core.system == "ps1" && !valid_ps1(data, ext) {
        return Err(Error::Invalid);
    }
    identify(core, data)
}

fn read(path: &Path, max: usize) -> Result<Vec<u8>> {
    use std::os::unix::fs::OpenOptionsExt;
    let file = fs::OpenOptions::new()
        .read(true)
        .custom_flags(libc::O_NOFOLLOW | libc::O_NONBLOCK)
        .open(path)?;
    let meta = file.metadata()?;
    if !meta.is_file() || meta.len() > max as u64 {
        return Err(Error::Invalid);
    }
    let mut data = Vec::with_capacity(meta.len() as usize);
    file.take(max as u64 + 1).read_to_end(&mut data)?;
    if data.len() > max {
        return Err(Error::Invalid);
    }
    Ok(data)
}

/// Inspect a file without loading large disc images completely into memory.
fn identify_path(path: &Path, core: &CoreDescriptor) -> Result<(String, &'static str)> {
    if core.system == "ps1" {
        use std::os::unix::fs::OpenOptionsExt;
        let meta = fs::symlink_metadata(path)?;
        if !meta.is_file() || meta.file_type().is_symlink() || meta.len() > core.max_rom_bytes as u64 {
            return Err(Error::Invalid);
        }
        let ext = path.extension().and_then(|x| x.to_str()).unwrap_or("");
        let probe_file = fs::OpenOptions::new()
            .read(true)
            .custom_flags(libc::O_NOFOLLOW | libc::O_NONBLOCK)
            .open(path)?;
        let mut probe = Vec::new();
        probe_file
            .take(if ext.eq_ignore_ascii_case("chd") {
                1024
            } else {
                4 * 1024 * 1024
            })
            .read_to_end(&mut probe)?;
        if !valid_ps1(&probe, ext) {
            return Err(Error::Invalid);
        }
        let id = ps1_identity(path, ext, core.max_rom_bytes)?;
        return Ok((id, "AUTO"));
    }
    let mut data = read(path, core.max_rom_bytes.min(128 * 1024 * 1024))?;
    identify_path_data(core, path, &mut data)
}

/// Collect PS1 entries from the system root and from one level of package
/// directories. Entries referenced by an M3U playlist are hidden in favour of
/// the playlist itself.
fn ps1_paths(
    dir: &Path,
    core: &CoreDescriptor,
    depth: u8,
    out: &mut Vec<PathBuf>,
) -> io::Result<()> {
    let mut files = Vec::new();
    let mut directories = Vec::new();
    for entry in fs::read_dir(dir)? {
        let entry = entry?;
        let path = entry.path();
        let Ok(meta) = fs::symlink_metadata(&path) else {
            continue;
        };
        if meta.file_type().is_symlink() {
            continue;
        }
        if meta.is_dir() {
            if depth == 0 && !entry.file_name().to_string_lossy().starts_with('.') {
                directories.push(path);
            }
        } else if meta.is_file() {
            files.push(path);
        }
    }
    let mut referenced = HashSet::new();
    for file in &files {
        if file
            .extension()
            .and_then(|e| e.to_str())
            .is_some_and(|e| e.eq_ignore_ascii_case("m3u"))
        {
            if let Ok(data) = read(file, 4 * 1024 * 1024) {
                if let Some(entries) = parse_m3u(&String::from_utf8_lossy(&data)) {
                    for entry in entries {
                        referenced.insert(entry.to_ascii_lowercase());
                    }
                }
            }
        }
    }
    for file in files {
        let Some(desc) = descriptor(&file) else {
            continue;
        };
        if desc.id != core.id && desc.system != core.system {
            continue;
        }
        let lower = file
            .file_name()
            .map(|n| n.to_string_lossy().to_ascii_lowercase())
            .unwrap_or_default();
        if referenced.contains(&lower) {
            continue;
        }
        out.push(file);
    }
    if depth == 0 {
        for sub in directories {
            ps1_paths(&sub, core, 1, out)?;
        }
    }
    Ok(())
}

fn write(path: &Path, data: &[u8], replace: bool) -> Result<()> {
    let parent = path.parent().unwrap();
    let mut tmp = tempfile::NamedTempFile::new_in(parent)?;
    tmp.write_all(data)?;
    tmp.as_file().sync_all()?;
    if replace {
        tmp.persist(path)
    } else {
        tmp.persist_noclobber(path)
    }
    .map_err(|e| e.error)?;
    fs::File::open(parent)?.sync_all()?;
    Ok(())
}

pub fn cover_extension(data: &[u8]) -> Option<&'static str> {
    if data.starts_with(&[0x89, b'P', b'N', b'G', 0x0d, 0x0a, 0x1a, 0x0a]) {
        Some("png")
    } else if data.starts_with(&[0xff, 0xd8, 0xff]) {
        Some("jpg")
    } else if data.len() >= 12 && &data[..4] == b"RIFF" && &data[8..12] == b"WEBP" {
        Some("webp")
    } else {
        None
    }
}
pub fn cover_mime(ext: &str) -> Option<&'static str> {
    COVER_FORMATS
        .iter()
        .find(|(e, _)| *e == ext)
        .map(|(_, m)| *m)
}

#[derive(Clone, Debug, PartialEq, Eq, Serialize, Deserialize)]
struct FileIdentity {
    size: u64,
    device: u64,
    inode: u64,
    modified: i64,
    modified_ns: i64,
    changed: i64,
    changed_ns: i64,
}
impl FileIdentity {
    fn of(meta: &fs::Metadata) -> Self {
        use std::os::unix::fs::MetadataExt;
        Self {
            size: meta.len(),
            device: meta.dev(),
            inode: meta.ino(),
            modified: meta.mtime(),
            modified_ns: meta.mtime_nsec(),
            changed: meta.ctime(),
            changed_ns: meta.ctime_nsec(),
        }
    }
}
#[derive(Clone, Debug, PartialEq, Eq, Serialize, Deserialize)]
struct IndexEntry {
    identity: FileIdentity,
    id: String,
    #[serde(default)]
    region: String,
    #[serde(default)]
    version: u32,
}
#[derive(Clone, Debug, Default, Serialize, Deserialize)]
pub struct Settings {
    #[serde(default)]
    pub backends: BTreeMap<String, String>,
    #[serde(default = "default_true")]
    pub auto_covers: bool,
}
fn default_true() -> bool {
    true
}
/// Logical session save slot mapped to a backend-qualified filename slot.
/// Gopher64 keeps the historical names; other backends never share its files.
pub fn session_slot(core_id: &str, logical: &str) -> Result<String> {
    if !matches!(logical, "battery" | "state" | "state1" | "state2" | "state3" | "state4") {
        return Err(Error::Invalid);
    }
    Ok(if core_id == "gopher64" {
        logical.to_string()
    } else {
        format!("{logical}.{core_id}")
    })
}
pub struct Library {
    roms: PathBuf,
    covers: PathBuf,
    saves: PathBuf,
    games: BTreeMap<String, Game>,
    index_file: PathBuf,
    index: BTreeMap<PathBuf, IndexEntry>,
    settings_file: PathBuf,
    settings: Settings,
}
impl Library {
    pub fn new(root: &Path) -> io::Result<Self> {
        fs::create_dir_all(root.join("config"))?;
        let settings_file = root.join("config/settings.json");
        let mut settings = read(&settings_file, 256 * 1024)
            .ok()
            .and_then(|bytes| serde_json::from_slice::<Settings>(&bytes).ok())
            .unwrap_or_default();
        settings.backends.retain(|system, core| valid_backend(system, core));
        let mut lib = Self {
            roms: root.join("ROMS"),
            covers: root.join("assets/covers"),
            saves: root.join("saves"),
            games: BTreeMap::new(),
            index_file: root.join("config/library-index.json"),
            index: BTreeMap::new(),
            settings_file,
            settings,
        };
        for dir in [&lib.roms, &lib.covers, &lib.saves] {
            fs::create_dir_all(dir)?;
            if !dir.canonicalize()?.starts_with(root.canonicalize()?) {
                return Err(io::Error::other("External data directory"));
            }
        }
        let mut directories = Vec::new();
        for core in REGISTRY.iter().filter(|core| core.playable) {
            if directories.contains(&core.directory) {
                continue;
            }
            directories.push(core.directory);
            let dir = lib.roms.join(core.directory);
            fs::create_dir_all(&dir)?;
            if !dir.canonicalize()?.starts_with(root.canonicalize()?) {
                return Err(io::Error::other("External ROM directory"));
            }
        }
        if lib
            .index_file
            .parent()
            .unwrap()
            .canonicalize()?
            .starts_with(root.canonicalize()?)
        {
            lib.index = read(&lib.index_file, 16 * 1024 * 1024)
                .ok()
                .and_then(|v| serde_json::from_slice(&v).ok())
                .unwrap_or_default();
        } else {
            return Err(io::Error::other("External index directory"));
        }
        Ok(lib)
    }
    fn cover_path(&self, id: &str) -> Option<(PathBuf, &'static str)> {
        if id.len() != 64 || !id.bytes().all(|b| b.is_ascii_hexdigit()) {
            return None;
        }
        for (ext, mime) in COVER_FORMATS {
            let path = self.covers.join(format!("{id}.{ext}"));
            if path.is_file() {
                return Some((path, mime));
            }
        }
        None
    }
    fn record_index(&mut self, path: &Path, id: &str, region: &str) -> Result<()> {
        let meta = fs::symlink_metadata(path)?;
        let entry = IndexEntry {
            identity: FileIdentity::of(&meta),
            id: id.to_string(),
            region: region.to_string(),
            version: INDEX_VERSION,
        };
        if self.index.get(path) != Some(&entry) {
            self.index.insert(path.to_path_buf(), entry);
            let bytes = serde_json::to_vec(&self.index).map_err(|_| Error::Invalid)?;
            write(&self.index_file, &bytes, true)?;
        }
        Ok(())
    }
    fn describe(
        &self,
        core: &CoreDescriptor,
        file: PathBuf,
        id: String,
        bytes: usize,
        region: &'static str,
    ) -> Game {
        Game {
            name: file.file_stem().unwrap().to_string_lossy().into_owned(),
            file,
            id: id.clone(),
            cover: self.cover_path(&id).is_some(),
            bytes,
            region,
            system: core.system,
            core: core.id,
            core_name: core.name,
            input_layout: core.input,
            players: core.players,
            aspect_ratio: core.aspect_ratio,
        }
    }
    pub fn scan(&mut self) -> Result<Vec<Game>> {
        let mut games = BTreeMap::new();
        let mut index = BTreeMap::new();
        let mut scanned = Vec::new();
        for core in REGISTRY.iter().filter(|c| c.playable) {
            if scanned.contains(&core.directory) {
                continue;
            }
            scanned.push(core.directory);
            let dir = self.roms.join(core.directory);
            let mut paths = if core.system == "ps1" {
                let mut paths = Vec::new();
                ps1_paths(&dir, core, 0, &mut paths)?;
                paths
            } else {
                fs::read_dir(&dir)?
                    .map(|e| e.map(|d| d.path()))
                    .collect::<io::Result<Vec<_>>>()?
            };
            paths.sort();
            for path in paths.into_iter().filter(|p| {
                descriptor(p).is_some_and(|c| c.id == core.id || c.directory == core.directory)
            }) {
                let Ok(meta) = fs::symlink_metadata(&path) else {
                    continue;
                };
                let identity = FileIdentity::of(&meta);
                if !meta.is_file() || identity.size > core.max_rom_bytes as u64 {
                    continue;
                }
                let file_core = descriptor(&path).unwrap_or(core);
                // Standalone CHD identity is the full file hash, so its
                // metadata can be cached safely. CUE/M3U packages depend on
                // companion images and are re-identified on each scan.
                let cacheable = core.system != "ps1"
                    || path
                        .extension()
                        .and_then(|e| e.to_str())
                        .is_some_and(|e| e.eq_ignore_ascii_case("chd"));
                let cached = self
                    .index
                    .get(&path)
                    .filter(|entry| {
                        cacheable
                            && entry.identity == identity
                            && entry.version == INDEX_VERSION
                            && entry.id.len() == 64
                            && entry.id.bytes().all(|c| c.is_ascii_hexdigit())
                            && !entry.region.is_empty()
                    })
                    .cloned();
                let entry = match cached {
                    Some(entry) => entry,
                    None => {
                        let Ok((id, region)) = identify_path(&path, file_core) else {
                            continue;
                        };
                        let Ok(after) = fs::symlink_metadata(&path) else {
                            continue;
                        };
                        if FileIdentity::of(&after) != identity {
                            continue;
                        }
                        IndexEntry {
                            identity: identity.clone(),
                            id,
                            region: region.to_string(),
                            version: INDEX_VERSION,
                        }
                    }
                };
                games.entry(entry.id.clone()).or_insert_with(|| {
                    self.describe(
                        file_core,
                        path.clone(),
                        entry.id.clone(),
                        identity.size as usize,
                        region_name(&entry.region),
                    )
                });
                index.insert(path, entry);
            }
        }
        if self.index != index {
            if let Ok(bytes) = serde_json::to_vec(&index) {
                if let Err(error) = write(&self.index_file, &bytes, true) {
                    eprintln!("Library index: {error:?}");
                }
            }
            self.index = index;
        }
        self.games = games;
        Ok(self.games.values().cloned().collect())
    }
    pub fn import(&mut self, name: String, mut data: Vec<u8>) -> Result<(Game, bool)> {
        let path = Path::new(&name);
        let core = descriptor(path).ok_or(Error::Invalid)?;
        if name.contains(['/', '\\', '\0']) || name.len() > 180 || name.trim().is_empty() {
            return Err(Error::Invalid);
        }
        // Disc packages need companion files and therefore go through import_file.
        if core.system == "ps1" {
            return Err(Error::Invalid);
        }
        let ext = path.extension().and_then(|e| e.to_str()).unwrap_or("");
        if core.system == "genesis" && !valid_genesis(&data, ext) {
            return Err(Error::Invalid);
        }
        let (id, region) = identify_path_data(core, path, &mut data)?;
        self.scan()?;
        if let Some(g) = self.games.get(&id) {
            return Ok((g.clone(), true));
        }
        let directory = self.roms.join(core.directory);
        let mut file = directory.join(path.with_extension(core.extensions[0]));
        if file.try_exists()? {
            file = directory.join(format!(
                "{}-{}.{}",
                path.file_stem().unwrap().to_string_lossy(),
                &id[..12],
                core.extensions[0]
            ))
        }
        write(&file, &data, false)?;
        self.record_index(&file, &id, region)?;
        let game = self.describe(core, file, id.clone(), data.len(), region);
        self.games.insert(id, game.clone());
        Ok((game, false))
    }
    /// Store a validated disc (CHD) or a CUE/M3U package in its own directory.
    fn import_disc(&mut self, main_name: &str, main_path: &Path) -> Result<(Game, bool)> {
        let core = core_by_id("beetle-psx").ok_or(Error::Invalid)?;
        let (id, region) = identify_path(main_path, core)?;
        self.scan()?;
        if let Some(g) = self.games.get(&id) {
            return Ok((g.clone(), true));
        }
        let files = disc_package(main_path, main_name, core.max_rom_bytes)?;
        let total: usize = files
            .iter()
            .map(|f| f.size)
            .try_fold(0usize, |acc, size| acc.checked_add(size as usize))
            .filter(|total| *total <= core.max_rom_bytes)
            .ok_or(Error::Invalid)?;
        let directory = self.roms.join(core.directory);
        let stem = Path::new(main_name)
            .file_stem()
            .map(|s| s.to_string_lossy().into_owned())
            .filter(|s| !s.is_empty())
            .unwrap_or_else(|| "Juego".into());
        let base: String = stem
            .chars()
            .map(|c| if c.is_control() || c == '/' || c == '\\' { '_' } else { c })
            .collect();
        let mut package = directory.join(&base);
        if package.try_exists()? {
            package = directory.join(format!("{base}-{}", &id[..12]));
        }
        if package.try_exists()? {
            return Err(Error::Invalid);
        }
        let staging = tempfile::Builder::new()
            .prefix(".package-")
            .tempdir_in(&directory)?;
        for file in &files {
            let source = fs::File::open(&file.path)?;
            let mut target = fs::OpenOptions::new()
                .write(true)
                .create_new(true)
                .open(staging.path().join(&file.name))?;
            io::copy(&mut source.take(file.size), &mut target)?;
            target.sync_all()?;
        }
        fs::File::open(staging.path())?.sync_all()?;
        let staged = staging.keep();
        if let Err(error) = fs::rename(&staged, &package) {
            let _ = fs::remove_dir_all(&staged);
            return Err(error.into());
        }
        fs::File::open(&directory)?.sync_all()?;
        let main = package.join(main_name);
        self.record_index(&main, &id, region)?;
        let game = self.describe(core, main, id.clone(), total, region);
        self.games.insert(id, game.clone());
        Ok((game, false))
    }
    /// Save an already validated streaming upload to its system directory.
    pub fn import_file(&mut self, name: String, temp: &Path, size: usize) -> Result<(Game, bool)> {
        let path = Path::new(&name);
        let core = descriptor(path).ok_or(Error::Invalid)?;
        if name.contains(['/', '\\', '\0'])
            || name.len() > 180
            || name.trim().is_empty()
            || !safe_child_name(&name)
        {
            return Err(Error::Invalid);
        }
        if size > core.max_rom_bytes {
            return Err(Error::Invalid);
        }
        if core.system == "ps1" {
            return self.import_disc(&name, temp);
        }
        let (id, region) = identify_path(temp, core)?;
        self.scan()?;
        if let Some(g) = self.games.get(&id) {
            return Ok((g.clone(), true));
        }
        let directory = self.roms.join(core.directory);
        let mut file = directory.join(path.with_extension(core.extensions[0]));
        if file.try_exists()? {
            file = directory.join(format!(
                "{}-{}.{}",
                path.file_stem().unwrap().to_string_lossy(),
                &id[..12],
                core.extensions[0]
            ))
        }
        let mut src = fs::File::open(temp)?;
        let mut tmp = tempfile::NamedTempFile::new_in(&directory)?;
        io::copy(&mut src, &mut tmp)?;
        tmp.as_file().sync_all()?;
        tmp.persist_noclobber(&file).map_err(|e| e.error)?;
        fs::File::open(&directory)?.sync_all()?;
        self.record_index(&file, &id, region)?;
        let game = self.describe(core, file, id.clone(), size, region);
        self.games.insert(id, game.clone());
        Ok((game, false))
    }
    /// Import every valid ROM/package extracted from an archive staging area.
    pub fn import_archive(&mut self, staging: &Path, files: &[PathBuf]) -> ImportReport {
        let mut report = ImportReport::default();
        let core = match core_by_id("beetle-psx") {
            Some(core) => core,
            None => return report,
        };
        let present: HashSet<PathBuf> = files.iter().cloned().collect();
        let mut consumed: HashSet<PathBuf> = HashSet::new();
        let mut record = |report: &mut ImportReport, name: &str, result: Result<(Game, bool)>| match result {
            Ok((game, duplicate)) => {
                if duplicate {
                    if !report.duplicates.iter().any(|g| g.id == game.id) {
                        report.duplicates.push(game);
                    }
                } else if !report.imported.iter().any(|g| g.id == game.id) {
                    report.imported.push(game);
                }
            }
            Err(_) => report.failed.push(ImportFailure {
                name: name.to_string(),
                reason: "Archivo no válido o incompleto".into(),
            }),
        };
        let mut ordered = files.to_vec();
        ordered.sort();
        // First resolve multi-disc M3U playlists, then loose CUE sheets.
        for rel in ordered.iter().filter(|rel| {
            rel.extension()
                .and_then(|e| e.to_str())
                .is_some_and(|e| e.eq_ignore_ascii_case("m3u"))
        }) {
            let abs = staging.join(rel);
            let Some(name) = rel.file_name().and_then(|n| n.to_str()) else {
                continue;
            };
            let text = fs::read(&abs)
                .ok()
                .map(|data| String::from_utf8_lossy(&data).into_owned());
            let Some(entries) = text.as_deref().and_then(parse_m3u) else {
                record(&mut report, &rel.to_string_lossy(), Err(Error::Invalid));
                consumed.insert(rel.clone());
                continue;
            };
            let parent = rel.parent().unwrap_or_else(|| Path::new(""));
            let all_present = entries.iter().all(|entry| present.contains(&parent.join(entry)));
            if !all_present {
                record(&mut report, &rel.to_string_lossy(), Err(Error::Invalid));
                consumed.insert(rel.clone());
                continue;
            }
            match disc_package(&abs, name, core.max_rom_bytes) {
                Ok(package) => {
                    let mut members: Vec<PathBuf> = package
                        .iter()
                        .filter_map(|f| f.path.strip_prefix(staging).ok().map(Path::to_path_buf))
                        .collect();
                    let result = self.import_disc(name, &abs);
                    if result.is_ok() {
                        consumed.extend(members);
                    }
                    consumed.insert(rel.clone());
                    record(&mut report, &rel.to_string_lossy(), result);
                }
                Err(_) => {
                    consumed.insert(rel.clone());
                    record(&mut report, &rel.to_string_lossy(), Err(Error::Invalid));
                }
            }
        }
        let cues: Vec<PathBuf> = ordered
            .iter()
            .filter(|rel| {
                rel.extension()
                    .and_then(|e| e.to_str())
                    .is_some_and(|e| e.eq_ignore_ascii_case("cue"))
            })
            .cloned()
            .collect();
        for rel in &cues {
            if consumed.contains(rel) {
                continue;
            }
            let abs = staging.join(rel);
            let Some(name) = rel.file_name().and_then(|n| n.to_str()) else {
                continue;
            };
            match disc_package(&abs, name, core.max_rom_bytes) {
                Ok(package) => {
                    let mut members: Vec<PathBuf> = package
                        .iter()
                        .filter_map(|f| f.path.strip_prefix(staging).ok().map(Path::to_path_buf))
                        .collect();
                    let result = self.import_disc(name, &abs);
                    if result.is_ok() {
                        consumed.extend(members);
                    }
                    consumed.insert(rel.clone());
                    record(&mut report, &rel.to_string_lossy(), result);
                }
                Err(_) => {
                    consumed.insert(rel.clone());
                    record(&mut report, &rel.to_string_lossy(), Err(Error::Invalid));
                }
            }
        }
        for rel in &ordered {
            if consumed.contains(rel) {
                continue;
            }
            let Some(name) = rel.file_name().and_then(|n| n.to_str()) else {
                continue;
            };
            let Some(desc) = descriptor(Path::new(name)) else {
                continue;
            };
            if desc.system == "ps1" {
                let abs = staging.join(rel);
                let size = fs::metadata(&abs).map(|m| m.len() as usize).unwrap_or(usize::MAX);
                let result = self.import_file(name.to_string(), &abs, size);
                if result.is_ok() {
                    consumed.insert(rel.clone());
                }
                record(&mut report, &rel.to_string_lossy(), result);
            } else {
                let abs = staging.join(rel);
                let size = fs::metadata(&abs).map(|m| m.len() as usize).unwrap_or(usize::MAX);
                let result = self.import_file(name.to_string(), &abs, size);
                if result.is_ok() {
                    consumed.insert(rel.clone());
                }
                record(&mut report, &rel.to_string_lossy(), result);
            }
        }
        report
    }
    pub(super) fn game(&self, id: &str) -> Result<&Game> {
        self.games.get(id).ok_or(Error::Missing)
    }
    /// Path to a validated library file. Used by the runner for large discs.
    pub(super) fn game_file(&self, id: &str) -> Result<(PathBuf, &'static CoreDescriptor)> {
        let game = self.game(id)?;
        let core = core_by_id(game.core).ok_or(Error::Invalid)?;
        Ok((game.file.clone(), core))
    }
    pub fn rom(&self, id: &str) -> Result<Vec<u8>> {
        let (path, core) = self.game_file(id)?;
        // Disc images are streamed from their validated library path and are
        // never loaded through the small-ROM HTTP endpoint.
        if core.system == "ps1" {
            return Err(Error::Invalid);
        }
        let mut data = read(&path, core.max_rom_bytes)?;
        if identify_path_data(core, &path, &mut data)?.0 != id {
            return Err(Error::Missing);
        }
        Ok(data)
    }
    pub fn cover(&self, id: &str) -> Result<(Vec<u8>, &'static str)> {
        self.game(id)?;
        let (path, mime) = self.cover_path(id).ok_or(Error::Missing)?;
        Ok((read(&path, 8 * 1024 * 1024)?, mime))
    }
    pub fn cover_disk_path(&self, id: &str) -> Option<PathBuf> {
        self.cover_path(id).map(|(p, _)| p)
    }
    pub fn set_cover(&mut self, id: &str, data: &[u8]) -> Result<String> {
        self.game(id)?;
        if data.is_empty() || data.len() > 8 * 1024 * 1024 {
            return Err(Error::Invalid);
        }
        let ext = cover_extension(data).ok_or(Error::Invalid)?;
        for (old, _) in COVER_FORMATS {
            if old != ext {
                let _ = fs::remove_file(self.covers.join(format!("{id}.{old}")));
            }
        }
        let path = self.covers.join(format!("{id}.{ext}"));
        write(&path, data, true)?;
        if let Some(game) = self.games.get_mut(id) {
            game.cover = true;
        }
        Ok(ext.to_string())
    }
    pub fn remove_cover(&mut self, id: &str) -> Result<()> {
        self.game(id)?;
        for (old, _) in COVER_FORMATS {
            let _ = fs::remove_file(self.covers.join(format!("{id}.{old}")));
        }
        if let Some(game) = self.games.get_mut(id) {
            game.cover = false;
        }
        Ok(())
    }
    pub fn settings(&self) -> Settings {
        self.settings.clone()
    }
    pub fn save_settings(&mut self, mut next: Settings) -> Result<Settings> {
        if next.backends.iter().any(|(system, core)| !valid_backend(system, core)) {
            return Err(Error::Invalid);
        }
        next.backends.retain(|_, core| core != "gopher64");
        let bytes = serde_json::to_vec_pretty(&next).map_err(io::Error::other)?;
        write(&self.settings_file, &bytes, true)?;
        self.settings = next.clone();
        Ok(next)
    }
    /// Resolve a requested backend, or the persisted preference for a system.
    pub fn descriptor(
        &self,
        system: &str,
        requested: Option<&str>,
    ) -> Option<&'static CoreDescriptor> {
        if let Some(id) = requested {
            return REGISTRY
                .iter()
                .find(|core| core.playable && core.id == id && core.system == system);
        }
        let key = self
            .settings
            .backends
            .get(system)
            .filter(|core| valid_backend(system, core))
            .map(String::as_str);
        key.and_then(|id| {
            REGISTRY
                .iter()
                .find(|core| core.playable && core.id == id && core.system == system)
        })
        .or_else(|| default_descriptor(system))
    }
    fn save_path(&self, id: &str, slot: &str) -> Result<PathBuf> {
        if id.len() != 64 || !id.bytes().all(|b| b.is_ascii_hexdigit()) {
            return Err(Error::Invalid);
        }
        let legacy = matches!(
            slot,
            "battery" | "state" | "state1" | "state2" | "state3" | "state4"
        );
        let qualified = slot
            .split_once('.')
            .filter(|(base, backend)| {
                matches!(
                    *base,
                    "battery" | "state" | "state1" | "state2" | "state3" | "state4"
                ) && REGISTRY
                    .iter()
                    .any(|core| core.playable && core.id == *backend)
            })
            .is_some();
        if !legacy && !qualified {
            return Err(Error::Invalid);
        }
        Ok(self.saves.join(format!("{id}.{slot}")))
    }
    pub fn load(&self, id: &str, slot: &str) -> Result<Vec<u8>> {
        read(&self.save_path(id, slot)?, SAVE_MAX)
    }
    pub fn save(&self, id: &str, slot: &str, data: &[u8]) -> Result<()> {
        if data.is_empty() || data.len() > SAVE_MAX {
            return Err(Error::Invalid);
        }
        write(&self.save_path(id, slot)?, data, true)?;
        Ok(())
    }
}
fn valid_backend(system: &str, core: &str) -> bool {
    REGISTRY
        .iter()
        .any(|descriptor| descriptor.playable && descriptor.system == system && descriptor.id == core)
}
fn default_descriptor(system: &str) -> Option<&'static CoreDescriptor> {
    REGISTRY
        .iter()
        .find(|descriptor| descriptor.playable && descriptor.system == system)
}

#[cfg(test)]
mod tests {
    use super::*;
    fn fixture() -> Vec<u8> {
        let mut v = vec![0; 4096];
        v[..4].copy_from_slice(&[0x80, 0x37, 0x12, 0x40]);
        v[62] = b'P';
        v[255] = 9;
        v
    }
    fn nes_fixture() -> Vec<u8> {
        let mut v = vec![0; 16 + 16384];
        v[..4].copy_from_slice(b"NES\x1a");
        v[4] = 1;
        v
    }
    fn gba_fixture() -> Vec<u8> {
        let mut v = vec![0; 0x400];
        v[3] = 0xea;
        v[4..20].copy_from_slice(&[
            0x24, 0xff, 0xae, 0x51, 0x69, 0x9a, 0xa2, 0x21, 0x3d, 0x84, 0x82, 0x0a, 0x84, 0xe4,
            0x09, 0xad,
        ]);
        let sum = v[0xa0..=0xbc].iter().fold(0u8, |a, b| a.wrapping_add(*b));
        v[0xbd] = !sum;
        v
    }
    #[test]
    fn dedup_rename_reopen() {
        let root = tempfile::tempdir().unwrap();
        let mut lib = Library::new(root.path()).unwrap();
        let (game, dup) = lib.import("Test.Z64".into(), fixture()).unwrap();
        assert!(!dup);
        assert_eq!(game.region, "PAL");
        for (size, name) in [(2, "test.v64"), (4, "test.n64")] {
            let mut v = fixture();
            v.chunks_exact_mut(size).for_each(|c| c.reverse());
            let (g, d) = lib.import(name.into(), v).unwrap();
            assert!(d);
            assert_eq!(game.id, g.id);
        }
        lib.save(&game.id, "battery", b"abc").unwrap();
        lib.save(&game.id, "state", b"def").unwrap();
        fs::rename(game.file, lib.roms.join("N64").join("Renamed.n64")).unwrap();
        let mut lib = Library::new(root.path()).unwrap();
        assert_eq!(lib.scan().unwrap().len(), 1);
        assert_eq!(lib.rom(&game.id).unwrap(), fixture());
        assert_eq!(lib.load(&game.id, "battery").unwrap(), b"abc");
        assert_eq!(lib.load(&game.id, "state").unwrap(), b"def");
        assert!(lib.save(&game.id, "../bad", b"!").is_err());
    }
    #[test]
    fn nes_gba_import_validation_and_systems() {
        let root = tempfile::tempdir().unwrap();
        let mut lib = Library::new(root.path()).unwrap();
        let (nes, _) = lib.import("Game.nes".into(), nes_fixture()).unwrap();
        assert_eq!(nes.system, "nes");
        assert_eq!(nes.players, 2);
        let (gba, _) = lib.import("Game.gba".into(), gba_fixture()).unwrap();
        assert_eq!(gba.system, "gba");
        assert_eq!(gba.players, 1);
        assert_eq!(gba.input_layout, InputLayout::RetroPad);
        assert!(lib.import("bad.gba".into(), vec![0; 1024]).is_err());
        assert!(lib.import("bad.nes".into(), vec![0; 1024]).is_err());
        assert_eq!(lib.scan().unwrap().len(), 2);
        assert!(lib.rom(&nes.id).unwrap().starts_with(b"NES\x1a"));
    }
    #[test]
    fn covers_are_validated_and_switch_formats() {
        let root = tempfile::tempdir().unwrap();
        let mut lib = Library::new(root.path()).unwrap();
        let (game, _) = lib.import("Test.Z64".into(), fixture()).unwrap();
        assert!(!game.cover);
        assert!(lib.set_cover(&game.id, b"not an image").is_err());
        let png = b"\x89PNG\r\n\x1a\nrest";
        assert_eq!(lib.set_cover(&game.id, png).unwrap(), "png");
        assert_eq!(lib.cover(&game.id).unwrap().1, "image/png");
        let jpg = b"\xff\xd8\xffrest";
        assert_eq!(lib.set_cover(&game.id, jpg).unwrap(), "jpg");
        assert_eq!(lib.cover(&game.id).unwrap().1, "image/jpeg");
        assert!(!lib.covers.join(format!("{}.png", game.id)).exists());
        lib.scan().unwrap();
        assert!(lib.game(&game.id).unwrap().cover);
    }
    #[test]
    fn backend_settings_default_persist_and_validate() {
        let root = tempfile::tempdir().unwrap();
        let mut lib = Library::new(root.path()).unwrap();
        assert_eq!(lib.descriptor("n64", None).unwrap().id, "gopher64");
        assert_eq!(
            lib.descriptor("n64", Some("mupen64plus")).unwrap().id,
            "mupen64plus"
        );
        assert!(lib.descriptor("n64", Some("bogus")).is_none());
        assert_eq!(lib.descriptor("nes", None).unwrap().id, "nestopia");
        assert_eq!(lib.descriptor("ps1", None).unwrap().input, InputLayout::DualAnalog);
        assert!(lib.descriptor("nds", None).is_none());
        assert!(
            lib.save_settings(Settings {
                backends: BTreeMap::from([("n64".into(), "bogus".into())]),
                auto_covers: true,
            })
            .is_err()
        );
        let saved = lib
            .save_settings(Settings {
                backends: BTreeMap::from([("n64".into(), "mupen64plus".into())]),
                auto_covers: true,
            })
            .unwrap();
        assert_eq!(saved.backends.get("n64").map(String::as_str), Some("mupen64plus"));
        let mut reopened = Library::new(root.path()).unwrap();
        assert_eq!(reopened.descriptor("n64", None).unwrap().id, "mupen64plus");
        let saved = reopened
            .save_settings(Settings {
                backends: BTreeMap::from([("n64".into(), "gopher64".into())]),
                auto_covers: true,
            })
            .unwrap();
        assert!(saved.backends.is_empty());
        let reopened = Library::new(root.path()).unwrap();
        assert_eq!(reopened.descriptor("n64", None).unwrap().id, "gopher64");
    }

    #[test]
    fn backend_saves_are_qualified_and_isolated() {
        let root = tempfile::tempdir().unwrap();
        let mut lib = Library::new(root.path()).unwrap();
        let (game, _) = lib.import("test.z64".into(), fixture()).unwrap();
        assert_eq!(session_slot("gopher64", "battery").unwrap(), "battery");
        assert_eq!(
            session_slot("mupen64plus", "battery").unwrap(),
            "battery.mupen64plus"
        );
        assert_eq!(
            session_slot("mupen64plus", "state1").unwrap(),
            "state1.mupen64plus"
        );
        assert!(session_slot("mupen64plus", "other").is_err());
        lib.save(&game.id, "battery", b"legacy").unwrap();
        let qualified = session_slot("mupen64plus", "battery").unwrap();
        assert!(matches!(lib.load(&game.id, &qualified), Err(Error::Missing)));
        lib.save(&game.id, &qualified, b"mupen").unwrap();
        assert_eq!(lib.load(&game.id, "battery").unwrap(), b"legacy");
        assert_eq!(lib.load(&game.id, &qualified).unwrap(), b"mupen");
        assert_eq!(fs::read_dir(root.path().join("saves")).unwrap().count(), 2);
        for bad in ["battery.bogus", "../battery", "state1.mupen64plus/../x", "state5"] {
            assert!(lib.save(&game.id, bad, b"x").is_err());
        }
    }

    #[test]
    fn registry_exposes_all_requested_systems() {
        let gopher = REGISTRY.iter().find(|c| c.id == "gopher64").unwrap();
        let mupen = REGISTRY.iter().find(|c| c.id == "mupen64plus").unwrap();
        assert_ne!(gopher.runner, mupen.runner);
        for id in [
            "nestopia", "bsnes", "mgba-gb", "mgba-gbc", "mgba", "blastem", "gearsystem-sms",
            "gearsystem-gg", "beetle-pce", "beetle-ngp", "beetle-ngpc", "beetle-ws", "beetle-wsc",
            "beetle-psx",
        ] {
            let core = REGISTRY.iter().find(|c| c.id == id).unwrap_or_else(|| panic!("{id}"));
            assert!(core.playable);
            assert_eq!(core.runner, "libretro-runner");
            assert!(core.library.is_some());
            assert!(!core.thumbnail.is_empty());
        }
        assert!(REGISTRY.iter().all(|c| c.system != "nds"));
    }
    #[test]
    fn disc_packages_and_archive_staging() {
        let root = tempfile::tempdir().unwrap();
        let mut lib = Library::new(root.path()).unwrap();
        let staging = root.path().join("ROMS/.staging");
        fs::create_dir_all(staging.join("multi")).unwrap();
        fs::write(staging.join("game.nes"), nes_fixture()).unwrap();
        let mut chd = vec![0u8; 2048];
        chd[..8].copy_from_slice(b"MComprHD");
        fs::write(staging.join("game.chd"), &chd).unwrap();
        let cue = "FILE \"disc.bin\" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n";
        fs::write(staging.join("disc.cue"), cue).unwrap();
        fs::write(staging.join("disc.bin"), vec![7u8; 4096]).unwrap();
        fs::write(
            staging.join("multi/collection.m3u"),
            "disc1.cue\ndisc2.cue\n",
        )
        .unwrap();
        for disc in 1..=2 {
            fs::write(
                staging.join(format!("multi/disc{disc}.cue")),
                format!("FILE \"disc{disc}.bin\" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n"),
            )
            .unwrap();
            fs::write(
                staging.join(format!("multi/disc{disc}.bin")),
                vec![disc as u8; 4096],
            )
            .unwrap();
        }
        fs::write(
            staging.join("broken.cue"),
            "FILE \"missing.bin\" BINARY\n  TRACK 01 MODE2/2352\n",
        )
        .unwrap();
        let files = vec![
            PathBuf::from("game.nes"),
            PathBuf::from("game.chd"),
            PathBuf::from("disc.cue"),
            PathBuf::from("disc.bin"),
            PathBuf::from("multi/collection.m3u"),
            PathBuf::from("multi/disc1.cue"),
            PathBuf::from("multi/disc1.bin"),
            PathBuf::from("multi/disc2.cue"),
            PathBuf::from("multi/disc2.bin"),
            PathBuf::from("broken.cue"),
        ];
        let report = lib.import_archive(&staging, &files);
        assert_eq!(report.imported.len(), 4, "{:?}", report);
        assert_eq!(report.failed.len(), 1);
        assert!(report.failed[0].name.contains("broken.cue"));
        let games = lib.scan().unwrap();
        assert_eq!(games.len(), 4);
        assert!(games.iter().any(|g| g.system == "nes"));
        assert_eq!(games.iter().filter(|g| g.system == "ps1").count(), 3);
        let multi = games
            .iter()
            .find(|g| g.system == "ps1" && g.file.extension().is_some_and(|e| e == "m3u"))
            .unwrap();
        assert_eq!(multi.name, "collection");
        assert!(multi.file.ends_with("collection.m3u"));
        assert!(multi.file.is_file());
        // Imported packages survive a reopen and are still deduplicated.
        let report = lib.import_archive(&staging, &files);
        assert!(report.imported.is_empty());
        assert_eq!(report.duplicates.len(), 4);
        let mut reopened = Library::new(root.path()).unwrap();
        assert_eq!(reopened.scan().unwrap().len(), 4);
        let (path, core) = reopened.game_file(&multi.id).unwrap();
        assert_eq!(core.system, "ps1");
        assert_eq!(fs::read(path).unwrap(), b"disc1.cue\ndisc2.cue\n");
    }

    #[test]
    fn invalid_and_collisions() {
        let root = tempfile::tempdir().unwrap();
        let mut lib = Library::new(root.path()).unwrap();
        for name in ["../bad.z64", "/bad.v64", "bad.txt"] {
            assert!(lib.import(name.into(), fixture()).is_err());
        }
        for data in [
            vec![0; 4096],
            fixture()[..32].to_vec(),
            fixture()[..4095].to_vec(),
        ] {
            assert!(lib.import("bad.z64".into(), data).is_err())
        }
        let game = lib.import("a.z64".into(), fixture()).unwrap().0;
        let mut other = fixture();
        other[50] = 1;
        lib.import("a.n64".into(), other).unwrap();
        assert_eq!(lib.scan().unwrap().len(), 2);
        assert_eq!(lib.rom(&game.id).unwrap(), fixture());
        std::os::unix::fs::symlink(&game.file, lib.roms.join("N64").join("0.z64")).unwrap();
        lib.scan().unwrap();
        assert_eq!(lib.game(&game.id).unwrap().name, "a");
    }
}
