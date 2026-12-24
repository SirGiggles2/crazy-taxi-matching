#!/usr/bin/env python3
"""Finished code that sits unlinked in a draft.   python3 tools/shcmatch/finishedruns.py ct1|ct2 [draft.c ...]     (repo root, WSL)

A draft (line 1 `/* Partial, not a build unit yet: ...`) often waits for one hard function while others in it are done. This lists each run of
functions that codediff.py gives 0, that shares no literal pool with code outside the run and has no bsr or bra out of it (one into it is fine). Such a run can be a build unit of its own.
Runs inside a linked unit, and runs with a function named in learn/benchmark.json, are left out. It writes nothing but codediff's build folder.
A run is a candidate only: cut it out with every declaration and inline helper it uses, give constant tables a @data range, and link it.
"""
import glob, os, re, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))


def references(code, base, start, end):
    """(from, to, is a call) for each pc-relative load and each bsr/bra in [start, end).
    A pool comes after the code that loads it, so a word some earlier load reads is a constant, not an instruction."""
    pool = set()
    for p in range(start, end, 2):
        if p in pool:
            continue
        op = struct.unpack_from('<H', code, p - base)[0]
        if op >> 12 in (0xA, 0xB):
            yield p, p + 4 + 2 * (((op & 0xFFF) ^ 0x800) - 0x800), True
        elif op >> 12 == 0xD or op >> 8 == 0xC7:
            to = (p & ~3) + 4 + 4 * (op & 0xFF)
            pool.update((to, to + 2))
            yield p, to, False
        elif op >> 12 == 9:
            to = p + 4 + 2 * (op & 0xFF)
            pool.add(to)
            yield p, to, False


def runs(funcs, end, done, refs, linked, locked):
    """The longest runs, no two overlapping. funcs: [(address, name)] in order; done: names at 0."""
    edge = [a for a, _ in funcs] + [end]
    found = []
    for i in range(len(funcs)):
        if edge[i] % 4:
            continue
        for j in range(len(funcs), i, -1):
            a, b, names = edge[i], edge[j], [n for _, n in funcs[i:j]]
            if any(n not in done or n in locked for n in names) or any(u < b and a < v for u, v in linked):
                continue
            if all(a <= y < b if a <= x < b else call or not a <= y < b for x, y, call in refs):
                found.append((b - a, a, b, names))
                break
    keep = []
    for r in sorted(found, reverse=True):
        if not any(r[1] < k[2] and k[1] < r[2] for k in keep):
            keep.append(r)
    return keep


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ('ct1', 'ct2'):
        sys.exit(__doc__)
    game, tree = sys.argv[1], os.path.join(REPO, sys.argv[1] + '-us')
    code, base = open(tree + '/1ST_READ.BIN', 'rb').read(), int(open(tree + '/BASE').read(), 16)
    rows = [l.split() for l in open(tree + '/functions.txt', encoding='latin1') if l.startswith('F ')]
    table = sorted((int(r[1], 16), int(r[2]), r[3]) for r in rows if len(r) > 3)
    first = {f: open(f, encoding='latin1').readline() for f in glob.glob(tree + '/src/*.c')}
    linked = [(int(m[1], 16), int(m[2], 16)) for m in (re.match(r'/\* @unit (\w+)-(\w+)', l) for l in first.values()) if m]
    locked = set(re.findall(r'"(\w+)"', open(HERE + '/learn/benchmark.json').read()))
    drafts = [os.path.abspath(f) for f in sys.argv[2:]] or sorted(f for f in first if 'Partial, not a build unit yet:' in first[f])

    def one(f):
        m = re.match(r'/\* Partial, not a build unit yet: (\w+)-(\w+)', open(f, encoding='latin1').readline())
        if not m:
            return f, None, 'line 1 is not a Partial line with a range', []
        a, b = int(m[1], 16), int(m[2], 16)
        env = dict(os.environ, CODEDIFF_DIR='build/fr%d' % drafts.index(f))      # short: SHC 5.0r32 fails on long paths
        p = subprocess.run([sys.executable, HERE + '/codediff.py', game, f, '-q'], capture_output=True, text=True, env=env, cwd=REPO)
        scores = re.findall(r'(?m)^CODE (\S+) (\d+)', p.stdout)
        if not scores:
            return f, None, ((p.stderr or p.stdout).strip().splitlines() or ['no output'])[-1][:200], []
        done = {n for n, s in scores if s == '0'}
        funcs = [(x, n) for x, _, n in table if a <= x < b]
        refs = list(references(code, base, a, b))       # in one go: a function's constants can sit inside the next one
        return f, len(funcs), sum(n in done for _, n in funcs), runs(funcs, b, done, refs, linked, locked)

    with ThreadPoolExecutor(8) as pool:
        for f, total, good, found in pool.map(one, drafts):
            if total is None:
                print('[ERROR] %s: %s' % (os.path.basename(f), good))
                continue
            print('%s: %d of %d functions at 0' % (os.path.basename(f), good, total))
            for size, a, b, names in found:
                print('  %08X-%08X %5d bytes  %s' % (a, b, size, ' '.join(names)))


if __name__ == '__main__':
    main()
