// Single producer/single consumer PCM queue shared between the emulator
// worker and the audio thread. Positions count stereo sample frames.
class StationAudio extends AudioWorkletProcessor {
    constructor() {
        super();
        this.phase = 0;
        this.port.onmessage = ({data}) => {
            this.header = new Int32Array(data, 0, 8);
            this.samples = new Float32Array(data, 32);
        };
    }

    process(_, outputs) {
        const output = outputs[0];
        if (!this.header || !output.length) return true;
        // A zero sample rate means the N64 has not submitted audio yet.
        const rate = Atomics.load(this.header, 2);
        if (!rate || Atomics.load(this.header, 5)) return true;
        let read = Atomics.load(this.header, 1);
        const written = Atomics.load(this.header, 0);
        const mask = 65535;
        let available = (written - read) >>> 0;
        const step = rate / sampleRate;
        let underrun = false;
        for (let i = 0; i < output[0].length; i++) {
            if (available < 2 || available < Math.floor(this.phase + step) + 1) {
                underrun = true;
                this.phase = 0;
                break;
            }
            const first = (read & mask) * 2;
            const second = ((read + 1) & mask) * 2;
            for (let channel = 0; channel < output.length; channel++) {
                const c = channel & 1;
                output[channel][i] = this.samples[first + c] * (1 - this.phase)
                    + this.samples[second + c] * this.phase;
            }
            this.phase += step;
            const consumed = Math.floor(this.phase);
            this.phase -= consumed;
            read += consumed;
            available -= consumed;
        }
        Atomics.store(this.header, 1, read);
        if (underrun) Atomics.add(this.header, 3, 1);
        return true;
    }
}
registerProcessor('station-audio', StationAudio);
