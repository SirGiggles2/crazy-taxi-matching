#!/usr/bin/env bash
# Build the compare workspace for one game from this repo's own C, the US executable and the US-address function
# table (CT2: ct2-us/functions.txt; CT1: high-confidence rows of the EU-to-US map). Nothing is written inside the repo.
# usage: bash tools/shcmatch/workspace.sh ct1|ct2     (run from the repo root, in WSL or Linux)
set -euo pipefail
G="${1:?usage: workspace.sh ct1|ct2}"
R="$(pwd)"; W="${SHCWORK:-$HOME/shcmatch-work}"
case "$G" in
  ct1) if [ -d "$R/ct1-us" ]; then D="$R/ct1-us"; EXE="$D/1ST_READ.BIN"; MAP=""; else D="$R/crazy-taxi-decomp"; EXE="$D/us_1ST_READ.BIN"; MAP="$R/tools/usport/out/ct1/eu2us.tsv"; fi;;
  ct2) D="$R/ct2-us"; EXE="$D/1ST_READ.BIN"; MAP="$R/tools/usport/out/eu2us.tsv";;
  *) echo "game must be ct1 or ct2"; exit 1;;
esac
O="$W/ws-$G"; rm -rf "$O"; mkdir -p "$O"
cp -r "$D/tools" "$D/src" "$D/BASE" "$O/"
cp "$EXE" "$O/1ST_READ.BIN"
# GCC-only line (__attribute__((...)) before a global): SHC cannot parse it. Stripped in this private copy only.
sed -i -E 's/__attribute__\(\((weak, )?section\("[^"]*"\)\)\) ?//' "$O"/src/*.c
if [ "$G" = ct2 ] || [ -z "$MAP" ]; then
  # ct2-us/functions.txt is at US addresses (tools/shcmatch/ct2ustable.py: map rows checked against the US bytes,
  # ct2-pinned.txt, the matched units' own lines).
  grep '^F ' "$D/functions.txt" > "$O/functions.txt"
else
  awk -F'\t' 'NR>1 && $6=="high" {printf "F %s %s %s\n",$4,$5,$3}' "$MAP" > "$O/functions.txt"
fi
echo "$G workspace: $O  ($(wc -l < "$O/functions.txt") functions, exe sha1 $(sha1sum "$O/1ST_READ.BIN" | cut -c1-12))"
