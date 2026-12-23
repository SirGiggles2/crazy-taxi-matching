#!/usr/bin/env python3
"""Try every way to split `if (a && b && c)` into nested ifs, in one function, two places at a time.

SHC keeps values in registers across `&&` in one test but starts fresh at a nested `if`, so the two
spellings give different registers far away from the test. One split alone often scores worse, so
this tries pairs too.

usage: nestsweep.py FILE.c FUNCTION SCORE_CMD [--jobs N] [--pairs]
SCORE_CMD gets a file name as its last argument and must print a line `CODE FUNCTION <number>`
("python3 tools/shcmatch/codediff.py ct1" does, from the top folder). The best text is written to build/FILE.nest.c, or
to the --out file. It never goes next to the source: two files with one @unit line break the build.
Left alone: an if whose body is a bare do or switch, tests with ?: at the top level, and ifs in comments.
"""
import argparse, concurrent.futures as cf, glob, itertools, os, re, shlex, shutil, subprocess, sys


def close(s, i, o='(', c=')'):
    """Index after the bracket that closes s[i]."""
    d = 0
    for j in range(i, len(s)):
        d += (s[j] == o) - (s[j] == c)
        if d == 0:
            return j + 1
    raise ValueError('unbalanced')


def blank(s):
    """s with comments and string contents replaced by spaces, same length."""
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',
                  lambda m: re.sub(r'[^\n]', ' ', m[0]), s, flags=re.S)


def skip(s, i):
    while i < len(s) and s[i].isspace():
        i += 1
    return i


def stmt(s, i):
    """Index after the statement that starts at s[i]."""
    i = skip(s, i)
    if s[i] == '{':
        return close(s, i, '{', '}')
    if re.match(r'(do|switch)\b', s[i:]):
        raise ValueError('bare do or switch')
    m = re.match(r'(if|for|while)\b\s*', s[i:])
    if m:
        j = stmt(s, close(s, i + m.end()))
        if m[1] == 'if':
            k = skip(s, j)
            if re.match(r'else\b', s[k:]):
                j = stmt(s, k + 4)
        return j
    return s.index(';', i) + 1


def terms(c):
    """Split a condition at top-level &&; None when it has a top-level || or ?:."""
    out, d, last = [], 0, 0
    for i, ch in enumerate(c):
        d += (ch == '(') - (ch == ')')
        if d == 0 and (c.startswith('||', i) or ch == '?'):
            return None
        if d == 0 and c.startswith('&&', i):
            out.append(c[last:i].strip())
            last = i + 2
    return out + [c[last:].strip()]


def places(f):
    """All (start, end, terms, body, else body) of ifs with && in f."""
    out, g = [], blank(f)
    for m in re.finditer(r'\bif\s*\(', g):
        e = close(g, m.end() - 1)
        t = terms(f[m.end():e - 1]) if g[m.end():e - 1] == f[m.end():e - 1] else None
        if not t or len(t) < 2:
            continue
        try:
            b = stmt(g, e)
            k, els, end = skip(g, b), '', b
            if re.match(r'else\b', g[k:]):
                end = stmt(g, k + 4)
                els = f[k + 4:end].strip()
        except ValueError:
            continue
        out.append((m.start(), end, t, f[e:b].strip(), els))
    return out


def split(t, body, els, cuts):
    """Nested text of one if; cuts is the set of && positions that become a new if."""
    groups, cur = [], [t[0]]
    for i, x in enumerate(t[1:]):
        if i in cuts:
            groups.append(cur)
            cur = []
        cur.append(x)
    groups.append(cur)
    s = body
    for g in reversed(groups):
        s = '{ if (%s) %s%s }' % (' && '.join(g), s, ' else ' + els if els else '')
    return s


def moves(f):
    for a, b, t, body, els in places(f):
        for n in range(1, len(t)):
            for cuts in itertools.combinations(range(len(t) - 1), n):
                yield (a, b), split(t, body, els, set(cuts)), '%s | %s' % (' && '.join(t)[:60], cuts)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('file'); p.add_argument('func'); p.add_argument('cmd')
    p.add_argument('--jobs', type=int, default=os.cpu_count()); p.add_argument('--pairs', action='store_true')
    p.add_argument('--out')
    a = p.parse_args()
    s = open(a.file).read()
    m = re.search(r'^[^\n;]*\b%s\([^;{]*\)\s*\{' % re.escape(a.func), s, re.M)
    if not m:
        sys.exit('no function ' + a.func)
    end = close(s, m.end() - 1, '{', '}')
    head, f, tail = s[:m.start()], s[m.start():end], s[end:]

    def score(job):
        n, text = job
        name = 'build/%s.n%d_%d.c' % (os.path.basename(a.file)[:-2], os.getpid(), n)
        os.makedirs('build', exist_ok=True)
        with open(name, 'w') as h:
            h.write(head + text + tail)
        env = dict(os.environ, CODEDIFF_DIR='build/nest%d_%d' % (os.getpid(), n))
        try:
            r = subprocess.run(shlex.split(a.cmd) + [name], capture_output=True, text=True, env=env).stdout
        finally:
            for d in glob.glob(env['CODEDIFF_DIR']) + glob.glob('ct?-us/' + env['CODEDIFF_DIR']):
                shutil.rmtree(d, ignore_errors=True)
            os.remove(name)
        g = re.search(r'^CODE %s (\d+)' % re.escape(a.func), r, re.M)
        return int(g[1]) if g else 10 ** 6

    ms = list(moves(f))
    jobs, notes = [f], ['as it is']
    for r, x, n in ms:
        jobs.append(f[:r[0]] + x + f[r[1]:]); notes.append(n)
    if a.pairs:
        for (r1, x1, n1), (r2, x2, n2) in itertools.combinations(ms, 2):
            if r1[1] <= r2[0]:
                jobs.append(f[:r1[0]] + x1 + f[r1[1]:r2[0]] + x2 + f[r2[1]:]); notes.append(n1 + '  +  ' + n2)
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = sorted(zip(ex.map(score, enumerate(jobs)), range(len(jobs))))
    was = dict((i, x) for x, i in res)[0]
    if was == 10 ** 6:
        sys.exit('no score for the file as it is: check SCORE_CMD (it must print "CODE %s <number>")' % a.func)
    print('%s: %d spellings, was %d' % (a.func, len(jobs), was))
    for x, i in res[:5]:
        print('  %d  %s' % (x, notes[i]))
    out = a.out or 'build/' + os.path.basename(a.file)[:-2] + '.nest.c'
    os.makedirs(os.path.dirname(out) or '.', exist_ok=True)
    with open(out, 'w') as h:
        h.write(head + jobs[res[0][1]] + tail)
    print('best text:', out)


if __name__ == '__main__':
    main()
