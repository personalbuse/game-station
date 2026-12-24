"""Run a local REA 6.7.0 Ghidra session with an explicit seed inventory.

Ghidra's whole-program analyzer can take hours on this optimized ELF.
The saved profile disables expensive global analyzers. Selected seeds
provide the scope for this pass. Direct focused recovery is separate.
"""
from pathlib import Path
import argparse
import json
import os
import subprocess

CORE_RVAS = (
    0x1d81c90, 0x1d81d70, 0x1d82070, 0x1d800a0, 0x1d800e0,
    0x1d80790, 0x1d82910, 0x1db7410, 0x1db9c40, 0x1dba9f0,
    0x1dbafe0, 0x1dbc720, 0x1dbd210, 0x1dc2110, 0x1e51b20,
    0x1e54360, 0x202b7e0, 0x202b9f0, 0x202f0a0, 0x209f940,
)
DISABLED = [
    "GCC Exception Handlers",
    "x86 Constant Reference Analyzer",
    "ASCII Strings",
    "Create Address Tables",
    "DWARF",
    "Function ID",
    "Function Start Search",
    "ELF Scalar Operand References",
    "Non-Returning Functions - Discovered",
    "Apply Data Archives",
    "Demangler Rust",
    "Shared Return Calls",
    "Data Reference",
    "Reference",
    "Subroutine References",
    "Disassemble Entry Points",
    "Demangler GNU",
    "Function Start Search After Data",
    "External Entry References",
    "Non-Returning Functions - Known",
    "Stack",
    "Call Convention ID",
    "Embedded Media",
    "Function Start Pre Search",
    "Rust String Analyzer",
    "Function Start Search After Code",
    "Decompiler Switch Analysis",
    "Call-Fixup Installer",
]

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary", type=Path)
    parser.add_argument("--rea", default=os.environ.get("REA", "rea"))
    parser.add_argument("--ghidra", type=Path)
    args = parser.parse_args()
    here = Path(__file__).resolve().parent
    folder = here / "profile-core"
    folder.mkdir(exist_ok=True)
    seeds = folder / "seeds.tsv"
    seeds.write_text("".join(f"0x{rva + 0x100000:x}\tfunction\n" for rva in CORE_RVAS))
    env = os.environ.copy()
    if args.ghidra:
        env["GHIDRA_INSTALL_DIR"] = str(args.ghidra.resolve())
    else:
        env.setdefault("GHIDRA_INSTALL_DIR", str(here.parent / "tools/ghidra_12.1.4_PUBLIC"))
    env["REA_GHIDRA_SEED_FILE"] = str(seeds)
    env["REA_GHIDRA_STARTUP_TIMEOUT_MS"] = "900000"
    env["REA_GHIDRA_DISABLED_ANALYZERS"] = ",".join(DISABLED)
    env.setdefault("GHIDRA_HEADLESS_MAXMEM", "1700M")
    env.setdefault("JAVA_TOOL_OPTIONS", "-XX:ActiveProcessorCount=2")
    seq = 0
    child = subprocess.Popen([args.rea, "--mcp"], stdin=subprocess.PIPE,
                             stdout=subprocess.PIPE, text=True, env=env)
    def request(method, params, notify=False):
        nonlocal seq
        seq += 1
        message = dict(jsonrpc="2.0", method=method, params=params)
        if not notify:
            message["id"] = seq
        print(json.dumps(message), file=child.stdin, flush=True)
        if notify:
            return
        for line in child.stdout:
            response = json.loads(line)
            if response.get("id") == seq:
                if "error" in response:
                    raise RuntimeError(response)
                return response["result"]
        raise RuntimeError("REA exited")
    def call(name, tag=None, **arguments):
        response = request("tools/call", dict(name=name, arguments=arguments))
        content = response.get("content", [])
        path = folder / ((tag or name) + ".json")
        if content and content[0].get("type") == "text":
            path.write_text(content[0]["text"] + "\n")
        else:
            path.write_text(json.dumps(response, indent=2))
        print(name, path.name, path.stat().st_size,
              str(content[0].get("text", ""))[:180] if content else "", flush=True)
        return not response.get("isError")
    try:
        request("initialize", dict(protocolVersion="2025-06-18", capabilities={},
                clientInfo=dict(name="game-station", version="0.1")))
        request("notifications/initialized", {}, notify=True)
        if not call("open_binary", path=str(args.binary.resolve()), provider_id="ghidra"):
            return
        if not call("binary_overview"):
            call("close_binary")
            return
        call("binary_session")
        call("list_procedures")
        for rva in CORE_RVAS:
            call("procedure_pseudo_code", f"code-{rva:x}", procedure=f"0x{rva+0x100000:x}")
        call("analyze_function", "rdp-read-dossier", procedure="0x1e81c90")
        call("export_evidence_bundle", path=str(folder / "bundle.json"), overwrite=True)
        call("close_binary")
    finally:
        child.stdin.close()
        child.wait()

if __name__ == "__main__":
    main()
