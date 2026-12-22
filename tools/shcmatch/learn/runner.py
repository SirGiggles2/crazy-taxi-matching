#!/usr/bin/env python3
"""Try the rules on every open, unlocked CT2 function where they apply. No AI. Every try is logged, wins and failures.

    python3 tools/shcmatch/learn/runner.py [--rules a,b] [--passes 2] [--jobs 12] [--tag pilot1]

Pass 1 tries each rule alone on today's C. The best result per function is kept, and pass 2 tries the rules again on top of it.
Kept only when the function's score drops, no call or store Sega has is lost, and no other function in the file gets a worse score.
Scores are whole-function (core.judge): fcmp.py stops at the first literal pool, which hid 60,607 of Sega's instructions.
Log: tools/shcmatch/ledger/learn-ct2.jsonl (one line per try, the edit as a diff against the parent text).
Costs: tools/shcmatch/ledger/learn-cost.jsonl. Best texts: $LEARNWORK/best/<tag>/<function>.c
"""
import argparse, collections, concurrent.futures as CF, datetime, difflib, json, os, time
import core, rules, survey

LEDGER = os.path.join(core.REPO, 'tools', 'shcmatch', 'ledger')
now = lambda: datetime.datetime.now().astimezone().isoformat(timespec='seconds')


def log(name, rows):
    with open(os.path.join(LEDGER, name), 'a', encoding='utf8', newline='\n') as f:
        for r in rows:
            f.write(json.dumps(r) + '\n')


def worse(base, new, fn):
    """Functions of the file that lost ground: a higher score, or no score any more."""
    return sorted(f for f, s in base['score'].items() if f != fn and new['score'].get(f, 1 << 30) > s)


def attempt(job):
    st, rule, variant, text = job
    r = core.compile_unit(text)
    fn = st['fn']
    row = {'t': now(), 'game': 'ct2', 'unit': st['unit'], 'fn': fn, 'rule': rule, 'variant': variant, 'steps_before': st['steps'],
           'parent': core.key(st['text']), 'key': core.key(text), 'score_before': st['score'], 'spots_before': len(st['spots']),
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
    row.update(score_after=s, spots_after=len(sp), neighbours_worse=[f if f not in core.locked()['functions']['ct2'] else 'locked' for f in lost[:8]],
               result='lost' if gone else 'neighbour' if s < st['score'] and lost else 'match' if s == 0 else 'better' if s < st['score'] else 'same' if s == st['score'] else 'worse')
    if row['result'] in ('match', 'better'):
        return row, dict(st, text=text, score=s, mine=mine, spots=sp, steps=st['steps'] + ['%s/%s' % (rule, variant)])
    return row, None


def states():
    fs, fns = survey.open_functions()
    table = core.ct2_functions()
    by_addr = {a: n for n, (a, _) in table.items()}
    out = []
    for u, fn, mine, orig, score, sp in fns:
        core.guard(fn)
        a, size = table[fn]
        out.append(dict(unit=u, fn=fn, text=fs[u], mine=mine, orig=orig, score=score, spots=sp, steps=[],
                        base=core.compile_unit(fs[u]), near=rules.near_calls(orig, a, size, by_addr)))
    return out


def sweep(sts, names, jobs, seen):
    todo = []
    for st in sts:
        c = rules.Ctx(st['text'], st['fn'], st['near'], st['orig'])
        if not c.body:
            continue
        for n in names:
            for variant, text in rules.RULES[n]['fn'](c):
                k = core.key(text)
                if text != st['text'] and k not in seen:
                    seen.add(k)
                    todo.append((st, n, variant, text))
    with CF.ThreadPoolExecutor(jobs) as ex:
        return list(ex.map(attempt, todo))


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--rules', default=','.join(rules.RULES))
    p.add_argument('--passes', type=int, default=2)
    p.add_argument('--jobs', type=int, default=12)
    p.add_argument('--tag', default='pilot1')
    a = p.parse_args()
    t0 = time.time()
    first = states()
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
    log('learn-ct2.jsonl', rows)
    out = os.path.join(core.L, 'best', a.tag)
    os.makedirs(out, exist_ok=True)
    start = {s['fn']: s for s in first}
    won = [f for f in cur if cur[f]['steps']]
    for f in won:
        open(os.path.join(out, f + '.c'), 'w', encoding='latin1').write(cur[f]['text'])
    json.dump({f: dict(unit=cur[f]['unit'], steps=cur[f]['steps'], score=[start[f]['score'], cur[f]['score']],
                       spots=[len(start[f]['spots']), len(cur[f]['spots'])]) for f in won}, open(os.path.join(out, 'index.json'), 'w'), indent=1)
    wall, comp = time.time() - t0, sum(r['secs'] for r in rows if not r['cached'])
    log('learn-cost.jsonl', [{'t': now(), 'what': 'sweep ' + a.tag, 'tries': len(rows), 'wall_s': round(wall), 'compile_s': round(comp), 'ai_tokens': 0}])
    print('\nrule               tries  match better same worse neighb. lost nocomp | functions better, unseen')
    for n in a.rules.split(','):
        rr = [r for r in rows if r['rule'] == n]
        c = collections.Counter(r['result'] for r in rr)
        f = {r['fn'] for r in rr if r['result'] in ('match', 'better') and rules.credit(n, r['fn'])}
        print('%-18s %5d  %5d %6d %4d %5d %7d %4d %6d | %d' % (n, len(rr), c['match'], c['better'], c['same'], c['worse'], c['neighbour'], c['lost'], c['nocompile'], len(f)))
    sp = sum(len(start[f]['spots']) - len(cur[f]['spots']) for f in won)
    print('\nopen functions %d | better %d | now at 0: %d (%d bytes) | spots fixed (net) %d | score points %d' % (
        len(first), len(won), sum(cur[f]['score'] == 0 for f in won), sum(core.ct2_functions()[f][1] for f in won if cur[f]['score'] == 0),
        sp, sum(start[f]['score'] - cur[f]['score'] for f in won)))
    print('wall %.0f s, compile %.0f s' % (wall, comp))


if __name__ == '__main__':
    main()
