#!/usr/bin/env python3
"""Why is this function stuck, and which tool is next? No AI tokens, one compile per file.

    python3 tools/shcmatch/stuck.py ct1|ct2 <file.c> [function ...] [--solve]     (repo root, WSL)
    python3 tools/shcmatch/stuck.py ct1|ct2 --open                                every kept (+asmfunc) function and every Partial file

One line per function: the kind of trouble, the codediff score, what differs. Then the next step for each kind. Easiest kinds first.
--solve also asks allocsim.py which change gives Sega's registers, when one renaming explains the whole function.
It is a hint, not a proof: only a build that says MATCH counts. Functions of the locked test set are left out.
"""
import argparse, bisect, collections, glob, importlib.util, os, re, subprocess, sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path[:0] = [os.path.join(REPO, 'tools', 'shcmatch'), os.path.join(REPO, 'tools', 'shcmatch', 'learn')]
import codediff, core, ct2exact, shdis

Verdict = collections.namedtuple('Verdict', 'kind score note swaps')

NEXT = {        # kind: (what it means, what to do); the order is the order of the report
    'exact': ('the instructions agree', 'take it out of +asmfunc and run build.sh. If the build then names a pool, a kept neighbour shares it and has to match first'),
    'pool': ('the instructions agree, a literal pool lies elsewhere',
             'check where the source file starts and ends (python3 -I tools/shcmatch/poolgroups.py {game}), then the order of the statements that load constants'),
    'calls': ('a near call (bsr, bra) where the other side has a far one (jsr, jmp)', 'the callee is in the wrong source file: join or cut the file (docs/findings/whole-file-units.md). Do not reword the C'),
    'scratch': ('only r0 to r3 differ, or a short-lived register', 'python3 -W ignore tools/shcmatch/externs.py {game} {file} {fn}; then python3 -I tools/shcmatch/regpos.py {game} {file} {fn}'),
    'registers': ('locals sit in each other\'s registers', 'python3 tools/shcmatch/stuck.py {game} {file} {fn} --solve; make only the changes it names. Else tools/shcmatch/nudge.py'),
    'stack': ('locals sit in each other\'s stack slots', 'python3 -I tools/shcdbg/webs.py {file} --func {fn} --flip A B, with the two locals'),
    'floats': ('only float registers differ', 'python3 -W ignore tools/shcmatch/floatpos.py {game} {file}; allocsim.py cannot place float registers'),
    'values': ('another constant, field offset or frame size', 'fix the number or the struct from the listing. Another frame size means a missing or an extra local'),
    'order': ('the same instructions in another order', 'python3 -W ignore tools/shcmatch/reword.py {game} {file} {fn} -o best.c --max-compiles 200; then stop'),
    'reuse': ('a value is kept in a register on one side and loaded again on the other', 'add or remove the local that holds it, or write the constant out at each use'),
    'code': ('other instructions', 'the C is wrong there: rewrite the places below from the listing. No blind search'),
    'table': ('a jump table hides where the pools are', 'compare it with the listing by hand ({game}-us/tools/shdis.py --func {fn}), or link it and run tools/shcmatch/whatdiffers.py {game}-us'),
    'draft': ('more than half differs', 'write the function again from the listing'),
}
KINDS = list(NEXT)
REUSE = {'mov r,r', 'fmov f,f', 'mov #n,r', 'mov.l @(pc),r', 'mov.w @(pc),r', 'nop'}
FILE = {'r%d' % n for n in range(4, 15)}            # the registers allocsim.py can place
MOST = 6                # questions to allocsim.py per function
SAVED = {'r%d' % n for n in range(8, 15)}


class At(int):
    """A word that knows its place, so the place is still there after core.flow()."""


def flow(words):
    marked = []
    for i, w in enumerate(words):
        marked.append(At(w))
        marked[-1].at = i
    return core.flow(marked)


def leaves(w, size):
    """A `bra` out of the function: a call in the last place to a function of the same file."""
    d = w & 0xFFF
    return w >> 12 == 0xA and not 0 <= w.at + 2 + (d - 0x1000 if d & 0x800 else d) < size


def text(w):
    t = shdis.decode(core.mask((w,))[0], 0)[0].strip()
    return re.sub(r'@\(0x[0-9a-f]+,pc\)', '@(pc)', t)


def registers(w):
    return re.findall(r'\b(?:r|fr|dr|xd)\d+\b', text(w))


def shape(w):
    """The instruction without register numbers and stack slots."""
    t = re.sub(r'@\(-?\w+,r15\)|@r15\b(?!\+)', '@(slot,SP)', text(w))
    t = re.sub(r'\br15\b', 'SP', t)
    return re.sub(r'\br\d+\b', 'r', re.sub(r'\b(?:fr|dr|xd)\d+\b', 'f', t))


def loose(w):
    """The shape without its constants."""
    return re.sub(r'(?<![\w.])-?(?:0x[0-9a-f]+|\d+)\b', 'n', shape(w))


def renaming(pairs):
    """{ours: Sega's} when the places that differ all rename the same way, else {}."""
    there = dict(pairs)
    return there if set(there.items()) == set(pairs) and len(set(there.values())) == len(there) else {}


def count(counter, most=4):
    return ', '.join('%s%s' % (k, ' x%d' % n if n > 1 else '') for k, n in counter.most_common(most)) + (', ...' if len(counter) > most else '')


def sort(mine, orig):
    """The verdict on our words against Sega's, literal pools included in both."""
    score, _, trusted = codediff.compare(mine, orig)
    a, b = (flow(mine), flow(orig)) if trusted else (mine, orig)
    done = lambda kind, note='', swaps=None: Verdict(kind, score, note, swaps or {})
    if score and not trusted:
        return done('table')
    if not score:
        moved = next(((x.at, y.at) for x, y in zip(a, b) if x.at != y.at), None) if trusted else None
        return done('pool', 'from halfword %d, Sega %d' % moved) if moved else done('exact')

    near = [sum(w >> 12 == 0xB or leaves(w, len(s)) for w in f) for f, s in ((a, mine), (b, orig))]
    far = [sum(w & 0xF0FF in (0x400B, 0x402B) for w in f) for f in (a, b)]
    if near[0] != near[1] and near[0] + far[0] == near[1] + far[1]:
        return done('calls', 'calls inside the file: ours %d, Sega %d' % tuple(near))

    left, right = [shape(w) for w in a], [shape(w) for w in b]
    if left == right:
        pairs = [p for x, y in zip(a, b) for p in zip(registers(x), registers(y))]
        other = collections.Counter(p for p in pairs if p[0] != p[1])
        note = count(collections.Counter({'%s for %s' % p: n for p, n in other.items()}))
        if any(set(p) & SAVED or set(p) <= FILE for p in other):
            return done('registers', note, renaming(list(other)))
        if not other:
            return done('stack', count(collections.Counter('%s for %s' % (text(x), text(y)) for x, y in zip(a, b) if text(x) != text(y))))
        return done('floats' if all(p[0][0] != 'r' for p in other) else 'scratch', note)
    if [loose(w) for w in a] == [loose(w) for w in b]:
        return done('values', count(collections.Counter('%s for %s' % (text(x), text(y)) for x, y, l, r in zip(a, b, left, right) if l != r)))

    if score * 2 > len(a) + len(b):
        return done('draft', '%d instructions, Sega %d' % (len(a), len(b)))
    extra, missing = [collections.Counter(p) - collections.Counter(q) for p, q in ((left, right), (right, left))]
    if not extra and not missing:
        return done('order')
    note = '; '.join(t + count(c) for t, c in (('extra ', extra), ('missing ', missing)) if c)
    kinds = {re.sub(r'#-?\w+', '#n', s) for s in [*extra, *missing]}
    return done('reuse' if kinds <= REUSE else 'code', note)


def wants(webs, swaps):
    """The questions for allocsim.py, each a list of --want values. webs: [(register, webs alive at the same time)] by number.

    A register holds one variable after another, and often only one pair of them is swapped: ask for each pair alone, then for all."""
    put = lambda i: '%d=%s' % (i, swaps[webs[i][0]])
    move = [i for i, (place, _) in enumerate(webs) if place in FILE and swaps.get(place) in FILE]
    asks = [[put(i), put(j)] for i in move for j in move
            if i < j and j in webs[i][1] and webs[j][0] == swaps[webs[i][0]] and webs[i][0] == swaps[webs[j][0]]]
    whole = [put(i) for i in move]
    return asks + [whole] if whole and whole not in asks else asks


def kept(source):
    """The functions the build takes from the original: +asmfunc=a:ADDR,b"""
    m = re.search(r'\+asmfunc=(\S+)', source.split('\n', 1)[0])
    return [n.split(':')[0] for n in m[1].split(',')] if m else []


def is_stuck(first, fn, kind):
    """In a linked unit only the kept functions are open: the build proved the others, whatever their score."""
    return fn in kept(first) if first.startswith('/* @unit') else kind != 'exact'


def solved(functions, units):
    """{function: file} of the functions inside a stretch that a linked unit has proved. A draft of one can stay behind in another file."""
    return {fn: name for fn, at in functions for name, start, end, _ in units if start <= at < end}


def advice(kind, game, file, fn):
    return NEXT[kind][1].format(game=game, file=file, fn=fn)


def answers(out, err):
    """The first three answers of one allocsim.py run. When its replay is wrong somewhere, an answer is only a guess."""
    hits = [l.strip() for l in out.splitlines() if re.match(r'  (moves|register|no register|create|one extra)', l)]
    if not hits:
        return (err.strip() or 'nothing does it').splitlines()[-1]
    return ('GUESS, the replay is not exact here: ' if 'replay WRONG' in out else '') + ' | '.join(hits[:3])


def solve(path, fn, swaps):
    """What allocsim.py answers for this renaming."""
    tool = os.path.join(REPO, 'tools', 'shcdbg', 'allocsim.py')
    spec = importlib.util.spec_from_file_location('allocsim', tool)
    sim = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(sim)
    try:
        f = sim.Function(path, '', sim.webs.number(path, fn))
    except SystemExit as e:
        return 'allocsim: %s' % str(e.code)[-300:]
    asks = wants([(None if f.float[i] else sim.NAME.get(w['reg']), set(f.clash[i])) for i, w in enumerate(f.web)], swaps)
    if not asks:
        return 'allocsim: no variable in %s that it can move' % ', '.join(swaps)
    out = []
    for ask in asks[:MOST]:
        out.append('if ' + ', '.join('%s goes to %s' % (f.show(int(x.split('=')[0])), x.split('=')[1]) for x in ask[:4]) + (', ...' if len(ask) > 4 else ''))
        for name, mode in ('uses', []), ('register', ['--register']), ('order', ['--order']):
            cmd = [sys.executable, '-I', tool, path, '--func', fn, '--top', '3', *mode] + [x for w in ask for x in ('--want', w)]
            try:
                r = subprocess.run(cmd, capture_output=True, text=True, errors='replace', timeout=60)
                out.append('  %-9s %s' % (name, answers(r.stdout, r.stderr)))
            except subprocess.TimeoutExpired:
                out.append('  %-9s no answer in 60 s' % name)
    if len(asks) > MOST:
        out.append('%d more pairs not asked' % (len(asks) - MOST))
    return '\n'.join(out)


def trim(words, start, starts):
    """Sega's words up to the next function. starts: every function's address, sorted."""
    i = bisect.bisect_right(starts, start)
    return words[:(starts[i] - start) // 2] if i < len(starts) else words


def addresses(game):
    with open(os.path.join(REPO, game + '-us', 'functions.txt')) as f:
        return {p[3]: int(p[1], 16) for p in map(str.split, f) if len(p) > 3 and p[0] == 'F'}


def examine(game, path, names):
    """[(function, Verdict)] for the named functions, or for all that are kept or differ."""
    with open(path, encoding='latin1') as f:
        first = f.readline()
    rows, at = [], addresses(game)
    starts = sorted(set(at.values()))
    found = codediff.listing(game, path, names)
    for fn, words in found.items():
        try:
            core.guard(fn, game)
        except core.Locked:
            continue
        v = sort(words[0], trim(words[1], at[fn], starts)) if words else Verdict('exact', 0, '', {})
        if names or is_stuck(first, fn, v.kind):
            rows.append((fn, v))
    return rows


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('game', choices=('ct1', 'ct2'))
    p.add_argument('file', nargs='?')
    p.add_argument('function', nargs='*')
    p.add_argument('--open', action='store_true')
    p.add_argument('--solve', action='store_true')
    a = p.parse_args()
    if bool(a.file) == a.open:
        p.error('name a file, or --open')
    files, done = [os.path.abspath(a.file)] if a.file else [], {}
    if a.open:
        root = os.path.join(REPO, a.game + '-us')
        with open(os.path.join(root, 'functions.txt')) as f:
            done = solved([(l.split()[3], int(l.split()[1], 16)) for l in f if l.startswith('F ')], ct2exact.units(root))
        for path in sorted(glob.glob(os.path.join(REPO, a.game + '-us', 'src', '*.c'))):
            with open(path, encoding='latin1') as f:
                first = f.readline()
            if '+asmfunc' in first or first.startswith('/* Partial'):
                files.append(path)
    rows = []
    for path in files:
        try:
            rows += [(path, fn, v) for fn, v in examine(a.game, path, a.function) if fn not in done]
        except SystemExit as e:                     # codediff.py stops the program when a file does not compile
            print('[ERROR] %s: %s' % (os.path.relpath(path, REPO), str(e.code).strip().splitlines()[-1]), file=sys.stderr)
    rows.sort(key=lambda r: (KINDS.index(r[2].kind), r[2].score))
    for kind in KINDS:
        group = [r for r in rows if r[2].kind == kind]
        if not group:
            continue
        print('\n%s (%d): %s\n  next: %s' % (kind.upper(), len(group), NEXT[kind][0], advice(kind, a.game, *(
            (os.path.relpath(group[0][0], REPO), group[0][1]) if len(group) == 1 else ('FILE', 'FUNCTION')))))
        for path, fn, v in group:
            print(('  %4d  %-28s %-22s %s' % (v.score, fn, os.path.basename(path), v.note)).rstrip())
            if a.solve and v.swaps:
                print('        ' + solve(path, fn, v.swaps).replace('\n', '\n        '))


if __name__ == '__main__':
    main()
