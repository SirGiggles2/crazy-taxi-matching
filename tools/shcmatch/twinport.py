#!/usr/bin/env python3
"""Turn a finished file of one game into a first draft for the other game.

    python3 tools/shcmatch/twinport.py ct1-us/src/ct1_0c03022c.c 0C027F10-0C0287DA > ct2-us/src/ct2_0c027f10.c

Lines up the machine code of the file's range with the range in the other game, reads which address stands where in both,
and puts the other game's names and addresses into the C. Prints what it could not map and where the code differs to stderr.
The draft proves nothing: score it with port.py and link it.
"""
import collections, difflib, os, re, struct, sys

BASE = 0x0C010000


class Game:
    def __init__(self, d):
        self.rom = open(d + '/1ST_READ.BIN', 'rb').read()
        self.name, self.size, self.addr = {}, {}, {}
        for l in open(d + '/functions.txt', encoding='latin1'):
            p = l.split()
            if len(p) > 3 and p[0] == 'F':
                a = int(p[1], 16)
                self.name[a], self.size[a] = p[3], int(p[2])
        if os.path.exists(d + '/symbols.txt'):
            for l in open(d + '/symbols.txt', encoding='latin1'):
                m = re.match(r'([0-9A-Fa-f]{8})\s+(\S+)', l)
                if m:
                    self.name.setdefault(int(m[1], 16), m[2])
                    self.addr[m[2]] = int(m[1], 16)
        for a, n in self.name.items():
            self.addr.setdefault(n, a)

    def half(self, a):
        return struct.unpack_from('<H', self.rom, a - BASE)[0]

    def word(self, a):
        return struct.unpack_from('<I', self.rom, a - BASE)[0]

    def code(self, start, end):
        """[(address, signature, address or None it names)], constants left out"""
        pool, out = set(), []
        for a in range(max(BASE, start - 1022), end, 2):
            w = self.half(a)
            if w >> 12 == 13 or w >> 8 == 0xC7:
                t = (a & ~3) + 4 + (w & 255) * 4
                pool |= {t, t + 2}
            elif w >> 12 == 9:
                pool.add(a + 4 + (w & 255) * 2)
        for a in range(start, end, 2):
            if a in pool:
                continue
            w, h, ref = self.half(a), self.half(a) >> 12, None
            if h == 13:
                ref = self.word((a & ~3) + 4 + (w & 255) * 4)
                sig = (13,)
            elif h in (10, 11):
                d = (w & 0xFFF) - (0x1000 if w & 0x800 else 0)
                ref = a + 4 + d * 2
                sig = (h,) if h == 11 else (10,)
            elif h == 9:
                sig = (9,)
            elif h == 8:
                sig = (w >> 8,)
            elif h == 12 and w >> 8 == 0xC7:
                sig = (0xC7,)
            elif h in (0, 2, 3, 4, 6, 15):
                sig = (h, w & (255 if h in (0, 4) else 15))
            elif h in (7, 14):
                sig = (h, w & 255)
            else:
                sig = (h, w & 15)
            out.append((a, sig, ref))
        return out


def main():
    src, rng = sys.argv[1], sys.argv[2]
    s = open(src, encoding='latin1').read()
    g1 = re.search(r'(ct[12])-us', src.replace('\\', '/'))[1]
    g2 = 'ct2' if g1 == 'ct1' else 'ct1'
    A, B = Game(g1 + '-us'), Game(g2 + '-us')
    m = re.match(r'/\* @unit (\w+)-(\w+)', s)
    lo, hi = (int(x, 16) for x in (sys.argv[3].split('-') if len(sys.argv) > 3 else m.groups()))
    LO, HI = (int(x, 16) for x in rng.split('-'))
    a, b = A.code(lo, hi), B.code(LO, HI)
    sm = difflib.SequenceMatcher(None, [x[1] for x in a], [x[1] for x in b], autojunk=False)
    vote = collections.defaultdict(collections.Counter)
    where = {}
    for i, j, n in sm.get_matching_blocks():
        for k in range(n):
            where[a[i + k][0]] = b[j + k][0]
            if a[i + k][2] and b[j + k][2]:
                vote[a[i + k][2]][b[j + k][2]] += min(n, 20)
    ok = lambda v: 0x0C000000 <= v < 0x0D000000
    to = {}
    for x, c in vote.items():
        c = collections.Counter({y: n for y, n in c.items() if (x in A.size) == (y in B.size)})      # code to code, data to data
        if not c:
            continue
        y, n = c.most_common(1)[0]
        if ok(x) and ok(y):
            to[x] = y
            if len(c) > 1:
                print('unsure %08X -> %s' % (x, ', '.join('%08X (%d)' % q for q in c.most_common(3))), file=sys.stderr)
    for x in A.size:                                   # functions inside the range, by where their first instruction went
        if lo <= x < hi:
            near = [where[q] - (q - x) for q in range(x, x + 40, 2) if q in where]
            starts = [y for y in near if y in B.size] or near        # a start the list knows, else the first guess
            if starts:
                to[x] = starts[0]
    print('same instructions: %d of %d here, %d there' % (sum(n for _, _, n in sm.get_matching_blocks()), len(a), len(b)), file=sys.stderr)
    for t, i, i2, j, j2 in sm.get_opcodes():
        if t != 'equal':
            f = max((x for x in A.size if x <= a[min(i, len(a) - 1)][0]), default=0)
            print('%-8s %s %08X +%d | %08X +%d' % (t, A.name.get(f, ''), a[min(i, len(a) - 1)][0], i2 - i, b[min(j, len(b) - 1)][0], j2 - j), file=sys.stderr)
    lost, known = set(), re.compile(r'\b(D|FUN|US)_0c([0-9a-f]{6})\b')

    def put(m):
        n = m[0]
        x = A.addr.get(n)
        k = known.fullmatch(n)
        if x is None and k:
            x = int('0c' + k[2], 16)
        if x is None:
            return n
        y = to.get(x)
        if y is None:                                  # inside a table or struct that did map
            q = max((z for z in to if z <= x and x - z < 64), default=None)
            y = to[q] + x - q if q is not None and k and k[1] == 'D' else None
            lost.add('%s%s' % (n, ' (guessed from %08X)' % q if y else ''))
            if y is None:
                return n
        nm = B.name.get(y)
        if nm and re.fullmatch(r'data_0c[0-9a-f]{6}', nm):
            nm = None
        return nm or ('FUN' if k and k[1] != 'D' or not k and x in A.size else 'D') + '_%08x' % y

    def keep(m):                                       # a function that went elsewhere stays as a declaration only
        x = A.addr.get(m[2])
        if x is None or LO <= to.get(x, 0) < HI:
            return m[0]
        return '' if m[1].startswith('static') else m[1] + ';\n'

    body = re.sub(r'^((?:\w[\w \t*]*?[ *])(\w+)\([^;{}]*?\))\s*\n\{\n.*?^\}\n', keep, s[s.index('*/') + 2:], flags=re.S | re.M)
    while True:                                        # declarations nothing uses any more
        words = collections.Counter(re.findall(r'\w+', re.sub(r'/\*.*?\*/', '', body, flags=re.S)))
        less = re.sub(r'^(?:extern )?[A-Za-z_][^\n(){}=;,]*?\b(\w+)(?:\[[^;\n,]*\]|\([^;{}]*\))*;[^\n]*\n',
                      lambda m: '' if words[m[1]] < 2 else m[0], body, flags=re.M)
        if less == body:
            break
        body = less
    out = re.sub(r'\b[A-Za-z_]\w+\b', put, body)
    print('/* @unit %s -macsave=1 %s */%s' % (rng.upper(), '+res00' if g2 == 'ct2' else '-extra=a=400 -round=zero +r01', out), end='')
    if lost:
        print('not found in the code: ' + ', '.join(sorted(lost)), file=sys.stderr)


main()
