use axum::{
    body::{Body, to_bytes},
    http::{Request, StatusCode},
};
use controller_bridge::Bridge;
use flate2::{Compression, write::DeflateEncoder};
use std::io::Write;
use tower::ServiceExt;

fn zip(entries: &[(&str, &[u8])]) -> Vec<u8> {
    let mut out = Vec::new();
    let mut central = Vec::new();
    for (name, data) in entries {
        let mut encoder = DeflateEncoder::new(Vec::new(), Compression::default());
        encoder.write_all(data).unwrap();
        let payload = encoder.finish().unwrap();
        let mut crc = flate2::Crc::new();
        crc.update(data);
        let offset = out.len() as u32;
        out.extend_from_slice(b"PK\x03\x04");
        out.extend_from_slice(&20u16.to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes());
        out.extend_from_slice(&8u16.to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes());
        out.extend_from_slice(&crc.sum().to_le_bytes());
        out.extend_from_slice(&(payload.len() as u32).to_le_bytes());
        out.extend_from_slice(&(data.len() as u32).to_le_bytes());
        out.extend_from_slice(&(name.len() as u16).to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes());
        out.extend_from_slice(name.as_bytes());
        out.extend_from_slice(&payload);
        central.extend_from_slice(b"PK\x01\x02");
        central.extend_from_slice(&0x031eu16.to_le_bytes());
        central.extend_from_slice(&20u16.to_le_bytes());
        central.extend_from_slice(&0u16.to_le_bytes());
        central.extend_from_slice(&8u16.to_le_bytes());
        central.extend_from_slice(&0u16.to_le_bytes());
        central.extend_from_slice(&0u16.to_le_bytes());
        central.extend_from_slice(&crc.sum().to_le_bytes());
        central.extend_from_slice(&(payload.len() as u32).to_le_bytes());
        central.extend_from_slice(&(data.len() as u32).to_le_bytes());
        central.extend_from_slice(&(name.len() as u16).to_le_bytes());
        central.extend_from_slice(&0u16.to_le_bytes());
        central.extend_from_slice(&0u16.to_le_bytes());
        central.extend_from_slice(&0u16.to_le_bytes());
        central.extend_from_slice(&0u16.to_le_bytes());
        central.extend_from_slice(&(0o100644u32 << 16).to_le_bytes());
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

fn nes_fixture() -> Vec<u8> {
    let mut rom = vec![0u8; 16 + 16384];
    rom[..4].copy_from_slice(b"NES\x1a");
    rom[4] = 1;
    rom
}
fn gba_fixture() -> Vec<u8> {
    const LOGO: [u8; 16] = [
        0x24, 0xff, 0xae, 0x51, 0x69, 0x9a, 0xa2, 0x21, 0x3d, 0x84, 0x82, 0x0a, 0x84, 0xe4, 0x09,
        0xad,
    ];
    let mut rom = vec![0u8; 192];
    rom[3] = 0xea;
    rom[4..20].copy_from_slice(&LOGO);
    let mut sum = 0u8;
    for b in &rom[0xa0..=0xbc] {
        sum = sum.wrapping_add(*b);
    }
    rom[0xbd] = !sum;
    rom
}
fn cue(disc: u8) -> (String, Vec<u8>, Vec<u8>) {
    let name = format!("disc{disc}");
    let text = format!("FILE \"{name}.bin\" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n");
    let mut bin = vec![disc; 2352 * 8];
    bin[..16].copy_from_slice(b"SYNTHETIC-TEST!!");
    (name, text.into_bytes(), bin)
}

#[tokio::test]
async fn archive_upload_imports_roms_and_ps1_packages() {
    let dir = tempfile::tempdir().unwrap();
    let bridge = Bridge::new("unused".into(), dir.path().join("config"), 0);
    let app = server::router(dir.path().into(), bridge, 8787).unwrap();
    const HOST: &str = "127.0.0.1:8787";
    const ORIGIN: &str = "http://127.0.0.1:8787";
    let (n1, c1, b1) = cue(1);
    let (n2, c2, b2) = cue(2);
    let m3u = format!("{n1}.cue\n{n2}.cue\n").into_bytes();
    let nes = nes_fixture();
    let gba = gba_fixture();
    let broken = b"FILE \"missing.bin\" BINARY\nTRACK 01 MODE2/2352\n";
    let entries: Vec<(&str, &[u8])> = vec![
        ("bundle/readme.txt", b"not a ROM"),
        ("bundle/game.nes", &nes),
        ("bundle/gba/adv.gba", &gba),
        ("bundle/single/disc.cue", b"FILE \"single.bin\" BINARY\nTRACK 01 MODE2/2352\nINDEX 01 00:00:00\n"),
        ("bundle/single/single.bin", &[]),
        ("bundle/multi/collection.m3u", &m3u),
        ("bundle/multi/disc1.cue", &c1),
        ("bundle/multi/disc1.bin", &b1),
        ("bundle/multi/disc2.cue", &c2),
        ("bundle/multi/disc2.bin", &b2),
        ("bundle/broken.cue", broken),
    ];
    // Fill the synthetic single-disc BIN with bytes.
    let mut owned: Vec<(String, Vec<u8>)> = entries
        .iter()
        .map(|(n, d)| (n.to_string(), d.to_vec()))
        .collect();
    for (name, data) in &mut owned {
        if name.ends_with("single.bin") {
            *data = vec![3u8; 2352 * 8];
        }
    }
    let refs: Vec<(&str, &[u8])> = owned.iter().map(|(n, d)| (n.as_str(), d.as_slice())).collect();
    let archive = zip(&refs);
    let request = Request::builder()
        .method("POST")
        .uri("/api/import-archive/pack.zip")
        .header("host", HOST)
        .header("origin", ORIGIN)
        .body(Body::from(archive.clone()))
        .unwrap();
    let response = app.clone().oneshot(request).await.unwrap();
    assert_eq!(response.status(), StatusCode::OK);
    let report: serde_json::Value =
        serde_json::from_slice(&to_bytes(response.into_body(), 1024 * 1024).await.unwrap()).unwrap();
    assert_eq!(report["imported"].as_array().unwrap().len(), 4, "{report}");
    assert_eq!(report["failed"].as_array().unwrap().len(), 1, "{report}");
    assert!(report["failed"][0]["name"].as_str().unwrap().contains("broken.cue"));

    // The same archive is deduplicated, including multi-disc packages.
    let request = Request::builder()
        .method("POST")
        .uri("/api/import-archive/pack.zip")
        .header("host", HOST)
        .header("origin", ORIGIN)
        .body(Body::from(archive))
        .unwrap();
    let response = app.clone().oneshot(request).await.unwrap();
    assert_eq!(response.status(), StatusCode::OK);
    let report: serde_json::Value =
        serde_json::from_slice(&to_bytes(response.into_body(), 1024 * 1024).await.unwrap()).unwrap();
    assert_eq!(report["imported"].as_array().unwrap().len(), 0, "{report}");
    assert_eq!(report["duplicates"].as_array().unwrap().len(), 4, "{report}");

    let request = Request::builder()
        .uri("/api/games")
        .header("host", HOST)
        .body(Body::empty())
        .unwrap();
    let response = app.clone().oneshot(request).await.unwrap();
    assert_eq!(response.status(), StatusCode::OK);
    let games: Vec<serde_json::Value> =
        serde_json::from_slice(&to_bytes(response.into_body(), 1024 * 1024).await.unwrap()).unwrap();
    assert_eq!(games.len(), 4, "{games:?}");
    let nes_game = games.iter().find(|g| g["system"] == "nes").unwrap();
    let gba_game = games.iter().find(|g| g["system"] == "gba").unwrap();
    let cue_game = games.iter().find(|g| g["system"] == "ps1" && g["name"] == "disc").unwrap();
    let m3u_game = games.iter().find(|g| g["system"] == "ps1" && g["name"] == "collection").unwrap();
    for game in [nes_game, gba_game, cue_game, m3u_game] {
        let id = game["id"].as_str().unwrap();
        let request = Request::builder()
            .uri(format!("/api/rom/{id}"))
            .header("host", HOST)
            .body(Body::empty())
            .unwrap();
        let response = app.clone().oneshot(request).await.unwrap();
        if game["system"] == "ps1" {
            assert_eq!(response.status(), StatusCode::BAD_REQUEST);
        } else {
            assert_eq!(response.status(), StatusCode::OK);
            let bytes = to_bytes(response.into_body(), 1024 * 1024).await.unwrap();
            assert_eq!(&bytes[..], if game["system"] == "nes" { nes.as_slice() } else { gba.as_slice() });
        }
    }
    // Multi-disc package keeps its playlist and all component discs together.
    let multi_dir = std::fs::read_dir(dir.path().join("ROMS/PS1"))
        .unwrap()
        .map(|e| e.unwrap().path())
        .find(|p| p.is_dir() && p.join("collection.m3u").is_file())
        .unwrap();
    for file in ["collection.m3u", "disc1.cue", "disc1.bin", "disc2.cue", "disc2.bin"] {
        assert!(multi_dir.join(file).is_file(), "missing {file}");
    }
    // No staging or upload leftovers remain beside the library folders.
    for entry in std::fs::read_dir(dir.path().join("ROMS")).unwrap() {
        let name = entry.unwrap().file_name().to_string_lossy().into_owned();
        assert!(!name.starts_with('.'), "leftover {name}");
    }
}

#[tokio::test]
async fn archive_upload_rejects_unsafe_zip_and_bad_name() {
    let dir = tempfile::tempdir().unwrap();
    let bridge = Bridge::new("unused".into(), dir.path().join("config"), 0);
    let app = server::router(dir.path().into(), bridge, 8787).unwrap();
    const HOST: &str = "127.0.0.1:8787";
    const ORIGIN: &str = "http://127.0.0.1:8787";
    let archive = zip(&[("../evil.nes", &nes_fixture())]);
    let request = Request::builder()
        .method("POST")
        .uri("/api/import-archive/pack.zip")
        .header("host", HOST)
        .header("origin", ORIGIN)
        .body(Body::from(archive))
        .unwrap();
    let response = app.clone().oneshot(request).await.unwrap();
    assert_eq!(response.status(), StatusCode::BAD_REQUEST);
    let body = to_bytes(response.into_body(), 4096).await.unwrap();
    assert!(String::from_utf8_lossy(&body).contains("Ruta interna"));
    for name in ["pack.tar", "bad%2Fname.zip", "..zip"] {
        let request = Request::builder()
            .method("POST")
            .uri(format!("/api/import-archive/{name}"))
            .header("host", HOST)
            .header("origin", ORIGIN)
            .body(Body::from("not a zip"))
            .unwrap();
        let response = app.clone().oneshot(request).await.unwrap();
        assert_eq!(response.status(), StatusCode::BAD_REQUEST, "{name}");
    }
}
