"""Index selected unstripped native functions with LLVM debug info."""
import hashlib, re, subprocess, sys
from pathlib import Path

repo = Path(sys.argv[1] if len(sys.argv)>1 else Path(__file__).parent/"gopher64").resolve()
elf = repo/"target/debug/gopher64"
with elf.open("rb") as f:
    print("# ELF SHA256", hashlib.file_digest(f,"sha256").hexdigest())
print("address\tfunction\tlocation")
pattern = re.compile(r"^(?:gopher64::(?:device::|ui::(?:video|audio|input|storage)::|savestates::)|rdp_|RDP::CommandProcessor::(?:enqueue_command|op_|scanout))")
rows=[]
for line in subprocess.check_output(["llvm-nm","--numeric-sort","--defined-only","--demangle",elf],text=True).splitlines():
    fields = line.split(maxsplit=2)
    if len(fields)==3 and fields[1] in ("T","t") and pattern.match(fields[2]) and "closure" not in fields[2]:
        rows.append(("0x"+fields[0],fields[2]))
assert rows
locations = subprocess.check_output(["llvm-addr2line","-e",elf],text=True,input="".join(a+"\n" for a,_ in rows))
for (addr,name),loc in zip(rows,locations.splitlines(),strict=True):
    print(addr,name,loc.removeprefix(str(repo)+"/"),sep="\t")
