#!/usr/bin/env bash
# One group unit: compile units-<game>/<unit>.c and compare its functions with Sega's bytes. Used by unitsweep.sh.
# usage: unitone.sh <run dir> <unit name> ; prints "<unit>\t<function>\t<MATCH|differs>" lines, or "<unit>\tFAIL\t<first error>"
R="$1"; u="$2"
cd "$R" || exit 1
FC=tools/fcmp.py; [ -f "$FC" ] || FC=tools/common/fcmp.py
out=$(FCMP_DIR="build/fc_$u" timeout 300 python3 "$FC" "src/$u.c" 2>&1)
res=$(printf '%s\n' "$out" | awk -v u="$u" '$2=="MATCH"||$2=="differs"{print u "\t" $1 "\t" $2}')
if [ -n "$res" ]; then printf '%s\n' "$res"; else printf '%s\tFAIL\t%s\n' "$u" "$(printf '%s\n' "$out" | grep -v '^[[:space:]]*$' | head -1 | cut -c1-120)"; fi
rm -rf "build/fc_$u"
