#!/usr/bin/env python3
"""The practice benchmark: today's rules on the locked practice files, beside permute.py with the same number of compiles.

    python3 tools/shcmatch/learn/bench.py --tag <round>       (pilot end and round ends only)

Starts from the old generated C. Prints totals per set, never function names or C, so nobody tunes a rule on one test function.
The final exam is not a choice here: it needs its own script, once, at the very end of the learning work.
Totals go to tools/shcmatch/ledger/learn-bench.jsonl.
"""
import argparse, concurrent.futures as CF
import core, baseline, rules, runner, versus

PRACTICE = ('solved_test', 'open_test')


def states(which):
    """Functions of the set's own files (twins and near-copies are locked but not scored) that have a score above 0."""
    lock = core.locked()['functions']['ct2']
    fns = {f for f, r in lock.items() if r['set'] == which and r['why'].startswith('file ')}
    fs, res = baseline.all_units()
    table, img = core.ct2_functions(), core.ct2_image()
    by_addr = {a: n for n, (a, _) in table.items()}
    zero = {f for r in res.values() for f, s in r['score'].items() if s == 0} & fns
    out, seen = [], set()
    for u, r in res.items():
        for fn, s in r['score'].items():
            if fn not in fns or fn in zero or fn in seen or not r['fns'].get(fn):
                continue
            core.guard(fn, allow=PRACTICE)
            seen.add(fn)
            a, size = table[fn]
            o = img.code(a, size)
            out.append(dict(unit=u, fn=fn, text=fs[u], mine=r['fns'][fn], orig=o, score=s, spots=core.spots(r['fns'][fn], o), steps=[],
                            base=r, near=rules.near_calls(o, a, size, by_addr)))
    return out, len(fns), len(zero)


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--tag', required=True)
    a = p.parse_args()
    for which in PRACTICE:
        sts, total, zero = states(which)
        cur, tries, seen, todo = {s['fn']: s for s in sts}, dict.fromkeys((s['fn'] for s in sts), 0), set(), sts
        for _ in range(2):
            best = {}
            for row, st in runner.sweep(todo, list(rules.RULES), 12, seen):
                tries[row['fn']] += 1
                if st and (st['fn'] not in best or (st['score'], len(st['spots'])) < (best[st['fn']]['score'], len(best[st['fn']]['spots']))):
                    best[st['fn']] = st
            cur.update(best)
            todo = list(best.values())
        with CF.ThreadPoolExecutor(12) as ex:
            old = dict(ex.map(versus.one, [(s, tries[s['fn']], 1) for s in sts if tries[s['fn']]]))
        sides = {'rules': {f: (s['score'], len(s['spots'])) for f, s in cur.items()}, 'permute': {f: v[:2] for f, v in old.items() if v}}
        print('%s: %d functions, %d already at 0, %d without a usable score, %d tested, %d where a rule applies' % (
            which, total, zero, total - zero - len(sts), len(sts), sum(v > 0 for v in tries.values())))
        for side, got in sides.items():
            pairs = [(s['score'], got[s['fn']][0], len(s['spots']), got[s['fn']][1]) for s in sts if s['fn'] in got]
            r = dict(t=runner.now(), tag=a.tag, set=which, side=side, tested=len(sts), compiles=sum(tries.values()) if side == 'rules' else sum(v[2] for v in old.values() if v),
                     better=sum(y < x for x, y, _, _ in pairs), at_zero=sum(y == 0 for _, y, _, _ in pairs),
                     spots_fixed=sum(x - y for _, _, x, y in pairs), points=sum(x - y for x, y, _, _ in pairs))
            runner.log('learn-bench.jsonl', [r])
            print('  %-8s compiles %4d | better %3d | at 0: %2d | spots fixed (net) %3d | score points %4d' % (
                side, r['compiles'], r['better'], r['at_zero'], r['spots_fixed'], r['points']))


if __name__ == '__main__':
    main()
