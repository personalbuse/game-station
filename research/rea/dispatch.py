"""Recover the two opcode tables from native RIP-relative function-pointer stores.

This is a bounded interpreter for the small straight-line machine-code
initializers identified in the Flatpak ELF, not a CPU emulator. Every slot
must be present, pointing into the executable and matching repeated upstream
names. Symbol names are correlations with the pinned source declarations.
"""
from pathlib import Path
import argparse
import collections
import csv
import hashlib
import re
import subprocess
import sys

SHA256 = "e2664b91efaac4ea344a658426b7c84a4af35353b029b2d769679b6cd3318c85"
TABLES = [
    ("cpu", 0x1dbcaf0, 0x1dbd20b, "cpu.rs", {
        "instrs": (0x48780,64), "special_instrs": (0x48980,64),
        "regimm_instrs": (0x48c80,32),
    }),
    ("rsp", 0x1f61590, 0x1f61eac, "rsp_cpu.rs", {
        "instrs": (0x3c60,64), "special_instrs": (0x3a60,64),
        "regimm_instrs": (0x4160,32), "cop0_instrs": (0x4260,32),
        "cop2_instrs": (0x45e0,16), "lwc2_instrs": (0x4360,32),
        "swc2_instrs": (0x4460,32), "vec_instrs": (0x3e60,64),
    }),
]

def relocations(binary):
    relocs={}
    for line in subprocess.check_output(["readelf","-Wr",binary], text=True).splitlines():
        fields=line.split()
        if len(fields)==4 and fields[2]=="R_X86_64_RELATIVE":
            relocs[int(fields[0],16)]=int(fields[3],16)
    return relocs

def recover(binary,start,end,relocs):
    out=subprocess.check_output(["objdump","-dw",f"--start-address={start:#x}",
                                 f"--stop-address={end:#x}",binary],text=True)
    regs={}; memory={}
    for line in out.splitlines():
        fields=line.split("\t")
        if len(fields)<3:continue
        pc=int(fields[0].strip().rstrip(":"),16)
        op=fields[-1].strip()
        if m:=re.match(r"(lea|mov)\s+[^ ]+\(%rip\),(%\w+)\s+# ([\da-f]+)",op):
            mnemonic, destination, address=m.groups()
            address=int(address,16)
            if mnemonic=="mov":address=relocs[address]
            regs[destination]=address
        elif m:=re.fullmatch(r"vmovq\s+(%\w+),(%xmm\d+)",op):
            regs[m[2]]=regs[m[1]]
        elif m:=re.fullmatch(r"vpbroadcastq\s+(%xmm\d+),(%ymm\d+)",op):
            regs[m[2]]=(regs[m[1]],)*4
        elif m:=re.fullmatch(r"(mov|vmovdqu)\s+(%\w+),0x([\da-f]+)\(%rdi\)",op):
            value=regs[m[2]]
            offset=int(m[3],16)
            for n,entry in enumerate(value if isinstance(value,tuple) else (value,)):
                slot=offset+8*n
                if slot in memory:raise RuntimeError(f"double write {slot:#x}")
                memory[slot]=(entry,pc)
        elif op not in ("ret","vzeroupper"):
            raise RuntimeError(f"unhandled {op}")
    return memory,out

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary",type=Path)
    parser.add_argument("upstream",type=Path)
    parser.add_argument("--out",type=Path,default=Path("."))
    args=parser.parse_args()
    if hashlib.sha256(args.binary.read_bytes()).hexdigest()!=SHA256:
        raise SystemExit("Unknown ELF")
    relocs=relocations(args.binary)
    table=csv.writer(sys.stdout,delimiter="\t",lineterminator="\n")
    table.writerow(("core","table","opcode","slot_offset","writer_rva",
                    "target_rva","ghidra_entry","source_name"))
    for core,start,end,source,tables in TABLES:
        memory,asm=recover(args.binary,start,end,relocs)
        (args.out/f"{core}-dispatch.asm").write_text(asm)
        text=(args.upstream/"src/device"/source).read_text()
        targets=collections.defaultdict(set)
        covered=set()
        for name,(base,length) in tables.items():
            match=re.search(rf"device\..*?\.{name} = \[(.*?)\]",text,re.S)
            if not match: raise RuntimeError(f"missing table {name}")
            entries=re.findall(r"device::\w+::\w+",match[1])
            assert len(entries)==length,(name,len(entries))
            for opcode,entry in enumerate(entries):
                slot=base+8*opcode
                target,writer=memory[slot]
                assert 0x18c8c40<=target<0x3ee0140
                covered.add(slot)
                targets[entry].add(target)
                table.writerow((core,name,f"{opcode:02x}",f"{slot:x}",f"{writer:x}",
                                f"{target:x}",f"{target+0x100000:x}",entry))
        assert covered==set(memory)
        assert all(len(t)==1 for t in targets.values()),{n:t for n,t in targets.items() if len(t)>1}

if __name__=="__main__":main()
