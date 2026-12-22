"""protofix: make failing group units compile by widening prototypes the failing line calls.

A unit that fails with "Number of parameters mismatch" (2202) has a call whose argument count differs from the unit's
prototype for that function. For each such unit this tool loops:
  compile (tools/fcmp.py, no function filter) -> read the first error line -> for every function called on that line
  that has a parameter list in its prototype, rewrite the prototype to the empty form `RET name();` -> recompile.
It stops when the unit compiles, when the error is not a parameter-count/convert error, or after 12 rounds.
Rewrites go into units-<game>/<unit>.c; each changed prototype is logged to tools/shcmatch/protofix/<game>.tsv
(unit, function, old prototype). Units that still fail are left as they were.

    python3 -I tools/shcmatch/protofix.py <workdir> <game>        e.g.  ~/shcmatch-work ct2
Needs unitres-<game>.tsv (FAIL rows, from unitsweep.sh) and the run dir <workdir>/us-run-<game>.
Note: an empty prototype passes float arguments as double, so a function that compiles now may still need work.
"""
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

work, game = os.path.expanduser(sys.argv[1]), sys.argv[2]
run = os.path.join(work, 'us-run-' + game)
units = os.path.join(work, 'units-' + game)
logdir = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'protofix')
ERR = re.compile(r'u\.c\((\d+)\) : (\d+) \(E\)')
CALLEES = (2202, 2203, 2204, 2212, 2213)       # parameter count / parameter conversion errors


def compile_unit(unit, text):
    open(os.path.join(run, 'src', unit + '.c'), 'w').write(text)
    env = dict(os.environ, FCMP_DIR='build/pt_' + unit, PATH=work + os.pathsep + os.environ['PATH'])
    fc = 'tools/fcmp.py' if os.path.exists(os.path.join(run, 'tools/fcmp.py')) else 'tools/common/fcmp.py'
    try:
        r = subprocess.run(['python3', fc, 'src/%s.c' % unit], cwd=run, env=env, capture_output=True,
                           text=True, errors='replace', timeout=240)
        out = r.stdout + r.stderr                          # the compiler's errors can arrive on either
    except subprocess.TimeoutExpired:
        out = 'TIMEOUT'
    subprocess.run(['rm', '-rf', os.path.join(run, 'build/pt_' + unit)])
    return out


def do_unit(unit):
    orig = open(os.path.join(units, unit + '.c'), errors='replace', newline='').read()
    text, log = orig, []
    for _ in range(12):
        out = compile_unit(unit, text)
        m = ERR.search(out)
        if not m:
            break                                          # no error line: compiled (or timed out)
        line_no, code = int(m.group(1)), int(m.group(2))
        if code not in CALLEES:
            break
        lines = text.split('\n')
        if line_no > len(lines):
            break
        names = set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', lines[line_no - 1]))
        changed = False
        for name in names:
            pat = re.compile(r'(?m)^((?:unsigned |signed )?\w[\w ]*?\*?\s*)\b%s\s*\(([^)]+)\)\s*;' % re.escape(name))
            pm = pat.search(text)
            if pm and pm.group(2).strip() not in ('', 'void'):
                log.append((unit, name, pm.group(0).strip()))
                text = text[:pm.start()] + pm.group(1) + name + '();' + text[pm.end():]
                changed = True
        if not changed:
            break
    ok = not ERR.search(compile_unit(unit, text)) and log
    if ok:
        open(os.path.join(units, unit + '.c'), 'w', newline='').write(text)
    open(os.path.join(run, 'src', unit + '.c'), 'w').write(text if ok else orig)
    return log if ok else []


fails = [l.split('\t')[0] for l in open(os.path.join(work, 'unitres-%s.tsv' % game)) if '\tFAIL\t' in l]
with ThreadPoolExecutor(os.cpu_count() or 4) as ex:
    res = list(ex.map(do_unit, fails))
os.makedirs(logdir, exist_ok=True)
with open(os.path.join(logdir, game + '.tsv'), 'w') as f:
    for part in res:
        for r in part:
            f.write('\t'.join(r) + '\n')
print('failing units: %d, now compile: %d' % (len(fails), sum(1 for p in res if p)))
