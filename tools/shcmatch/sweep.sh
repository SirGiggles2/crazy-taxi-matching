#!/usr/bin/env bash
# Compile every src/*.c of a game with each SHC release (all releases in parallel) and compare each function with
# Sega's bytes, instruction by instruction, addresses masked (the repo's own tools/fcmp.py).
# One line per file in $SHCWORK/res-<game>/<release>.txt:   <file> <MATCH n> <differs n> <errors n> <status>
# One line per function in $SHCWORK/res-<game>/<release>.fn.tsv:   <file> <function> <MATCH|differs>
# status: ok | empty (no code in the file) | no-table (its functions are not in the function table: hand-written
# or new code) | asm-reject (SHC compiled it but every SHC release's asmsh rejects the output: seen only for
# FSRRA and FSCA, which are not in the SH7750 of the Dreamcast) | error (anything else that failed)
# usage: bash tools/shcmatch/sweep.sh ct1|ct2 [release ...]
set -uo pipefail
G="${1:?usage: sweep.sh ct1|ct2 [release ...]}"; shift || true
W="${SHCWORK:-$HOME/shcmatch-work}"; export PATH="$W:$PATH"
REL="${*:-shc-v5.0r26 shc-v5.0r28 shc-v5.0r31 shc-v5.0r32 shc-v5.1r01 shc-v5.1r03 shc-v5.1r04 shc-v5.1r08 shc-v5.1r11 shc-v5.1r13}"
OUT="$W/res-$G"; mkdir -p "$OUT"
for v in $REL; do
  rm -f "$OUT/$v.txt" "$OUT/$v.fn.tsv"
  (
    R="$W/run-$G-$v"; rm -rf "$R"; mkdir -p "$R"; cp -r "$W/ws-$G"/* "$R"/; cd "$R"
    echo "SDK_PATH=\"$W/hyb/$v\"" > .env
    FC=tools/fcmp.py; [ -f "$FC" ] || FC=tools/common/fcmp.py
    for f in src/*.c; do
      u="$(basename "$f" .c)"
      out="$(FCMP_DIR=build/fcx timeout 300 python3 "$FC" "$f" 2>&1)"
      m=$(echo "$out" | grep -c ' MATCH'); d=$(echo "$out" | grep -c 'differs')
      echo "$out" | awk -v f="$u" '$2=="MATCH"||$2=="differs"{print f "\t" $1 "\t" $2}' >> "$OUT/$v.fn.tsv"
      if [ $((m + d)) -gt 0 ]; then st=ok; e=0
      elif ! grep -q -E '^[A-Za-z_].*\)[[:space:]]*(\{|$)' "$f"; then st=empty; e=0
      elif echo "$out" | grep -q -E 'link: no output|Empty source program'; then st=empty; e=0
      elif echo "$out" | grep -q 'ILLEGAL MNEMONIC'; then st=asm-reject; e=0
      elif [ -z "$(echo "$out" | tr -d '[:space:]')" ]; then st=no-table; e=0
      else st=error; e=1; fi
      echo "$u $m $d $e $st" >> "$OUT/$v.txt"
    done
    echo DONE >> "$OUT/$v.txt"
    rm -rf "$R"
  ) &
done
wait
echo "sweep done: $OUT"
