#!/bin/sh
# Run identical seeded homebrew sequences through the native and WebAssembly port.
set -eu
cd "$(dirname "$0")"
tools=${GS_TOOLS:-../../../research/tools}
bindgen=${WASM_BINDGEN:-$tools/wasm-bindgen-0.2.129-x86_64-unknown-linux-musl/wasm-bindgen}
target_dir="$(cargo metadata --offline --no-deps --format-version 1 | python3 -c 'import sys,json; print(json.load(sys.stdin)["target_directory"])')"
cargo build --release --offline --locked --example boot
cargo build --release --offline --locked --target wasm32-unknown-unknown
"$bindgen" --target web --out-dir pkg "$target_dir/wasm32-unknown-unknown/release/gopher64_core.wasm"
mkdir -p "$target_dir/traces"
node verify.mjs "$tools/libdragon/examples/joypadtest/joypadtest.z64"
for name in timers joypadtest mixertest helloworld rdpqdemo
do
    rom="$tools/libdragon/examples/$name/$name.z64"
    sha256sum "$rom"
    "$target_dir/release/examples/boot" "$rom" 150 > "$target_dir/traces/$name.native.log"
    # Native IS-Viewer prints guest debug text to stdout. Compare only the structured rows.
    grep -E '^[0-9]+ pc=' "$target_dir/traces/$name.native.log" > "$target_dir/traces/$name.native"
    test "$(wc -l < "$target_dir/traces/$name.native")" -eq 15
    node boot.mjs "$rom" 150 > "$target_dir/traces/$name.wasm"
    diff -u "$target_dir/traces/$name.native" "$target_dir/traces/$name.wasm"
    tail -1 "$target_dir/traces/$name.wasm"
done
