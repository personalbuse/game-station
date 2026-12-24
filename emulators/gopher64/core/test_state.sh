#!/bin/sh
# Reproduce software-state native/WASM cross-load and the optional Vulkan replay.
set -eu
cd "$(dirname "$0")"
tools=${GS_TOOLS:-../../../research/tools}
bindgen=${WASM_BINDGEN:-$tools/wasm-bindgen-0.2.129-x86_64-unknown-linux-musl/wasm-bindgen}
rom=${STATE_ROM:-$tools/libdragon/examples/mixertest/mixertest.z64}
target_dir="$(cargo metadata --offline --no-deps --format-version 1 | python3 -c 'import sys,json; print(json.load(sys.stdin)["target_directory"])')"
cargo build --offline --locked --release --example state_roundtrip
cargo build --offline --locked --release --target wasm32-unknown-unknown
"$bindgen" --target web --out-dir pkg "$target_dir/wasm32-unknown-unknown/release/gopher64_core.wasm"
mkdir -p "$target_dir/traces"
"$target_dir/release/examples/state_roundtrip" "$rom" "$target_dir/traces/mixertest.state" | tee "$target_dir/traces/state-native.log"
hash="$(sed -n 's/.*replay_sha256=//p' "$target_dir/traces/state-native.log")"
[ "${#hash}" -eq 64 ]
node verify_state.mjs "$rom" "$target_dir/traces/mixertest.state" "$hash"
if [ "${VULKAN_STATE:-0}" = 1 ]; then
    cargo build --offline --locked --release --features native-rdp --example state_roundtrip
    "$target_dir/release/examples/state_roundtrip" "$rom" "$target_dir/traces/mixertest-vulkan.state" --native
fi
