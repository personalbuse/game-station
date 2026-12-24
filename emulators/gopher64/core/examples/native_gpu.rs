use gopher64_core::Core;
fn main() -> Result<(), Box<dyn std::error::Error>> {
    let args: Vec<_> = std::env::args().collect();
    let mut rom = std::fs::read(&args[1])?;
    match rom[..4] {
        [0x37, 0x80, 0x40, 0x12] => {
            for chunk in rom.chunks_exact_mut(2) {
                chunk.swap(0, 1)
            }
        }
        [0x40, 0x12, 0x37, 0x80] => {
            for chunk in rom.chunks_exact_mut(4) {
                chunk.reverse()
            }
        }
        _ => (),
    }
    let mut core = Core::new_native(&rom)?;
    let fields: usize = args[2].parse()?;
    let now = std::time::Instant::now();
    let mut lit = 0;
    for field in 0..fields {
        core.run_frame()?;
        if field % 100 == 99 || field == fields - 1 {
            lit = core
                .video_frame()
                .chunks_exact(4)
                .filter(|p| p[0] | p[1] | p[2] != 0)
                .count();
            eprintln!(
                "{} pc={:08x} {}x{} lit={} avg_ms={:.2}",
                field + 1,
                core.pc(),
                core.width(),
                core.height(),
                lit,
                1000. * now.elapsed().as_secs_f64() / (field + 1) as f64
            );
        }
        core.audio_samples();
    }
    if args.len() > 3 {
        let mut out = format!("P6\n{} {}\n255\n", core.width(), core.height()).into_bytes();
        for rgba in core.video_frame().chunks_exact(4) {
            out.extend(&rgba[..3])
        }
        std::fs::write(&args[3], out)?;
    }
    if lit == 0 {
        return Err("No visible frame in sample".into());
    }
    Ok(())
}
