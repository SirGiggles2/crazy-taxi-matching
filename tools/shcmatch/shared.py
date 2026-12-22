#!/usr/bin/env python3
"""Code that Crazy Taxi 1 and 2 share, and which side is solved.  Run from the repo root.

    python3 tools/shcmatch/shared.py              what can be ported now: solved in one game, open in the other
    python3 tools/shcmatch/shared.py open         open in both games: solve one, get two
    python3 tools/shcmatch/shared.py <name or US address>      the twin of one function

Reads docs/findings/shared-code.tsv (same = equal bytes; moved = equal except addresses; close and changed = similar code, ranked by
likeness). Solved means inside an @unit range, so it is only as true as your last MATCH.
"""
import os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ct2exact import units


def rows(path='docs/findings/shared-code.tsv'):
    head, *body = open(path).read().splitlines()
    done = {g: [(s, e) for _, s, e, _ in units(g + '-us')] for g in ('ct1', 'ct2')}
    for l in body:
        r = dict(zip(head.split('\t'), l.split('\t')))
        for g in done:
            r[g] = 'solved' if any(s <= int(r[g + '_addr'], 16) < e for s, e in done[g]) else 'open'
        yield r


if __name__ == '__main__':
    want = sys.argv[1].lower().replace('0x', '') if len(sys.argv) > 1 else ''
    all_ = list(rows())
    if want and want != 'open':
        out = [r for r in all_ if want in [r[k].lower() for k in ('ct1_addr', 'ct2_addr', 'ct1_name', 'ct2_name')]]
    elif want:
        out = [r for r in all_ if r['ct1'] == r['ct2'] == 'open']
    else:
        out = [r for r in all_ if r['ct1'] != r['ct2'] and r['class'] in ('same', 'moved')]
    for r in out:
        print('%-7s %s  CT1 %s %-6s %5s %-28s CT2 %s %-6s %5s %s' % (r['class'], r['likeness'], r['ct1_addr'], r['ct1'], r['ct1_size'], r['ct1_name'],
                                                                  r['ct2_addr'], r['ct2'], r['ct2_size'], r['ct2_name']))
    print('%d pairs, %d CT1 bytes, %d CT2 bytes' % (len(out), sum(int(r['ct1_size']) for r in out), sum(int(r['ct2_size']) for r in out)))
