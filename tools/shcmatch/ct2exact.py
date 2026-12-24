#!/usr/bin/env python3
"""Count US @unit code and @data ranges after a clean matching build.

usage: python3 -I tools/shcmatch/ct2exact.py [ct2-us dir]
       python3 -I tools/shcmatch/ct2exact.py --game ct1 build/ct1-us-match
Use --include-recipes only after replaying all standalone CT1 proofs.
"""
import argparse, glob, json, os, re
from pathlib import Path

BASE = 0x0C010000      # both games
FILE_SIZE = 1452148   # US 1ST_READ.BIN, sha256 8057a8e3...
HEAD = re.compile(r'\s*/\*\s*@unit\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})'
                  r'(?:\s+@data\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8}))?')   # as ct2-us/tools/1-2-baseline/units.py

ASM_HEAD = re.compile(r'\s*;\s*@unit\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})()()\s*$')   # src/<name>.src: assembly in the original


def sources(root):
    """every C and assembly file under src/"""
    return sorted(c for x in ('c', 'src') for c in glob.glob(os.path.join(root, 'src', '**', '*.' + x), recursive=True))


def header(path):
    """the match of a unit's first line, or None: start, end, data start, data end"""
    with open(path, errors='replace') as f:
        return (ASM_HEAD if path.endswith('.src') else HEAD).match(f.readline())


def loads(image, at, stop):
    """(start, end) of every constant that the code at..stop loads. It follows the branches and the switches from the first instruction;
    after a switch that it cannot read, every word counts as an instruction, which can only name too many"""
    def word(a):
        return int.from_bytes(image[a - BASE:a - BASE + 2], 'little')

    def reads(mova, a, op):
        """Whether the jump at a takes its target from the table that the mova just before it names (op 0xD: mov.w @(r0,rm),rn; 0xE: mov.l)"""
        return mova is not None and a - mova[0] <= 14 and any(word(p) & 0xF00F == op for p in range(mova[0] + 2, a, 2))

    out, seen, todo = [], set(), [at]
    while todo:
        a, last = todo.pop(), None                      # last: the last mova (its address, its target)
        while at <= a < stop and a not in seen:
            seen.add(a)
            w, go = word(a), a + 2
            if w >> 12 in (0x9, 0xD):                   # mov.w / mov.l @(disp,pc),rn
                n = 2 if w >> 12 == 0x9 else 4
                t = (a & -n if n == 4 else a) + 4 + (w & 0xFF) * n
                out.append((t, t + n))
            elif w >> 8 == 0xC7:                        # mova @(disp,pc),r0: a float constant or a switch's table
                t = (a & -4) + 4 + (w & 0xFF) * 4
                last = a, t
                out.append((t, t + 4))
            elif w >> 8 in (0x89, 0x8B, 0x8D, 0x8F):    # bt, bf, bt/s, bf/s
                todo.append(a + 4 + ((w & 0xFF ^ 0x80) - 0x80) * 2)
            elif w >> 12 == 0xB:                        # bsr: it may call code inside the function
                todo.append(a + 4 + ((w & 0xFFF ^ 0x800) - 0x800) * 2)
            elif w >> 12 == 0xA:                        # bra
                todo.append(a + 4 + ((w & 0xFFF ^ 0x800) - 0x800) * 2)
                go = 0
            elif w in (0x000B, 0x002B) or w & 0xF0FF == 0x402B:             # rts, rte, jmp @rn
                if w & 0xF0FF == 0x402B and reads(last, a, 0xE):        # a table of addresses
                    todo += range(at, stop, 2)
                go = 0
            elif w & 0xF0FF == 0x0023:                  # braf: the table of 16 bit distances ends where the first case behind it begins
                cases, first = [], last[1] if reads(last, a, 0xD) else stop
                t = first
                while t < min([c for c in cases if c > first] + [stop]):
                    c = a + 4 + ((word(t) ^ 0x8000) - 0x8000)
                    if c & 1 or not at <= c < stop:
                        cases = []
                        break
                    cases.append(c)
                    out.append((t, t + 2))
                    t += 2
                todo += cases or range(at, stop, 2)
                go = 0
            if not go:
                break                                   # the delay slot cannot hold a load: the console stops on one
            a = go
    return out


def kept(path, root, start, end):
    """the parts of a C unit that are the original's instructions, not its C (+asmfunc=f1[:end],f2,...): each named function up to
    the next row of functions.txt, and the pool words that it loads"""
    with open(path, errors='replace') as f:
        m = re.search(r'\s\+asmfunc=(\S+)', f.readline().split('*/')[0])
    if not m:
        return []
    with open(os.path.join(root, 'functions.txt')) as f:
        rows = [(int(r[1], 16), int(r[2]), r[3]) for r in map(str.split, f) if r and r[0] in ('F', 'D')]
    game, out = Path(root) / '1ST_READ.BIN', []
    image = game.read_bytes() if game.is_file() else b''      # without the game (the queue tools): the functions only
    for name in (x.split(':')[0] for x in m.group(1).split(',')):
        at = next((a for a, _, n in rows if n == name and start <= a < end), None)
        if at is None:
            raise ValueError('%s: +asmfunc function %s is not in its range' % (path, name))
        stop = min([end] + [a for a, *_ in rows if a > at])      # not at + size: a size can end at a switch, before its cases
        out.append((at, stop))
        out += loads(image, at, stop)
    return sorted((s, e) for s, e in out if start <= s < end)


def units(root):
    """(file, start, end, data) of every unit; one with +asmfunc functions gives a row for each stretch between them"""
    out = []
    for c in sources(root):
        m = header(c)
        if m:
            data = (int(m.group(3), 16), int(m.group(4), 16)) if m.group(3) else None
            name, at, end = os.path.relpath(c, root), int(m.group(1), 16), int(m.group(2), 16)
            for s, e in kept(c, root, at, end):
                if s > at:
                    out.append((name, at, s, data))
                    data = None
                at = max(at, e)
            if at < end or data:
                out.append((name, at, end, data))
    return out


def count(us):
    spans = sorted([(s, e, n) for n, s, e, _ in us] + [(d[0], d[1], n) for n, _, _, d in us if d])
    for (s1, e1, n1), (s2, e2, n2) in zip(spans, spans[1:]):
        if s2 < e1:
            raise ValueError('overlap: %s and %s at %08X' % (n1, n2, s2))
    return sum(e - s for _, s, e, _ in us), sum(d[1] - d[0] for *_, d in us if d)


def recipes(folder):
    for path in sorted(folder.glob('*.json')):
        item = json.loads(path.read_text(encoding='utf-8'))
        start, end = (int(a, 16) for a in item['code'])
        data = tuple(int(a, 16) for a in item['data']) if 'data' in item else None
        yield path.name, start, end, data


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--game', choices=('ct1', 'ct2'), default='ct2')
    parser.add_argument('--include-recipes', action='store_true')
    parser.add_argument('root', nargs='?')
    args = parser.parse_args()
    if args.include_recipes and args.game != 'ct1':
        parser.error('standalone recipes are only available for CT1')
    root = args.root or ('ct2-us' if args.game == 'ct2' else 'ct1-us' if Path('ct1-us').is_dir() else 'build/ct1-us-match')
    if not (Path(root) / 'src').is_dir():
        parser.error(f'no src directory in {root}')
    built, retail = Path(root) / 'build' / 'out.bin', Path(root) / '1ST_READ.BIN'
    if not (built.is_file() and retail.is_file() and built.read_bytes() == retail.read_bytes()):
        parser.exit(1, '[ERROR] no count: build/out.bin is missing or differs from 1ST_READ.BIN. Bytes count only after MATCH.\n')
    newer = [f for f in sources(root) if os.stat(f).st_mtime > built.stat().st_mtime]
    if newer:
        parser.exit(1, '[ERROR] no count: %s changed after the last finished build. Build again first.\n' % newer[0])
    size = FILE_SIZE if args.game == 'ct2' else 1468208
    ranges = units(root)
    if args.include_recipes:
        proofs = list(recipes(Path(__file__).parent / 'exact' / 'ct1'))
        print('including %d standalone recipe bytes' % sum(count(proofs)))
        ranges.extend(proofs)
    c, d = count(ranges)
    print('exact code %d data %d of %d (%.4f%%)' % (c, d, size, 100.0 * (c + d) / size))
    print('assembly units: %d bytes of that' % sum(e - s for n, s, e, _ in ranges if n.endswith('.src')))
