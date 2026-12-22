#!/usr/bin/env bash
# Totals per SHC release from sweep.sh results.   usage: bash tools/shcmatch/summary.sh ct1|ct2
W="${SHCWORK:-$HOME/shcmatch-work}"; cd "$W/res-${1:?usage: summary.sh ct1|ct2}" || exit 1
printf '%-14s %8s %8s %7s | %5s %6s %8s %10s %5s\n' release match differs match% ok empty no-table asm-reject error
for f in shc-*.txt; do
  awk -v n="${f%.txt}" '$1=="DONE"{next} {m+=$2; d+=$3; s[$5]++}
    END {printf "%-14s %8d %8d %6.1f%% | %5d %6d %8d %10d %5d\n", n, m, d, (m+d>0?100*m/(m+d):0), s["ok"], s["empty"], s["no-table"], s["asm-reject"], s["error"]}' "$f"
done
