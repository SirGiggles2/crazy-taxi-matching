#!/usr/bin/env python3
"""Pick the benchmark once and write benchmark.json. Refuses to run when it exists: the sets never change after learning starts.

    python3 tools/shcmatch/learn/lock.py          (WSL, repo root)

Whole Sega files, chosen by a fixed seed inside size and kind groups:
  solved_test  15% of the @unit files     open_test  5% of docs/findings/ct2-queue.tsv
  exam          5% of the @unit files  +  3% of the queue (run once, at the end)
Files with a function named in dk-idioms or saved in matched/ct2 are left out: their answers already shaped our rules.
Then every CT1 twin and every near-copy in either game is locked with its file. A near-copy has 12 or more instructions
and a masked similarity of 0.90 or more. Shorter functions (a load and a return) look alike by chance, so only twins count there.
"""
import collections, csv, difflib, glob, json, multiprocessing as mp, os, random, re, sys
import core

SEED = 20261221
MIN_CODE, NEAR = 12, 0.90


def solved_units(funcs):
    out = []
    for c in sorted(glob.glob(os.path.join(core.REPO, 'ct2-us', 'src', '**', '*.c'), recursive=True)):
        m = re.match(r'\s*/\*\s*@unit\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})', open(c, errors='replace').readline())
        if m:
            a, b = int(m.group(1), 16), int(m.group(2), 16)
            fs = [n for n, (x, _) in funcs.items() if a <= x < b]
            out.append({'id': os.path.relpath(c, os.path.join(core.REPO, 'ct2-us')).replace('\\', '/'), 'bytes': b - a, 'fns': fs,
                        'kind': 'sdk' if 'sa2sdk' in c else 'game'})
    return out


def open_units(funcs):
    out = []
    for r in csv.DictReader(open(os.path.join(core.REPO, 'docs', 'findings', 'ct2-queue.tsv')), delimiter='\t'):
        out.append({'id': 'hyp-%s-%s' % (r['hyp'], r['start']), 'bytes': int(r['bytes']), 'kind': r['lane'],
                    'fns': [n for n in r['names'].split() if n in funcs]})
    return out


def pick(units, shares, rnd):
    """Walk the files in (kind, size) order with a random start, so every group is represented."""
    size = lambda b: 0 if b < 200 else 1 if b < 1000 else 2 if b < 4000 else 3
    units = [u for u in units if u['fns']]
    rnd.shuffle(units)
    units.sort(key=lambda u: (u['kind'], size(u['bytes'])))
    got, used = {}, set()
    for name, share in shares:
        n = max(1, round(len(units) * share))
        step, at = len(units) / n, rnd.random()
        got[name] = []
        for i in range(n):
            j = int((i + at) * step) % len(units)
            while j in used:
                j = (j + 1) % len(units)
            used.add(j)
            got[name].append(units[j])
    return got


def _near(job):
    name, a, pool = job
    hits, ca = [], collections.Counter(a)
    for game, other, b in pool:
        if not (0.8 <= len(a) / len(b) <= 1.25):
            continue
        if 2 * sum((ca & collections.Counter(b)).values()) < NEAR * (len(a) + len(b)):
            continue
        if difflib.SequenceMatcher(None, a, b, autojunk=False).ratio() >= NEAR:
            hits.append((game, other))
    return name, hits


def main():
    if os.path.exists(core.LOCK):
        sys.exit('[ERROR] benchmark.json exists. The sets are fixed; do not pick again.')
    funcs, img2, img1 = core.ct2_functions(), core.ct2_image(), core.ct1_image()
    taint = set(re.findall(r'\w+', open(os.path.join(core.REPO, 'skills', 'decomp-king', 'dk-idioms', 'SKILL.md'), encoding='utf8').read()))
    taint |= {os.path.basename(p)[:-2] for p in glob.glob(os.path.join(core.REPO, 'tools', 'shcmatch', 'matched', 'ct2', '**', '*.c'), recursive=True)}
    clean = lambda us: [u for u in us if not taint & set(u['fns'])]
    rnd = random.Random(SEED)
    s_all, o_all = solved_units(funcs), open_units(funcs)
    s = pick(clean(s_all), [('solved_test', .15), ('exam', .05)], rnd)
    o = pick(clean(o_all), [('open_test', .05), ('exam', .03)], rnd)
    sets = {'solved_test': s['solved_test'], 'open_test': o['open_test'], 'exam': s['exam'] + o['exam']}
    lock = {'ct2': {}, 'ct1': {}}
    prio = ('exam', 'solved_test', 'open_test')                    # a function in two sets belongs to the stricter one
    for name in prio:
        for u in sets[name]:
            for f in u['fns']:
                lock['ct2'].setdefault(f, {'set': name, 'why': 'file ' + u['id']})
    by_addr = {a: n for n, (a, _) in funcs.items()}
    ct1 = {}
    twins = 0
    for r in csv.reader(open(os.path.join(core.REPO, 'build', 'work', 'ct1_vs_ct2', 'ct1_vs_ct2_matches.tsv')), delimiter='\t'):
        if not r[0].startswith('0x') and not r[4].startswith('0x'):
            continue
        if r[0].startswith('0x'):
            ct1[r[2]] = (int(r[0], 16), int(r[1]))
        if r[0].startswith('0x') and r[4].startswith('0x'):
            f2 = by_addr.get(int(r[4], 16))
            if f2 in lock['ct2']:
                lock['ct1'].setdefault(r[2], {'set': lock['ct2'][f2]['set'], 'why': 'twin of ' + f2})
                twins += 1
    pool = []
    for game, fs, img in (('ct2', funcs, img2), ('ct1', ct1, img1)):
        for n, (a, size) in fs.items():
            c = core.mask(img.code(a, size))
            if len(c) >= MIN_CODE:
                pool.append((game, n, tuple(c)))
    code = {n: c for g, n, c in pool if g == 'ct2'}
    direct = [f for f in lock['ct2'] if f in code]
    with mp.Pool() as p:
        res = p.map(_near, [(f, code[f], pool) for f in direct], chunksize=4)
    near = collections.Counter()
    for f, hits in sorted(res, key=lambda x: prio.index(lock['ct2'][x[0]]['set'])):
        for game, n in hits:
            if n not in lock[game]:
                lock[game][n] = {'set': lock['ct2'][f]['set'], 'why': 'near-copy of ' + f}
                near[game] += 1
    json.dump({'seed': SEED, 'made': '2026-12-21', 'near': NEAR, 'min_code': MIN_CODE,
               'files': {k: [u['id'] for u in v] for k, v in sets.items()}, 'functions': lock},
              open(core.LOCK, 'w', newline='\n'), indent=1, sort_keys=True)
    for k, v in sets.items():
        print(k, len(v), 'files', sum(u['bytes'] for u in v), 'bytes', sum(len(u['fns']) for u in v), 'functions')
    print('clean solved files %d of %d, open %d of %d' % (len(clean(s_all)), len(s_all), len(clean(o_all)), len(o_all)))
    print('twins locked', twins, '| near-copies locked', dict(near), '| total', {g: len(x) for g, x in lock.items()})


if __name__ == '__main__':
    main()
