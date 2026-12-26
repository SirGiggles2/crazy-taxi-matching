#!/usr/bin/env python3
"""Try the rules on every open, unlocked function where they apply. No AI. Every try is logged, wins and failures.

    python3 tools/shcmatch/learn/runner.py [--game ct1|ct2] [--rules a,b] [--passes 2] [--jobs 12] [--tag pilot1]

Pass 1 tries each rule alone on today's C. The best result per function is kept, and pass 2 tries the rules again on top of it.
Kept only when the function's score drops, no call or store Sega has is lost, and no other function in the file gets a worse score.
Scores are whole-function (core.judge): fcmp.py stops at the first literal pool, which hid 60,607 of Sega's instructions.
Log: tools/shcmatch/ledger/learn-ct2.jsonl (one line per try, the edit as a diff against the parent text).
Costs: tools/shcmatch/ledger/learn-cost.jsonl. Best texts: $LEARNWORK/best/<tag>/<function>.c
CT1 keeps logs in $LEARNWORK/ledger/ct1 and best texts in $LEARNWORK/best/ct1/<tag>.
"""
import argparse, collections, concurrent.futures as CF, datetime, difflib, json, os, time
import core, rules, survey

LEDGER = os.path.join(core.REPO, 'tools', 'shcmatch', 'ledger')
now = lambda: datetime.datetime.now().astimezone().isoformat(timespec='seconds')


def ledger(game):
    return LEDGER if game == 'ct2' else os.path.join(core.L, 'ledger', game)


def best_dir(game, tag):
    if not tag or os.path.basename(tag) != tag or tag in ('.', '..'):
        raise ValueError('tag must be one directory name')
    root = os.path.join(core.L, 'best')
    return os.path.join(root, tag) if game == 'ct2' else os.path.join(root, game, tag)


def log(name, rows, game='ct2'):
    os.makedirs(ledger(game), exist_ok=True)
    with open(os.path.join(ledger(game), name), 'a', encoding='utf8', newline='\n') as f:
        for r in rows:
            f.write(json.dumps(r) + '\n')


def worse(base, new, fn):
    """Functions of the file that lost ground: a higher score, or no score any more."""
    return sorted(f for f, s in base['score'].items() if f != fn and new['score'].get(f, 1 << 30) > s)


def attempt(job):
    st, rule, variant, text = job
    game = st.get('game', 'ct2')
    r = core.compile_unit(text, game)
    fn = st['fn']
    row = {'t': now(), 'game': game, 'unit': st['unit'], 'fn': fn, 'rule': rule, 'variant': variant, 'steps_before': st['steps'],
           'parent': core.key(st['text'], game), 'key': core.key(text, game), 'score_before': st['score'], 'spots_before': len(st['spots']),
           'labels_before': [survey.label(st['mine'], st['orig'], s) for s in st['spots']][:12],
           'secs': r['secs'], 'cached': r['cached'],
           'diff': ''.join(difflib.unified_diff(st['text'].splitlines(1), text.splitlines(1), 'before', 'after', n=0))}
    if fn not in r['score']:
        row.update(result='nocompile', err=r.get('err', '')[-200:])
        return row, None
    mine = r['fns'][fn]
    sp = core.spots(mine, st['orig']) if r['score'][fn] else []
    lost = worse(st['base'], r, fn)
    s = r['score'][fn]
    gone = s < st['score'] and core.lost(st['mine'], mine, st['orig'])
    row.update(score_after=s, spots_after=len(sp), neighbours_worse=[f if f not in core.locked()['functions'][game] else 'locked' for f in lost[:8]],
               result='lost' if gone else 'neighbour' if s < st['score'] and lost else 'match' if s == 0 else 'better' if s < st['score'] else 'same' if s == st['score'] else 'worse')
    if row['result'] in ('match', 'better'):
        return row, dict(st, text=text, score=s, mine=mine, spots=sp, steps=st['steps'] + ['%s/%s' % (rule, variant)])
    return row, None


def states(game='ct2', jobs=12):
    fs, fns = survey.open_functions(game, jobs)
    table = core.functions(game)
    by_addr = {a: n for n, (a, _) in table.items()}
    out = []
    for u, fn, mine, orig, score, sp in fns:
        core.guard(fn, game)
        a, size = table[fn]
        out.append(dict(game=game, unit=u, fn=fn, text=fs[u], mine=mine, orig=orig, score=score, spots=sp, steps=[],
                        base=core.compile_unit(fs[u], game), near=rules.near_calls(orig, a, size, by_addr)))
    return out


def sweep(sts, names, jobs, seen):
    todo = []
    for st in sts:
        c = rules.Ctx(st['text'], st['fn'], st['near'], st['orig'])
        if not c.body:
            continue
        for n in names:
            for variant, text in rules.RULES[n]['fn'](c):
                k = core.key(text, st.get('game', 'ct2'))
                if text != st['text'] and k not in seen:
                    seen.add(k)
                    todo.append((st, n, variant, text))
    with CF.ThreadPoolExecutor(jobs) as ex:
        return list(ex.map(attempt, todo))


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--game', choices=('ct1', 'ct2'), default='ct2')
    p.add_argument('--rules', default=','.join(rules.RULES))
    p.add_argument('--passes', type=int, default=2)
    p.add_argument('--jobs', type=int, default=12)
    p.add_argument('--tag', default='pilot1')
    a = p.parse_args()
    t0 = time.time()
    first = states(a.game, a.jobs)
    cur = {s['fn']: s for s in first}
    seen, rows = set(), []
    todo = list(cur.values())
    for k in range(a.passes):
        res = sweep(todo, a.rules.split(','), a.jobs, seen)
        for r, _ in res:
            r.update(tag=a.tag, **{'pass': k + 1})
        rows += [r for r, _ in res]
        best = {}
        for r, st in res:
            if st and (st['fn'] not in best or (st['score'], len(st['spots'])) < (best[st['fn']]['score'], len(best[st['fn']]['spots']))):
                best[st['fn']] = st
        cur.update(best)
        todo = list(best.values())
        print('pass %d: %d tries, %d functions better' % (k + 1, len(res), len(best)), flush=True)
    log('learn-' + a.game + '.jsonl', rows, a.game)
    out = best_dir(a.game, a.tag)
    os.makedirs(out, exist_ok=True)
    start = {s['fn']: s for s in first}
    won = [f for f in cur if cur[f]['steps']]
    for f in won:
        open(os.path.join(out, f + '.c'), 'w', encoding='latin1').write(cur[f]['text'])
    json.dump({f: dict(unit=cur[f]['unit'], steps=cur[f]['steps'], score=[start[f]['score'], cur[f]['score']],
                       spots=[len(start[f]['spots']), len(cur[f]['spots'])]) for f in won}, open(os.path.join(out, 'index.json'), 'w'), indent=1)
    wall, comp = time.time() - t0, sum(r['secs'] for r in rows if not r['cached'])
    log('learn-cost.jsonl', [{'t': now(), 'what': 'sweep ' + a.tag, 'tries': len(rows), 'wall_s': round(wall), 'compile_s': round(comp), 'ai_tokens': 0}], a.game)
    print('\nrule               tries  match better same worse neighb. lost nocomp | functions better, unseen')
    for n in a.rules.split(','):
        rr = [r for r in rows if r['rule'] == n]
        c = collections.Counter(r['result'] for r in rr)
        f = {r['fn'] for r in rr if r['result'] in ('match', 'better') and rules.credit(n, r['fn'])}
        print('%-18s %5d  %5d %6d %4d %5d %7d %4d %6d | %d' % (n, len(rr), c['match'], c['better'], c['same'], c['worse'], c['neighbour'], c['lost'], c['nocompile'], len(f)))
    sp = sum(len(start[f]['spots']) - len(cur[f]['spots']) for f in won)
    print('\nopen functions %d | better %d | now at 0: %d (%d bytes) | spots fixed (net) %d | score points %d' % (
        len(first), len(won), sum(cur[f]['score'] == 0 for f in won), sum(core.functions(a.game)[f][1] for f in won if cur[f]['score'] == 0),
        sp, sum(start[f]['score'] - cur[f]['score'] for f in won)))
    print('wall %.0f s, compile %.0f s' % (wall, comp))


if __name__ == '__main__':
    main()
