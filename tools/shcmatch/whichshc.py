#!/usr/bin/env python3
"""Which SHC built this function? Look for a fingerprint in Sega's own code. No compile, no C needed.

    python3 tools/shcmatch/whichshc.py ct1|ct2 [start end]      (repo root; hex addresses)

SHC 5.1 computes 2.0 (fldi1, fadd) and -1.0 (fldi1, fneg). SHC 5.0r31/r32 load both from the literal pool.
Prints one line per function that shows either sign, and a count per 0x1000 region. Most functions show none: then it says nothing.
It reads pool data after the code as instructions too, so trust several functions of a file, not one.
Functions locked in learn/benchmark.json are skipped.
"""
import collections, json, os, re, struct, sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
POOL = {0x40000000: '2.0', 0xBF800000: '-1.0'}


def signs(d, base, a, size):
    """(constants loaded from the pool, constants computed) in one function."""
    old, new, one, addr = [], [], set(), None
    for i, x in enumerate(struct.unpack_from('<%dH' % (size // 2), d, a - base)):
        if x & 0xFF00 == 0xC700:                                      # mova @(d,pc),r0
            addr = ((a + 2 * i) & ~3) + 4 + (x & 255) * 4
        elif x & 0xF0FF == 0xF008 and addr is not None and addr - base + 4 <= len(d):       # fmov.s @r0,FRn
            v = struct.unpack_from('<I', d, addr - base)[0]
            if v in POOL:
                old.append(POOL[v])
        if x & 0xF0FF == 0xF09D:                                      # fldi1
            one.add(x >> 8 & 15)
        elif x & 0xF0FF == 0xF04D and x >> 8 & 15 in one:             # fneg
            new.append('-1.0')
        elif x & 0xF00F == 0xF000 and x >> 8 & 15 == x >> 4 & 15 and x >> 8 & 15 in one:    # fadd FRn,FRn
            new.append('2.0')
        elif x >> 12 == 15 and x & 15 in (8, 12, 0, 1, 2, 3):         # written again
            one.discard(x >> 8 & 15)
    return old, new


def main():
    g = sys.argv[1]
    lo, hi = (int(x, 16) for x in sys.argv[2:4]) if len(sys.argv) > 3 else (0, 1 << 32)
    root = os.path.join(REPO, g + '-us')
    base = int(open(os.path.join(root, 'BASE')).read(), 16)
    d = open(os.path.join(root, '1ST_READ.BIN'), 'rb').read()
    skip = json.load(open(os.path.join(REPO, 'tools', 'shcmatch', 'learn', 'benchmark.json')))['functions'][g]
    count = collections.defaultdict(lambda: [0, 0])
    for p in (l.split() for l in open(os.path.join(root, 'functions.txt'))):
        if not p or p[0] != 'F' or p[3] in skip:
            continue
        a, size = int(p[1], 16), int(p[2])
        if size < 4 or not lo <= a < hi or a + size - base > len(d):
            continue
        old, new = signs(d, base, a, size)
        if old or new:
            count[a >> 12][0] += bool(old)
            count[a >> 12][1] += bool(new)
            print('%08x %5d %-36s 5.0: %-12s 5.1: %s' % (a, size, p[3], ','.join(old) or '-', ','.join(new) or '-'))
    print('\nregion    functions like 5.0 | like 5.1')
    for k, (o, n) in sorted(count.items()):
        print('%08x  %4d | %4d' % (k << 12, o, n))


if __name__ == '__main__':
    main()
