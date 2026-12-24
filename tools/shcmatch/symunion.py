#!/usr/bin/env python3
"""Settle a git merge conflict in symbols.txt or functions.txt: keep the rows of both sides.  python3 tools/shcmatch/symunion.py <file> ...

Only exact repeats go; one address may have two names. It stops when the two sides disagree about a function's row, because a person must choose.
functions.txt D rows are put back in address order. Then split asm/ again (addunit.py does it, or split_asm.py), build and look for MATCH.
"""
import sys


def union(lines):
    out, seen, base = [], set(), False
    for l in lines:
        mark = l[:7]
        if mark in ('<' * 7, '=' * 7, '>' * 7, '|' * 7):
            base = mark == '|' * 7                                  # diff3 style: the common ancestor belongs to neither side
            continue
        if base: continue
        l = l.rstrip('\r\n') + ('\r\n' if l.endswith('\r\n') else '\n')
        k = tuple(l.split())
        if k and k[0][0] != '#':
            if k in seen: continue
            seen.add(k)
        out.append(l)
    rows = {}
    for l in out:
        k = l.split()
        if len(k) == 4 and k[0] == 'F' and rows.setdefault(k[1], k) != k: raise ValueError('two different rows for %s: %s | %s' % (k[1], ' '.join(rows[k[1]]), ' '.join(k)))
    is_row = lambda l: l[:2] in ('F ', 'D ')
    if any(map(is_row, out)):
        return [l for l in out if not is_row(l)] + sorted(filter(is_row, out), key=lambda l: l.split()[1])
    return out


if __name__ == '__main__':
    if len(sys.argv) < 2: sys.exit(__doc__)
    for f in sys.argv[1:]:
        lines = open(f, encoding='latin1', newline='').readlines()
        try: new = union(lines)
        except ValueError as e: sys.exit('[ERROR] %s: %s' % (f, e))
        open(f, 'w', encoding='latin1', newline='').writelines(new)
        print('%s: %d lines, %d before' % (f, len(new), len(lines)))
