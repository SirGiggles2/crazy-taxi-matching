#!/usr/bin/env python3
"""Try combinations of wordings of one function and keep the best. No AI tokens, about 15 tries a second.

    python3 -W ignore tools/shcmatch/wordsearch.py ct1|ct2 <template.c> <function> [-s seconds] [-j jobs] [-o best.c] [--seed N]     (repo root, WSL)

The template is a normal C file with alternatives marked in it; the first one is where the search starts:

    {{i++||i = i + 1}}                 one place
    {{loc:float a, b;||float b, a;}}   a named place: every place with the same name takes the same number of alternative
    {{if (a || b)|||if (b || a)}}      with ||| between them, an alternative may hold C's ||

Line 1 gives the compiler options: `/* @unit <start>-<end> <options> */`, or `/* Partial, not a build unit yet: <start>-<end>, options <options>`.

Score = (instructions that differ without literal pools, as codediff.py; then halfwords that differ with branches left out), (0, 0) is best.
(0, 0) is not a match: link it. (0, n) means right instructions with pool words in another order or at another distance. Swapped registers: ask tools/shcdbg/webs.py first. Stop when two one-minute runs bring nothing.
"""
import argparse, concurrent.futures, itertools, os, random, re, shutil, signal, subprocess, sys, tempfile, threading, time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path[:0] = [os.path.join(ROOT, 'tools/shcmatch'), os.path.join(ROOT, 'tools/shcmatch/learn')]
import codediff, core


def parse(text):
    """The text around the places, the name of each place, and the alternatives by name."""
    parts, names, alts = [], [], {}
    pos = 0
    for n, m in enumerate(re.finditer(r'\{\{(.*?)\}\}(?!\})', text, re.S)):
        name = re.match(r'(\w+):(?!:)', m[1])
        body = m[1][name.end():] if name else m[1]
        if '||||' in body:
            sys.exit('[ERROR] "||||" in {{%s}}: write ; or /**/ for an empty alternative' % m[1][:60])
        opts = body.split('|||' if '|||' in body else '||')
        key = name[1] if name else '#%d' % n
        if len(opts) != len(alts.get(key, [opts])[0]):
            sys.exit('[ERROR] place %s has %d alternatives here and %d earlier' % (key, len(opts), len(alts[key][0])))
        parts.append(text[pos:m.start()])
        names.append((key, len(alts.setdefault(key, []))))
        alts[key].append(opts)
        pos = m.end()
    return parts + [text[pos:]], names, alts


def fill(parts, names, alts, choice):
    out = [parts[0]]
    for (key, i), rest in zip(names, parts[1:]):
        out += [alts[key][i][choice[key]], rest]
    return ''.join(out)


def halfwords(listing):
    """Ours and Sega's halfwords from fcmp.py -v, or None when it did not score."""
    if not re.search(r'^SCORE', listing, re.M):
        return None
    ours, sega = [], []
    for line in listing.splitlines():
        m = re.match(r'  [> ]\s*\d+  ([0-9a-f]{4}|    ) .{26}\s*\| ?([0-9a-f]{4})?', line)
        if m:
            if m[1].strip(): ours.append(int(m[1], 16))
            if m[2]: sega.append(int(m[2], 16))
    return ours, sega


def run(command, seconds=30, **where):
    """The output of a command, or None when it takes too long. Then its children stop too: SHC can hang, and wibo outlives a killed parent."""
    p = subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, errors='replace', start_new_session=True, **where)
    try:
        return p.communicate(timeout=seconds)
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL); p.communicate()
        return None
    except BaseException:                                          # stopped by `timeout` or Ctrl-C: the child is in its own session
        try: os.killpg(p.pid, signal.SIGKILL)
        except ProcessLookupError: pass
        p.communicate()
        raise


def main():
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(1))           # `timeout` sends this: still remove the work folders
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('game', choices=('ct1', 'ct2')); a.add_argument('template'); a.add_argument('function')
    a.add_argument('-s', type=float, default=60); a.add_argument('-j', type=int, default=3); a.add_argument('-o'); a.add_argument('--seed', type=int, default=1)
    a = a.parse_args()
    random.seed(a.seed)
    text = open(a.template, encoding='latin1').read()
    if codediff.with_options(text) is None: print('[WARN] no @unit or Partial line: compiled with the default options')
    first = text.split('\n', 1)[0]                     # -o keeps the file's own line 1: an @unit line there would register a draft
    text = codediff.with_options(text) or text
    parts, names, alts = parse(text)
    size = {k: len(v[0]) for k, v in alts.items()}
    for k in alts:
        if k[0] != '#' and sum(n[0] == k for n in names) == 1: print('[NOTE] place name "%s" is used once. If it is a C label, write a space before it: {{ %s: ...}}' % (k, k))
    if not size: sys.exit('[ERROR] no {{...||...}} in ' + a.template)
    tree = os.path.join(ROOT, a.game + '-us')
    work = tempfile.mkdtemp(prefix='ws_', dir=tree + '/src')       # fcmp.py takes only paths below the game folder
    seen, failed, lock, local, number = {}, [], threading.Lock(), threading.local(), itertools.count()

    def score(choice):
        text = fill(parts, names, alts, choice)
        with lock:
            if text in seen: return seen[text]
        if not hasattr(local, 'n'): local.n = next(number)
        path = '%s/%d.c' % (work, local.n)
        open(path, 'w', encoding='latin1', newline='\n').write(text)
        env = dict(os.environ, FCMP_DIR='build/%s_%d' % (os.path.basename(work), local.n))
        out = run([sys.executable, 'tools/fcmp.py', os.path.relpath(path, tree), a.function, '--score', '-v'], cwd=tree, env=env)
        words = out and halfwords(out[0])
        if words is None: failed[:] = ''.join(out).strip().splitlines()[-3:] if out else ['the compiler hangs on this wording']
        if words is None: s = (9999, 0)
        elif not words[0]: s = (0, 0)
        else:
            s = (codediff.compare(*words)[0], 0)
            x, y = core.flow(words[0]), core.flow(words[1])
            if x and y: s = (s[0], sum(p != q and p >> 12 != 0xB for p, q in zip(x, y)))
        with lock: seen[text] = s
        return s

    def mutate(choice, n):
        return dict(choice, **{k: random.randrange(size[k]) for k in random.sample(sorted(size), min(n, len(size)))})

    total = 1
    for n in size.values(): total *= n
    start = {k: 0 for k in size}
    began = time.time()
    try:
        best = (score(start), start)
        print('start', best[0], 'combinations', total, flush=True)
        if best[0][0] == 9999: sys.exit('[ERROR] the first wording does not compile or %s is not in it\n%s' % (a.function, '\n'.join(failed)))
        pool, small = [best], total <= a.s * 10
        todo = [dict(zip(size, c)) for c in itertools.product(*map(range, size.values()))] if small else \
               [dict(start, **{k: i}) for k, n in size.items() for i in range(1, n)]
        with concurrent.futures.ThreadPoolExecutor(a.j) as ex:
            while todo and best[0] != (0, 0) and time.time() - began < a.s:
                batch, todo = todo[:a.j * 4], todo[a.j * 4:]
                for c, s in zip(batch, ex.map(score, batch)):
                    pool.append((s, c))
                    if s < best[0]:
                        best = (s, c); print('%5.0fs %6d tries %s' % (time.time() - began, len(seen), s), flush=True)
                if not todo and not small:
                    pool = sorted(pool, key=lambda p: p[0])
                    pool = [p for i, p in enumerate(pool) if p[1] not in [q[1] for q in pool[max(0, i - 40):i]]][:40]
                    todo = [mutate(random.choice(pool[:12])[1], random.choice((1, 1, 2, 2, 3, 4))) for _ in range(a.j * 4)] + [mutate(start, 5) for _ in range(a.j)]
    finally:
        shutil.rmtree(work)
        for n in range(a.j + 1): shutil.rmtree('%s/build/%s_%d' % (tree, os.path.basename(work), n), ignore_errors=True)
    print('best %s after %d tries, %.0fs%s' % (best[0], len(seen), time.time() - began, ', every combination tried' if small and not todo else ''))
    bad = sum(s[0] == 9999 for s in seen.values())
    if bad: print('[WARN] %d of them did not compile: %s' % (bad, ' / '.join(failed)[:200]))
    for (key, i) in names:
        if best[1][key]: print('  %s: %s' % (key, alts[key][i][best[1][key]]))
    if a.o: open(a.o, 'w', encoding='latin1', newline='\n').write(first + '\n' + fill(parts, names, alts, best[1]).split('\n', 1)[1])


if __name__ == '__main__':
    main()
