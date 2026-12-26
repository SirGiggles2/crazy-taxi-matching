#!/usr/bin/env python3
"""Compile every CT2 workspace file once through the cache, then check the scores against score.sh's table.

    python3 tools/shcmatch/learn/baseline.py       (WSL, repo root)
"""
from pathlib import Path
import concurrent.futures as CF, os, re, time
import core
import sys

sys.path.insert(0, os.path.dirname(core.HERE))


def scorable(text):
    """False for a solved @unit that is only a wrapper around an SDK include: nothing is open there and the key cannot hold includes."""
    return not (re.match(r'\s*/\*\s*@unit\s', text) and re.search(r'^\s*#\s*include', text, re.M))


def files(game='ct2'):
    fs = {p.stem: p.read_text(encoding='latin1') for p in sorted(Path(core.workspace(game), 'src').glob('*.c'))}
    # A Partial is still a draft even if a different file now covers its range.
    return {k: v for k, v in fs.items() if scorable(v)}


def all_units(jobs=12, game='ct2'):
    fs = files(game)
    with CF.ThreadPoolExecutor(jobs) as ex:
        return fs, dict(zip(fs, ex.map(lambda text: core.compile_unit(text, game), fs.values())))


def main():
    t = time.time()
    fs, res = all_units()
    print('files %d ok %d, wall %.0f s, compile time %.0f s, slowest %.1f s' % (
        len(res), sum(r['ok'] for r in res.values()), time.time() - t, sum(r['secs'] for r in res.values()), max(r['secs'] for r in res.values())))
    old = {}
    for l in open(os.path.join(core.W, 'score-ct2-shc-v5.1r03.tsv')):
        p = l.rstrip('\n').split('\t')
        old[p[0], p[1]] = int(p[2])
    new = {(u, f): s for u, r in res.items() for f, s in r['score'].items()}
    both = set(old) & set(new)
    print('scores: old %d, new %d, both %d, different %d' % (len(old), len(new), len(both), sum(old[k] != new[k] for k in both)))
    print('only old', len(set(old) - set(new)), sorted(set(old) - set(new))[:4], '| only new', len(set(new) - set(old)), sorted(set(new) - set(old))[:4])
    for u, r in res.items():
        if not r['ok'] and 'no functions' not in r.get('err', ''):
            print('no score', u, r.get('err', '')[-110:].replace('\n', ' '))


if __name__ == '__main__':
    main()
