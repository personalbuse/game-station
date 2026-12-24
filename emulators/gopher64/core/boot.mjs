import {readFileSync,writeFileSync} from 'node:fs';
import {Core,initSync} from './pkg/gopher64_core.js';
initSync({module:readFileSync(new URL('./pkg/gopher64_core_bg.wasm',import.meta.url))});
const core=new Core(readFileSync(process.argv[2]));
const frames=Number(process.argv[3]);
let pcm=0,count=0;
for(let frame=1;frame<=frames;frame++){
    [0x00550080,0x00ab0000,0x55000010,0xab000020].forEach((word,port)=>core.set_input(port,frame>=80&&frame<110?word:0));
    core.run_frame();
    const audio=core.audio_samples();
    count+=audio.length;
    for(const sample of audio)pcm=(Math.imul(pcm,31)+sample)>>>0;
    if(frame===frames||frame%10===0){
        const pixels=core.video_frame();
        let lit=0;
        for(let i=0;i<pixels.length;i+=4)if(pixels[i]|pixels[i+1]|pixels[i+2])lit++;
        const hash=pixels.reduce((h,b)=>(Math.imul(h,31)+b)>>>0,0);
        const hex=v=>v.toString(16).padStart(8,'0');
        console.log(`${frame} pc=${hex(core.pc())} ${core.width()}x${core.height()} lit=${lit} hash=${hex(hash)} samples=${count} pcm=${hex(pcm)} rate=${core.sample_rate()} missing=${core.unsupported_primitives()}`);
        if(frame===frames&&process.argv[4])writeFileSync(process.argv[4],pixels);
    }
}
core.free();
