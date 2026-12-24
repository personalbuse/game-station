#!/bin/bash
set -eu
cd "$(dirname "$0")"
target=$(realpath "$1")
mode=${2:-core}
: "${GHIDRA_INSTALL_DIR:=$PWD/../tools/ghidra_12.1.4_PUBLIC}"
: "${GS_RESEARCH_RUN:=$(mktemp -d -t station-ghidra-XXXXXXXX)}"
mkdir -p "$GS_RESEARCH_RUN" ../decompilation
export XDG_CONFIG_HOME="$GS_RESEARCH_RUN/config"
export XDG_CACHE_HOME="$GS_RESEARCH_RUN/cache"
export XDG_DATA_HOME="$GS_RESEARCH_RUN/data"
export JAVA_TOOL_OPTIONS="-Duser.home=$GS_RESEARCH_RUN -XX:ActiveProcessorCount=2"
export GHIDRA_HEADLESS_MAXMEM=${GHIDRA_HEADLESS_MAXMEM:-2100M}
python3 locations.py "$target" --frames unwind.tsv > candidates.tsv
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" "$GS_RESEARCH_RUN" Focused -import "$target" \
    -noanalysis -readOnly -scriptPath "$PWD" -postScript StationCandidates.java \
    "$PWD/candidates.tsv" "$(realpath ../decompilation)" "$mode" -deleteProject
