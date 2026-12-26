#!/usr/bin/env python3
"""The old rewriter against the rules: same functions, same number of compiles for each function.

    python3 tools/shcmatch/learn/versus.py [--tag pilot1] [--share 0.25] [--seed 1]

Uses ct2-us/tools/permute.py's own moves, start (flatten) and keep rule (no worse), 4 candidates a round, through the same cached
compile. Counting compiles, not seconds, keeps a busy PC from tilting the result: both sides compile the same files.
"""
import argparse, collections, concurrent.futures as CF, json, os, random, sys, tempfile
import core, runner


def permuter(text, fn, game='ct2'):
    """permute.py is a script that reads its arguments when loaded: load a private copy for this function."""
    src = open(os.path.join(core.REPO, game + '-us', 'tools', 'permute.py')).read()
    with tempfile.NamedTemporaryFile('w', suffix='.c', encoding='latin1', delete=False) as f:
        f.write(text)
    g = {'__name__': 'permute_copy', '__file__': 'permute.py'}
    try:
        exec(compile(src.replace('args = sys.argv[1:]', 'args = %r' % [f.name, fn]), 'permute.py', 'exec'), g)
    finally:
        os.unlink(f.name)
    return g


def one(job):
    st, budget, seed = job
    fn = st['fn']
    try:
        game = st.get('game', 'ct2')
        g = permuter(st['text'], fn, game)
    except KeyError:
        return fn, None
    rnd, best, score, spots, used = random.Random('%s%s' % (seed, fn)), g['BODY'], st['score'], len(st['spots']), 0
    seen = {best}

    def test(body):
        r = core.compile_unit(g['HEAD'] + body + g['TAIL'], game)
        if fn not in r['score'] or runner.worse(st['base'], r, fn):
            return None
        s = r['score'][fn]
        return s, body, len(core.spots(r['fns'][fn], st['orig'])) if s else 0
    fl = g['flatten'](best)
    first = [fl] if fl else []
    while used < budget and score:
        cands, idle = first, 0
        first = []
        while not cands or (len(cands) < min(4, budget - used) and idle < 40):
            b = g['mutate'](best, random.Random(rnd.random()))
            idle += 1
            if b not in seen:
                seen.add(b)
                cands.append(b)
            if idle >= 40:
                break
        if not cands:
            break
        used += len(cands)
        res = [x for x in map(test, cands) if x]
        if res:
            s, b, n = min(res, key=lambda x: x[0])
            if s <= score:
                best, score, spots = b, s, n
    return fn, (score, spots, used)


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--game', choices=('ct1', 'ct2'), default='ct2')
    p.add_argument('--tag', default='pilot1')
    p.add_argument('--share', type=float, default=.25)
    p.add_argument('--seed', type=int, default=1)
    a = p.parse_args()
    tries = collections.Counter()
    for l in open(os.path.join(runner.ledger(a.game), 'learn-' + a.game + '.jsonl')):
        r = json.loads(l)
        if r.get('tag') == a.tag:
            tries[r['fn']] += 1
    won = json.load(open(os.path.join(runner.best_dir(a.game, a.tag), 'index.json')))
    sts = [s for s in runner.states(a.game) if tries[s['fn']]]
    random.Random(a.seed).shuffle(sts)
    sts = sts[:round(len(sts) * a.share)]
    with CF.ThreadPoolExecutor(12) as ex:
        res = dict(ex.map(one, [(s, tries[s['fn']], a.seed) for s in sts]))
    rows = {'rules': [], 'permute': []}
    for s in sts:
        w = won.get(s['fn'])
        rows['rules'].append((s['score'], w['score'][1] if w else s['score'], len(s['spots']), w['spots'][1] if w else len(s['spots']), tries[s['fn']]))
        q = res[s['fn']] or (s['score'], len(s['spots']), 0)
        rows['permute'].append((s['score'], q[0], len(s['spots']), q[1], q[2]))
    print('%d functions, no text for permute: %d' % (len(sts), sum(v is None for v in res.values())))
    for k, v in rows.items():
        print('%-8s compiles %5d | better %4d | at 0: %3d | spots fixed (net) %4d | score points %5d' % (
            k, sum(x[4] for x in v), sum(x[1] < x[0] for x in v), sum(x[1] == 0 for x in v), sum(x[2] - x[3] for x in v), sum(x[0] - x[1] for x in v)))


if __name__ == '__main__':
    main()
