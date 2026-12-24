#!/bin/bash
set -eu
cd "$(dirname "$0")"
target=$(realpath "$1")
: "${GHIDRA_INSTALL_DIR:=$PWD/../tools/ghidra_12.1.4_PUBLIC}"
: "${GS_RESEARCH_RUN:=$(mktemp -d -t station-renderer-XXXXXXXX)}"
mkdir -p "$GS_RESEARCH_RUN" ../decompilation/renderer
export XDG_CONFIG_HOME="$GS_RESEARCH_RUN/config"
export XDG_CACHE_HOME="$GS_RESEARCH_RUN/cache"
export XDG_DATA_HOME="$GS_RESEARCH_RUN/data"
export JAVA_TOOL_OPTIONS="-Duser.home=$GS_RESEARCH_RUN -XX:ActiveProcessorCount=2"
export GHIDRA_HEADLESS_MAXMEM=${GHIDRA_HEADLESS_MAXMEM:-1300M}
python3 renderer_candidates.py "$target" unwind.tsv > renderer-candidates.tsv
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" "$GS_RESEARCH_RUN" Renderer -import "$target" -readOnly -noanalysis \
    -scriptPath "$PWD" -postScript StationCandidates.java "$PWD/renderer-candidates.tsv" "$(realpath ../decompilation/renderer)" core -deleteProject
