#!/usr/bin/env bash
# Score every function of every compiled group unit: SCORE = instructions not in common with Sega's (0 = match).
# Needs mkunit.py and unitsweep.sh (it uses their run dir). Writes $SHCWORK/unitscore-<game>.tsv:
#   <unit> <function> <score> <our bytes> <original bytes>
# usage: bash tools/shcmatch/unitscore.sh ct1|ct2
set -uo pipefail
G="${1:?usage: unitscore.sh ct1|ct2}"
W="${SHCWORK:-$HOME/shcmatch-work}"; export PATH="$W:$PATH"
R="$W/us-run-$G"
cat > "$W/unitscore-one.sh" <<'EOS'
#!/usr/bin/env bash
R="$1"; u="$2"; cd "$R"
FC=tools/fcmp.py; [ -f "$FC" ] || FC=tools/common/fcmp.py
FCMP_DIR="build/sc_$u" timeout 300 python3 "$FC" "src/$u.c" --score 2>&1 | awk -v u="$u" '$1=="SCORE"{s[$2]=$3} $2=="MATCH"||$2=="differs"{b=""; if(match($0,/C [0-9]+ bytes/)){b=substr($0,RSTART+2,RLENGTH-8)} o=""; if(match($0,/original [0-9]+/)){o=substr($0,RSTART+9,RLENGTH-9)} if($1 in s) print u "\t" $1 "\t" s[$1] "\t" b "\t" o}'
rm -rf "build/sc_$u"
EOS
good=$(grep -v -P '\tFAIL\t' "$W/unitres-$G.tsv" | cut -f1 | sort -u)
echo "$good" | xargs -P "$(nproc)" -n1 bash "$W/unitscore-one.sh" "$R" > "$W/unitscore-$G.tsv"
echo "scored $(wc -l < "$W/unitscore-$G.tsv") functions in $(echo "$good" | wc -l) units"
awk -F'\t' '{if($3==0)m++; else if($3<=20)n++; else t++} END{print "match " m ", near (1-20) " n ", far (21+) " t}' "$W/unitscore-$G.tsv"
