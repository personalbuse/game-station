"""Validate all 14 registered libretro descriptors with synthetic fixtures.

Runs bin/libretro-runner against bin/cores and temporary save/bios roots. No
user ROMs, saves or Controller data are touched. Run with python3 -I.
"""
import json
import os
import socket
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def make_roms(root: Path) -> dict[str, str]:
    # Minimal legal synthetic ROMs. They only need to boot and emit frames.
    nes = bytearray(16 + 0x4000 + 0x2000)
    nes[:16] = b"NES\x1a\x01\x01\x00\x00" + b"\0" * 8
    code = bytes([0x78, 0xD8, 0xA2, 0xFF, 0x9A, 0x4C, 0x05, 0x80])
    nes[16:16 + len(code)] = code
    prg = 16
    nes[prg + 0x3FFA:prg + 0x3FFC] = bytes([0x00, 0x80])
    nes[prg + 0x3FFC:prg + 0x3FFE] = bytes([0x00, 0x80])
    nes[prg + 0x3FFE:prg + 0x4000] = bytes([0x00, 0x80])
    (root / "test.nes").write_bytes(nes)

    # SNES 64 KiB LoROM.
    rom = bytearray(0x10000)
    snes_code = bytes([
        0x78, 0x18, 0xFB, 0xC2, 0x30, 0xA2, 0xFF, 0x1F, 0x9A, 0xE2, 0x20,
        0xA9, 0x0F, 0x8D, 0x00, 0x21, 0xA9, 0x00, 0x8D, 0x21, 0x21,
        0xA9, 0xFF, 0x8D, 0x22, 0x21, 0x8D, 0x22, 0x21,
        0xA9, 0x80, 0x8D, 0x15, 0x21, 0xA9, 0x00, 0x8D, 0x16, 0x21, 0x8D, 0x17, 0x21,
        0xA9, 0xFF, 0x8D, 0x18, 0x21, 0x8D, 0x19, 0x21,
        0xA9, 0x11, 0x8D, 0x2C, 0x21, 0x80, 0xFE,
    ])
    rom[:len(snes_code)] = snes_code
    rom[0x100] = 0x40
    rom[0x7FC0:0x7FC0 + 21] = b"GAME STATION TEST    "[:21]
    rom[0x7FD5:0x7FDC] = bytes([0x20, 0x00, 0x06, 0x00, 0x01, 0x33, 0x00])
    for off in (0x7FE4, 0x7FE6, 0x7FE8, 0x7FEA, 0x7FEE, 0x7FF4, 0x7FF6, 0x7FF8, 0x7FFA, 0x7FFE):
        table = 0x8100 if off in (0x7FEA, 0x7FEE, 0x7FFA, 0x7FFE) else 0x8000
        rom[off:off + 2] = struct.pack("<H", table)
    rom[0x7FFC:0x7FFE] = struct.pack("<H", 0x8000)
    rom[0x7FDC:0x7FE0] = b"\x00" * 4
    checksum = sum(rom) & 0xFFFF
    if checksum in (0, 0xFFFF):
        rom[0x7F00] = 1
        checksum = sum(rom) & 0xFFFF
    rom[0x7FDC:0x7FDE] = struct.pack("<H", (~checksum) & 0xFFFF)
    rom[0x7FDE:0x7FE0] = struct.pack("<H", checksum)
    (root / "test.sfc").write_bytes(rom)

    # GB/GBC 32 KiB.
    logo = bytes([
        0xCE, 0xED, 0x66, 0x66, 0xCC, 0x0D, 0x00, 0x0B, 0x03, 0x73, 0x00, 0x83,
        0x00, 0x0C, 0x00, 0x0D, 0x00, 0x08, 0x11, 0x1F, 0x88, 0x89, 0x00, 0x0E,
        0xDC, 0xCC, 0x6E, 0xE6, 0xDD, 0xDD, 0xD9, 0x99, 0xBB, 0xBB, 0x67, 0x63,
        0x6E, 0x0E, 0xEC, 0xCC, 0xDD, 0xDC, 0x99, 0x9F, 0xBB, 0xB9, 0x33, 0x3E,
    ])

    def make_gb(cgb: bool) -> bytes:
        gb = bytearray(0x8000)
        gb[0x104:0x134] = logo
        gb[0x134:0x13C] = b"TESTGAME"
        gb[0x143] = 0x80 if cgb else 0x00
        checksum = 0
        for value in gb[0x134:0x14D]:
            checksum = (checksum - value - 1) & 0xFF
        gb[0x14D] = checksum
        gb[0x14E:0x150] = struct.pack(">H", sum(gb) & 0xFFFF)
        gb[0x101:0x104] = bytes([0xC3, 0x50, 0x01])
        code = bytes([
            0xF3, 0x31, 0xFE, 0xFF, 0x3E, 0xE4, 0xE0, 0x47, 0x21, 0x00, 0x80,
            0x06, 0x10, 0x3E, 0xFF, 0x22, 0x05, 0x20, 0xFA, 0x3E, 0x91, 0xE0,
            0x40, 0x18, 0xFE,
        ])
        gb[0x150:0x150 + len(code)] = code
        return bytes(gb)

    (root / "test.gb").write_bytes(make_gb(False))
    (root / "test.gbc").write_bytes(make_gb(True))

    # GBA 64 KiB: ARM branch to 0xC0, then infinite loop.
    gba = bytearray(0x10000)
    gba[0:4] = bytes.fromhex("2e0000ea")
    gba[0xC0:0xC4] = bytes.fromhex("feffffea")
    (root / "test.gba").write_bytes(gba)

    # Genesis 64 KiB.
    md = bytearray(0x10000)
    md[0:4] = struct.pack(">I", 0x00FFFE00)
    md[4:8] = struct.pack(">I", 0x00000200)
    md[0x100:0x110] = b"SEGA MEGA DRIVE "
    md[0x110:0x120] = b"(C)GAMESTATION  "
    md[0x120:0x150] = b"TEST GENESIS ROM".ljust(48, b" ")
    md[0x150:0x180] = b"TEST GENESIS ROM".ljust(48, b" ")
    md[0x180:0x1A0] = b"GM 00000001-00000000".ljust(32, b" ")
    md[0x1A0:0x1A2] = struct.pack(">H", 0xFFFF)
    md[0x1A2:0x1A4] = struct.pack(">H", 0xFFFF)
    md[0x1A4:0x1A8] = b"J   "
    md[0x1F0:0x200] = b"JUE         "
    md_code = bytes.fromhex(
        "46FC2700" "41F900C00000" "41F900C00004" "32BC8004" "32BC8144"
        "32BC8230" "32BC8407" "32BC8700" "23FCC000000000C00004"
        "30BC0EEE" "60FE"
    )
    md[0x200:0x200 + len(md_code)] = md_code
    chk = sum(struct.unpack(">H", md[i:i + 2])[0] for i in range(0x200, len(md), 2)) & 0xFFFF
    md[0x18E:0x190] = struct.pack(">H", chk)
    (root / "test.md").write_bytes(md)

    # SMS / Game Gear 32 KiB Z80.
    def make_z80() -> bytes:
        z = bytearray(0x8000)
        z[0:4] = bytes([0xF3, 0xC3, 0x00, 0x01])
        z[0x7FF0:0x7FF8] = b"TMR SEGA"
        z[0x7FFA] = 0x4C
        code = bytearray()
        regs = {0: 0x36, 1: 0x40, 2: 0xFF, 5: 0xFF, 6: 0xFB, 7: 0x00, 10: 0xFF}
        for reg, value in regs.items():
            code += bytes([0x3E, value, 0xD3, 0xBF, 0x3E, 0x80 | reg, 0xD3, 0xBF])
        code += bytes([0x3E, 0x00, 0xD3, 0xBF, 0x3E, 0xC0, 0xD3, 0xBF])
        code += bytes([0x3E, 0x3F, 0xD3, 0xBE, 0x3E, 0x3F, 0xD3, 0xBE])
        code += bytes([0x3E, 0x00, 0xD3, 0xBF, 0x3E, 0x40, 0xD3, 0xBF])
        code += bytes([0x06, 0x20, 0x3E, 0xFF, 0xD3, 0xBE, 0x05, 0x20, 0xF9, 0x18, 0xFE])
        z[0x100:0x100 + len(code)] = code
        return bytes(z)

    (root / "test.sms").write_bytes(make_z80())
    (root / "test.gg").write_bytes(make_z80())

    pce = bytearray(0x8000)
    pce[0:2] = bytes([0x80, 0xFE])
    pce[0x1FFE:0x2000] = struct.pack("<H", 0xE000)
    (root / "test.pce").write_bytes(pce)

    ngp = bytearray(0x40000)
    ngp[0:16] = b"SNK CORPORATION "
    (root / "test.ngp").write_bytes(ngp)
    (root / "test.ngc").write_bytes(ngp)

    def make_ws() -> bytes:
        ws = bytearray(0x10000)
        ws[0:2] = bytes([0x80, 0xFE])
        ws[0xFFF0:0xFFFE] = b"\xEA\x00\x00\x00\x00" + b"TESTWS".ljust(9, b" ")
        ws[0xFFFE:0x10000] = struct.pack("<H", sum(ws[:0xFFFE]) & 0xFFFF)
        return bytes(ws)

    (root / "test.ws").write_bytes(make_ws())
    (root / "test.wsc").write_bytes(make_ws())

    # PS1 CUE/BIN: 200 empty MODE2/2352 sectors.
    (root / "test.bin").write_bytes(bytes(2352 * 200))
    (root / "test.cue").write_text(
        'FILE "test.bin" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n'
    )
    return {
        "nes": "test.nes", "snes": "test.sfc", "gb": "test.gb", "gbc": "test.gbc",
        "gba": "test.gba", "genesis": "test.md", "sms": "test.sms", "gg": "test.gg",
        "pce": "test.pce", "ngp": "test.ngp", "ngpc": "test.ngc", "ws": "test.ws",
        "wsc": "test.wsc", "ps1": "test.cue",
    }


CASES = [
    ("nes", "nestopia", "nestopia_libretro.so", "retropad", 2),
    ("snes", "bsnes", "bsnes_libretro.so", "retropad", 2),
    ("gb", "mgba-gb", "mgba_libretro.so", "retropad", 1),
    ("gbc", "mgba-gbc", "mgba_libretro.so", "retropad", 1),
    ("gba", "mgba", "mgba_libretro.so", "retropad", 1),
    ("genesis", "blastem", "blastem_libretro.so", "retropad", 2),
    ("sms", "gearsystem-sms", "gearsystem_libretro.so", "retropad", 2),
    ("gg", "gearsystem-gg", "gearsystem_libretro.so", "retropad", 1),
    ("pce", "beetle-pce", "mednafen_pce_fast_libretro.so", "retropad", 2),
    ("ngp", "beetle-ngp", "mednafen_ngp_libretro.so", "retropad", 1),
    ("ngpc", "beetle-ngpc", "mednafen_ngp_libretro.so", "retropad", 1),
    ("ws", "beetle-ws", "mednafen_wswan_libretro.so", "retropad", 1),
    ("wsc", "beetle-wsc", "mednafen_wswan_libretro.so", "retropad", 1),
    ("ps1", "beetle-psx", "mednafen_psx_libretro.so", "dual-analog", 2),
]


def validate(system: str, core_id: str, library: str, layout: str, players: int,
             rom: Path, fixtures: Path) -> dict:
    runner = ROOT / "bin/libretro-runner"
    with tempfile.TemporaryDirectory(prefix=f"gs-libretro-{system}-") as folder:
        tmp = Path(folder)
        sock = tmp / "sock"
        srv = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        srv.bind(str(sock))
        srv.listen(1)
        env = os.environ.copy()
        env.update(
            GS_CORE_LIBRARY=str(ROOT / "bin/cores" / library),
            GS_CORE_ID=core_id, GS_CORE_SYSTEM=system,
            GS_SYSTEM_DIR=str(fixtures), GS_SAVE_DIR=str(tmp),
            GS_PLAYERS=str(players), GS_INPUT_LAYOUT=layout, GS_JPEG_QUALITY="70",
        )
        log_path = tmp / "runner.log"
        log = log_path.open("wb")
        proc = subprocess.Popen(
            [str(runner), str(sock), str(rom), str(tmp / "battery")],
            env=env, stderr=log, stdout=subprocess.DEVNULL,
        )
        info = {"system": system, "core": core_id, "errors": []}
        try:
            srv.settimeout(20)
            conn, _ = srv.accept()

            def recv_packet(timeout: float):
                conn.settimeout(timeout)
                header = b""
                while len(header) < 5:
                    chunk = conn.recv(5 - len(header))
                    if not chunk:
                        raise EOFError("runner closed socket")
                    header += chunk
                tag = header[0:1]
                length = struct.unpack("<I", header[1:])[0]
                body = b""
                while len(body) < length:
                    chunk = conn.recv(length - len(body))
                    if not chunk:
                        raise EOFError("runner closed socket")
                    body += chunk
                return tag, body

            def command(tag: bytes, payload: bytes = b"", expect=(b"K", b"E", b"S", b"B"),
                        timeout: float = 8.0):
                conn.sendall(tag + struct.pack("<I", len(payload)) + payload)
                deadline = time.time() + timeout
                while time.time() < deadline:
                    packet_tag, body = recv_packet(max(0.1, min(0.5, deadline - time.time())))
                    if packet_tag == b"V":
                        info["video"] = [list(struct.unpack("<HH", body[5:9])), len(body)]
                        continue
                    if packet_tag == b"A":
                        info["audio_packets"] = info.get("audio_packets", 0) + 1
                        info["audio_rate"] = struct.unpack("<I", body[5:9])[0]
                        continue
                    if packet_tag == b"T":
                        info["fps"] = round(struct.unpack("<d", body[:8])[0], 2)
                        continue
                    if packet_tag == b"M":
                        info["disc"] = list(struct.unpack("<II", body))
                        continue
                    if packet_tag in expect:
                        return packet_tag, body
                raise TimeoutError(tag)

            tag, body = recv_packet(20)
            assert tag == b"R", (tag, body)
            info["ready"] = [tag.decode(), body.decode(errors="replace")[:80]]

            deadline = time.time() + 6
            frames = audio = 0
            jpeg_ok = True
            while time.time() < deadline:
                try:
                    tag, body = recv_packet(0.5)
                except socket.timeout:
                    continue
                if tag == b"V":
                    frames += 1
                    width, height = struct.unpack("<HH", body[5:9])
                    info["video"] = [width, height]
                    jpeg_ok = jpeg_ok and body[9:11] == b"\xff\xd8"
                    info["video_seq"] = struct.unpack("<I", body[1:5])[0]
                elif tag == b"A":
                    audio += 1
                    info["audio_rate"] = struct.unpack("<I", body[5:9])[0]
                    info["audio_samples"] = info.get("audio_samples", 0) + (len(body) - 9) // 4
                elif tag == b"T":
                    info["fps"] = round(struct.unpack("<d", body[:8])[0], 2)
                elif tag == b"M":
                    info["disc"] = list(struct.unpack("<II", body))
                elif tag == b"F":
                    info["errors"].append("F:" + body.decode(errors="replace")[:120])
                    break
                if frames >= 3 and audio >= 1:
                    break
            info.update(video_frames=frames, audio_packets_run=audio, jpeg_ok=jpeg_ok)
            if frames == 0:
                info["errors"].append("no video")
            if audio == 0:
                info["errors"].append("no audio")

            try:
                tag, body = command(b"S", expect=(b"S", b"E"))
                if tag == b"S":
                    info["state_bytes"] = len(body)
                    info["state_magic"] = body[:4].decode(errors="replace")
                    info["state_load"] = command(b"L", body, expect=(b"K", b"E"))[0].decode()
                else:
                    info["state_load"] = "save failed: " + body.decode(errors="replace")[:80]
            except Exception as error:
                info["errors"].append("state:" + repr(error))
            try:
                tag, body = command(b"B", expect=(b"B", b"E"))
                info["battery"] = [tag.decode(), len(body), body[:4].decode(errors="replace")]
            except Exception as error:
                info["errors"].append("battery:" + repr(error))
            try:
                info["pause"] = command(b"P", b"\x01", expect=(b"K", b"E"))[0].decode()
                info["resume"] = command(b"P", b"\x00", expect=(b"K", b"E"))[0].decode()
            except Exception as error:
                info["errors"].append("pause:" + repr(error))
            try:
                tag, body = command(b"X", expect=(b"B", b"E"))
                info["close_reply"] = tag.decode()
                info["close_save_bytes"] = len(body)
            except Exception as error:
                info["errors"].append("close:" + repr(error))
        except Exception as error:
            info["errors"].append("exception:" + repr(error))
        finally:
            try:
                returncode = proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()
                returncode = proc.wait()
            info["exit"] = returncode
            log.close()
            stderr = log_path.read_text(errors="replace")
            if returncode != 0 or stderr.strip():
                info["stderr"] = stderr[-600:]
            srv.close()
        return info


def main() -> int:
    only = set(sys.argv[1:])
    results = {}
    failed = False
    with tempfile.TemporaryDirectory(prefix="gs-libretro-fixtures-") as folder:
        fixtures = Path(folder)
        (fixtures / "bios").mkdir()
        roms = make_roms(fixtures)
        for system, core_id, library, layout, players in CASES:
            if only and system not in only:
                continue
            if not (ROOT / "bin/libretro-runner").is_file() or not (ROOT / "bin/cores" / library).is_file():
                raise SystemExit("Missing bin/libretro-runner or bin/cores; run ./build.sh")
            info = validate(system, core_id, library, layout, players,
                            fixtures / roms[system], fixtures)
            results[system] = info
            print(json.dumps(info, ensure_ascii=False), flush=True)
            if info["errors"]:
                failed = True
    if failed:
        return 1
    print(f"libretro descriptors PASS: {len(results)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
