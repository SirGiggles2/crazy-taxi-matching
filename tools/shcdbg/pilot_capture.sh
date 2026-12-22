#!/bin/bash
# Modern SHC pilot, step 1 (docs/findings/shc-pilot-r13.md). Run in WSL from anywhere:
#   bash tools/shcdbg/pilot_capture.sh src/sa2sdk/<dir>/<unit>.c
# Capture shcpep's inputs (snapshot at shcpep start) and outputs (snapshot at shcasm start), twice each, for one unit.
set -e
U=$1; NAME=$(basename $U .c)
CR="$(cd "$(dirname "$0")/../.." && pwd)"; cd "$CR/ct2-us"
SDK=$HOME/shcmatch-work/sdk/shc-v5.1r13; SHC=$SDK/bin/shc.exe; SHCW="Z:$(echo $SDK/bin | tr / '\\')"
export PATH=$HOME/shcmatch-work:$PATH
read -r FLAGS INC OPTS < <(python3 -I - "$U" <<'PY'
import re, sys, os
u = sys.argv[1]
opts = re.match(r'\s*/\*\s*@unit\s+\S+(?:\s+@data\s+\S+)?\s*(.*?)\s*\*/', open(u).readline()).group(1).split()
fs = next((o[1:-5] for o in opts if re.fullmatch(r'\+\w+flags', o)), None)
fl = [f for f in open('tools/1-2-baseline/shc_flags%s.txt' % ('.' + fs if fs else '')).read().split() if not f.startswith('-include=')]
inc = [o[5:] for o in opts if o.startswith('+inc=')] + ['src'] + [d for d in ('src', 'modules', 'events', 'sdk/include', 'sdk') if os.path.isdir(d)]
print(','.join(fl), '-include=' + ','.join(d.replace('/', '\\') for d in inc), ','.join(o for o in opts if not o.startswith(('+', '@'))) or '-')
PY
)
FL=${FLAGS//,/ }; [ "$OPTS" = "-" ] && OPTS=""; OP=${OPTS//,/ }
L=$HOME/shcmatch-work/ct2us; ln -sfn "$CR/ct2-us" "$L"      # space-free path for SHC's -include list
D=$HOME/shcmatch-work/pilot-r13/$NAME; W=$D/work; mkdir -p $W
trap 'rm -rf "$W"' EXIT      # also on an early exit from set -e
IL=""; i=0; for d in $(echo ${INC#-include=} | tr ',' ' '); do d=${d//\\//}; ln -sfn "$L/$d" $W/i$i; IL="$IL,i$i"; i=$((i+1)); done
INC="-include=${IL#,}"
echo "FL=$FL INC=$INC OP=$OP"
for run in 1 2; do for stage in shcpep shcasm; do
  cd $W; rm -rf tmp u.s; mkdir tmp; cp "$L/$U" u.c
  SNAP_DEST=$D/run$run/$stage-in SHC_LIB=$SHCW SHC_INC=$SHCW SHC_TMP=tmp \
    python3 -I "$CR/tools/shcdbg/shcdbg.py" --exe $stage.exe --script "$CR/tools/shcdbg/scripts/snap.py" -- \
    wibo $SHC u.c -code=asm -object=u.s $FL $INC $OP | grep '^\[snap\]'
  cp u.s $D/run$run/u.s
done; done
cd $D; echo "== $D"; ls -la run1/shcpep-in run1/shcasm-in | awk '{print $5, $9}'
# SHC names its temp folder SHCxxxx per run; .prm holds that path and .cmn a date-time, so expect those to differ.
for k in shcpep-in shcasm-in; do a=$(ls -d run1/$k/SHC*); b=$(ls -d run2/$k/SHC*)
  for f in $(ls $a); do cmp -s $a/$f $b/$f && echo "same $k/$f" || echo "DIFF $k/$f $(cmp -l $a/$f $b/$f 2>&1 | wc -l) bytes"; done; done
cmp -s run1/u.s run2/u.s && echo "same u.s" || echo "DIFF u.s"
