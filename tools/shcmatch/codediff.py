#!/usr/bin/env python3
"""How far is each function from Sega's, literal pools left out?   python3 tools/shcmatch/codediff.py ct1|ct2 <file.c> [function ...] [-q]

fcmp.py counts pool words in the middle of a function as differences, so its score can rise while the code gets better.
This follows the branches on both sides, drops the pools, and compares instructions only (addresses masked, as fcmp.py does).
Prints `CODE <function> <n>` (instructions not in common) and the places that differ; -q leaves the places out.
0 means the instructions agree. When they do, the order of the pool is compared too: `POOL ORDER` says that a load takes its value
from another place in the pool than Sega's. Constants and addresses themselves are NOT checked: only the linked build proves a match.
Code that nothing reaches is not followed. Unoptimised code keeps the exit of a last `return;` behind the real one, so the
number of exits is compared as well and printed when it differs.
A function with a jump table, or one whose size in functions.txt is wrong, is marked: do not trust its number.
It compiles through fcmp.py, in build/codediff, with the options of the file's @unit line or of its
`/* Partial, not a build unit yet: <start>-<end>, options <options>. */` line.
"""
import difflib, os, re, subprocess, sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(REPO, 'tools', 'shcmatch', 'learn'))
import core
import shdis


def with_options(text):
    """The text with a Partial line 1 turned into the @unit line fcmp.py reads its options from; None when line 1 is neither."""
    m = re.match(r'/\* Partial, not a build unit yet: (\w+-\w+), options ((?:[-+]\w[\w=]*(?:,[\w=]+)* ?)+)', text)
    if not m and re.match(r'\s*/\*\s*partial\b', text, re.I):       # the default options would make exact functions look wrong
        sys.exit('[ERROR] line 1 is a Partial line without readable options; write: /* Partial, not a build unit yet: <start>-<end>, options <options>. */')
    if m:
        return '/* @unit %s %s */' % m.groups() + text[text.index('\n'):]
    return text if re.match(r'\s*/\*\s*@unit ', text) else None


def listing(game, src, want):
    """{function: (our words, Sega's words) or None when fcmp.py finds no difference at all}"""
    root = os.path.join(REPO, game + '-us')
    text = open(src, encoding='latin1').read()
    fixed = with_options(text)
    if fixed is None:
        print('[WARN] no @unit or Partial line: compiled with the default options', file=sys.stderr)
    elif fixed != text:
        src = os.path.join(os.path.dirname(os.path.abspath(src)), 'zz_codediff_%d.c' % os.getpid())
        open(src, 'w', encoding='latin1', newline='\n').write(fixed)
    try:
        return scores(root, src, want)
    finally:
        if fixed not in (None, text):
            os.remove(src)


def scores(root, src, want):
    p = subprocess.run(['python3', 'tools/fcmp.py', os.path.relpath(src, root), *want, '--score', '-v'], cwd=root, capture_output=True, text=True,
                       errors='replace', env=dict(os.environ, FCMP_DIR=os.environ.get('CODEDIFF_DIR', 'build/codediff')))
    out, fn = {}, None
    for l in p.stdout.splitlines():
        m = re.match(r'SCORE (\S+) (\d+)$', l)
        if m:
            fn = m[1]
            out[fn] = ([], [])
        elif fn and re.match(r'%s\s+MATCH ' % re.escape(fn), l):
            out[fn] = None
        elif fn and out[fn] is not None and (m := re.match(r'  [> ]\s*\d+  ([0-9a-f]{4}|    ) .{26}\s*\| ?([0-9a-f]{4})?', l)):
            for side, w in zip(out[fn], (m[1].strip(), m[2])):
                if w:
                    side.append(int(w, 16))
    if not out:
        sys.exit((p.stdout + p.stderr).strip()[-800:] or 'no function of this file is in functions.txt')
    return out


def compare(mine, orig):
    """(instructions not in common, [(ours, Sega's)] per place, trusted)"""
    a, b = core.flow(mine), core.flow(orig)
    ok = a is not None and b is not None
    a, b = (a, b) if ok else (mine, orig)
    # word by word once the pools are out: mask() on the whole list would blank instructions that now sit where a pool was
    x, y = [[core.mask((w,))[0] for w in s] for s in (a, b)] if ok else (core.mask(tuple(a)), core.mask(tuple(b)))
    ops = [o for o in difflib.SequenceMatcher(None, x, y, autojunk=False).get_opcodes() if o[0] != 'equal']
    return sum(o[2] - o[1] + o[4] - o[3] for o in ops), [(a[i:j], b[k:l], i) for _, i, j, k, l in ops], ok


def slots(words, odd):
    """For each pc-relative load, in code order, the rank of its pool place. odd: the function starts at 2 mod 4.

    None for a jump table, and when a load would point at an instruction: then the function does not stand at this alignment."""
    at, out = core.reach(words), []
    if at is None:
        return None
    for j in at:
        w = words[j]
        if w >> 12 == 0x9:
            out.append(j + 2 + (w & 0xFF))
        elif w >> 12 == 0xD or w >> 8 == 0xC7:
            out.append((j + odd & ~1) + 2 + 2 * (w & 0xFF) - odd)
    if set(out) & set(at):
        return None
    ranks = {t: n for n, t in enumerate(sorted(set(out)))}
    return [ranks[t] for t in out]


def pool_order(mine, orig, odd):
    """The first load whose pool place differs, as (number of the load, our place, Sega's place), all from 1; None when the order agrees.

    The loads must be the same ones, so ask only when compare() says 0. Our function can stand at the other alignment, so both are tried."""
    sega, first = slots(orig, odd), None
    for o in (odd, 1 - odd):
        ours = slots(mine, o)
        if ours is None:
            continue
        if sega is None or len(ours) != len(sega) or ours == sega:
            return None
        first = first or next((n + 1, a + 1, b + 1) for n, (a, b) in enumerate(zip(ours, sega)) if a != b)
    return first


def exits(words):
    """How many `rts` + `nop` pairs, reached or not."""
    return sum(a == 0x000B and b == 0x0009 for a, b in zip(words, words[1:]))


def behind(game):
    """{function: the words between its end in functions.txt and the next function, at most 16}: an exit nothing reaches is there"""
    root = os.path.join(REPO, game + '-us')
    base = int(open(os.path.join(root, 'BASE')).read(), 16)
    rom = open(os.path.join(root, '1ST_READ.BIN'), 'rb').read()
    f = sorted((int(l[1], 16), int(l[2]), l[3]) for l in map(str.split, open(os.path.join(root, 'functions.txt'))) if len(l) > 3 and l[0] == 'F')
    out = {}
    for (a, n, name), after in zip(f, f[1:] + [(base + len(rom), 0, '')]):
        end = a + n - base
        w = [int.from_bytes(rom[i:i + 2], 'little') for i in range(end, min(end + 32, after[0] - base), 2)]
        start = next((i for i, v in enumerate(w) if v >> 7 == 0xFF or v == 0x4F22 or v & 0xFF0F == 0x2F06), len(w))
        out[name] = w[:start]           # a function with no line in functions.txt can start there: add #-n,r15, sts.l pr or mov.l rN,@-r15
    return out


def main():
    args = [a for a in sys.argv[1:] if a != '-q']
    if len(args) < 2 or args[0] not in ('ct1', 'ct2'):
        sys.exit(__doc__)
    more = behind(args[0])
    start = {l[3]: int(l[1], 16) for l in map(str.split, open(os.path.join(REPO, args[0] + '-us', 'functions.txt'))) if len(l) > 3 and l[0] == 'F'}
    for fn, w in listing(args[0], os.path.abspath(args[1]), args[2:]).items():
        n, places, ok = compare(*w) if w else (0, [], True)
        print('CODE %s %d%s' % (fn, n, '' if ok else '   (jump table: pools not left out)'))
        if w and ok and exits(w[0]) != exits(w[1] + more.get(fn, [])):
            print('  EXITS ours %d, Sega %d: a `return;` that nothing reaches, not in the score' % (exits(w[0]), exits(w[1] + more.get(fn, []))))
        order = pool_order(*w, start.get(fn, 0) >> 1 & 1) if w and ok and n == 0 else None
        if order:
            print('  POOL ORDER differs: load %d takes place %d of the pool, Sega\'s takes %d. Not exact.' % order)
        if '-q' in sys.argv:
            continue
        name = lambda s: [shdis.decode(v, 0)[0].strip() for v in s]
        for ours, sega, at in places:
            print('  instruction %d' % at)
            l, r = name(ours), name(sega)
            for k in range(max(len(l), len(r))):
                print('    %-34s | %s' % (l[k] if k < len(l) else '', r[k] if k < len(r) else ''))


if __name__ == '__main__':
    main()
