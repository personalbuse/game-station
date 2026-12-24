// The CPU, RSP, PIF and device state reside in the Rust/WASM module.
// This file provides the worker event loop and transfers frames and PCM.
let core;
let saveUrl;
let savePending=false;
let retrySave=false;
let saveTask=Promise.resolve();
let controls;
let audioHeader;
let audio;
let paused = true;
let readyForVideo = true;
let deadline;
let period;
let timer;
let lastReport;
let frames = 0;
let totalMs = 0;
const capacity = 65536;
const mask = capacity - 1;

function queueAudio() {
    const rate = core.sample_rate();
    const samples = core.audio_samples();
    if (!rate || !samples.length) return;
    Atomics.store(audioHeader, 2, rate);
    const written = Atomics.load(audioHeader, 0);
    const read = Atomics.load(audioHeader, 1);
    const free = capacity - ((written - read) >>> 0);
    const count = Math.min(free, samples.length >> 1);
    for (let i = 0; i < count; i++) {
        const pos = ((written + i) & mask) * 2;
        audio[pos] = samples[i * 2] / 32768;
        audio[pos + 1] = samples[i * 2 + 1] / 32768;
    }
    Atomics.store(audioHeader, 0, written + count);
    if (count < samples.length / 2) Atomics.add(audioHeader, 4, 1);
}

function save(force=false) {
    if (!core) return Promise.resolve();
    if (savePending && !force) return saveTask;
    if (!force && !retrySave && !core.save_dirty()) return saveTask;
    savePending=true;
    saveTask=saveTask.catch(()=>{}).then(async()=>{
        try {
            const response=await fetch(saveUrl,{method:'PUT',body:core.export_save()});
            if (!response.ok) throw new Error(await response.text());
            retrySave=false;
            if(force)self.postMessage({type:'saved'});
        } catch(error){
            retrySave=true;
            self.postMessage({type:'error',error:String(error)});
            if(force)throw error;
        } finally {savePending=false;}
    });
    return saveTask;
}

function fail(error) {
    paused = true;
    clearTimeout(timer);
    self.postMessage({type: 'error', error: String(error)});
}

function frame() {
    if (paused || !core) return;
    try {
        const start = performance.now();
        for (let p = 0; p < 4; p++) core.set_input(p, Atomics.load(controls, p) >>> 0);
        core.run_frame();
        queueAudio();
        if (readyForVideo) {
            const width = core.width(), height = core.height();
            if (width && height) {
                const pixels = core.video_frame();
                readyForVideo = false;
                self.postMessage({type: 'frame', width, height, pixels}, [pixels.buffer]);
            }
        }
        frames++;
        totalMs += performance.now() - start;
        const now = performance.now();
        if (now - lastReport >= 1000) {
            self.postMessage({type: 'stats', hz: frames * 1000 / (now - lastReport),
                ms: totalMs / frames, unsupported:core.unsupported_primitives(), queued: (Atomics.load(audioHeader, 0) - Atomics.load(audioHeader, 1)) >>> 0,
                underflows: Atomics.load(audioHeader, 3), overflows: Atomics.load(audioHeader, 4)});
            void save();
            frames = 0;
            totalMs = 0;
            lastReport = now;
        }
        deadline = Math.max(deadline + period, now - period);
        timer = setTimeout(frame, Math.max(0, deadline - now));
    } catch (error) { fail(error); }
}

self.onmessage = async ({data}) => {
    try {
        switch (data.type) {
            case 'start': {
                if (core) return;
                const mod = await import('./core/gopher64_core.js');
                await mod.default();
                const response = await fetch('/api/rom/' + encodeURIComponent(data.rom));
                if (!response.ok) throw new Error('No se pudo cargar la ROM');
                const rom = new Uint8Array(await response.arrayBuffer());
                core = new mod.Core(rom);
                saveUrl="/api/save/"+encodeURIComponent(data.rom)+"/battery";
                const saved=await fetch(saveUrl);
                if(saved.ok)core.import_save(new Uint8Array(await saved.arrayBuffer()));
                else if(saved.status!==404)throw new Error("No se pudo leer el guardado");
                controls = new Int32Array(data.controls);
                audioHeader = new Int32Array(data.audio, 0, 8);
                audio = new Float32Array(data.audio, 32);
                period = data.pal ? 20 : 1000 / 60;
                paused = false;
                deadline = lastReport = performance.now();
                self.postMessage({type: 'ready'});
                frame();
                break;
            }
            case 'close':
                paused=true;clearTimeout(timer);
                await save(true);self.postMessage({type:'closed'});
                break;
            case 'save':
                await save(true);
                break;
            case 'ack':
                readyForVideo = true;
                break;
            case 'pause':
                paused = data.paused;
                clearTimeout(timer);
                if (!paused) {
                    deadline = lastReport = performance.now();
                    frames = totalMs = 0;
                    frame();
                }
                break;
        }
    } catch (error) { fail(error); }
};
