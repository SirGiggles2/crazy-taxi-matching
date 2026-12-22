#!/usr/bin/env python3
"""Find CT1's SHC runtime helpers (underscore names in ws-ct1/functions.txt) in US CT2 by exact bytes.

Run in WSL from the repo root:  python3 -I tools/shcmatch/ct2pin.py
Prints "F <us ct2 addr> <size> <name>" for each helper whose CT1 bytes occur exactly once in US CT2, at a 2-byte
aligned offset, and that ws-ct2/functions.txt does not name yet. Then lists the helpers it skipped and why.
The size is CT1's table size. Read-only; paste the F lines into tools/shcmatch/ct2-pinned.txt.
"""
import os
import sys

W = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
BASE = 0x0C010000


def table(game):
    rows = []
    for line in open(os.path.join(W, 'ws-' + game, 'functions.txt')):
        p = line.split()
        if len(p) >= 4 and p[0] == 'F':
            rows.append((int(p[1], 16), int(p[2]), p[3]))
    return rows


def main():
    ct1 = open(os.path.join(W, 'ws-ct1', '1ST_READ.BIN'), 'rb').read()
    ct2 = open(os.path.join(W, 'ws-ct2', '1ST_READ.BIN'), 'rb').read()
    named = {n for _, _, n in table('ct2')}
    skipped = []
    for addr, size, name in table('ct1'):
        if not name.startswith('_') or name in named:
            continue
        code = ct1[addr - BASE:addr - BASE + size]
        if size < 8:
            skipped.append((name, f'only {size} bytes'))
            continue
        hits = []
        at = ct2.find(code)
        while at >= 0:
            if at % 2 == 0:
                hits.append(at)
            at = ct2.find(code, at + 1)
        if len(hits) == 1:
            print(f'F {BASE + hits[0]:08x} {size} {name}')
        else:
            skipped.append((name, f'{len(hits)} exact hits'))
    for name, why in skipped:
        print(f'# skipped {name}: {why}', file=sys.stderr)


if __name__ == '__main__':
    main()
