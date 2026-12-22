#!/usr/bin/env bash
# Compile every group unit from mkunit.py (units-<game>/grp_*.c) and compare its functions with Sega's bytes.
# Writes $SHCWORK/unitres-<game>.tsv (<unit> <function> <MATCH|differs>, or <unit> FAIL <error>) and prints totals
# against the single-file sweep of the same release, plus the most common compile errors.
# usage: bash tools/shcmatch/unitsweep.sh ct1|ct2 [release]
set -uo pipefail
G="${1:?usage: unitsweep.sh ct1|ct2 [release]}"; V="${2:-shc-v5.1r03}"
HERE="$(cd "$(dirname "$0")" && pwd)"
W="${SHCWORK:-$HOME/shcmatch-work}"; export PATH="$W:$PATH"
R="$W/us-run-$G"; rm -rf "$R"; cp -r "$W/ws-$G" "$R"; cp "$W/units-$G"/grp_*.c "$R/src/"
echo "SDK_PATH=\"$W/hyb/$V\"" > "$R/.env"
ls "$W/units-$G" | grep '^grp_' | sed 's/\.c$//' | xargs -P "$(nproc)" -n1 bash "$HERE/unitone.sh" "$R" > "$W/unitres-$G.tsv"
total=$(ls "$W/units-$G" | grep -c '^grp_')
echo "units: $total, compile failed: $(grep -c -P '\tFAIL\t' "$W/unitres-$G.tsv")"
awk -F'\t' '$2!="FAIL"{c[$3]++} END{print "functions in good units: MATCH " c["MATCH"] ", differs " c["differs"]}' "$W/unitres-$G.tsv"
REF="$W/res-$G/$V.fn.tsv"
[ -f "$REF" ] && awk -F'\t' -v ref="$REF" 'BEGIN{while((getline l < ref)>0){split(l,p,"\t"); b[p[2]]=p[3]}} $2!="FAIL"{ if($2 in b){n++; if(b[$2]=="MATCH")s++; if($3=="MATCH")u++; if(b[$2]=="MATCH"&&$3!="MATCH")lost++; if(b[$2]!="MATCH"&&$3=="MATCH")gained++}} END{print "same " n " functions: single-file MATCH " s ", unit MATCH " u ", gained " gained+0 ", lost " lost+0}' "$W/unitres-$G.tsv"
echo "first errors:"; grep -P '\tFAIL\t' "$W/unitres-$G.tsv" | cut -f3 | sed 's/^[^:]*: *//' | sort | uniq -c | sort -rn | head -8
