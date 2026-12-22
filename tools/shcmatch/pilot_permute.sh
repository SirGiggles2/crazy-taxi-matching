#!/usr/bin/env bash
# Pilot: run the repo's permuter (tools/permute.py) on a sample of near-ish functions and report how many reach score 0.
# Picks functions of 8-60 instructions with score 3-20, spread evenly. Three workers, each with its own workspace copy.
# usage: bash tools/shcmatch/pilot_permute.sh ct1|ct2 [count] [iters] [release]
set -uo pipefail
G="${1:?usage: pilot_permute.sh ct1|ct2 [count] [iters] [release]}"; N="${2:-24}"; IT="${3:-40}"; V="${4:-shc-v5.1r03}"
W="${SHCWORK:-$HOME/shcmatch-work}"; export PATH="$W:$PATH"
OUT="$W/pilot-$G"; rm -rf "$OUT"; mkdir -p "$OUT"
awk -F'\t' -v tbl="$W/ws-$G/functions.txt" -v n="$N" 'BEGIN{while((getline l < tbl)>0){split(l,p," "); sz[p[4]]=p[3]/2}}
  $3>=3 && $3<=20 && ($2 in sz) && sz[$2]>=8 && sz[$2]<=60 {print $1 "\t" $2 "\t" $3 "\t" sz[$2]}' "$W/score-$G-$V.tsv" > "$OUT/cand.tsv"
total=$(wc -l < "$OUT/cand.tsv"); step=$(( total / N )); [ "$step" -lt 1 ] && step=1
awk -v s="$step" 'NR%s==1' "$OUT/cand.tsv" | head -n "$N" > "$OUT/sample.tsv"
echo "candidates: $total, sampled: $(wc -l < "$OUT/sample.tsv")"
run_worker() {
  k="$1"; R="$OUT/w$k"; mkdir -p "$R"; cp -r "$W/ws-$G"/* "$R"/; cd "$R"
  echo "SDK_PATH=\"$W/hyb/$V\"" > .env
  P=tools/permute.py; [ -f "$P" ] || P=tools/common/permute.py
  awk -v k="$k" 'NR%3==k' "$OUT/sample.tsv" | while IFS=$'\t' read -r f fn s z; do
    t0=$(date +%s)
    res=$(timeout 900 python3 "$P" "src/$f.c" "$fn" --iters "$IT" --jobs 4 --out "$R/$fn.best.c" 2>&1 | tail -3 | tr '\n' ' ' | cut -c1-120)
    echo -e "$f\t$fn\tstart=$s\t$(( $(date +%s) - t0 ))s\t$res" >> "$OUT/results.tsv"
  done
}
for k in 0 1 2; do run_worker "$k" & done
wait
echo "done: $OUT/results.tsv"; wc -l < "$OUT/results.tsv"
