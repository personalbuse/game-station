#!/bin/bash
# Run via xvfb-run -a for an isolated X11 server. The reference does not exit
# when BK2 input ends. Capture a screenshot before terminating the owned child.
set -eu
cd "$(dirname "$0")/.."
: "${UPSTREAM:=$PWD/research/upstream/gopher64}"
: "${LIBDRAGON:=$PWD/research/tools/libdragon}"
: "${OUT:=$PWD/research/benchmarks/native}"
mkdir -p "$OUT"
export HOME="$(mktemp -d)" SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11
export XDG_CONFIG_HOME="$HOME/config" XDG_CACHE_HOME="$HOME/cache" XDG_DATA_HOME="$HOME/data"
unset WAYLAND_DISPLAY
for name in "$@"; do
    "$UPSTREAM/target/debug/gopher64" --rng-seed 42 --bk2-input-log "$PWD/research/upstream/four-ports.txt" "$LIBDRAGON/examples/$name/$name.z64" >"$OUT/$name.log" 2>&1 &
    pid=$!
    trap 'kill "$pid" 2>/dev/null || true' EXIT
    sleep "${SECONDS_TO_SAMPLE:-10}"
    if ! kill -0 "$pid" 2>/dev/null; then cat "$OUT/$name.log"; exit 1; fi
    import -window root "$OUT/$name.png"
    kill -TERM "$pid" || true
    wait "$pid" || true
    trap - EXIT
done
