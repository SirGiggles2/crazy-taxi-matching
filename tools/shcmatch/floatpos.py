#!/usr/bin/env python3
"""A call is one instruction off? Try every place for the callee's float parameters. No AI tokens.

    python3 -W ignore tools/shcmatch/floatpos.py ct1|ct2 <file.c> [callee ...] [-j jobs] [-o best.c]     (repo root)

Floats and integers use different registers, so `f(int a, float d, VEC *p)` and `f(int a, VEC *p, float d)` pass the same
values, but SHC orders the loads differently at some calls. This moves the float parameters of each callee through all
places (prototype, definition and every call in the file), scores the whole file with codediff and prints what got better.
getCourseDistPoint had hidden this way behind about 2,300 wordings of its calls (CT1 trainExec, 4 -> 0).
Other files that call the same function need the same order.
"""
import argparse, concurrent.futures, itertools, os, re, shutil, signal, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools/shcmatch'))
import wordsearch


def split_args(text, start):
    """The arguments of the call whose '(' is at start: [(from, to)], and the place after ')'."""
    depth, at, args, i = 0, start + 1, [], start
    while i < len(text):
        c = text[i]
        if c in '([{': depth += 1
        elif c in ')]}':
            depth -= 1
            if not depth:
                args.append((at, i))
                return args, i + 1
        elif c == ',' and depth == 1:
            args.append((at, i)); at = i + 1
        elif c in '"\'':
            i = re.compile(r'(?:\\.|[^\\%s])*' % c, re.S).match(text, i + 1).end()
        elif text.startswith('/*', i): i = text.index('*/', i) + 1
        i += 1
    raise ValueError('unbalanced call')


def is_float(parameter):
    return re.match(r'\s*(const\s+)?float\b(?![^,]*[*\[])', parameter) is not None


def orders(kinds):
    """Every order that keeps the floats in order and the others in order."""
    n = len(kinds); floats = [i for i in range(n) if kinds[i]]; rest = [i for i in range(n) if not kinds[i]]
    ways = list(itertools.combinations(range(n), len(floats)))
    if len(ways) > 60: ways = [tuple(range(k, k + len(floats))) for k in range(n - len(floats) + 1)]      # all floats together
    for places in ways:
        f, r = iter(floats), iter(rest)
        order = tuple(next(f) if i in places else next(r) for i in range(n))
        if order != tuple(range(n)): yield order


def callees(text):
    found = {}
    for m in re.finditer(r'(?m)^(?!typedef|return|else)(?:extern\s+|static\s+)?\w[\w\s\*]*?\b(\w+)\s*\(', text):
        args, end = split_args(text, m.end() - 1)
        kinds = [is_float(text[x:y]) for x, y in args]
        if any(kinds) and not all(kinds): found.setdefault(m[1], kinds)
    return found


def reorder(text, name, order):
    out, pos = '', 0
    for m in re.finditer(r'\b%s\s*\(' % name, text):
        if m.start() < pos: return None                           # a call inside its own arguments
        args, end = split_args(text, m.end() - 1)
        if len(args) != len(order): return None
        parts = [text[x:y].strip() for x, y in args]
        out += text[pos:m.end()] + ', '.join(parts[i] for i in order) + ')'
        pos = end
    return out + text[pos:]


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('game', choices=('ct1', 'ct2')); p.add_argument('file'); p.add_argument('callee', nargs='*')
    p.add_argument('-j', type=int, default=3); p.add_argument('-o')
    p = p.parse_args()
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(1))           # `timeout` sends this: still remove the copies
    text = open(p.file, encoding='latin1').read()
    kinds = callees(text)
    names = p.callee or sorted(kinds)
    tag = 'fp_%d' % os.getpid(); src = os.path.join(ROOT, p.game + '-us', 'src')

    def score(job):
        n, body = job
        path = os.path.join(src, '%s_%d.c' % (tag, n)); build = 'build/%s_%d' % (tag, n)
        open(path, 'w', encoding='latin1', newline='\n').write(body)
        try:
            out = wordsearch.run([sys.executable, '-W', 'ignore', 'tools/shcmatch/codediff.py', p.game, path, '-q'], 60, cwd=ROOT,
                                 env=dict(os.environ, CODEDIFF_DIR=build))
            return {m[1]: int(m[2]) for m in re.finditer(r'^CODE (\S+) (\d+)', out[0] if out else '', re.M)}
        finally:
            os.remove(path); shutil.rmtree(os.path.join(ROOT, p.game + '-us', build), ignore_errors=True)

    base = score((0, text))
    if not base: sys.exit('[ERROR] the file does not compile')
    jobs = [(name, order, reorder(text, name, order)) for name in names for order in orders(kinds.get(name, []))]
    jobs = [j for j in jobs if j[2]]
    print('%d open functions, %d orders of %d callees' % (sum(v != 0 for v in base.values()), len(jobs), len({j[0] for j in jobs})), flush=True)
    best = None
    with concurrent.futures.ThreadPoolExecutor(p.j) as ex:
        for (name, order, body), got in zip(jobs, ex.map(score, enumerate((j[2] for j in jobs), 1))):
            if set(got) != set(base): continue
            change = {f: (base[f], got[f]) for f in base if got[f] != base[f]}
            gain = sum(a - b for a, b in change.values())
            if gain > 0: print('%s order %s: %s' % (name, ' '.join(map(str, order)), ', '.join('%s %d -> %d' % (f, a, b) for f, (a, b) in change.items())), flush=True)
            if gain > 0 and (best is None or gain > best[0]): best = (gain, body)
    if not best: print('no order is better')
    elif p.o: open(p.o, 'w', encoding='latin1', newline='\n').write(best[1])


if __name__ == '__main__':
    main()
