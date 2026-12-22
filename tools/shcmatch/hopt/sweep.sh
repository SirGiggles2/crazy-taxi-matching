#!/usr/bin/env bash
# One CT2 option sweep: compile every ws-ct2/src file under one SHC release and flag set, score each function with
# fcmp.py --score (instructions not in common with Sega's, 0 = match). docs/findings/ct2-hidden-options.md.
# usage: bash sweep.sh <name> <release> <sed expr applied to shc_flags.txt, or -> [files list | ALL]
#   <release>: a folder name under $SHCWORK/hyb, or a path; HOPT_R13 in it stands for $SHCWORK (mkr13.sh's copy).
# writes $SHCWORK/hopt/out/<name>.tsv (file fn score), <name>.err (files with no score), <name>.flags. P=8 compiles at once.
set -uo pipefail
W=${SHCWORK:-$HOME/shcmatch-work}; H=$W/hopt; export PATH="$W:$PATH"
name=$1; rel=${2//HOPT_R13/$W}; ed=$3; list=${4:-ALL}
R=$H/run/$name; rm -rf "$R"; mkdir -p "$R" "$H/out"; cp -r "$W"/ws-ct2/* "$R"/
case "$rel" in /*) RP=$rel;; *) RP=$W/hyb/$rel;; esac
echo "SDK_PATH=\"$RP\"" > "$R/.env"
F=$R/tools/1-2-baseline/shc_flags.txt
[ "$ed" != "-" ] && sed -i -e "$ed" "$F"
cp "$F" "$H/out/$name.flags"
if [ "$list" = ALL ]; then ls "$R/src" | grep '\.c$' | sed 's/\.c$//' > "$R/files"; else cp "$list" "$R/files"; fi
# wibo sometimes hangs on one file: 60 s limit, one retry
one() {
  cd "$1"; u=$2
  for t in 1 2; do
    out=$(FCMP_DIR="build/fc_$u" timeout 60 python3 tools/fcmp.py "src/$u.c" --score 2>&1)
    printf '%s\n' "$out" | grep -q '^SCORE' && break
  done
  s=$(printf '%s\n' "$out" | awk -v f="$u" '$1=="SCORE"{print f "\t" $2 "\t" $3}')
  if [ -n "$s" ]; then printf '%s\n' "$s"; else printf '%s %s\n' "$u" "$(printf '%s\n' "$out" | grep -v '^\s*$' | head -2 | tr '\n' ' ' | cut -c1-200)" >&2; fi
  rm -rf "build/fc_$u"
}
export -f one
xargs -a "$R/files" -P "${P:-8}" -I{} bash -c 'one "$0" "$1"' "$R" {} > "$H/out/$name.tsv" 2> "$H/out/$name.err"
rm -rf "$R"
echo "$name: $(wc -l < "$H/out/$name.tsv") functions, $(wc -l < "$H/out/$name.err") files without a score"
