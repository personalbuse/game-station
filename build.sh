#!/bin/sh
set -eu
cd "$(dirname "$0")"
bindgen=${WASM_BINDGEN:-research/tools/wasm-bindgen-0.2.129-x86_64-unknown-linux-musl/wasm-bindgen}
if [ ! -x "$bindgen" ]; then bindgen="$(command -v wasm-bindgen)"; else bindgen="$(realpath "$bindgen")"; fi
target=${CARGO_TARGET_DIR:-target}
cargo build --locked --release -p frontend --target wasm32-unknown-unknown
"$bindgen" --target web --no-typescript --out-dir assets "$target/wasm32-unknown-unknown/release/frontend.wasm"
cargo build --locked --offline -p input --bin basico-config
"$target/debug/basico-config" > assets/basico-config.js
for asset in frontend.js frontend_bg.wasm start.js navigation.js detect.js station.css basico-config.js basico.js basico.css; do
    gzip -n -9 -c "assets/$asset" > "assets/$asset.gz"
done
cargo build --locked --release -p launcher -p native-runner -p mupen64plus-runner -p libretro-runner
sh scripts/install-cores.sh
mkdir -p bin bios
publish_binary() {
    temporary="$(mktemp "bin/.$2.XXXXXX")"
    install -m755 "$1" "$temporary"
    mv -f "$temporary" "bin/$2"
}
publish_binary "$target/release/launcher" game-station
publish_binary "$target/release/native-runner" native-runner
publish_binary "$target/release/mupen64plus-runner" mupen64plus-runner
publish_binary "$target/release/libretro-runner" libretro-runner
