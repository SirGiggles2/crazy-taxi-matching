"""poolscan: find generated C that uses the wrong address constants.

For every scored function in unitscore-<game>.tsv, compare
  - the 0x0C...... constants written in its C (units-<game>/grp_N.c), with
  - the 0c...... pool values in Sega's code (tools/shdis.py --func, run in the workspace).
A constant that is in the C but not in Sega's pool (and the other way round) is a likely wrong address.
Read-only. Output: poolscan-<game>.tsv in the work dir, one row per function:
  unit, function, score, DIFF|same|NOFUNC, C-only addresses, Sega-only addresses (8-digit hex).

    python3 -I tools/shcmatch/poolscan.py <workdir> <game>      e.g.  ~/shcmatch-work ct2
"""
import os
import re
import runpy
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

work, game = os.path.expanduser(sys.argv[1]), sys.argv[2]
ws = os.path.join(work, 'ws-' + game)
units = os.path.join(work, 'units-' + game)

source_tools = runpy.run_path(os.path.join(os.path.dirname(__file__), 'matched.py'))
extract = source_tools['extract']
code_only = source_tools['code_only']
C_ADDRESS = source_tools['C_ADDRESS']
POOL = re.compile(r';\s*=\s*([0-9a-f]{8})\b', re.I)


def c_consts(unit, name):
    text = open(os.path.join(units, unit + '.c'), errors='replace').read()
    span = extract(text, name)
    if span is None:
        return None
    start, end = span
    return {int(x, 16) for x in C_ADDRESS.findall(code_only(text[start:end]))}


SHDIS = 'tools/shdis.py' if os.path.exists(os.path.join(ws, 'tools/shdis.py')) else 'tools/sim/shdis.py'  # CT1 kit: tools/sim/


def sega_pool(name):
    result = subprocess.run([sys.executable, SHDIS, '--func', name], cwd=ws,
                            capture_output=True, text=True, errors='replace')
    if result.returncode or not re.search(rf'^{re.escape(name)}:\s*$', result.stdout, re.M):
        return None
    vals = {int(x, 16) for x in POOL.findall(result.stdout)}
    return {v for v in vals if 0x0C000000 <= v <= 0x0CFFFFFF}


def one(row):
    unit, name, score = row[0], row[1], row[2]
    c = c_consts(unit, name)
    if c is None:
        return (unit, name, score, 'NOFUNC', '', '')
    s = sega_pool(name)
    if s is None:
        return (unit, name, score, 'NOFUNC', '', '')
    only_c, only_s = sorted(c - s), sorted(s - c)
    return (unit, name, score, 'DIFF' if (only_c or only_s) else 'same',
            ','.join('%08x' % v for v in only_c), ','.join('%08x' % v for v in only_s))


rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(work, 'unitscore-%s.tsv' % game))]
rows = [r for r in rows if len(r) >= 3 and r[2].isdigit()]   # score 0 too: SCORE cannot see a wrong address
with ThreadPoolExecutor(8) as ex:
    res = list(ex.map(one, rows))
with open(os.path.join(work, 'poolscan-%s.tsv' % game), 'w') as f:
    for r in res:
        f.write('\t'.join(map(str, r)) + '\n')
n = {k: sum(1 for r in res if r[3] == k) for k in ('DIFF', 'same', 'NOFUNC')}
print('scanned %d functions: %s' % (len(res), n))
