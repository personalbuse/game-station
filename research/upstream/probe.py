"""Exercise isolated pinned source functions, not the Flatpak."""
import subprocess, sys, tempfile
from pathlib import Path
here = Path(__file__).resolve().parent
repo = Path(sys.argv[1] if len(sys.argv)>1 else here/"gopher64").resolve()
commit = "511f261f3a014eafb59db77e623594d0b4d12bab"

def part(path, start="", end=""):
    source = subprocess.check_output(["git","-C",repo,"show",f"{commit}:{path}"],text=True)
    a = source.index(start)
    return source[a:source.index(end,a) if end else None]

rust = "".join([
    "#![allow(dead_code)]\nmod ui {pub mod input_profile {",
    part("src/ui/input_profile.rs","pub const R_DPAD","pub const AXIS_RIGHT"),
    "} pub mod input {",part("src/ui/input.rs","pub struct InputData","fn bound_axis"),
    "}} mod bk2 {",part("src/device/controller/bk2.rs"),"}",
    part("src/device.rs","fn swap_rom","pub fn get_rom_contents"),
    part("src/device/cart/rom.rs","pub fn is_system_pal","fn set_cic"),
    part("src/ui/audio.rs","const TARGET_FRAMES","const MAX_FRAMES"),
    part("src/ui/audio.rs","fn frequency_ratio","pub fn update_freq"),
    part("src/ui/input.rs","const MAX_AXIS_VALUE","pub const UNKNOWN"),
    part("src/ui/input.rs","fn bound_axis","fn set_axis_value"),
    "#[derive(PartialEq)]",part("src/device/rsp_interface.rs","pub enum DmaDir","#[derive"),
    part("src/device/rsp_interface.rs","fn dma_cycles","fn fifo_push"),
    part("src/device/memory.rs","pub fn masked_write_32","#[inline"),
    part("src/device/controller.rs","fn data_crc","pub fn start_pak_switch"),
    part("src/device/si.rs","fn copy_rdram_to_pif","fn copy_pif_to_rdram"),
    """
use std::arch::x86_64::*;
mod device {
    use std::arch::x86_64::__m128i;
    pub struct Cpu { pub gpr: [u64;32] }
    pub struct VectorUnit {pub vpr:[__m128i;32],pub shuffle:[__m128i;16],
        pub acch: __m128i,pub accm: __m128i,pub accl: __m128i}
    pub struct Rsp {pub cpu:VectorUnit}
    pub struct Device {pub cpu:Cpu,pub rsp:Rsp}
}
""",
    part("src/device/cpu_instructions.rs","pub fn rd(","fn se8("),
    part("src/device/cpu_instructions.rs","pub fn addiu(","pub fn slti("),
    part("src/device/rsp_vu_instructions.rs","fn vt(","fn de("),
    part("src/device/rsp_vu_instructions.rs","fn vte(","pub fn vmulu("),
    """
fn main(){
    let mut rom:Vec<u8>=(0..4096).map(|x|x as u8).collect();
    rom[..4].copy_from_slice(&[0x80,0x37,0x12,0x40]);
    for width in [1,2,4] {
        let mut raw=rom.clone();
        for chunk in raw.chunks_exact_mut(width){chunk.reverse();}
        let magic=u32::from_be_bytes(raw[..4].try_into().unwrap());
        assert_eq!(swap_rom(raw).unwrap(),rom);
        println!("rom {magic:08x} normalized 4096 bytes");
    }
    assert!(swap_rom(vec![0;4096]).is_none());
    let regions:Vec<u8>=(0..=255).filter(|&code|{rom[0x3e]=code;is_system_pal(&rom)}).collect();
    assert_eq!(regions,b"DFIPSUXY");
    println!("pal {}",String::from_utf8(regions).unwrap());
    let mut d:device::Device=unsafe{std::mem::zeroed()};
    d.cpu.gpr[1]=0x7fffffff;
    addiu(&mut d,0x24220001);
    assert_eq!(d.cpu.gpr[2],0xffffffff80000000);
    println!("addiu {:016x}",d.cpu.gpr[2]);
    unsafe{
        d.rsp.cpu.shuffle[0]=_mm_set_epi8(15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,0);
        d.rsp.cpu.vpr[1]=_mm_setr_epi16(-32768,32767,-1,1,0,16384,12345,-12345);
        d.rsp.cpu.vpr[2]=_mm_setr_epi16(-32768,32767,1,1,0,-16384,999,999);
        vmulf(&mut d,0x4a0208c0);
        let lanes:[i16;8]=std::mem::transmute(d.rsp.cpu.vpr[3]);
        assert_eq!(lanes,[32767,32766,0,0,0,-8192,376,-376]);
        println!("vmulf {lanes:?}");
    }
    let mut word=0x12345678;
    masked_write_32(&mut word,0xabcdef01,0x00ff00ff);
    let mut wire=[0;4];
    copy_rdram_to_pif(&word.to_ne_bytes(),0,&mut wire);
    assert_eq!(wire,[0x12,0xcd,0x56,1]);
    println!("pif {wire:02x?}");
    for (rows,len) in [(1,8),(4,8),(2,4096)] {
        let read=dma_cycles(DmaDir::Read,rows,len);
        let write=dma_cycles(DmaDir::Write,rows,len);
        println!("sp {rows} x {len} read {read} write {write}");
    }
    for queued in [0,2,12] {
        let ratio=frequency_ratio(1.0,queued as f64,0.02);
        println!("audio queued {queued} ratio {ratio:.6}");
    }
    for (mut x,mut y) in [(1.0,1.0),(85.0,0.0),(85.0,-85.0)] {
        apply_deadzone(&mut x,&mut y,5);
        bound_axis(&mut x,&mut y);
        println!("stick {} {}",x.round() as i8,y.round() as i8);
    }
    let pak:[u8;32]=std::array::from_fn(|i|i as u8);
    println!("pak 00..1f {:02x}",data_crc(&pak));
    let input=std::env::args().nth(1).unwrap();
    let mut log=bk2::Playback::open(std::path::Path::new(&input)).unwrap();
    for port in 0..4 {assert!(log.connected(port));}
    for frame in 0..3 {
        let words:[u32;4]=std::array::from_fn(|p|log.input(p).data);
        println!("input {frame} {words:08x?}");
        assert_eq!(words,if frame==0{[0x00550080,0x00ab0040,0x55000010,0xab000020]}else{[0;4]});
        log.advance();
    }
}
"""])
cpp="".join([
    "#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <cstdlib>\n#include <iostream>\n",
    part("parallel-rdp/interface.cpp","typedef struct {\n  uint32_t depthbuffer_address;","static void *g_tmem"),
    "static RDP_DEVICE rdp_device{};\n",
    part("parallel-rdp/interface.cpp","static const uint64_t RDP_PRIMITIVE_SETUP_CLOCKS","uint64_t rdp_process_commands"),
    r"""
int main(){
    auto &d=rdp_device;
    d.scissor_xl=320; d.scissor_yl=240; d.frame_buffer_info.framebuffer_pixel_size=2;
    constexpr uint32_t w1=0x36000000u|(319<<14)|(239<<2);
    for(unsigned mode=0;mode<4;mode++){
        d.cycle_type=mode; d.busy_until=0;
        auto pixels=rdp_rectangle_pixels(w1,0);
        assert(pixels==(mode>=2?320*240:319*239));
        rdp_add_busy(RDP_PRIMITIVE_SETUP_CLOCKS+rdp_pixel_clocks(pixels));
        rdp_add_busy(RDP_SYNC_CLOCKS);
        std::cout<<"rdp mode "<<mode<<" pixels "<<pixels<<" cpu_cycles "<<d.busy_until<<'\n';
    }
    assert(d.busy_until==28899);
    rdp_translate_busy_until(28900,5); assert(d.busy_until==5);
    d.scissor_field=1;d.scissor_yh=1;
    for(unsigned odd=0;odd<2;odd++){
        d.scissor_keep_odd=odd;
        auto rows=rdp_rectangle_rows(w1,0); assert(rows==119+odd);
        std::cout<<"rdp odd "<<odd<<" rows "<<rows<<'\n';
    }
}
"""])
with tempfile.TemporaryDirectory() as tmp:
    for name,cmd,code in [("input.rs",["rustc","--edition=2024","-Ctarget-cpu=x86-64-v3"],rust),("timing.cpp",["clang++","-std=c++20"],cpp)]:
        src=Path(tmp)/name
        src.write_text(code)
        exe=src.with_suffix("")
        subprocess.run([*cmd,src,"-o",exe],cwd=repo,check=True)
        subprocess.run([exe,here/"four-ports.txt"],check=True)
