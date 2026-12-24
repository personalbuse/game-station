//! Backend-private cartridge save container for Mupen64Plus.
//! It stores the core's EEPROM/SRAM/FlashRAM/Controller Pak files verbatim,
//! without attempting to reinterpret Gopher64's `GS64` format.
use std::{
    collections::hash_map::DefaultHasher,
    fs,
    hash::{Hash, Hasher},
    path::Path,
    time::UNIX_EPOCH,
};

const MAGIC: &[u8; 8] = b"GSM64P01";
const MAX_ARCHIVE: usize = 64 * 1024 * 1024;
const MAX_FILES: usize = 256;

fn valid_name(name: &str) -> bool {
    !name.is_empty()
        && name.len() <= 180
        && name != "."
        && name != ".."
        && !name.contains(['/', '\\', '\0'])
        && !name.contains("..")
}

pub fn read_archive(path: &Path) -> Result<Vec<(String, Vec<u8>)>, String> {
    let meta = match fs::symlink_metadata(path) {
        Ok(meta) => meta,
        Err(error) if error.kind() == std::io::ErrorKind::NotFound => return Ok(Vec::new()),
        Err(error) => return Err(format!("No se pudo leer la batería: {error}")),
    };
    if !meta.is_file() || meta.len() == 0 {
        return Ok(Vec::new());
    }
    if meta.len() > MAX_ARCHIVE as u64 {
        return Err("La batería Mupen64Plus excede el límite de 64 MiB".into());
    }
    let data = fs::read(path).map_err(|error| format!("No se pudo leer la batería: {error}"))?;
    if data.len() < 12 || &data[..8] != MAGIC {
        return Err("Formato de batería Mupen64Plus no válido".into());
    }
    let count = u32::from_le_bytes(data[8..12].try_into().unwrap()) as usize;
    if count > MAX_FILES {
        return Err("Batería Mupen64Plus con demasiados archivos".into());
    }
    let mut pos = 12usize;
    let mut entries = Vec::with_capacity(count);
    for _ in 0..count {
        if pos + 2 > data.len() {
            return Err("Batería Mupen64Plus truncada".into());
        }
        let name_len = u16::from_le_bytes(data[pos..pos + 2].try_into().unwrap()) as usize;
        pos += 2;
        if name_len == 0 || name_len > 180 || pos + name_len + 4 > data.len() {
            return Err("Entrada de batería Mupen64Plus inválida".into());
        }
        let name = String::from_utf8(data[pos..pos + name_len].to_vec())
            .map_err(|_| "Nombre de batería Mupen64Plus inválido".to_string())?;
        pos += name_len;
        let size = u32::from_le_bytes(data[pos..pos + 4].try_into().unwrap()) as usize;
        pos += 4;
        if !valid_name(&name) || pos + size > data.len() {
            return Err("Archivo de batería Mupen64Plus inválido".into());
        }
        entries.push((name, data[pos..pos + size].to_vec()));
        pos += size;
    }
    if pos != data.len() {
        return Err("Batería Mupen64Plus con datos sobrantes".into());
    }
    Ok(entries)
}

pub fn extract_archive(entries: &[(String, Vec<u8>)], directory: &Path) -> Result<(), String> {
    fs::create_dir_all(directory)
        .map_err(|error| format!("No se pudo crear el directorio de guardado: {error}"))?;
    for (name, data) in entries {
        if !valid_name(name) {
            return Err("Nombre de guardado Mupen64Plus inválido".into());
        }
        let target = directory.join(name);
        fs::write(&target, data)
            .map_err(|error| format!("No se pudo restaurar {name}: {error}"))?;
    }
    Ok(())
}

fn read_stable(path: &Path) -> Result<Vec<u8>, String> {
    for attempt in 0..3 {
        let before = fs::symlink_metadata(path)
            .map_err(|error| format!("No se pudo leer {}: {error}", path.display()))?;
        let data = fs::read(path)
            .map_err(|error| format!("No se pudo leer {}: {error}", path.display()))?;
        let after = fs::symlink_metadata(path)
            .map_err(|error| format!("No se pudo leer {}: {error}", path.display()))?;
        let same = before.len() == after.len()
            && before.modified().ok() == after.modified().ok()
            && data.len() as u64 == after.len();
        if same || attempt == 2 {
            return Ok(data);
        }
        std::thread::sleep(std::time::Duration::from_millis(2));
    }
    unreachable!()
}

pub fn export_archive(directory: &Path) -> Result<Vec<u8>, String> {
    fs::create_dir_all(directory)
        .map_err(|error| format!("No se pudo abrir el directorio de guardado: {error}"))?;
    let mut files = Vec::new();
    let iter = fs::read_dir(directory)
        .map_err(|error| format!("No se pudo leer el directorio de guardado: {error}"))?;
    for entry in iter.flatten() {
        let path = entry.path();
        let Ok(meta) = fs::symlink_metadata(&path) else {
            continue;
        };
        if !meta.is_file() {
            continue;
        }
        let name = entry.file_name().to_string_lossy().into_owned();
        if !valid_name(&name) {
            continue;
        }
        files.push((name, path));
    }
    files.sort_by(|a, b| a.0.cmp(&b.0));
    if files.len() > MAX_FILES {
        return Err("Demasiados archivos de guardado Mupen64Plus".into());
    }
    let mut archive = Vec::with_capacity(64 * 1024);
    archive.extend_from_slice(MAGIC);
    archive.extend_from_slice(&(files.len() as u32).to_le_bytes());
    for (name, path) in files {
        let data = read_stable(&path)?;
        if data.len() > MAX_ARCHIVE || archive.len() + name.len() + data.len() + 6 > MAX_ARCHIVE {
            return Err("La batería Mupen64Plus excede el límite de 64 MiB".into());
        }
        archive.extend_from_slice(&(name.len() as u16).to_le_bytes());
        archive.extend_from_slice(name.as_bytes());
        archive.extend_from_slice(&(data.len() as u32).to_le_bytes());
        archive.extend_from_slice(&data);
    }
    Ok(archive)
}

pub fn signature(directory: &Path) -> u64 {
    let mut entries = Vec::new();
    if let Ok(iter) = fs::read_dir(directory) {
        for entry in iter.flatten() {
            let path = entry.path();
            let Ok(meta) = fs::symlink_metadata(&path) else {
                continue;
            };
            if !meta.is_file() {
                continue;
            }
            let modified = meta
                .modified()
                .ok()
                .and_then(|time| time.duration_since(UNIX_EPOCH).ok())
                .map(|duration| duration.as_nanos())
                .unwrap_or(0);
            entries.push((
                entry.file_name().to_string_lossy().into_owned(),
                meta.len(),
                modified,
            ));
        }
    }
    entries.sort();
    let mut hasher = DefaultHasher::new();
    entries.hash(&mut hasher);
    hasher.finish()
}

#[cfg(test)]
mod tests {
    use super::*;

    fn archive(entries: &[(&str, &[u8])]) -> Vec<u8> {
        let mut data = MAGIC.to_vec();
        data.extend_from_slice(&(entries.len() as u32).to_le_bytes());
        for (name, payload) in entries {
            data.extend_from_slice(&(name.len() as u16).to_le_bytes());
            data.extend_from_slice(name.as_bytes());
            data.extend_from_slice(&(payload.len() as u32).to_le_bytes());
            data.extend_from_slice(payload);
        }
        data
    }

    #[test]
    fn archive_roundtrip_and_signature() {
        let root = tempfile::tempdir().unwrap();
        let source = root.path().join("source");
        assert_eq!(read_archive(&root.path().join("missing")).unwrap(), Vec::new());
        fs::create_dir_all(source.join("nested")).unwrap();
        fs::write(source.join("game.eep"), b"eeprom-data").unwrap();
        fs::write(source.join("game.sra"), b"sram").unwrap();
        fs::write(source.join("nested/ignored.bin"), b"x").unwrap();
        let first = export_archive(&source).unwrap();
        assert!(first.starts_with(MAGIC));
        let archive_path = root.path().join("archive.bin");
        fs::write(&archive_path, &first).unwrap();
        let entries = read_archive(&archive_path).unwrap();
        assert_eq!(
            entries,
            vec![
                ("game.eep".to_string(), b"eeprom-data".to_vec()),
                ("game.sra".to_string(), b"sram".to_vec()),
            ]
        );
        let target = root.path().join("target");
        extract_archive(&entries, &target).unwrap();
        assert_eq!(fs::read(target.join("game.eep")).unwrap(), b"eeprom-data");
        assert_eq!(fs::read(target.join("game.sra")).unwrap(), b"sram");
        assert!(!target.join("nested/ignored.bin").exists());
        let before = signature(&source);
        fs::write(source.join("game.sra"), b"changed").unwrap();
        assert_ne!(signature(&source), before);
        let empty = root.path().join("empty");
        fs::create_dir_all(&empty).unwrap();
        assert_eq!(export_archive(&empty).unwrap(), archive(&[]));
    }

    #[test]
    fn rejects_malformed_or_unsafe_archives() {
        let root = tempfile::tempdir().unwrap();
        let path = root.path().join("bad.bin");
        let good = archive(&[("game.eep", b"data")]);
        assert_eq!(read_archive(&path).unwrap(), Vec::new());
        let mut cases = vec![
            b"NOTMAGIC\x00\x00\x00\x00".to_vec(),
            good[..10].to_vec(),
            good[..good.len() - 1].to_vec(),
            [good.as_slice(), b"extra"].concat(),
        ];
        let mut too_many = MAGIC.to_vec();
        too_many.extend_from_slice(&((MAX_FILES + 1) as u32).to_le_bytes());
        cases.push(too_many);
        cases.push(archive(&[("../escape", b"x")]));
        cases.push(archive(&[("game..eep", b"x")]));
        cases.push(archive(&[("/absolute", b"x")]));
        for (index, data) in cases.into_iter().enumerate() {
            fs::write(&path, data).unwrap();
            assert!(read_archive(&path).is_err(), "case {index} should fail");
        }
        let target = root.path().join("target");
        assert!(extract_archive(&[("../escape".into(), b"x".to_vec())], &target).is_err());
        assert!(!root.path().join("escape").exists());
        assert!(extract_archive(&[("ok.eep".into(), b"x".to_vec())], &target).is_ok());
        assert_eq!(fs::read(target.join("ok.eep")).unwrap(), b"x");
    }
}
