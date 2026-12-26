#!/usr/bin/env python3
"""Sort first, set the file up, then search. Local, no AI tokens.

    python3 -W ignore tools/shcmatch/sortfirst.py ct1|ct2 <file.c> -o best.c [--budget N] [--history PATH] [--seed N]     (repo root, WSL)

1. stuck.py sorts every function of the file. Those that agree are left alone.
2. The compiler treats a call differently when the callee is in the same source file. So empty stand-ins for the functions close by that the
   file calls are put behind the unit (+tail). They stay only when the file as a whole gets closer and no exact function is lost.
3. What is left of the budget goes to reword.py, the nearest function first.

--budget counts compiles, of steps 1 to 3 together. Exit 0 when every function that was looked at agrees, 1 when something is left.
A 0 here is no proof: only a build that says MATCH counts.
"""
import argparse, os, re, subprocess, sys, tempfile

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path[:0] = [os.path.join(REPO, 'tools', 'shcmatch'), os.path.join(REPO, 'tools', 'shcmatch', 'learn')]
import codediff, core, stuck

NEAR = 0x6000                       # a Sega file is seldom longer
BSR = 4096
POOL = 1100                         # further than mov.l reaches, so the constants come before it
REST = 'sortFirstRest'
TYPES = {'int', 'char', 'short', 'long', 'float', 'double', 'unsigned', 'signed'}


def stand_in(text, name):
    """An empty function for the prototype of name in the file, or None."""
    m = re.search(r'^(?:extern )?((?:const |struct |unsigned )*\w+[ *]+)%s\(([^()]*)\);' % re.escape(name), text, re.M)
    if not m:
        return None
    params = []
    for i, p in enumerate(x.strip() for x in m[2].split(',')):
        words = re.findall(r'\w+', p)
        unnamed = p not in ('', 'void', '...') and (p.endswith('*') or len([w for w in words if w not in ('const', 'struct')]) == 1 or words[-1] in TYPES)
        params.append(p + ('' if p.endswith('*') else ' ') + 'a%d' % i if unnamed else p)
    body = '' if m[1].strip() == 'void' else '    return 0;\n'
    return '%s%s(%s)\n{\n%s}\n' % (m[1], name, ', '.join(params), body)


def defined(text):
    return set(re.findall(r'^(?:static )?\w[\w *]*\b(\w+)\([^;{]*\)\s*\{', text, re.M))


def callees(text, at, start, end):
    """Functions close to the unit that the file calls and does not hold, by address."""
    called = set(re.findall(r'^ .*', text, re.M))
    called = set(re.findall(r'\b(\w+)\(', '\n'.join(called))) - defined(text)
    called -= set().union(*core.locked()["functions"].values())
    return sorted((n for n in called if n in at and (start - NEAR <= at[n] < start or end <= at[n] < end + NEAR)), key=at.get)


def sleeps(size):
    """A line of about size bytes: _builtin_sleep() is one instruction."""
    n, body = max(size // 2, 1), []
    for k in (1024, 256, 64, 16, 4, 1):
        body += ['SF%d' % k] * (n // k)
        n %= k
    return '    %s\n' % ' '.join(body)


def filler(name, size):
    return 'void %s(void)\n{\n%s}\n' % (name, sleeps(size))


def length(text):
    """Bytes of filler in a piece of the file."""
    return 2 * sum(int(k) for k in re.findall(r'^    (?:SF\d+ ?)+$', text, re.M) for k in re.findall(r'SF(\d+)', k))


MACROS = '#define SF1 _builtin_sleep();\n' + ''.join('#define SF%d SF%d SF%d SF%d SF%d\n' % (k, k // 4, k // 4, k // 4, k // 4) for k in (4, 16, 64, 256, 1024))


def setup(text, names, at, end):
    """The file with stand-ins for names behind the unit, or None."""
    first, rest = text.split('\n', 1)
    if '+tail=' in first or not re.search(r'\s\*/\s*$', first):
        return None
    out, here, tail = [], end, None
    for name in sorted((n for n in names if at[n] >= end), key=at.get) + [n for n in names if at[n] < end]:
        body = stand_in(rest, name)
        if body is None:
            continue
        gap = at[name] - here if at[name] >= end else 0 if here - end > 2 * BSR else 3 * BSR
        if gap > 8:
            gap = gap if out else max(gap, POOL)
            out.append(filler('%s%d' % (REST, len(out)) if out else REST, gap))
            here += gap
        elif not out:                                   # right behind the unit: it has to be the long one itself
            body = body.replace('\n{\n', '\n{\n' + sleeps(POOL), 1)
            here += POOL
        tail = tail or (REST if gap > 8 else name)
        out.append(body)
        here += 4
    if not out:
        return None
    note = ('\n/* Not in this unit (+tail): empty stand-ins for functions of the same source file. The compiler calls a function of the same file\n'
            '   by bsr when it is close enough, and loads its address again at each call. */\n')
    return re.sub(r'\s*\*/\s*$', ' +tail=%s */' % tail, first) + '\n' + rest.rstrip('\n') + '\n' + note + MACROS + ''.join(out)


def better(new, old):
    return set(old) <= set(new) and all(new[f] == 0 for f in old if old[f] == 0) and sum(new[f] for f in old) < sum(old.values())


def queue(rows, kept=()):
    """Function names for the search. rows: {name: (kind, score)}. kept: in a linked unit the build has proved all others, whatever their score."""
    return sorted((f for f, (kind, score) in rows.items() if score and (not kept or f in kept)), key=lambda f: rows[f][1])


class Trial:
    """Scores whole files and counts the compiles."""
    def __init__(self, game, budget):
        self.game, self.left = game, budget
        self.src = os.path.join(REPO, game + '-us', 'src')
        self.at = stuck.addresses(game)
        self.starts = sorted(set(self.at.values()))

    def __call__(self, text):
        """{function: (kind, score)}, or None when it does not compile or the budget is gone. Locked functions are left out."""
        if self.left < 1:
            return None
        self.left -= 1
        handle, path = tempfile.mkstemp('.c', 'zz_sort_', self.src)
        os.close(handle)
        os.environ['CODEDIFF_DIR'] = 'build/' + os.path.basename(path)[:-2]
        try:
            with open(path, 'w', encoding='latin1', newline='\n') as f:
                f.write(text)
            rows = {}
            for fn, words in codediff.listing(self.game, path, []).items():
                try:
                    core.guard(fn, self.game)
                except core.Locked:
                    continue
                v = stuck.sort(words[0], stuck.trim(words[1], self.at[fn], self.starts)) if words else None
                rows[fn] = (v.kind, v.score) if v else ('exact', 0)
            return rows
        except SystemExit:
            return None
        finally:
            os.remove(path)
            subprocess.run(['rm', '-rf', os.path.join(os.path.dirname(self.src), os.environ['CODEDIFF_DIR'])])


def scores(rows):
    return {f: s for f, (_, s) in rows.items()}


def stretches(names, at, end):
    """A source file is one stretch of the game, so it can only grow outwards from the unit: (sets in front, sets behind), the nearest first."""
    front, behind = sorted((n for n in names if at[n] < end), key=lambda n: -at[n]), sorted((n for n in names if at[n] >= end), key=at.get)
    return [front[:i + 1] for i in range(len(front))], [behind[:i + 1] for i in range(len(behind))]


def file_setup(text, rows, trial, limit):
    """(file, rows) with the stand-ins that bring the file closest: first how far Sega's file goes on in front, then how far behind."""
    m = re.match(r'/\* (?:@unit|Partial[^:]*:) (\w+)-(\w+)', text)
    start, end = int(m[1], 16), int(m[2], 16)
    best, floor, kept = (text, rows), trial.left - limit, []
    for side in stretches(callees(text, trial.at, start, end), trial.at, end):
        chosen = kept
        for group in side:
            if trial.left <= floor or not any(scores(best[1]).values()):
                break
            candidate = setup(text, kept + group, trial.at, end)
            found = trial(candidate) if candidate else None
            if found and better(scores(found), scores(best[1])):
                best, chosen = (candidate, found), kept + group
        kept = chosen
    return best


def search(text, fn, game, compiles, seed, history):
    """reword.py on one function: the better file or None, and the actual number of tries."""
    with tempfile.TemporaryDirectory() as tmp:
        draft, best = os.path.join(tmp, 'draft.c'), os.path.join(tmp, 'best.c')
        with open(draft, 'w', encoding='latin1', newline='\n') as f:
            f.write(text)
        result = subprocess.run([sys.executable, '-W', 'ignore', os.path.join(REPO, 'tools', 'shcmatch', 'reword.py'), game, draft, fn, '-o', best, '-j', '1', '-s', '900',
                        '--seed', str(seed), '--max-compiles', str(compiles)] + (['--history', history] if history else []), capture_output=True, cwd=REPO)
        attempts = re.search(rb'^best \d+ after (\d+) tries,', result.stdout, re.M)
        if result.returncode or not attempts:
            sys.exit(result.stderr.decode(errors='replace')[-800:] or 'missing reword count')
        used = int(attempts[1])
        if os.path.exists(best):
            with open(best, encoding='latin1') as f:
                return f.read(), used
        return None, used


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('game', choices=('ct1', 'ct2')); p.add_argument('file'); p.add_argument('-o', required=True)
    p.add_argument('--budget', type=int, default=100); p.add_argument('--seed', type=int, default=1); p.add_argument('--history')
    p.add_argument('--only', help='search one claimed +asmfunc name')
    a = p.parse_args()
    with open(a.file, encoding='latin1') as f:
        text = f.read()
    if a.only and (a.only not in stuck.kept(text) or a.only not in defined(text)):
        p.error('expected a kept function with a C definition')
    trial = Trial(a.game, a.budget)
    rows = trial(text)
    if rows is None:
        sys.exit('[ERROR] the file does not compile')
    show = lambda what, rows: print('%-10s %s' % (what, ', '.join('%s %s %d' % (f, *rows[f]) for f in rows if rows[f][1]) or 'all agree'), flush=True)
    show('start', rows)
    before = scores(rows)
    if a.only and a.only not in rows:
        return 1
    if not a.only or before[a.only]:
        text, rows = file_setup(text, rows, trial, max(a.budget // 3, 3))
    show('file setup', rows)
    todo = queue(rows, [a.only] if a.only else stuck.kept(text))
    while todo and trial.left > 2:
        fn = todo.pop(0)
        share = trial.left // (len(todo) + 1) - 1           # one compile to look at the whole file again
        if share < 2:
            continue
        found, used = search(text, fn, a.game, share, a.seed, a.history)
        trial.left -= used
        new = trial(found) if found else None
        if new and better(scores(new), scores(rows)):
            text, rows = found, new
    show('end', rows)
    print('compiles %d of %d; solved: %s' % (a.budget - trial.left, a.budget, ' '.join(f for f in rows if before.get(f) and not rows[f][1]) or 'none'))
    if a.only and scores(rows).get(a.only) != 0:
        return 1
    if a.only or scores(rows) != before:
        with open(a.o, 'w', encoding='latin1', newline='\n') as f:
            f.write(text)
    return 0 if a.only else any(scores(rows).values())


if __name__ == '__main__':
    sys.exit(main())
