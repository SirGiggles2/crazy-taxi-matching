#!/usr/bin/env bash
# Run every line of a settings file (name release sed-expr) through sweep.sh, one setting at a time.
# Skips settings whose output exists. usage: bash runall.sh settings.txt
HERE="$(cd "$(dirname "$0")" && pwd)"; W=${SHCWORK:-$HOME/shcmatch-work}
while read -r n r e; do
  [ -z "$n" ] && continue
  [ -s "$W/hopt/out/$n.tsv" ] && continue
  bash "$HERE/sweep.sh" "$n" "$r" "$e" ALL
done < "${1:?usage: runall.sh settings.txt}"
