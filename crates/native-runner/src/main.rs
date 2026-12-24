//! Native Gopher64 process. Guest failures are confined to this process.
//! The server supplies a private Unix socket rather than using stdout for IPC.
//! Each packet consists of a tag, a little-endian u32 length, and payload bytes.
use emulator_api::protocol::{
    self, TAG_ACK, TAG_AUDIO, TAG_BATTERY, TAG_BATTERY_PERIODIC, TAG_ERROR, TAG_FATAL, TAG_INPUT,
    TAG_LOAD_STATE, TAG_PAUSE, TAG_READY, TAG_RIGHT, TAG_STATE, TAG_STATS, TAG_STOP, TAG_VIDEO,
};
// Gopher64's software CPU loop is sensitive to code alignment on older Intel
// CPUs (for example Ivy Bridge). Keep the core layout aligned like the
// baseline binary; removing this 48-byte pad slows `run_frame` by about 17%.
#[used]
#[unsafe(link_section = ".text")]
static GS_CORE_LAYOUT_PAD: [u8; 48] = [0x90; 48];

use gopher64_core::Core;
use jpeg_encoder::{ColorType, Encoder};
use std::{
    env, fs, io,
    os::unix::net::UnixStream,
    path::Path,
    sync::mpsc,
    thread,
    time::{Duration, Instant},
};

fn send(socket: &mut UnixStream, tag: u8, payload: &[u8]) -> io::Result<()> {
    protocol::write_packet(socket, tag, payload)
}

fn load_core(path: &Path) -> Result<(Core, &'static str), String> {
    let rom = fs::read(path).map_err(|e| e.to_string())?;
    #[cfg(feature = "native-rdp")]
    if env::var("GS_RENDERER").as_deref() != Ok("software") {
        match Core::new_native(&rom) {
            Ok(core) => return Ok((core, "vulkan")),
            Err(error) => {
                if env::var("GS_RENDERER").as_deref() == Ok("vulkan") {
                    return Err(error);
                }
                eprintln!(
                    "WebGPU/Vulkan native renderer unavailable: {error}; using limited software renderer"
                );
            }
        }
    }
    Core::new(&rom).map(|core| (core, "software"))
}

fn emit_frame(
    core: &mut Core,
    socket: &mut UnixStream,
    sequence: u32,
    jpeg_quality: u8,
    frame: &mut Vec<u8>,
    audio: &mut Vec<u8>,
) -> Result<(), String> {
    let width = core.width();
    let height = core.height();
    if width != 0 && height != 0 && width <= 2048 && height <= 2048 {
        let rgba = core.video_frame();
        if rgba.len() != width as usize * height as usize * 4 {
            return Err("Tamaño de fotograma incorrecto".into());
        }
        frame.clear();
        frame.extend_from_slice(&protocol::video_header(
            sequence,
            width as u16,
            height as u16,
        ));
        Encoder::new(&mut *frame, jpeg_quality)
            .encode(&rgba, width as u16, height as u16, ColorType::Rgba)
            .map_err(|err| err.to_string())?;
        protocol::write_packet(socket, TAG_VIDEO, frame).map_err(|err| err.to_string())?;
    }
    let rate = core.sample_rate();
    let samples = core.audio_samples();
    if protocol::valid_audio(rate, samples.len()) {
        audio.clear();
        protocol::append_audio_packet(audio, sequence, rate, &samples);
        protocol::write_packet(socket, TAG_AUDIO, audio).map_err(|err| err.to_string())?;
    }
    Ok(())
}

fn emulation_loop(socket: &mut UnixStream, rom: &Path, battery: &Path) -> Result<(), String> {
    let (mut core, renderer) = load_core(rom)?;
    if battery.exists() {
        core.import_save(&fs::read(battery).map_err(|err| err.to_string())?)?;
    }
    let mut reader = socket.try_clone().map_err(|err| err.to_string())?;
    let (commands, receiver) = mpsc::sync_channel(32);
    thread::spawn(move || {
        while let Ok(packet) = protocol::read_packet(&mut reader, protocol::MAX_PACKET) {
            if commands.send(packet).is_err() {
                break;
            }
        }
    });
    let send = |socket: &mut UnixStream, tag, bytes: &[u8]| {
        send(socket, tag, bytes).map_err(|err| err.to_string())
    };
    send(socket, TAG_READY, renderer.as_bytes())?;
    let period = Duration::from_secs_f64(if core.pal() { 1.0 / 50.0 } else { 1.0 / 60.0 });
    let mut deadline = Instant::now();
    let mut last_report = deadline;
    let mut last_save = deadline;
    let mut frames = 0u32;
    let mut total = 0.0;
    let mut sequence = 0u32;
    let mut paused = false;
    let jpeg_quality = protocol::env_jpeg_quality();
    let mut frame = Vec::with_capacity(16 * 1024);
    let mut audio = Vec::with_capacity(16 * 1024);
    let mut input_burst = 0u8;

    loop {
        // Process control messages at a frame boundary. Input bursts are
        // bounded so sustained state updates cannot starve run_frame.
        let wait = if paused {
            Duration::from_millis(100)
        } else {
            deadline.saturating_duration_since(Instant::now())
        };
        match receiver.recv_timeout(wait) {
            Ok((tag, bytes)) => {
                match tag {
                    TAG_INPUT => {
                        if let Some(inputs) = protocol::decode_four_words(&bytes) {
                            for (port, input) in inputs.into_iter().enumerate() {
                                core.set_input(port, input);
                            }
                        }
                    }
                    TAG_RIGHT if bytes.len() == 8 => {}
                    TAG_PAUSE if bytes.len() == 1 => {
                        paused = bytes[0] != 0;
                        deadline = Instant::now();
                        frames = 0;
                        total = 0.0;
                        last_report = deadline;
                        send(socket, TAG_ACK, &[])?;
                    }
                    TAG_BATTERY => send(socket, TAG_BATTERY, &core.export_save())?,
                    TAG_STATE => match core.save_state() {
                        Ok(bytes) => send(socket, TAG_STATE, &bytes)?,
                        Err(error) => send(socket, TAG_ERROR, error.as_bytes())?,
                    },
                    TAG_LOAD_STATE => match core.load_state(&bytes) {
                        Ok(()) => {
                            send(socket, TAG_ACK, &[])?;
                            emit_frame(
                                &mut core,
                                socket,
                                sequence,
                                jpeg_quality,
                                &mut frame,
                                &mut audio,
                            )?;
                        }
                        Err(error) => send(socket, TAG_ERROR, error.as_bytes())?,
                    },
                    TAG_STOP => {
                        send(socket, TAG_BATTERY, &core.export_save())?;
                        return Ok(());
                    }
                    _ => send(socket, TAG_ERROR, b"Unknown emulator command")?,
                }
                if tag == TAG_INPUT {
                    input_burst = input_burst.saturating_add(1);
                    if input_burst < 4 {
                        continue;
                    }
                } else {
                    continue;
                }
            }
            Err(mpsc::RecvTimeoutError::Disconnected) => return Ok(()),
            Err(mpsc::RecvTimeoutError::Timeout) if paused => continue,
            Err(mpsc::RecvTimeoutError::Timeout) => (),
        }
        input_burst = 0;
        let start = Instant::now();
        core.run_frame()?;
        let frame_ms = start.elapsed().as_secs_f64() * 1000.0;
        sequence = sequence.wrapping_add(1);
        // Encode once per frame for all viewers. Output pacing remains native.
        emit_frame(
            &mut core,
            socket,
            sequence,
            jpeg_quality,
            &mut frame,
            &mut audio,
        )?;
        frames += 1;
        total += frame_ms;
        let now = Instant::now();
        let since_report = now.duration_since(last_report);
        if since_report >= Duration::from_secs(1) {
            let mut report = Vec::with_capacity(20);
            report.extend((frames as f64 / since_report.as_secs_f64()).to_le_bytes());
            report.extend((total / frames as f64).to_le_bytes());
            report.extend(core.unsupported_primitives().to_le_bytes());
            send(socket, TAG_STATS, &report)?;
            last_report = now;
            total = 0.0;
            frames = 0;
        }
        if now.duration_since(last_save) >= Duration::from_secs(3) {
            if core.save_dirty() {
                send(socket, TAG_BATTERY_PERIODIC, &core.export_save())?;
            }
            last_save = now;
        }
        // Avoid a long catch-up burst after heavy guest work.
        deadline = (deadline + period).max(now);
    }
}

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let args: Vec<_> = env::args_os().collect();
    if args.len() != 4 {
        return Err("Usage: native-runner SOCKET ROM BATTERY".into());
    }
    let mut socket = UnixStream::connect(&args[1])?;
    socket.set_write_timeout(Some(Duration::from_secs(3)))?;
    // Return a diagnostic if initialization or emulation failed. A panic or
    // native driver abort instead closes the socket and the server recovers.
    if let Err(error) = emulation_loop(&mut socket, Path::new(&args[2]), Path::new(&args[3])) {
        let _ = send(&mut socket, TAG_FATAL, error.as_bytes());
        return Err(error.into());
    }
    Ok(())
}
