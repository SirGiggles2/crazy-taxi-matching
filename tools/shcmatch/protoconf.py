"""How often do our C files disagree about a function's signature? Stdlib only.
Run: python3 -I tools/shcmatch/protoconf.py ct1|ct2

Reads $SHCWORK/ws-<game>/src/*.c. A signature is a one-line prototype (`int f(int a4, int a5);`) or a definition header
(`int f(int a4)` followed by `{`). Names are normalised by dropping parameter names. Prints how many functions are declared
or defined with more than one distinct signature, and examples. This is what makes joined files fail with
"Prototype mismatch".
"""
import os
import re
import sys
from collections import defaultdict

game = sys.argv[1] if len(sys.argv) > 1 else sys.exit(__doc__)
work = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
src = os.path.join(work, 'ws-' + game, 'src')
PROTO = re.compile(r'^\s*((?:unsigned\s+|signed\s+|const\s+|struct\s+\w+\s*\*?\s*)?[A-Za-z_][\w\s\*]*?)\s*(\**)\s*([A-Za-z_]\w*)\s*\(([^()]*)\)\s*(;|\{)?\s*$')


def norm_params(p):
    out = []
    for part in p.split(','):
        part = part.strip()
        if not part or part == 'void':
            continue
        part = re.sub(r'\b[A-Za-z_]\w*$', '', part).strip() if re.search(r'[\s\*]\s*[A-Za-z_]\w*$', part) else part
        out.append(re.sub(r'\s+', ' ', part))
    return '(%s)' % ', '.join(out)


sig = defaultdict(lambda: defaultdict(set))       # name -> signature -> files
defs = defaultdict(set)                           # name -> files that define it
for f in sorted(os.listdir(src)):
    if not f.endswith('.c'):
        continue
    lines = open(os.path.join(src, f), encoding='latin1').read().split('\n')
    for i, line in enumerate(lines):
        if line.startswith((' ', '\t', '#', '/')) or '(' not in line:
            continue
        m = PROTO.match(line)
        if not m:
            continue
        ret, stars, name, params, tail = m.groups()
        if ret.strip() in ('return', 'else', 'if', 'while', 'for', 'switch'):
            continue
        is_def = tail == '{' or (tail is None and i + 1 < len(lines) and lines[i + 1].strip() == '{')
        if tail is None and not is_def:
            continue
        s = '%s%s %s' % (re.sub(r'\s+', ' ', ret.strip()), stars, norm_params(params))
        sig[name][s].add(f)
        if is_def:
            defs[name].add(f)
conf = {n: v for n, v in sig.items() if len(v) > 1}
print('%s: %d function names seen, %d with more than one signature (%.1f%%)' % (game, len(sig), len(conf), 100.0 * len(conf) / max(1, len(sig))))
kinds = defaultdict(int)
for n, v in conf.items():
    rets = {s.split(' (')[0] for s in v}
    kinds['return type differs' if len(rets) > 1 else 'parameters differ'] += 1
print(dict(kinds))
for n in list(conf)[:6]:
    print('  %s:' % n)
    for s, fs in conf[n].items():
        print('      %-60s %s' % (s[:60], ','.join(sorted(fs))[:40]))
multi_def = {n: f for n, f in defs.items() if len(f) > 1}
print('functions defined in more than one file: %d' % len(multi_def))
