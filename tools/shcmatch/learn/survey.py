#!/usr/bin/env python3
"""List the open, unlocked spots of CT2: how many, how big, and which instruction shapes repeat.

    python3 tools/shcmatch/learn/survey.py [--top 40] [--show <function>]

A label is the masked difference with register numbers and displacements removed, so the same trouble gets the same label.
"""
import collections, glob, os, re, sys
import core, baseline
import shdis


def done_ranges():
    out = []
    for c in glob.glob(os.path.join(core.REPO, 'ct2-us', 'src', '**', '*.c'), recursive=True):
        m = re.match(r'\s*/\*\s*@unit\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})', open(c, errors='replace').readline())
        if m:
            out.append((int(m.group(1), 16), int(m.group(2), 16)))
    return out


def shape(w):
    """One instruction without its register numbers, displacement or immediate."""
    t = shdis.decode(w, 0)[0]
    t = re.sub(r'\bfr\d+|\bdr\d+|\bxd\d+', 'f', t)
    t = re.sub(r'\br15\b', 'SP', t)
    t = re.sub(r'\br\d+\b', 'r', t)
    t = re.sub(r'0x[0-9a-fA-F]+|(?<![\w])-?\d+', 'n', t)
    return re.sub(r'\s+', ' ', re.sub(r'\s*[;!].*$', '', t)).strip()


def label(mine, orig, sp):
    i1, i2, j1, j2 = sp
    a, b = [shape(w) for w in mine[i1:i2]], [shape(w) for w in orig[j1:j2]]
    if a == b:
        return 'REG ' + ' / '.join(a)
    if sorted(a) == sorted(b):
        return 'ORDER ' + ' / '.join(sorted(a))
    return 'C[%s] S[%s]' % (' / '.join(a), ' / '.join(b))


def open_functions():
    """[(unit, function, mine, orig, score, spots)] for every open, unlocked function with a score above 0."""
    fs, res = baseline.all_units()
    table, img, done = core.ct2_functions(), core.ct2_image(), done_ranges()
    out, seen = [], set()
    for u, r in res.items():
        for fn, s in r['score'].items():
            if fn in seen or s == 0 or not r['fns'].get(fn):
                continue
            seen.add(fn)
            a, size = table[fn]
            if any(x <= a < y for x, y in done):
                continue
            try:
                core.guard(fn)
            except core.Locked:
                continue
            o = img.code(a, size)
            out.append((u, fn, r['fns'][fn], o, s, core.spots(r['fns'][fn], o)))
    return fs, out


def main():
    top = int(sys.argv[sys.argv.index('--top') + 1]) if '--top' in sys.argv else 40
    fs, fns = open_functions()
    if '--show' in sys.argv:
        want = core.guard(sys.argv[sys.argv.index('--show') + 1])
        for u, fn, m, o, s, sp in fns:
            if fn == want:
                print(u, fn, 'score', s)
                for x in sp:
                    print(' ', label(m, o, x))
        return
    lab, where = collections.Counter(), collections.defaultdict(set)
    for u, fn, m, o, s, sp in fns:
        for x in sp:
            k = label(m, o, x)
            lab[k] += 1
            where[k].add(fn)
    n = sum(lab.values())
    print('functions %d, spots %d, labels %d, spots in a label seen in 3+ functions %d' % (
        len(fns), n, len(lab), sum(c for k, c in lab.items() if len(where[k]) >= 3)))
    print('one-spot functions', sum(len(x[5]) == 1 for x in fns), '| 2-3 spots', sum(2 <= len(x[5]) <= 3 for x in fns))
    for k, c in sorted(lab.items(), key=lambda kv: -len(where[kv[0]]))[:top]:
        print('%4d spots %4d fns  %s' % (c, len(where[k]), k[:150]))


if __name__ == '__main__':
    main()
