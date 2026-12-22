#!/usr/bin/env bash
# For one release, ask fcmp how far each function is from Sega's: SCORE = instructions not in common (0 = match).
# Writes $SHCWORK/score-<game>-<release>.tsv:  <file> <function> <score>      (files compile in parallel)
# usage: bash tools/shcmatch/score.sh ct1|ct2 [release]     (needs workspace.sh and fetch.sh done)
set -uo pipefail
G="${1:?usage: score.sh ct1|ct2 [release]}"; V="${2:-shc-v5.1r03}"
W="${SHCWORK:-$HOME/shcmatch-work}"; export PATH="$W:$PATH"
OUT="$W/score-$G-$V.tsv"; : > "$OUT"
N="$(nproc)"; TMP="$W/score-run-$G"; rm -rf "$TMP"; mkdir -p "$TMP"
one() {  # worker k of N: private copy of the workspace, every N-th file
  k="$1"; R="$TMP/w$k"; mkdir -p "$R"; cp -r "$W/ws-$G"/* "$R"/; cd "$R"
  echo "SDK_PATH=\"$W/hyb/$V\"" > .env
  FC=tools/fcmp.py; [ -f "$FC" ] || FC=tools/common/fcmp.py
  i=0
  for f in src/*.c; do
    i=$((i+1)); [ $((i % N)) -eq "$k" ] || continue
    u="$(basename "$f" .c)"
    FCMP_DIR=build/fcx timeout 300 python3 "$FC" "$f" --score 2>&1 | awk -v f="$u" '$1=="SCORE"{print f "\t" $2 "\t" $3}' >> "$TMP/out$k.tsv"
  done
}
for k in $(seq 0 $((N-1))); do one "$k" & done
wait
cat "$TMP"/out*.tsv > "$OUT" 2>/dev/null; rm -rf "$TMP"
echo "scores: $OUT ($(wc -l < "$OUT") functions)"
