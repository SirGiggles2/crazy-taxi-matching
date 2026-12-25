#!/usr/bin/env bash
# One command from a fresh clone to checked builds. Linux x86_64 or WSL.
#   bash start.sh <Crazy Taxi 1 US> <Crazy Taxi 2 US>      each is a 1ST_READ.BIN or a disc .gdi; any order; one game alone works too
set -euo pipefail
cd "$(dirname "$0")"
[ $# -gt 0 ] || { echo "usage: bash start.sh <Crazy Taxi 1 US> <Crazy Taxi 2 US>   (1ST_READ.BIN or disc .gdi, one or both)"; exit 1; }
W="${SHCWORK:-$HOME/shcmatch-work}"
GAMES=""
for IN in "$@"; do
  T="$(mktemp)"
  case "$IN" in
    *.gdi|*.GDI) python3 ct2-us/tools/gdi_read.py "$IN" 1ST_READ.BIN "$T";;
    *) cp "$IN" "$T";;
  esac
  case "$(sha256sum "$T" | cut -d' ' -f1)" in
    67daaabc743ad6da0515cc25363eaf5e6624fba9353cda4dabfe2ee5c610c044) g=ct1;;
    8057a8e37636ad78b1fc70ee590bd314686546b13ffe100623d86b572aec53c1) g=ct2;;
    *) rm "$T"; echo "[ERROR] $IN is not the US release of Crazy Taxi 1 (v1.004) or Crazy Taxi 2"; exit 1;;
  esac
  mv "$T" "$g-us/1ST_READ.BIN"; GAMES="$GAMES $g"; echo "$g: $IN is the right file"
done
echo "== compiler (public decomp.me archive) and wibo"
bash tools/shcmatch/fetch.sh
for g in $GAMES; do
  cat > "$g-us/.env" <<EOF
SDK_PATH="$W/hyb/shc-v5.1r03"
SDK_R13_PATH="$W/sdk/shc-v5.1r13"
SDK_R11_PATH="$W/sdk/shc-v5.1r11"
SDK_R08_PATH="$W/sdk/shc-v5.1r08"
SDK_R01_PATH="$W/hyb/shc-v5.1r01"
SDK_R32_PATH="$W/sdk/shc-v5.0r32"
SDK_R28_PATH="$W/sdk/shc-v5.0r28"
DC_NATIVE=1
DC_WIBO="$W"
EOF
  echo "== $g: split Sega's code into asm/ on your machine, then build"
  ( cd "$g-us" && python3 tools/1-2-baseline/split_asm.py 1ST_READ.BIN "$(cat BASE)" functions.txt . && bash build.sh )
  python3 tools/shcmatch/ct2exact.py --game "$g" "$g-us"
  bash tools/shcmatch/workspace.sh "$g"
done
echo "Ready. Next: read AGENTS.md"
