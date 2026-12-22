#!/usr/bin/env bash
# dk-setup smoke test. Run in WSL from the repo root: bash skills/decomp-king/dk-setup/smoke.sh
# Compiles candidate fixtures, exercises the pool check, and rebuilds an exact CT1 unit.
set -euo pipefail
trap 'echo "SMOKE FAIL" >&2' ERR
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../../.." && pwd)"
W="${SHCWORK:-$HOME/shcmatch-work}"; export PATH="$W:$PATH"
[ -d "$W/ws-ct1" ] || { echo "SMOKE FAIL: no $W/ws-ct1 (run tools/shcmatch/workspace.sh ct1)"; exit 1; }
[ -d "$W/hyb/shc-v5.1r03" ] || { echo "SMOKE FAIL: no $W/hyb/shc-v5.1r03 (run tools/shcmatch/fetch.sh)"; exit 1; }
R="$(mktemp -d "$W/smoke-XXXXXX")"
trap 'rm -rf "$R"' EXIT
cp -r "$W/ws-ct1"/* "$R"/
cd "$R"; echo "SDK_PATH=\"$W/hyb/shc-v5.1r03\"" > .env
cp "$HERE/smoke_ct1.c" src/dk_smoke.c
FC=tools/fcmp.py; [ -f "$FC" ] || FC=tools/common/fcmp.py
out=$(FCMP_DIR=build/fc python3 "$FC" src/dk_smoke.c 2>&1); echo "$out" | grep -E "MATCH|differs"
ok=1
for f in GetLightVector pfAddChar CopyBackupBuffer End_Time_Count; do
  echo "$out" | grep -Eq "^$f +MATCH" || { echo "expected MATCH: $f"; ok=0; }
done
echo "$out" | grep -Eq "^CourseTableGet +differs" || { echo "expected differs: CourseTableGet"; ok=0; }
[ "$ok" = 1 ]

python3 -I -B - "$ROOT/tools/shcmatch/matched.py" "$HERE/smoke_ct1.c" <<'PY'
import importlib.util
import os
from pathlib import Path
import sys

spec = importlib.util.spec_from_file_location('matched', sys.argv[1])
matched = importlib.util.module_from_spec(spec)
spec.loader.exec_module(matched)
source = Path(sys.argv[2]).read_text()
for name in ('GetLightVector', 'pfAddChar', 'CopyBackupBuffer', 'End_Time_Count'):
    start, end = matched.extract(source, name)
    if matched.pool_wrong(source[start:end], name, os.getcwd()):
        sys.exit(f'{name}: candidate pool check rejected the retail addresses')

start, end = matched.extract(source, 'pfAddChar')
wrong = source[start:end].replace('0x0C26C018', '0x0C26C01Cu')
if matched.pool_wrong(wrong, 'pfAddChar', os.getcwd()) != ['0c26c01c']:
    sys.exit('pfAddChar: candidate pool check missed the deliberately wrong address')
print('Pool check passed four candidates and rejected the wrong address')
PY

# Helper check: fcmp masks call targets, so a char struct (_slow_mvn) prints MATCH for Sega's _quick_mvn call.
sed 's/int b\[0x25B0 \/ 4\]/char b[0x25B0]/' "$HERE/smoke_ct1.c" > "$R/char_backup.c"
grep -q 'char b\[0x25B0\]' "$R/char_backup.c"
python3 -I -B "$ROOT/tools/shcmatch/matched.py" check ct1 "$HERE/smoke_ct1.c" CopyBackupBuffer GetLightVector
if python3 -I -B "$ROOT/tools/shcmatch/matched.py" check ct1 "$R/char_backup.c" CopyBackupBuffer > "$R/neg.txt"; then
  echo "helper check missed the char struct"; false
fi
grep -q -- '+_slow_mvn -_quick_mvn' "$R/neg.txt"
echo 'Helper check passed the int struct and rejected the char struct'

SHCWORK="$W" python3 -I -B "$ROOT/tools/shcmatch/verify_ct1_unit.py" \
  "$ROOT/tools/shcmatch/exact/ct1/palette.json" --image "$R/1ST_READ.BIN"
echo "SMOKE PASS"
