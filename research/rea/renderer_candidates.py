"""Resolve renderer FFI pointer slots observed in Ghidra to ELF FDEs."""
from pathlib import Path
import csv
import subprocess
import sys
binary = Path(sys.argv[1])
unwind = Path(sys.argv[2])
# Ghidra PTR_DAT addresses (minus 0x100000) from successful device/RDP,
# VI and video-init pseudocode. The wrappers and call signatures suggest
# the source function names. Some neighboring FDEs are added as candidates.
slots = {
    0x405f520: "src/ui/video.rs:300:rdp_check_rdram",
    0x405f528: "src/ui/video.rs:291:rdp_process_commands",
    0x405f530: "src/ui/video.rs:295:rdp_translate_busy_until",
    0x405f920: "src/ui/video.rs:182:rdp_update_screen",
    0x405f928: "src/ui/video.rs:186:rdp_render_frame",
    0x405f950: "src/ui/video.rs:285:rdp_set_vi_register",
    0x405f968: "src/ui/video.rs:309:rdp_onscreen_message",
    0x4060198: "src/ui/video.rs:141:rdp_init",
}
records = {}
for line in subprocess.check_output(["readelf", "-Wr", binary], text=True).splitlines():
    tokens = line.split()
    if len(tokens) != 4 or tokens[2] != "R_X86_64_RELATIVE":
        continue
    address = int(tokens[0],16)
    if address in slots:
        records[int(tokens[3],16)] = (address,slots[address])
print("start\tend\tlea\tlocation\tsource")
with unwind.open() as inp:
    for entry in csv.DictReader(inp, delimiter="\t"):
        start,end = int(entry["start"],16),int(entry["end"],16)
        if start in records:
            slot, name = records[start]
            print(f"{start:x}\t{end:x}\t0\t{slot:x}\t{name}")
        elif 0x3e09180 <= start <= 0x3e0cdb0:
            print(f"{start:x}\t{end:x}\t0\t0\tsrc/ui/video.rs:291:neighbor-unassigned")
