"""poolfix: repair wrong address constants in generated C, keeping only changes the compiler confirms.

For each unit in poolscan-<game>.tsv with DIFF rows: pair every wrong C address with the one Sega address
that is clearly its partner (unique, within 0x4000), rewrite it in that function, recompile the unit with
tools/fcmp.py --score, and discard rewrites that worsen their function's score. Save the remaining edits only
if the final rebuild preserves every baseline score. The score cannot detect a wrong pool value. Kept rewrites
are written into units-<game>/<unit>.c and logged to <repo>/tools/shcmatch/poolfix/<game>.tsv
(unit, function, old address, new address, score before, score after).

    python3 -I tools/shcmatch/poolfix.py <workdir> <game>        e.g.  ~/shcmatch-work ct2
Needs poolscan.py output and the run dir <workdir>/us-run-<game> (made by unitsweep.sh).
"""
import os
import runpy
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

work, game = os.path.expanduser(sys.argv[1]), sys.argv[2]
units = os.path.join(work, 'units-' + game)
logdir = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'poolfix')
source_tools = runpy.run_path(os.path.join(os.path.dirname(__file__), 'matched.py'))
extract = source_tools['extract']
code_only = source_tools['code_only']
C_ADDRESS = source_tools['C_ADDRESS']


def pairs(only_c, only_s):
    out = {}
    for a in only_c:
        near = [b for b in only_s if abs(b - a) <= 0x4000]
        if len(near) == 1 and sum(1 for x in only_c if abs(x - near[0]) <= 0x4000) == 1:
            out[a] = near[0]
    return out


def rewrite(text, name, mp):
    start, end = extract(text, name)
    body = text[start:end]
    for literal in reversed(list(C_ADDRESS.finditer(code_only(body)))):
        old = int(literal[1], 16)
        if old in mp:
            body = body[:literal.start()] + f'0x{mp[old]:X}' + body[literal.end(1):]
    return text[:start] + body + text[end:]


def scores(run, unit, src):
    open(os.path.join(run, 'src', unit + '.c'), 'w').write(src)
    env = dict(os.environ, FCMP_DIR='build/pf_' + unit, PATH=work + os.pathsep + os.environ['PATH'])
    fc = 'tools/fcmp.py' if os.path.exists(os.path.join(run, 'tools/fcmp.py')) else 'tools/common/fcmp.py'
    try:
        result = subprocess.run(['python3', fc, 'src/%s.c' % unit, '--score'], cwd=run, env=env,
                                capture_output=True, text=True, errors='replace', timeout=240)
        out = result.stdout if result.returncode == 0 else ''
    except subprocess.TimeoutExpired:
        out = ''
    subprocess.run(['rm', '-rf', os.path.join(run, 'build/pf_' + unit)])
    return {l.split()[1]: int(l.split()[2]) for l in out.splitlines() if l.startswith('SCORE ')}


def do_unit(run, item):
    unit, rows = item
    orig = open(os.path.join(units, unit + '.c'), errors='replace').read()
    base = scores(run, unit, orig)
    edits, new = {}, orig
    for name, only_c, only_s in rows:
        mp = pairs(only_c, only_s)
        if mp and extract(new, name) and name in base:
            new = rewrite(new, name, mp)
            edits[name] = mp
    if not edits:
        return []
    after = scores(run, unit, new)
    # A score counts instructions, and an address sits in the pool as data, so a right address often leaves the
    # score unchanged. Keep a rewrite unless its function scores worse or stops compiling.
    keep = [n for n in edits if n in after and after[n] <= base[n]]
    if keep != list(edits):
        new = orig
        for name in keep:
            new = rewrite(new, name, edits[name])
        after = scores(run, unit, new) if keep else base
    if not keep or any(after.get(name, score + 1) > score for name, score in base.items()):
        return []
    open(os.path.join(units, unit + '.c'), 'w').write(new)
    return [(unit, n, '%08x' % a, '%08x' % b, base[n], after[n])
            for n in keep for a, b in edits[n].items()]


byunit = {}
for l in open(os.path.join(work, 'poolscan-%s.tsv' % game)):
    f = l.rstrip('\n').split('\t')
    if len(f) < 6 or f[3] != 'DIFF':
        continue
    c = [int(x, 16) for x in f[4].split(',') if x]
    s = [int(x, 16) for x in f[5].split(',') if x]
    byunit.setdefault(f[0], []).append((f[1], c, s))

with tempfile.TemporaryDirectory(prefix='poolfix-', dir=work) as scratch:
    run = os.path.join(scratch, 'run')
    shutil.copytree(os.path.join(work, 'us-run-' + game), run, ignore=shutil.ignore_patterns('build'))
    with ThreadPoolExecutor(os.cpu_count() or 4) as ex:
        res = [r for part in ex.map(lambda item: do_unit(run, item), byunit.items()) for r in part]
os.makedirs(logdir, exist_ok=True)
with open(os.path.join(logdir, game + '.tsv'), 'w') as f:
    for r in res:
        f.write('\t'.join(map(str, r)) + '\n')
fixed = {(r[0], r[1]) for r in res}
zero = {(r[0], r[1]) for r in res if r[5] == 0}
print('kept rewrites in %d functions; %d now score 0' % (len(fixed), len(zero)))
