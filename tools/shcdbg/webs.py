#!/usr/bin/env python3
"""Why did SHC give this variable that register or stack slot? Prints the allocator's own table (SHC 5.1r03 and 5.1r01, WSL).

    python3 -I tools/shcdbg/webs.py t.c                       # one line per web (a variable's life, or a shared constant)
    python3 -I tools/shcdbg/webs.py t.c --flip i o            # what would put the LAST web `i` ahead of the last web `o`
    python3 -I tools/shcdbg/webs.py t.c --raw > dump.txt      # everything the compiler printed

With several functions in t.c, --func takes a name, or N for the N-th, counted from 0. Line 1 (`@unit` or `Partial`) gives the release and the options:
`+r01` is SHC 5.1r01 (CT1 game code), `+r28` 5.0r28, `+r32` 5.0r32, else 5.1r03. --flags adds to them.

    profit = priori - floor(sum of the clashing webs' priori / number of clashing webs)

Highest profit is coloured first. reg >= 0 is a register, 0 is none (a constant reloaded each time), < 0 is a stack colour.
Method and worked example: docs/findings/shc-webs.md.
"""
import argparse, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))


def command(path, flags, script):
    """The shcdbg.py call for one script, with the release and options of the file's line 1."""
    first = open(path, encoding='latin1').readline()
    words = first.replace('*/', ' ').replace('. ', ' ').split() if re.match(r'\s*/\*\s*(@unit|Partial)\b', first) else []
    release = next(('shc-v' + v for w, v in (('+r01', '5.1r01'), ('+r28', '5.0r28'), ('+r32', '5.0r32')) if w in words), 'shc-v5.1r03')
    flags = ' '.join([w for w in words if re.match(r'-[a-z]', w)] + ([flags] if flags else []))
    cmd = [sys.executable, '-I', HERE + '/shcdbg.py', '--exe', 'shcmdl.exe', '--release', release, '--script', HERE + '/scripts/' + script]
    return cmd + (['--flags=' + flags] if flags else []) + ['--compile', path]


def dump(path, flags):
    r = subprocess.run(command(path, flags, 'webs.py'), capture_output=True, text=True, errors='replace')
    return r.stdout + r.stderr


def number(path, func):
    """The place of a function in the file: a number as it is, a name looked up among the definitions that start in column 0."""
    if re.fullmatch(r'-?\d+', func):
        return int(func)
    text = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m[0]), open(path, encoding='latin1').read(), flags=re.S)
    names = [m[1] for m in re.finditer(r'^[A-Za-z_][\w \t*]*?\b(\w+)\s*\([^;{}]*\)\s*\{', text, re.M)]
    if func not in names:
        sys.exit('no function %s in %s; it has %s' % (func, path, ', '.join(names)))
    return names.index(func)


def parse(text):
    """The final list of each function: [{id: web}]."""
    out, parts = [], text.split('[ LOGICAL REGISTER LIST ]')
    for before, part in zip(parts, parts[1:]):
        leaf = dict(re.findall(r'(?m)^\|\s*(\d+)\|\s*([A-Za-z_]\w*)\s*\|', before.split('[ LEAF TABLE ]')[-1]))
        webs = {}
        for b in re.split(r'\+-{20,}\n', part)[1:]:
            m = re.search(r'\(0x(\w+)\)lregno=(-?\d+),\s+pregno=(-?\d+),\s+set=(.*)', b)
            if not m:
                continue
            p = re.search(r'priori=(-?\d+),\s+profit=(-?\d+)', b)
            name = re.search(r'name="(.*?)"', b)
            what = re.search(r'contents=(.*)', b)
            nodes = re.search(r'chained nodes =([\d\s|]*)', b)
            clash = re.search(r'clashed lregs =([0-9a-f\s|]*)', b)
            life = re.findall(r'\{\s*(\d+),\s*(\d+)\}', b.split('exp area')[0])
            const = what and re.match(r'(ADDRESS|NUMBER) CONST,\s*value=(\d+)\s*$', what[1])
            if const and const[2] in leaf:          # the number is a line of the leaf table; an extern scalar is listed as NUMBER, like a real number
                what = [0, what[1].strip() + (' &' if const[1] == 'ADDRESS' else ' or &') + leaf[const[2]]]
            webs[m[1]] = dict(lreg=int(m[2]), reg=int(m[3]), pri=int(p[1]), profit=int(p[2]),
                              name=(name[1] if name else '') or (what[1].strip() if what else '') or '(temp)',
                              nodes=len(re.findall(r'\d+', nodes[1])) if nodes else 0,
                              life=(int(life[0][0]), int(life[-1][1])) if life else (0, 0),
                              clash=re.findall(r'\b[0-9a-f]{8}\b', clash[1]) if clash else [])
        for w in webs.values():
            w['clash'] = [c for c in w['clash'] if c in webs]
        out.append(webs)
    return out


def profit(webs, k, change=None):
    """The compiler's formula. change: {id: added priori}."""
    ch, w = change or {}, webs[k]
    if not w['clash']:
        return w['pri'] + ch.get(k, 0)
    s = sum(webs[c]['pri'] + ch.get(c, 0) for c in w['clash'])
    return w['pri'] + ch.get(k, 0) - s // len(w['clash'])


def flip(webs, a, b):
    """Smallest change of ONE web's priori that ranks the last web named a level with or above the last one named b."""
    last = lambda n: max((k for k in webs if webs[k]['name'] == n), key=lambda k: webs[k]['life'][1], default=None)
    ka, kb = last(a), last(b)
    if not ka or not kb:
        sys.exit('no web named %s' % (b if ka else a))
    print('now: %s profit %d, %s profit %d' % (a, webs[ka]['profit'], b, webs[kb]['profit']))
    rows = []
    for k in webs:
        for d in sorted(range(-12, 13), key=abs):
            if d and webs[k]['pri'] + d > 0 and profit(webs, ka, {k: d}) >= profit(webs, kb, {k: d}):
                moved = sum(profit(webs, x, {k: d}) != webs[x]['profit'] for x in webs)
                rows.append((moved, abs(d), d, k))
                break
    print('fewest webs disturbed first (a tie can go either way):')
    for moved, _, d, k in sorted(rows)[:12]:
        print('  %-28s priori %3d %+d   changes the profit of %d webs' % (webs[k]['name'][:28], webs[k]['pri'], d, moved))


def main():
    p = argparse.ArgumentParser()
    p.add_argument('file')
    p.add_argument('--func', default='0', help='name, or place counted from 0')
    p.add_argument('--flags', default='')
    p.add_argument('--flip', nargs=2, metavar=('A', 'B'))
    p.add_argument('--raw', action='store_true')
    a = p.parse_args()
    a.func = number(a.file, a.func)
    text = dump(a.file, a.flags)
    if a.raw:
        return print(text)
    fs = parse(text)
    if a.func >= len(fs):
        sys.exit('no table printed:\n' + text[-1500:])
    webs = fs[a.func]
    bad = sum(bool(w['clash']) and profit(webs, k) != w['profit'] for k, w in webs.items())
    print('%d function(s); function %d: %d webs, formula wrong on %d' % (len(fs), a.func, len(webs), bad))
    if a.flip:
        return flip(webs, *a.flip)
    print('  reg profit priori refs clash  life         name')
    for w in sorted(webs.values(), key=lambda w: -w['profit']):
        print('%5d %6d %6d %4d %5d  %5d-%-5d  %s' % (w['reg'], w['profit'], w['pri'], w['nodes'], len(w['clash']), *w['life'], w['name'][:50]))


if __name__ == '__main__':
    main()
