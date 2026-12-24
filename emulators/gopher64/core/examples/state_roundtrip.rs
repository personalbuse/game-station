use gopher64_core::Core;
use sha2::{Digest, Sha256};

fn run(core: &mut Core, fields: usize) -> Vec<u8> {
    let mut hash = Sha256::new();
    for field in 0..fields {
        for port in 0..4 {
            let word = if (field & 8) != 0 { 0x0055_0080 } else { 0 };
            core.set_input(port, word);
        }
        core.run_frame().expect("execute VI field");
        hash.update(core.pc().to_le_bytes());
        hash.update(core.width().to_le_bytes());
        hash.update(core.height().to_le_bytes());
        hash.update(core.video_frame());
        hash.update(core.sample_rate().to_le_bytes());
        for sample in core.audio_samples() {
            hash.update(sample.to_le_bytes());
        }
    }
    hash.finalize().to_vec()
}
fn new_core(rom: &[u8], native: bool) -> Core {
    #[cfg(feature = "native-rdp")]
    if native {
        return Core::new_native(rom).unwrap();
    }
    assert!(!native, "Native renderer feature unavailable");
    Core::new(rom).unwrap()
}
fn main() {
    let mut args = std::env::args().skip(1);
    let rom = std::fs::read(args.next().expect("ROM path")).unwrap();
    let output = args.next().expect("State fixture output path");
    let native = args.next().as_deref() == Some("--native");
    let mut core = new_core(&rom, native);
    run(&mut core, 90);
    let pixels_at_save = core.video_frame();
    let snapshot = core.save_state().expect("save machine");
    std::fs::write(output, &snapshot).unwrap();
    let first = run(&mut core, 60);
    core.load_state(&snapshot).expect("restore machine");
    assert_eq!(pixels_at_save, core.video_frame());
    let second = run(&mut core, 60);
    assert_eq!(first, second);
    let pc = core.pc();
    let mut corrupt = snapshot.clone();
    *corrupt.last_mut().unwrap() ^= 1;
    assert!(core.load_state(&corrupt).is_err());
    assert!(core.load_state(&snapshot[..snapshot.len() - 1]).is_err());
    corrupt[9] = 2;
    assert!(core.load_state(&corrupt).is_err());
    assert_eq!(pc, core.pc());
    drop(core);
    let mut fresh = new_core(&rom, native);
    fresh.load_state(&snapshot).expect("reopen machine");
    assert_eq!(first, run(&mut fresh, 60));
    drop(fresh);
    let mut different = rom.clone();
    let last = different.len() - 1;
    different[last] ^= 1;
    let mut other = new_core(&different, native);
    assert!(other.load_state(&snapshot).is_err());
    let hash = first.iter().map(|b| format!("{b:02x}")).collect::<String>();
    println!("state_bytes={} replay_sha256={hash}", snapshot.len());
}
