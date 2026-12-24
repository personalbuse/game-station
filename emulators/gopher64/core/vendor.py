"""Reproduce the modified GPLv3 device sources from the pinned upstream checkout."""
from pathlib import Path
import re, subprocess, sys
root=Path(__file__).resolve().parent
repo=Path(sys.argv[1]).resolve() if len(sys.argv)>1 else root.parents[2]/"research/upstream/gopher64"
pin="511f261f3a014eafb59db77e623594d0b4d12bab"
def get(path):
    return subprocess.check_output(["git","-C",repo,"show",f"{pin}:src/{path}.rs"],text=True)
def put(path,s):
    out=root/f"src/{path}.rs"
    out.parent.mkdir(parents=True,exist_ok=True)
    s=s.replace('use std::arch::x86_64::*;', 'use std::arch::x86_64::*;\n#[cfg(target_arch="wasm32")]\nuse crate::simd::*;')
    out.write_text('// Gopher64 v1.2.6 GPLv3. Game-Station browser adaptation, 2026-12-22. See vendor.py.\n'+s)
def replace(s,start,end,val=""):
    a=s.index(start)
    return s[:a]+val+s[s.index(end,a):]
s=get("device")
s=replace(s,"const N64_EXTENSIONS","pub mod ai;",'use crate::{netplay,ui};\nuse rand::SeedableRng;\n')
s=replace(s,"pub fn run_game","#[derive(serde::Serialize",'')
s=replace(s,"    pub cheats:","\n}",'')
s=replace(s,"    pub fn clone_state","    pub fn new")
s=replace(s,"            cheats:","\n        })")
s=s.replace('rng: set_rng(),','rng: rand::rngs::Xoshiro256PlusPlus::seed_from_u64(42),')
s=s.replace('    #[serde(skip)]\n    pub ui:','    pub ui:')
put("device",s)
paths=subprocess.check_output(["git","-C",repo,"ls-tree","-r","--name-only",pin,"src/device"],text=True).splitlines()
for path in paths:
    if not path.endswith(".rs"):continue
    path=path[4:-3]
    s=get(path)
    if path=="device/rdram":
        s=replace(s,'    let alignment =','    // hack, skip','    device.rdram.mem=vec![0;device.rdram.size as usize];\n')
        s=s.replace("use crate::retroachievements;","").replace("use std::alloc::{Layout, alloc_zeroed};","")
    if path=="device/vi":
        s=replace(s,'use crate::{','const VI_STATUS','use crate::device;\n')
        s=replace(s,'        VI_ORIGIN_REG if','        _ => {}')
        s=replace(s,'    ui::video::set_register','pub fn field_event','''}
pub fn update_screen(device: &mut device::Device) {
    device.cpu.running=false;
    device.ui.presented=true;
}

''')
        s=replace(s,'    if device.vi.half_lines != 0 {\n        if device.cheats','    schedule_field(device, start);')
        s=s[:s.index("fn reset_pace_deadline")]
        s=s.replace("impl Vi {", "impl Vi {\n    pub(crate) fn scanout_field_for_renderer(&self) -> u32 { self.scanout_field as u32 }\n", 1)
    if path=="device/cart":
        s=replace(s,'    let local_offset','    [\n        byte2bcd','    let now=utc;\n')
    if path=="device/cart/sc64":
        s=replace(s,"                    'u' =>","                    'm' =>","                    'u' | 'M' => { device.cart.sc64.regs[SC64_DATA0_REG]=0; device.cart.sc64.regs[SC64_DATA1_REG]=0; }\n")
    if path=="device/cpu":
        s=s.replace("while device.cpu.running {","""while device.cpu.running {
        if device.ui.budget == 0 { return; }
        device.ui.budget -= 1;""")
    if path=="device/rsp_cpu":
        s=s.replace("    loop {\n        device.rsp.cpu.gpr","    loop {\n        if device.ui.budget==0 { break; }\n        device.ui.budget -= 1;\n        device.rsp.cpu.gpr")
    if path=="device/cop0":
        s=s.replace("device::rdp::translate_busy_until(device.cpu.cop0.regs[COP0_COUNT_REG], data);","#[cfg(all(feature = \"native-rdp\", not(target_arch = \"wasm32\")))]\n            crate::native_rdp::translate_busy_until(device.cpu.cop0.regs[COP0_COUNT_REG], data);\n            device.ui.rdp.busy_until=data+device.ui.rdp.busy_until.saturating_sub(device.cpu.cop0.regs[COP0_COUNT_REG]);")
    if path=="device/cop1":
        s=s.replace('    let flush =','    #[cfg(not(target_arch="wasm32"))]\n    let flush =')
        s=s.replace('    let fcr31 = device.cpu.cop1.fcr31;', '    #[cfg(not(target_arch="wasm32"))]\n    let fcr31 = device.cpu.cop1.fcr31;\n    #[cfg(target_arch="wasm32")]\n    let _=device;')
    if path=="device/rdp":
        s=replace(s,"// keep the RDP","pub fn read_regs_dps")
        s=s.replace("ui::video::process_rdp_list(now)","crate::rdp::process(device,now)")
    put(path,s)
s=get("ui/storage")
s="use crate::device;\n"+s[s.index("#[derive(PartialEq)]"):s.index("#[derive(Default)]")]+s[s.index("#[derive(Default, Clone"):s.index("impl Save {")]+s[s.index("fn get_save_type"):s.index("pub fn get_game_crc")].replace("fn get_save_type","pub fn get_save_type")+s[s.index("pub fn format_saves"):s.index("pub fn decompress_file")]
s=s.replace('#[derive(PartialEq)]','#[derive(PartialEq, serde::Serialize, serde::Deserialize)]')
s+="""
#[derive(Default, serde::Serialize, serde::Deserialize)]
pub struct Storage {pub saves:Saves,pub save_type:Vec<SaveTypes>}
pub fn schedule_save(device:&mut device::Device,_kind:SaveTypes){device.ui.dirty=true;}
pub fn save_event(device:&mut device::Device){device.ui.dirty=true;}
"""
put("ui/storage",s)
s=get("ui/input_profile")
put("ui/input_profile",s[s.index("pub const R_DPAD"):s.index("pub const AXIS_RIGHT")])
