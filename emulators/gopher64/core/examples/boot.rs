use gopher64_core::Core;
fn main() {
    let mut args = std::env::args().skip(1);
    let rom = std::fs::read(args.next().unwrap()).unwrap();
    let mut core = Core::new(&rom).unwrap();
    let frames = args.next().unwrap().parse::<usize>().unwrap();
    let mut pcm = 0u32;
    let mut count = 0;
    for frame in 1..=frames {
        for (port, word) in [0x00550080, 0x00ab0000, 0x55000010, 0xab000020]
            .into_iter()
            .enumerate()
        {
            core.set_input(port, if (80..110).contains(&frame) { word } else { 0 });
        }
        core.run_frame().unwrap();
        let audio = core.audio_samples();
        count += audio.len();
        for sample in audio {
            pcm = pcm.wrapping_mul(31).wrapping_add(sample as u32);
        }
        let pixels = core.video_frame();
        if frame == frames || frame % 10 == 0 {
            let hash = pixels
                .iter()
                .fold(0u32, |h, &b| h.wrapping_mul(31).wrapping_add(b as u32));
            let lit = pixels
                .chunks_exact(4)
                .filter(|p| p[0] != 0 || p[1] != 0 || p[2] != 0)
                .count();
            println!(
                "{frame} pc={:08x} {}x{} lit={lit} hash={hash:08x} samples={count} pcm={pcm:08x} rate={} missing={}",
                core.pc(),
                core.width(),
                core.height(),
                core.sample_rate(),
                core.unsupported_primitives()
            );
        }
    }
}
