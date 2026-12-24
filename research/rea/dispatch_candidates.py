"""Create Ghidra candidate ranges from the verified opcode-table mapping."""
from pathlib import Path
import csv,sys
frames={int(r["start"],16):int(r["end"],16)
        for r in csv.DictReader(Path(sys.argv[1]).open(),delimiter="\t")}
seen=set()
print("start\tend\tlea\tlocation\tsource")
for r in csv.DictReader(Path(sys.argv[2]).open(),delimiter="\t"):
    address=int(r["target_rva"],16)
    if address in seen:continue
    seen.add(address)
    name=r["source_name"].replace("device::","src/device/").replace("::",".rs:")
    print(f"{address:x}\t{frames[address]:x}\t{r['writer_rva']}\t0\t{name}")
for address,name in [(0x1dbcaf0,"src/device/cpu.rs:61:map_instructions"),
                     (0x1f61590,"src/device/rsp_cpu.rs:247:map_instructions")]:
    print(f"{address:x}\t{frames[address]:x}\t0\t0\t{name}")
