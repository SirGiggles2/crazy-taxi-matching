#!/usr/bin/env python3
"""The US matching queue of one game: every open Sega-file hypothesis, in the order we match them. Stdlib only. Read-only.
Written for CT2; for CT1 add --ct1 and give the CT1 tree: ct2queue.py build/ct1-us-match /tmp/gp-ct1.tsv --ct1

Run in WSL from the repo root, after groups.py --pool-aware and score.sh ct2:

    python3 -I -B tools/shcmatch/groups.py ct2 --pool-aware --output /tmp/gp-ct2.tsv
    python3 -I tools/shcmatch/ct2queue.py ct2-us /tmp/gp-ct2.tsv > docs/findings/ct2-queue.tsv

Inputs: $SHCWORK/ws-ct2/functions.txt (US addresses; FUN_ names there still carry the European address),
$SHCWORK/score-ct2-shc-v5.1r03.tsv (score = instructions not in common, 0 = masked match), ct2-us/sdk.txt,
and the @unit headers in ct2-us/src (those ranges are done and left out).

Twins: CT1 functions whose bytes equal a CT2 function (EXACT_ASM) or equal it with addresses masked
(RELOC_ASM), from build/work/ct1_vs_ct2/ct1_vs_ct2_matches.tsv (tools/ct1_vs_ct2_match.py). A file's value is
its own bytes plus its twins' CT1 bytes, because matching it also gives the CT1 port.

Lanes: bank (every function score 0), sdk (any sdk.txt function), game (the rest, all scored),
held (a function has no score yet). Rank inside a lane: density (score per byte of value) ascending, then bytes ascending.
Flags are not decided here: each unit takes -extra=a=400 only if its retail code shows the nop after
mov Rm,r0 (docs/findings/ct2-hidden-options.md).
"""
import glob, os, re, sys

W = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
HEAD = re.compile(r'\s*/\*\s*@unit\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})')
LANES = ('bank', 'sdk', 'game', 'held')


def inside(a, rs):
    return any(s <= a < e for s, e in rs)


TWINS = os.path.join('build', 'work', 'ct1_vs_ct2', 'ct1_vs_ct2_matches.tsv')


def twins(ct1=False):
    """Address in this game -> sizes and names of its byte-equal functions in the other game; and this game's library functions."""
    tw, name, lib = {}, {}, set()
    if not os.path.exists(TWINS):
        sys.exit('[ERROR] %s missing: run tools/ct1_vs_ct2_match.py first' % TWINS)
    for l in open(TWINS):
        p = l.rstrip('\n').split('\t')
        me, other = (p[:4], p[4:8]) if ct1 else (p[4:8], p[:4])
        if len(p) > 8 and me[3] == 'sdk':
            lib.add(int(me[0], 16))
        if len(p) > 8 and p[8] in ('EXACT_ASM', 'RELOC_ASM'):
            tw.setdefault(int(me[0], 16), []).append(int(other[1]))
            name.setdefault(int(me[0], 16), []).append(other[2])
    return tw, name, lib


def main(ct2, hyp, ct1=False):
    game = 'ct1' if ct1 else 'ct2'
    tw, twname, lib = twins(ct1)
    funcs = {}
    for l in open(os.path.join(W, 'ws-' + game, 'functions.txt')):
        p = l.split()
        if len(p) >= 4 and p[0] == 'F':
            funcs.setdefault(p[3], int(p[1], 16))
    score = {}
    for l in open(os.path.join(W, 'score-%s-shc-v5.1r03.tsv' % game)):
        p = l.rstrip('\n').split('\t')
        if len(p) == 3 and p[2].lstrip('-').isdigit():
            score[p[1]] = int(p[2])
    done = []
    for c in glob.glob(os.path.join(ct2, 'src', '**', '*.c'), recursive=True):
        m = HEAD.match(open(c, errors='replace').readline())
        if m:
            done.append((int(m.group(1), 16), int(m.group(2), 16)))
    sdk_r, sdk_f = [], lib if ct1 else set()      # CT1's sdk.txt holds European addresses: use the match table's scope
    for l in [] if ct1 else open(os.path.join(ct2, 'sdk.txt')):
        p = l.split()
        if p and p[0] == 'range':
            sdk_r.append((int(p[1], 16), int(p[2], 16)))
        elif p and p[0] == 'func':
            sdk_f.add(int(p[1], 16))

    rows = []
    for l in open(hyp):
        p = l.rstrip('\n').split('\t')
        if p[0] == 'hypothesis_id':
            continue
        s, e, names = int(p[1], 16), int(p[2], 16), p[5].split()
        addrs = [funcs[x] for x in names if x in funcs]
        if addrs and all(inside(a, done) for a in addrs):
            continue
        sc = [score.get(x) for x in names]
        tot = sum(v for v in sc if v is not None)
        if any(inside(a, sdk_r) or a in sdk_f for a in addrs):
            lane = 'sdk'
        elif any(v is None for v in sc):
            lane = 'held'
        elif tot == 0:
            lane = 'bank'
        else:
            lane = 'game'
        tf = sum(len(tw.get(a, [])) for a in addrs)
        tb = sum(sum(tw.get(a, [])) for a in addrs)
        dens = float('inf') if any(v is None for v in sc) else tot / (e - s + tb)   # unscored: last in its lane
        rows.append((lane, dens, e - s, p[0], s, e, len(names), tot, tf, tb, ' '.join(names), ' '.join(n for a in addrs for n in twname.get(a, [])) or '-'))
    rows.sort(key=lambda r: (LANES.index(r[0]), r[1], r[2]))
    print('order\tlane\thyp\tstart\tend\tbytes\tfuncs\tscore\ttwin_funcs\ttwin_bytes\tdensity\tnames\ttwin_names')
    for i, r in enumerate(rows, 1):
        lane, dens, size, h, s, e, n, tot, tf, tb, names, tn = r
        print('%d\t%s\t%s\t%08X\t%08X\t%d\t%d\t%d\t%d\t%d\t%.3f\t%s\t%s' % (i, lane, h, s, e, size, n, tot, tf, tb, dens, names, tn))


if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if x != '--ct1']
    if len(a) != 2:
        sys.exit(__doc__)
    main(*a, ct1='--ct1' in sys.argv)
