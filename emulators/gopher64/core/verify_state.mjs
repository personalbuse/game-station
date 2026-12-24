import { readFileSync } from "node:fs";
import { createHash } from "node:crypto";
import assert from "node:assert/strict";
import { Core, initSync } from "./pkg/gopher64_core.js";

initSync({ module: readFileSync(new URL("./pkg/gopher64_core_bg.wasm", import.meta.url)) });
const rom = readFileSync(process.argv[2]);
const snapshot = readFileSync(process.argv[3]);
const nativeHash = process.argv[4];
const core = new Core(rom);
function run(core, fields) {
    const hash = createHash("sha256");
    const u32 = Buffer.alloc(4);
    const add = n => { u32.writeUInt32LE(n >>> 0); hash.update(u32); };
    for (let field = 0; field < fields; field++) {
        for (let port = 0; port < 4; port++) core.set_input(port, (field & 8) ? 0x00550080 : 0);
        core.run_frame();
        add(core.pc());
        add(core.width());
        add(core.height());
        hash.update(core.video_frame());
        add(core.sample_rate());
        const pcm = core.audio_samples();
        const bytes = Buffer.alloc(pcm.length * 2);
        for (let i = 0; i < pcm.length; i++) bytes.writeInt16LE(pcm[i], i * 2);
        hash.update(bytes);
    }
    return hash.digest("hex");
}
core.load_state(snapshot); // Native -> WASM portable software state.
assert.equal(run(core, 60), nativeHash);
const wasmSnapshot = core.save_state();
const replay = run(core, 30);
core.load_state(wasmSnapshot);
assert.equal(run(core, 30), replay);
let reopened = new Core(rom);
reopened.load_state(wasmSnapshot);
assert.equal(run(reopened, 30), replay);
const corrupt = wasmSnapshot.slice();
corrupt[corrupt.length - 1] ^= 1;
const pc = reopened.pc();
assert.throws(() => reopened.load_state(corrupt));
assert.throws(() => reopened.load_state(wasmSnapshot.slice(0, -1)));
assert.equal(reopened.pc(), pc);
console.log("native/WASM cross-load, WASM replay, close/reopen, and corruption rejection passed");
core.free();
reopened.free();
