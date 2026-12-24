//! Minimal, bounded ZIP extractor for bulk imports. It intentionally supports
//! only stored and deflated entries in classic (non-ZIP64) archives and rejects
//! traversal, links, encryption and oversized payloads.
use flate2::{Crc, read::DeflateDecoder};
use std::{
    collections::HashSet,
    fs,
    io::{self, Read, Seek, SeekFrom, Write},
    path::{Path, PathBuf},
};

pub const MAX_ARCHIVE_BYTES: u64 = 4_294_967_295;
const MAX_ENTRIES: usize = 4096;
const MAX_UNPACKED: u64 = MAX_ARCHIVE_BYTES;
const COMPANION_EXTENSIONS: &[&str] = &[
    "bin", "img", "iso", "wav", "mp3", "flac", "ogg", "sub", "ccd",
];

pub fn archive_extensions() -> HashSet<String> {
    let mut allowed: HashSet<String> = emulator_api::REGISTRY
        .iter()
        .filter(|core| core.playable)
        .flat_map(|core| core.extensions.iter())
        .map(|ext| ext.to_ascii_lowercase())
        .collect();
    for ext in COMPANION_EXTENSIONS {
        allowed.insert((*ext).to_string());
    }
    allowed
}

fn invalid(message: &str) -> String {
    message.to_string()
}

fn u16_at(data: &[u8], at: usize) -> Option<u16> {
    data.get(at..at + 2)
        .map(|b| u16::from_le_bytes(b.try_into().unwrap()))
}
fn u32_at(data: &[u8], at: usize) -> Option<u32> {
    data.get(at..at + 4)
        .map(|b| u32::from_le_bytes(b.try_into().unwrap()))
}

struct Entry {
    name: String,
    components: Vec<String>,
    method: u16,
    crc: u32,
    compressed: u64,
    uncompressed: u64,
    local_offset: u64,
}

fn safe_components(name: &str) -> Result<Option<Vec<String>>, String> {
    if name.is_empty() || name.starts_with('/') || name.contains('\\') || name.contains('\0') {
        return Err(invalid("Ruta interna del ZIP no permitida"));
    }
    let directory = name.ends_with('/');
    let mut components = Vec::new();
    for part in name.split('/') {
        if part.is_empty() {
            continue;
        }
        if part == "." || part == ".." || part.len() > 128 {
            return Err(invalid("Ruta interna del ZIP no permitida"));
        }
        components.push(part.to_string());
    }
    if components.is_empty() {
        return Ok(None);
    }
    if directory {
        return Ok(None);
    }
    if components[0] == "__MACOSX"
        || components
            .last()
            .is_some_and(|n| n.starts_with('.') || n == "Thumbs.db")
    {
        return Ok(None);
    }
    Ok(Some(components))
}

fn read_entries(
    zip: &Path,
    allowed: &HashSet<String>,
) -> Result<(Vec<Entry>, u64), String> {
    let mut file = fs::File::open(zip).map_err(|_| invalid("No se pudo abrir el ZIP"))?;
    let length = file
        .metadata()
        .map_err(|_| invalid("No se pudo leer el ZIP"))?
        .len();
    if length < 22 {
        return Err(invalid("El archivo ZIP está vacío o dañado"));
    }
    let tail_len = length.min(65_557) as usize;
    file.seek(SeekFrom::End(-(tail_len as i64)))
        .map_err(|_| invalid("No se pudo leer el ZIP"))?;
    let mut tail = vec![0u8; tail_len];
    file.read_exact(&mut tail)
        .map_err(|_| invalid("No se pudo leer el ZIP"))?;
    let mut eocd = None;
    for pos in (0..=tail_len - 22).rev() {
        if &tail[pos..pos + 4] == b"PK\x05\x06" {
            let comment = u16_at(&tail, pos + 20).unwrap_or(0) as usize;
            if pos + 22 + comment == tail_len {
                eocd = Some(pos);
                break;
            }
        }
    }
    let pos = eocd.ok_or_else(|| invalid("El ZIP no tiene un directorio central válido"))?;
    let disk = u16_at(&tail, pos + 4).unwrap_or(1);
    let cd_disk = u16_at(&tail, pos + 6).unwrap_or(1);
    let entries_disk = u16_at(&tail, pos + 8).unwrap_or(0xffff);
    let entries = u16_at(&tail, pos + 10).unwrap_or(0xffff);
    let cd_size = u32_at(&tail, pos + 12).unwrap_or(0xffff_ffff);
    let cd_offset = u32_at(&tail, pos + 16).unwrap_or(0xffff_ffff);
    if disk != 0 || cd_disk != 0 || entries_disk != entries {
        return Err(invalid("ZIP multidisco no soportado"));
    }
    if entries == 0xffff || cd_size == 0xffff_ffff || cd_offset == 0xffff_ffff {
        return Err(invalid(
            "ZIP64 no soportado; usa un ZIP estándar o sube los archivos por separado",
        ));
    }
    let entries = entries as usize;
    if entries == 0 || entries > MAX_ENTRIES {
        return Err(invalid("El ZIP está vacío o contiene demasiados archivos"));
    }
    let cd_size = cd_size as usize;
    if cd_size > 64 * 1024 * 1024
        || (cd_offset as u64).saturating_add(cd_size as u64) > length
    {
        return Err(invalid("Directorio central del ZIP inválido"));
    }
    file.seek(SeekFrom::Start(cd_offset as u64))
        .map_err(|_| invalid("No se pudo leer el ZIP"))?;
    let mut cd = vec![0u8; cd_size];
    file.read_exact(&mut cd)
        .map_err(|_| invalid("Directorio central del ZIP truncado"))?;
    let mut entries_out = Vec::new();
    let mut cursor = 0usize;
    let mut planned = 0u64;
    for _ in 0..entries {
        if u32_at(&cd, cursor) != Some(0x0201_4b50) {
            return Err(invalid("Entrada ZIP dañada"));
        }
        let made_by = u16_at(&cd, cursor + 4).ok_or_else(|| invalid("ZIP dañado"))?;
        let flags = u16_at(&cd, cursor + 8).ok_or_else(|| invalid("ZIP dañado"))?;
        let method = u16_at(&cd, cursor + 10).ok_or_else(|| invalid("ZIP dañado"))?;
        let crc = u32_at(&cd, cursor + 16).ok_or_else(|| invalid("ZIP dañado"))?;
        let compressed = u32_at(&cd, cursor + 20).ok_or_else(|| invalid("ZIP dañado"))? as u64;
        let uncompressed = u32_at(&cd, cursor + 24).ok_or_else(|| invalid("ZIP dañado"))? as u64;
        let name_len = u16_at(&cd, cursor + 28).ok_or_else(|| invalid("ZIP dañado"))? as usize;
        let extra_len = u16_at(&cd, cursor + 30).ok_or_else(|| invalid("ZIP dañado"))? as usize;
        let comment_len = u16_at(&cd, cursor + 32).ok_or_else(|| invalid("ZIP dañado"))? as usize;
        let disk_start = u16_at(&cd, cursor + 34).ok_or_else(|| invalid("ZIP dañado"))?;
        let external = u32_at(&cd, cursor + 38).ok_or_else(|| invalid("ZIP dañado"))?;
        let local_offset = u32_at(&cd, cursor + 42).ok_or_else(|| invalid("ZIP dañado"))? as u64;
        let name_start = cursor + 46;
        let name_bytes = cd
            .get(name_start..name_start + name_len)
            .ok_or_else(|| invalid("ZIP dañado"))?;
        let raw_name = String::from_utf8_lossy(name_bytes).into_owned();
        cursor = name_start + name_len + extra_len + comment_len;
        if cursor > cd.len() {
            return Err(invalid("ZIP dañado"));
        }
        if flags & 1 != 0 {
            return Err(invalid("No se admiten ZIP con contraseña"));
        }
        if disk_start != 0
            || compressed == 0xffff_ffff
            || uncompressed == 0xffff_ffff
            || local_offset == 0xffff_ffff
        {
            return Err(invalid("ZIP64 no soportado"));
        }
        if (made_by >> 8) == 3 {
            let mode = (external >> 16) & 0xffff;
            if mode & 0o170000 == 0o120000 {
                return Err(invalid("El ZIP contiene enlaces simbólicos"));
            }
        }
        let Some(components) = safe_components(&raw_name)? else {
            continue;
        };
        let name = raw_name.trim_end_matches('/').to_string();
        let ext = components
            .last()
            .and_then(|n| n.rsplit_once('.').map(|(_, e)| e.to_ascii_lowercase()))
            .unwrap_or_default();
        if !allowed.contains(&ext) {
            continue;
        }
        if method != 0 && method != 8 {
            return Err(invalid("Método de compresión ZIP no soportado"));
        }
        if method == 0 && compressed != uncompressed {
            return Err(invalid("Entrada ZIP almacenada inválida"));
        }
        if uncompressed > MAX_UNPACKED {
            return Err(invalid("El contenido del ZIP supera el límite permitido"));
        }
        planned = planned
            .checked_add(uncompressed)
            .ok_or_else(|| invalid("El contenido del ZIP supera el límite permitido"))?;
        if planned > MAX_UNPACKED {
            return Err(invalid("El contenido del ZIP supera el límite permitido"));
        }
        entries_out.push(Entry {
            name,
            components,
            method,
            crc,
            compressed,
            uncompressed,
            local_offset,
        });
    }
    if entries_out.is_empty() {
        return Err(invalid("El ZIP no contiene ROMs ni discos compatibles"));
    }
    Ok((entries_out, length))
}

fn io_bad(_: io::Error) -> String {
    invalid("No se pudo extraer el contenido del ZIP")
}

pub fn extract_zip(
    zip: &Path,
    staging: &Path,
    allowed: &HashSet<String>,
) -> Result<Vec<PathBuf>, String> {
    let (entries, archive_length) = read_entries(zip, allowed)?;
    let mut file = fs::File::open(zip).map_err(io_bad)?;
    let mut extracted = Vec::new();
    let mut seen = HashSet::new();
    for entry in entries {
        let rel = entry.components.iter().collect::<PathBuf>();
        let key = rel.to_string_lossy().to_ascii_lowercase();
        if !seen.insert(key) {
            return Err(invalid("El ZIP contiene rutas duplicadas"));
        }
        file.seek(SeekFrom::Start(entry.local_offset))
            .map_err(io_bad)?;
        let mut header = [0u8; 30];
        file.read_exact(&mut header).map_err(io_bad)?;
        if &header[..4] != b"PK\x03\x04" {
            return Err(invalid("Cabecera local del ZIP dañada"));
        }
        let name_len = u16::from_le_bytes(header[26..28].try_into().unwrap()) as u64;
        let extra_len = u16::from_le_bytes(header[28..30].try_into().unwrap()) as u64;
        let data_start = entry
            .local_offset
            .checked_add(30)
            .and_then(|v| v.checked_add(name_len))
            .and_then(|v| v.checked_add(extra_len))
            .ok_or_else(|| invalid("ZIP dañado"))?;
        let data_end = data_start
            .checked_add(entry.compressed)
            .ok_or_else(|| invalid("ZIP dañado"))?;
        if data_end > archive_length {
            return Err(invalid("Entrada ZIP truncada"));
        }
        file.seek(SeekFrom::Start(data_start)).map_err(io_bad)?;
        let target = staging.join(&rel);
        if let Some(parent) = target.parent() {
            fs::create_dir_all(parent).map_err(io_bad)?;
        }
        let mut out = fs::OpenOptions::new()
            .write(true)
            .create_new(true)
            .open(&target)
            .map_err(io_bad)?;
        let mut crc = Crc::new();
        let mut written = 0u64;
        let mut buf = vec![0u8; 64 * 1024];
        {
            let limited = (&mut file).take(entry.compressed);
            if entry.method == 0 {
                let mut reader = limited;
                loop {
                    let n = reader.read(&mut buf).map_err(io_bad)?;
                    if n == 0 {
                        break;
                    }
                    written += n as u64;
                    if written > entry.uncompressed {
                        return Err(invalid("Entrada ZIP con tamaño incorrecto"));
                    }
                    crc.update(&buf[..n]);
                    out.write_all(&buf[..n]).map_err(io_bad)?;
                }
            } else {
                let mut reader = DeflateDecoder::new(limited);
                loop {
                    let n = reader.read(&mut buf).map_err(io_bad)?;
                    if n == 0 {
                        break;
                    }
                    written += n as u64;
                    if written > entry.uncompressed {
                        return Err(invalid("Entrada ZIP con tamaño incorrecto"));
                    }
                    crc.update(&buf[..n]);
                    out.write_all(&buf[..n]).map_err(io_bad)?;
                }
            }
        }
        if written != entry.uncompressed || crc.sum() != entry.crc {
            let _ = fs::remove_file(&target);
            return Err(invalid("Entrada ZIP corrupta (tamaño o CRC incorrecto)"));
        }
        if entry.name.ends_with(".zip") {
            // Nested archives are not extracted automatically.
            let _ = fs::remove_file(&target);
            continue;
        }
        extracted.push(rel);
    }
    if extracted.is_empty() {
        return Err(invalid("El ZIP no contiene ROMs ni discos compatibles"));
    }
    Ok(extracted)
}

#[cfg(test)]
mod tests {
    use super::*;
    use flate2::{Compression, write::DeflateEncoder};
    use std::collections::HashSet;

    fn zip_bytes(entries: &[(&str, &[u8], u16, u32, u32, Option<(u16, u32)>)] ) -> Vec<u8> {
        // (name, data, flags, external_attr, declared_uncompressed_override, method_override)
        let mut out = Vec::new();
        let mut central = Vec::new();
        for (name, data, flags, external, declared, override_) in entries {
            let method = override_.map(|(m, _)| m).unwrap_or(8);
            let payload = if method == 8 {
                let mut encoder = DeflateEncoder::new(Vec::new(), Compression::default());
                encoder.write_all(data).unwrap();
                encoder.finish().unwrap()
            } else if method == 0 {
                data.to_vec()
            } else {
                data.to_vec()
            };
            let mut crc = Crc::new();
            crc.update(data);
            let crc_value = override_.map(|(_, c)| c).unwrap_or_else(|| crc.sum());
            let uncompressed = declared.to_owned();
            let offset = out.len() as u32;
            out.extend_from_slice(b"PK\x03\x04");
            out.extend_from_slice(&20u16.to_le_bytes());
            out.extend_from_slice(&flags.to_le_bytes());
            out.extend_from_slice(&method.to_le_bytes());
            out.extend_from_slice(&0u16.to_le_bytes());
            out.extend_from_slice(&0u16.to_le_bytes());
            out.extend_from_slice(&crc_value.to_le_bytes());
            out.extend_from_slice(&(payload.len() as u32).to_le_bytes());
            out.extend_from_slice(&uncompressed.to_le_bytes());
            out.extend_from_slice(&(name.len() as u16).to_le_bytes());
            out.extend_from_slice(&0u16.to_le_bytes());
            out.extend_from_slice(name.as_bytes());
            out.extend_from_slice(&payload);
            central.extend_from_slice(b"PK\x01\x02");
            central.extend_from_slice(&0x031eu16.to_le_bytes());
            central.extend_from_slice(&20u16.to_le_bytes());
            central.extend_from_slice(&flags.to_le_bytes());
            central.extend_from_slice(&method.to_le_bytes());
            central.extend_from_slice(&0u16.to_le_bytes());
            central.extend_from_slice(&0u16.to_le_bytes());
            central.extend_from_slice(&crc_value.to_le_bytes());
            central.extend_from_slice(&(payload.len() as u32).to_le_bytes());
            central.extend_from_slice(&uncompressed.to_le_bytes());
            central.extend_from_slice(&(name.len() as u16).to_le_bytes());
            central.extend_from_slice(&0u16.to_le_bytes());
            central.extend_from_slice(&0u16.to_le_bytes());
            central.extend_from_slice(&0u16.to_le_bytes());
            central.extend_from_slice(&0u16.to_le_bytes());
            central.extend_from_slice(&external.to_le_bytes());
            central.extend_from_slice(&offset.to_le_bytes());
            central.extend_from_slice(name.as_bytes());
        }
        let cd_offset = out.len() as u32;
        let cd_size = central.len() as u32;
        out.extend_from_slice(&central);
        out.extend_from_slice(b"PK\x05\x06");
        out.extend_from_slice(&0u16.to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes());
        out.extend_from_slice(&(entries.len() as u16).to_le_bytes());
        out.extend_from_slice(&(entries.len() as u16).to_le_bytes());
        out.extend_from_slice(&cd_size.to_le_bytes());
        out.extend_from_slice(&cd_offset.to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes());
        out
    }

    fn allowed() -> HashSet<String> {
        ["nes", "cue", "bin", "m3u", "chd"]
            .into_iter()
            .map(String::from)
            .collect()
    }

    #[test]
    fn extracts_stored_and_deflated_entries_and_ignores_other_files() {
        let dir = tempfile::tempdir().unwrap();
        let zip = dir.path().join("pack.zip");
        let mut stored_crc = Crc::new();
        stored_crc.update(b"track");
        let cue = b"FILE \"disc.bin\" BINARY\nTRACK 01 MODE2/2352\n" as &[u8];
        let nes = b"hello-definitely-not-a-nes" as &[u8];
        let data = zip_bytes(&[
            ("nested/readme.txt", b"ignored", 0, 0, 7, None),
            ("__MACOSX/._game.nes", b"junk", 0, 0, 4, None),
            ("nested/game.nes", nes, 0, 0, nes.len() as u32, None),
            ("stored.cue", cue, 0, 0, cue.len() as u32, None),
            ("disc.bin", b"track", 0, 0, 5, Some((0, stored_crc.sum()))),
        ]);
        fs::write(&zip, &data).unwrap();
        let staging = dir.path().join("staging");
        fs::create_dir_all(&staging).unwrap();
        let files = extract_zip(&zip, &staging, &allowed()).unwrap();
        assert_eq!(files.len(), 3);
        assert!(files.contains(&PathBuf::from("nested/game.nes")));
        assert!(files.contains(&PathBuf::from("stored.cue")));
        assert_eq!(fs::read(staging.join("disc.bin")).unwrap(), b"track");
        assert!(!staging.join("nested/readme.txt").exists());
    }

    #[test]
    fn rejects_unsafe_and_malformed_archives() {
        let dir = tempfile::tempdir().unwrap();
        let cases: Vec<(&str, Vec<u8>)> = vec![
            ("traversal", zip_bytes(&[("../evil.nes", b"x", 0, 0, 1, None)])),
            ("absolute", zip_bytes(&[("/etc/evil.nes", b"x", 0, 0, 1, None)])),
            ("backslash", zip_bytes(&[("dir\\evil.nes", b"x", 0, 0, 1, None)])),
            ("encrypted", zip_bytes(&[("game.nes", b"x", 1, 0, 1, None)])),
            ("symlink", zip_bytes(&[("game.nes", b"x", 0, (0o120777u32) << 16, 1, None)])),
            ("duplicate", zip_bytes(&[("game.nes", b"x", 0, 0, 1, None), ("GAME.NES", b"y", 0, 0, 1, None)])),
            ("corrupt_crc", zip_bytes(&[("game.nes", b"x", 0, 0, 1, Some((8, 1234)))])),
            ("method", zip_bytes(&[("game.nes", b"x", 0, 0, 1, Some((12, 0)))])),
            ("unsupported", zip_bytes(&[("readme.txt", b"x", 0, 0, 1, None)])),
            ("huge", zip_bytes(&[("a.nes", b"x", 0, 0, 3_000_000_000, None), ("b.nes", b"x", 0, 0, 3_000_000_000, None)])),
            ("zip64", {
                let mut z = zip_bytes(&[("game.nes", b"x", 0, 0, 1, None)]);
                let eocd = z.len() - 22;
                z[eocd + 10..eocd + 12].copy_from_slice(&0xffffu16.to_le_bytes());
                z
            }),
        ];
        for (name, data) in cases {
            let zip = dir.path().join(format!("{name}.zip"));
            fs::write(&zip, data).unwrap();
            let staging = dir.path().join(format!("staging-{name}"));
            fs::create_dir_all(&staging).unwrap();
            assert!(extract_zip(&zip, &staging, &allowed()).is_err(), "{name} should fail");
        }
    }
}
