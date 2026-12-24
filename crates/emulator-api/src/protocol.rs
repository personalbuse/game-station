//! Shared framing and media packet encoding for the runner IPC contract.
//!
//! This module is synchronous and dependency-free so both the native runners
//! and the async server supervisor can use the same byte-level contract.
use std::io::{self, Read, Write};

/// Maximum IPC packet accepted by the server and runners (64 MiB).
pub const MAX_PACKET: usize = 64 * 1024 * 1024;
pub const MAX_VIDEO_PACKET: usize = 8 * 1024 * 1024;
pub const MAX_AUDIO_PACKET: usize = 1024 * 1024;
pub const MAX_CONTROL_PACKET: usize = 2048;
pub const MAX_STATS_PACKET: usize = 20;
pub const HEADER_LEN: usize = 5;

/// Runner -> server event tags.
pub const TAG_READY: u8 = b'R';
pub const TAG_VIDEO: u8 = b'V';
pub const TAG_AUDIO: u8 = b'A';
pub const TAG_STATS: u8 = b'T';
pub const TAG_ACK: u8 = b'K';
pub const TAG_BATTERY: u8 = b'B';
pub const TAG_BATTERY_PERIODIC: u8 = b'b';
pub const TAG_STATE: u8 = b'S';
pub const TAG_DISC_INFO: u8 = b'M';
pub const TAG_ERROR: u8 = b'E';
pub const TAG_FATAL: u8 = b'F';

/// Server -> runner command tags.
pub const TAG_INPUT: u8 = b'I';
pub const TAG_RIGHT: u8 = b'J';
pub const TAG_PAUSE: u8 = b'P';
pub const TAG_LOAD_STATE: u8 = b'L';
pub const TAG_DISC: u8 = b'D';
pub const TAG_STOP: u8 = b'X';

/// Fixed media headers embedded in forwarded binary packets.
pub const VIDEO_PACKET_TYPE: u8 = 1;
pub const AUDIO_PACKET_TYPE: u8 = 2;
pub const MEDIA_HEADER_LEN: usize = 9;

pub const JPEG_QUALITY_DEFAULT: u8 = 82;
pub const JPEG_QUALITY_MIN: u8 = 40;
pub const JPEG_QUALITY_MAX: u8 = 95;

/// Web Audio-compatible PCM rates. Gopher64 can report rates as low as
/// 4 kHz, but browsers reject AudioBuffers below 8 kHz, so the shared contract
/// only emits rates both runners and clients can play.
pub const AUDIO_RATE_MIN: u32 = 8_000;
pub const AUDIO_RATE_MAX: u32 = 192_000;

/// Payload bound for a runner event tag. Commands are limited separately by
/// length checks in each handler.
pub const fn receiver_bound(tag: u8) -> usize {
    match tag {
        TAG_VIDEO => MAX_VIDEO_PACKET,
        TAG_AUDIO => MAX_AUDIO_PACKET,
        TAG_BATTERY | TAG_BATTERY_PERIODIC | TAG_STATE => MAX_PACKET,
        TAG_STATS => MAX_STATS_PACKET,
        _ => MAX_CONTROL_PACKET,
    }
}

pub fn encode_header(tag: u8, len: usize) -> io::Result<[u8; HEADER_LEN]> {
    if len > MAX_PACKET {
        return Err(io::Error::new(
            io::ErrorKind::InvalidData,
            "Oversized IPC packet",
        ));
    }
    let mut header = [0u8; HEADER_LEN];
    header[0] = tag;
    header[1..].copy_from_slice(&(len as u32).to_le_bytes());
    Ok(header)
}

pub fn decode_header(header: &[u8; HEADER_LEN]) -> io::Result<(u8, usize)> {
    let len = u32::from_le_bytes(header[1..].try_into().unwrap()) as usize;
    if len > MAX_PACKET {
        return Err(io::Error::new(
            io::ErrorKind::InvalidData,
            "Oversized IPC packet",
        ));
    }
    Ok((header[0], len))
}

/// Read one framed packet synchronously. Partial reads and oversized payloads
/// are rejected by `read_exact` / `decode_header`.
pub fn read_packet(reader: &mut (impl Read + ?Sized), max: usize) -> io::Result<(u8, Vec<u8>)> {
    let mut header = [0u8; HEADER_LEN];
    reader.read_exact(&mut header)?;
    let (tag, len) = decode_header(&header)?;
    if len > max {
        return Err(io::Error::new(
            io::ErrorKind::InvalidData,
            "Oversized IPC packet",
        ));
    }
    let mut body = vec![0u8; len];
    reader.read_exact(&mut body)?;
    Ok((tag, body))
}

pub fn write_packet(writer: &mut (impl Write + ?Sized), tag: u8, payload: &[u8]) -> io::Result<()> {
    let header = encode_header(tag, payload.len())?;
    writer.write_all(&header)?;
    writer.write_all(payload)
}

/// Four packed input words (16 bytes, little-endian) used by IPC `I`.
pub fn decode_four_words(bytes: &[u8]) -> Option<[u32; 4]> {
    (bytes.len() == 16).then(|| {
        std::array::from_fn(|port| {
            u32::from_le_bytes(bytes[port * 4..port * 4 + 4].try_into().unwrap())
        })
    })
}

/// Four right-stick pairs (8 bytes, little-endian) used by IPC `J`.
pub fn decode_right_sticks(bytes: &[u8]) -> Option<[u16; 4]> {
    (bytes.len() == 8).then(|| {
        std::array::from_fn(|port| u16::from_le_bytes([bytes[port * 2], bytes[port * 2 + 1]]))
    })
}

pub fn encode_words(words: &[u32; 4]) -> [u8; 16] {
    let mut out = [0u8; 16];
    for (i, word) in words.iter().enumerate() {
        out[i * 4..i * 4 + 4].copy_from_slice(&word.to_le_bytes());
    }
    out
}

pub fn encode_right_sticks(right: &[u16; 4]) -> [u8; 8] {
    let mut out = [0u8; 8];
    for (i, value) in right.iter().enumerate() {
        out[i * 2..i * 2 + 2].copy_from_slice(&value.to_le_bytes());
    }
    out
}

/// Header forwarded to browsers for a JPEG video frame.
pub fn video_header(sequence: u32, width: u16, height: u16) -> [u8; MEDIA_HEADER_LEN] {
    let mut header = [0u8; MEDIA_HEADER_LEN];
    header[0] = VIDEO_PACKET_TYPE;
    header[1..5].copy_from_slice(&sequence.to_le_bytes());
    header[5..7].copy_from_slice(&width.to_le_bytes());
    header[7..9].copy_from_slice(&height.to_le_bytes());
    header
}

/// Header forwarded to browsers for a PCM16 stereo audio packet.
pub fn audio_header(sequence: u32, rate: u32) -> [u8; MEDIA_HEADER_LEN] {
    let mut header = [0u8; MEDIA_HEADER_LEN];
    header[0] = AUDIO_PACKET_TYPE;
    header[1..5].copy_from_slice(&sequence.to_le_bytes());
    header[5..9].copy_from_slice(&rate.to_le_bytes());
    header
}

pub fn valid_audio(rate: u32, samples_len: usize) -> bool {
    (AUDIO_RATE_MIN..=AUDIO_RATE_MAX).contains(&rate)
        && samples_len > 0
        && samples_len.is_multiple_of(2)
}

/// Append the 9-byte audio header followed by interleaved stereo i16 LE PCM.
pub fn append_audio_packet(out: &mut Vec<u8>, sequence: u32, rate: u32, samples: &[i16]) {
    out.extend_from_slice(&audio_header(sequence, rate));
    for sample in samples {
        out.extend_from_slice(&sample.to_le_bytes());
    }
}

pub fn clamp_jpeg_quality(value: u8) -> u8 {
    value.clamp(JPEG_QUALITY_MIN, JPEG_QUALITY_MAX)
}

/// Read `GS_JPEG_QUALITY` once per process, defaulting to 82 and clamping to
/// the documented 40..=95 range.
pub fn env_jpeg_quality() -> u8 {
    std::env::var("GS_JPEG_QUALITY")
        .ok()
        .and_then(|value| value.parse::<u8>().ok())
        .map(clamp_jpeg_quality)
        .unwrap_or(JPEG_QUALITY_DEFAULT)
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    #[test]
    fn header_and_packet_bytes_are_stable() {
        assert_eq!(
            encode_header(TAG_VIDEO, 0x01020304).unwrap(),
            [b'V', 4, 3, 2, 1]
        );
        assert_eq!(
            encode_header(TAG_AUDIO, 9).unwrap(),
            [b'A', 9, 0, 0, 0]
        );
        assert!(encode_header(TAG_STATE, MAX_PACKET + 1).is_err());
        let mut stream = Vec::new();
        write_packet(&mut stream, TAG_INPUT, &[1, 2, 3]).unwrap();
        assert_eq!(stream, [b'I', 3, 0, 0, 0, 1, 2, 3]);
        let mut cursor = Cursor::new(stream);
        assert_eq!(read_packet(&mut cursor, MAX_PACKET).unwrap(), (TAG_INPUT, vec![1, 2, 3]));
    }

    #[test]
    fn partial_and_oversized_packets_are_rejected() {
        let mut partial = Cursor::new(vec![b'I', 16, 0, 0, 0, 1, 2]);
        assert_eq!(
            read_packet(&mut partial, MAX_PACKET).unwrap_err().kind(),
            io::ErrorKind::UnexpectedEof
        );
        let mut header = [0u8; HEADER_LEN];
        header[0] = TAG_VIDEO;
        header[1..].copy_from_slice(&((MAX_PACKET as u32) + 1).to_le_bytes());
        assert_eq!(
            decode_header(&header).unwrap_err().kind(),
            io::ErrorKind::InvalidData
        );
        let mut oversized = Cursor::new([b'V', 9, 0, 0, 0, 0][..].to_vec());
        assert_eq!(
            read_packet(&mut oversized, 8).unwrap_err().kind(),
            io::ErrorKind::InvalidData
        );
        assert_eq!(decode_header(&[b'V', 0, 0, 0, 0]).unwrap(), (TAG_VIDEO, 0));
    }

    #[test]
    fn media_headers_match_browser_contract() {
        assert_eq!(
            video_header(0x01020304, 320, 240),
            [1, 4, 3, 2, 1, 0x40, 0x01, 0xf0, 0x00]
        );
        assert_eq!(
            audio_header(7, 48000),
            [2, 7, 0, 0, 0, 0x80, 0xbb, 0, 0]
        );
        let mut packet = Vec::with_capacity(13);
        append_audio_packet(&mut packet, 1, 48000, &[0x1234, -2]);
        assert_eq!(packet[..9], audio_header(1, 48000));
        assert_eq!(&packet[9..], &[0x34, 0x12, 0xfe, 0xff]);
        assert!(valid_audio(48000, 4));
        assert!(!valid_audio(4000, 4));
        assert!(!valid_audio(48000, 0));
        assert!(!valid_audio(48000, 3));
    }

    #[test]
    fn input_words_roundtrip_and_limits() {
        let words = [0x01020304, 5, 6, 0xffffffff];
        assert_eq!(decode_four_words(&encode_words(&words)), Some(words));
        assert_eq!(decode_four_words(&[0; 15]), None);
        assert_eq!(decode_four_words(&[0; 17]), None);
        let right = [0x0102, 3, 4, 0xffff];
        assert_eq!(
            decode_right_sticks(&encode_right_sticks(&right)),
            Some(right)
        );
        assert_eq!(decode_right_sticks(&[0; 7]), None);
        assert_eq!(decode_right_sticks(&[0; 9]), None);
    }

    #[test]
    fn receiver_bounds_match_protocol() {
        assert_eq!(receiver_bound(TAG_VIDEO), MAX_VIDEO_PACKET);
        assert_eq!(receiver_bound(TAG_AUDIO), MAX_AUDIO_PACKET);
        assert_eq!(receiver_bound(TAG_BATTERY), MAX_PACKET);
        assert_eq!(receiver_bound(TAG_BATTERY_PERIODIC), MAX_PACKET);
        assert_eq!(receiver_bound(TAG_STATE), MAX_PACKET);
        assert_eq!(receiver_bound(TAG_STATS), 20);
        assert_eq!(receiver_bound(TAG_READY), 2048);
        assert_eq!(receiver_bound(TAG_ERROR), 2048);
    }

    #[test]
    fn jpeg_quality_defaults_and_clamps() {
        assert_eq!(clamp_jpeg_quality(0), 40);
        assert_eq!(clamp_jpeg_quality(82), 82);
        assert_eq!(clamp_jpeg_quality(255), 95);
    }
}
