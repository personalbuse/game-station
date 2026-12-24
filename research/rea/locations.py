"""Recover candidate source paths from this exact shipped ELF.

A Rust panic Location record contains a pointer, source-path length, line and
column. RIP-relative LEA candidates are associated with unwind FDE ranges. A
path reference is a hint to the containing or inlined function, never a symbol.
"""
from pathlib import Path
import argparse
import bisect
import hashlib
import re
import struct
import subprocess

SHA256 = "e2664b91efaac4ea344a658426b7c84a4af35353b029b2d769679b6cd3318c85"

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--frames", type=Path)
    args = parser.parse_args()
    data = args.elf.read_bytes()
    if hashlib.sha256(data).hexdigest() != SHA256:
        raise SystemExit("Unknown ELF; offsets are tied to Flatpak v1.2.6")
    locations = {}
    # .rela.dyn contains 92272 Elf64_Rela records. RW segment mapping is
    # linked virtual address - 0x2000. Only R_X86_64_RELATIVE (type 8)
    # relocations in that segment can be Location records.
    for offset in range(0x7170, 0x7170 + 92272 * 24, 24):
        pointer, kind, addend = struct.unpack_from("<QQq", data, offset)
        if kind != 8 or not 0x3ee2140 <= pointer < 0x406bef0:
            continue
        length, line, column = struct.unpack_from("<QII", data, pointer - 0x2000 + 8)
        if length > 96 or not 0 < line < 10000 or not 0 <= addend < len(data):
            continue
        path = data[addend:addend + length]
        if re.fullmatch(rb"src/(?:device|ui)(?:/[a-z_0-9]+)*\.rs", path):
            locations[pointer] = f"{path.decode()}:{line}:{column}"
    frames = [
        (int(a, 16), int(b, 16))
        for a, b in re.findall(rb"FDE cie=\w+ pc=(\w+)\.\.(\w+)",
            subprocess.check_output(["readelf", "-wf", args.elf]))
    ]
    frames.sort()
    if args.frames:
        args.frames.write_text("start\tend\n" + "".join(f"{a:x}\t{b:x}\n" for a, b in frames))
    print("start\tend\tlea\tlocation\tsource")
    for match in re.finditer(rb"[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]",
                              data[0x18c7c40:0x3ee0140]):
        pc = match.start() + 0x18c8c40
        address = pc + 7 + struct.unpack_from("<i", data, pc - 0x1000 + 3)[0]
        if address not in locations:
            continue
        index = bisect.bisect_right(frames, (pc, 2**64)) - 1
        if index >= 0:
            start, end = frames[index]
            if start <= pc < end:
                print(f"{start:x}\t{end:x}\t{pc:x}\t{address:x}\t{locations[address]}")

if __name__ == "__main__":
    main()
