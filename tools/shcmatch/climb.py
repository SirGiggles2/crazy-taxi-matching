#!/usr/bin/env python3
"""Rewrite one function in small steps by itself and keep what scores better. No template needed, no AI tokens.

    python3 -W ignore tools/shcmatch/climb.py ct1|ct2 <file.c> <function> -o best.c [-s seconds] [-j jobs] [--strict] [--seed N]     (repo root, WSL)

It nests and joins conditions, swaps neighbour lines, turns compares, rewrites loops, adds temps, reorders declarations and makes globals volatile,
names repeated constants, moves float arguments in prototypes (climbmoves.py), and it also walks a little uphill. wordsearch.py tries wordings you wrote; this one makes them. Good from a score of about 60 down.
Score = instructions that differ (codediff.py). With --strict also halfwords with branches and pc loads left out, for wrong load order or registers.
The rewrites are mechanical and can change what the code does (an odd `volatile`, a swapped line): read the result against the listing and write it
again cleanly with only the steps that helped. A 0 is not a match: link it.
"""
import argparse, concurrent.futures, hashlib, os, random, re, shutil, signal, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools/shcmatch'))
import climbmoves, codediff, wordsearch


def strict_words(ours, sega):
    """Halfwords that differ at the same place, with branches, mova and pc loads left out: their distances move with the pool."""
    skip = lambda w: w >> 12 in (0x9, 0xA, 0xB, 0xD) or w >> 8 in (0x89, 0x8B, 0x8D, 0x8F, 0xC7)
    same = lambda x, y: x == y or skip(x) and skip(y) and (x >> 8 == y >> 8 if x >> 12 in (0x8, 0x9, 0xC, 0xD) else x >> 12 == y >> 12)
    return sum(not same(x, y) for x, y in zip(ours, sega)) + abs(len(ours) - len(sega))


def close(s, i, a='{', b='}'):
    d = 0
    for j in range(i, len(s)):
        d += (s[j] == a) - (s[j] == b)
        if d == 0: return j
    return -1


def span(s, FN):
    for m in re.finditer(r'^[A-Za-z][\w \*]*?\b%s\s*\([^;{]*\)\s*\{' % re.escape(FN), s, re.M):
        return m.start(), m.end() - 1, close(s, m.end() - 1) + 1
    sys.exit('no function')


def conds(b):
    for m in re.finditer(r'\bif \(', b):
        e = close(b, m.end() - 1, '(', ')')
        if e > 0: yield m.start(), m.end(), e


def top(c, op):
    d = 0
    for i in range(len(c) - 1):
        d += (c[i] == '(') - (c[i] == ')')
        if d == 0 and c[i:i + 2] == op: yield i


def moves(s, FN):
    """Every one-step rewrite of the function (and of the externs it uses)."""
    a, o, z = span(s, FN); b = s[o:z]; out = []
    def put(nb, why): out.append((s[:o] + nb + s[z:], why))
    def sub(i, j, new, why): put(b[:i] + new + b[j:], why)
    for i, cs, ce in conds(b):
        c = b[cs:ce]; r = ce + 1
        while r < len(b) and b[r] in ' \n\t': r += 1
        e = close(b, r) + 1 if b[r] == '{' else b.find(';', r) + 1
        if e <= 0: continue
        body = b[r:e]; rest = b[e:].lstrip(); has = rest.startswith('else')
        if not has:
            for k in top(c, '&&'): sub(i, e, 'if (%s) { if (%s) %s }' % (c[:k].strip(), c[k + 2:].strip(), body), 'nest &&')
            for k in top(c, '||'): sub(i, e, 'if (%s) %s else if (%s) %s' % (c[:k].strip(), body, c[k + 2:].strip(), body), 'split ||')
            m = re.fullmatch(r'\{\s*if \((.*)\) (\{.*\})\s*\}', body, re.S)
            if m and not list(top(c, '||')) and '||' not in m[1]: sub(i, e, 'if (%s && %s) %s' % (c, m[1], m[2]), 'join if')
            if body.startswith('{') and rest.startswith('}') and len(rest.strip()) == 1: sub(i, e, 'if (!(%s)) return;\n%s' % (c, body[1:-1]), 'early return')
            sub(i, e, 'if (%s) { } else %s' % ('!(%s)' % c, body), 'not else')
        else:
            q = b.index('else', e) + 4
            while b[q] in ' \n\t': q += 1
            if b[q] == '{': f = close(b, q) + 1
            elif b[q:q + 2] == 'if': f = 0
            else: f = b.find(';', q) + 1
            if f > 0:
                sub(i, f, 'if (!(%s)) %s else %s' % (c, b[q:f], body), 'swap else')
                if re.search(r'\breturn\b[^;]*;\s*\}?$', body): sub(e, f, '\n' + (b[q + 1:f - 1] if b[q] == '{' else b[q:f]), 'drop else')
        for m in re.finditer(r'(.+?) == 0$', c):
            if '&&' not in c and '||' not in c: sub(cs, ce, '!' + (m[1] if re.fullmatch(r'\w+', m[1]) else '(%s)' % m[1]), '== 0 to !')
        m = re.fullmatch(r'([^=<>!&|]+?) (==|!=|<|>|<=|>=) ([^=<>!&|]+)', c)
        if m: sub(cs, ce, '%s %s %s' % (m[3], {'<': '>', '>': '<', '<=': '>=', '>=': '<='}.get(m[2], m[2]), m[1]), 'flip compare')
    st = [(m.start(1), m.end(1)) for m in re.finditer(r'(?<=[;{}\n])\s*([^;{}\n]+;)', b) if not re.match(r'(for|if|else|while|return|break|case|default|goto|continue)\b', m[1])]
    decl = re.compile(r'(?:unsigned |volatile |register )*(?:int|char|short|long|float|u32|u16|u8|[A-Z][A-Z0-9_]+)\s+\**\w+(?:\[\w*\])?(?:, \**\w+(?:\[\w*\])?)*;$')
    for (i, j), (k, l) in zip(st, st[1:]):
        if b[j:k].strip() == '' and bool(decl.match(b[i:j])) == bool(decl.match(b[k:l])): sub(i, l, b[k:l] + b[j:k] + b[i:j], 'swap lines')
    for i, j in st:
        t = b[i:j]
        if decl.match(t):
            for x, y in (('int ', 'unsigned '), ('int ', 'long '), ('int ', 'short '), ('int ', 'register int '), ('unsigned ', 'int '), ('u32 ', 'int '), ('float ', 'register float ')):
                if t.startswith(x): sub(i, j, y + t[len(x):], x + 'to ' + y)
            v = re.match(r'(.*?)(\**\w+), (.*;)$', t)
            if v and '[' not in t: sub(i, j, '%s%s %s%s' % (v[1], v[3], v[1], v[2] + ';'), 'rotate decl')
        else:
            m = re.fullmatch(r'(.+?)(\+\+|--);', t)
            if m: sub(i, j, '%s %s 1;' % (m[1], '+=' if m[2] == '++' else '-='), '++ to +='); sub(i, j, '%s = %s %s 1;' % (m[1], m[1], m[2][0]), '++ to = +')
            m = re.fullmatch(r'([^=]+?) ([-+*|&])= (.+);', t)
            if m: sub(i, j, '%s = %s %s %s;' % (m[1], m[1], m[2], m[3] if re.fullmatch(r'[\w.\->\[\]]+', m[3]) else '(%s)' % m[3]), 'expand op='); m[2] in '+*|&' and sub(i, j, '%s = %s %s %s;' % (m[1], '(%s)' % m[3], m[2], m[1]), 'op= swapped')
            m = re.fullmatch(r'([^=]+?) = ([^=].*);', t)
            if m and not re.match(r'[\w.\-+]+f?$', m[2]):
                for ty in ('int', 'float'): sub(i, j, '{ %s zz; zz = %s; %s = zz; }' % (ty, m[2], m[1]), 'temp ' + ty)
            m = re.fullmatch(r'(\w+)\((.*)\);', t)
            if m: sub(i, j, '{ void (*zf)(); zf = (void (*)())%s; zf(%s); }' % (m[1], m[2]), 'call through pointer')
    for m in re.finditer(r'([\w.\->\[\]]+) ([+*]) ([\w.\->\[\]]+)', b): sub(m.start(), m.end(), '%s %s %s' % (m[3], m[2], m[1]), 'commute')
    for m in re.finditer(r'for \(([^;()]*); ([^;]*); ([^;()]*)\) \{', b):
        e = close(b, m.end() - 1)
        if 'continue' not in b[m.end():e]: sub(m.start(), e + 1, '%s;\nwhile (%s) {%s%s;\n}' % (m[1], m[2], b[m.end():e], m[3]), 'for to while'); sub(m.start(), e + 1, '%s;\ndo {%s%s;\n} while (%s);' % (m[1], b[m.end():e], m[3], m[2]), 'for to do')
    for g in sorted(set(re.findall(r'\bD_0c\w{6}\b', b))):
        m = re.search(r'^extern (?!volatile)([^;\n]*\b%s\b[^;\n]*);' % g, s[:a], re.M)
        if m: out.append((s[:m.start()] + 'extern volatile ' + m[1] + ';' + s[m.end():], 'volatile ' + g))
    out += climbmoves.more(s, a, o, z)
    return out


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('game', choices=('ct1', 'ct2')); p.add_argument('file'); p.add_argument('function'); p.add_argument('-o', required=True)
    p.add_argument('-s', type=float, default=120); p.add_argument('-j', type=int, default=3); p.add_argument('--strict', action='store_true')
    p.add_argument('--seed', type=int, default=1)
    a = p.parse_args(); fn = a.function
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(1))           # `timeout` sends this: still remove the copies
    tree = os.path.join(ROOT, a.game + '-us'); seen = {}; rnd = random.Random(a.seed); BAD = 99999

    def score(s):
        k = hashlib.md5(s.encode('latin1')).hexdigest()[:12]
        if k in seen: return seen[k]
        tag = 'climb_%d_%s' % (os.getpid(), k); path = os.path.join(tree, 'src', tag + '.c'); n = BAD
        try:
            open(path, 'w', encoding='latin1', newline='\n').write(codediff.with_options(s) or s)      # fcmp.py reads options from a @unit line only
            out = wordsearch.run([sys.executable, '-W', 'ignore', 'tools/shcmatch/codediff.py', a.game, path, fn, '-q'], cwd=ROOT,
                                 env=dict(os.environ, CODEDIFF_DIR='build/' + tag))
            m = re.search(r'^CODE \S+ (\d+)', out[0] if out else '', re.M)
            if m: n = int(m[1])
            if m and a.strict:
                out = wordsearch.run([sys.executable, 'tools/fcmp.py', os.path.relpath(path, tree), fn, '--score', '-v'], cwd=tree,
                                     env=dict(os.environ, FCMP_DIR='build/%s_w' % tag))
                w = out and wordsearch.halfwords(out[0])
                n = n * 10 + strict_words(*w) if w else BAD
        finally:
            if os.path.exists(path): os.remove(path)
            for x in ('', '_w'): shutil.rmtree('%s/build/%s%s' % (tree, tag, x), ignore_errors=True)
        seen[k] = n
        return n

    s = open(a.file, encoding='latin1').read()
    span(s, fn)
    best = score(s); end = time.time() + a.s; hist = []
    if best == BAD: sys.exit('[ERROR] the file does not compile or %s does not score' % fn)
    print('start', best, flush=True)
    keep, cur, curn = s, s, best
    with concurrent.futures.ThreadPoolExecutor(a.j) as ex:
        while time.time() < end and best > 0:
            ms = list({m[0]: m for m in moves(cur, fn)}.values()); rnd.shuffle(ms); res = []
            for i in range(0, len(ms), 4 * a.j):
                part = ms[i:i + 4 * a.j]
                res += list(zip(ex.map(score, [m[0] for m in part]), part))
                if time.time() > end or min(r[0] for r in res) < (1 if cur == s else curn): break      # the start: try every single step, a 0 may be one away
            if not res: break
            n = min(r[0] for r in res)
            ok = [r for r in res if r[0] == n] if n < curn else [r for r in res if r[0] <= curn + 2]      # better, or sideways and a small step up
            if n >= curn and (not ok or len(hist) > 6):             # lost: back to the best text, one random step from it
                start = rnd.choice(moves(keep, fn)); v = score(start[0])
                cur, curn, hist = (start[0], v, [start[1]]) if v < BAD else (keep, best, [])
                continue
            pick = rnd.choice(ok)
            cur, curn = pick[1][0], pick[0]; hist.append(pick[1][1])
            if curn < best:
                best, keep = curn, cur
                open(a.o, 'w', encoding='latin1', newline='\n').write(keep)
                print('%d: %s (%d tries)' % (best, ' > '.join(hist), len(seen)), flush=True); hist = []
    print('best %d after %d tries%s' % (best, len(seen), '' if keep != s else ', nothing better found'))


if __name__ == '__main__':
    main()
