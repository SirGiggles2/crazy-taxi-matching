#!/usr/bin/env bash
# One command from a fresh clone to a checked build. Linux x86_64 or WSL.
#   bash start.sh <your 1ST_READ.BIN, or your Crazy Taxi 2 US disc .gdi>
set -euo pipefail
cd "$(dirname "$0")"
IN="${1:?usage: bash start.sh <1ST_READ.BIN or disc .gdi of Crazy Taxi 2 (US)>}"
W="${SHCWORK:-$HOME/shcmatch-work}"
SHA=8057a8e37636ad78b1fc70ee590bd314686546b13ffe100623d86b572aec53c1
case "$IN" in
  *.gdi|*.GDI) python3 ct2-us/tools/gdi_read.py "$IN" 1ST_READ.BIN ct2-us/1ST_READ.BIN;;
  *) cp "$IN" ct2-us/1ST_READ.BIN;;
esac
echo "$SHA  ct2-us/1ST_READ.BIN" | sha256sum -c - || { echo "[ERROR] not the US release of Crazy Taxi 2"; exit 1; }
echo "== compiler (public decomp.me archive) and wibo"
bash tools/shcmatch/fetch.sh
cat > ct2-us/.env <<EOF
SDK_PATH="$W/hyb/shc-v5.1r03"
SDK_R13_PATH="$W/sdk/shc-v5.1r13"
SDK_R11_PATH="$W/sdk/shc-v5.1r11"
DC_NATIVE=1
DC_WIBO="$W"
EOF
echo "== split Sega's code into asm/ on your machine, then build"
( cd ct2-us && python3 tools/1-2-baseline/split_asm.py 1ST_READ.BIN "$(cat BASE)" functions.txt . && bash build.sh )
python3 tools/shcmatch/ct2exact.py ct2-us
bash tools/shcmatch/workspace.sh ct2
echo "Ready. Next: read AGENTS.md"
