"""More C rewrites for climb.py, each one a lesson from Crazy Taxi 1 round 11 (dk-idioms [ct1-round11]).
more(s, a, o, z): s = file text, s[a:o] = head of the function, s[o:z] = its body with braces. Yields (new text, name)."""
import re
LIT = re.compile(r'(?<![\w.])(-?\d+\.\d+f(?: / \d+\.\d+f)?|0x[0-9A-Fa-f]+|\d+)(?![\w.])')
def args(t):
    d = 0; r = ['']
    for c in t:
        d += c in '([{'; d -= c in ')]}'
        if c == ',' and d == 0: r.append('')
        else: r[-1] += c
    return [x.strip() for x in r]
def close(s, i, a='(', b=')'):
    d = 0
    for j in range(i, len(s)):
        d += (s[j] == a) - (s[j] == b)
        if d == 0: return j
    return -1
def head(b):
    """offset just after the declarations at the top of the body"""
    p = b.index('\n') + 1
    while True:
        e = b.find('\n', p); l = b[p:e]
        if e > 0 and re.match(r'\s*(?:register |volatile |unsigned |struct )*(?:int|char|short|long|float|double|u32|u16|u8|[A-Z][A-Z0-9_]+)\s+\**\w+[^()]*;\s*$', l) and '(' not in l: p = e + 1
        else: return p
def spots(b, at):
    """line starts where a new statement may go before offset `at`: top, before the outer loop, before the line"""
    h = head(b); r = {h}; ls = b.rfind('\n', 0, at) + 1
    if re.match(r'\s*(?!else|\}|case|default)\S', b[ls:]) and ls >= h and re.search(r'[;{}]\s*$', b[:ls]): r.add(ls)
    for m in re.finditer(r'^[ \t]*(for|while|do)\b', b, re.M):
        if h <= m.start() <= at and re.search(r'[;{}]\s*$', b[:m.start()]):
            e = b.find('{', m.end()); e = close(b, e, '{', '}') if e > 0 else -1
            if e > at: r.add(m.start())
    return r
def more(s, a, o, z):
    b = s[o:z]; h = head(b); n = len(re.findall(r'\bk\d\b', b))
    put = lambda nb: s[:o] + nb + s[z:]
    if n < 4:
        k = 'k%d' % n
        seen = {}
        for m in LIT.finditer(b, h):
            if b[m.start() - 1] == '[' or b[:m.start()].rstrip().endswith('case'): continue
            seen.setdefault(m[1], []).append(m)
        for lit, ms in seen.items():
            if lit in '01' or (len(ms) == 1 and '.' not in lit and len(lit) < 3): continue
            ty = 'float' if '.' in lit else 'int'
            for p in spots(b, ms[0].start()):
                t = b[p:]
                for m in reversed(ms): t = t[:m.start() - p] + k + t[m.end() - p:]
                yield put(b[:h] + '%s %s;\n' % (ty, k) + b[h:p] + '%s = %s;\n' % (k, lit) + t), 'name ' + lit
        # a global used as a whole array or by address, held in a pointer
        for g in sorted(set(re.findall(r'(&?\bD_0c\w{6}\b)(?=\s*[,);])', b))):
            m = re.search(r'^extern (?:volatile )?(\w+) ([^;\n]*);', '\n'.join(l for l in s[:a].split('\n') if g.strip('&') in l), re.M)
            if not m or b.count(g) < 2: continue
            for p in spots(b, b.index(g)):
                if g[0] == '&': ty = '%s *%s' % (m[1], k)
                else:
                    if not re.search(re.escape(g) + r'\[\w*\](?!\[)', m[2]): continue
                    ty = '%s *%s' % (m[1], k)
                yield put(b[:h] + ty + ';\n' + b[h:p] + '%s = %s;\n' % (k, g) + re.sub(re.escape(g) + r'(?=\s*[,);])', k, b[p:])), 'name ' + g
    # x = e; if (x op y)  <->  if ((x = e) op y)
    for m in re.finditer(r'([\w.\->\[\]&()+* ]+?) = ([^=;{}\n][^;{}\n]*);\s*\n\s*if \(\1 (==|!=|<|>|<=|>=) ', b):
        yield put(b[:m.start()] + '\nif ((%s = %s) %s ' % (m[1].strip(), m[2], m[3]) + b[m.end():]), 'assign in if'
    for m in re.finditer(r'if \(\(([^()=]+) = ', b):
        e = close(b, b.index('((', m.start()) + 1)
        yield put(b[:m.start()] + '%s = %s;\nif (%s' % (m[1], b[m.end():e], m[1]) + b[e + 1:]), 'assign before if'
    # x = x op y  ->  x op= y
    for m in re.finditer(r'([\w.\->\[\]]+) = \1 ([-+*/&|^]|<<|>>) ([^;]+);', b): yield put(b[:m.start()] + '%s %s= %s;' % (m[1], m[2], m[3]) + b[m.end():]), 'contract op='
    # move one statement over the next two or three
    st = [(m.start(1), m.end(1)) for m in re.finditer(r'^[ \t]*([^\n;{}]+;)[ \t]*$', b, re.M) if m.start() >= h and not re.match(r'(for|if|else|while|return|break|case|default|goto|continue|do)\b', m[1])]
    for i in range(len(st)):
        for d in (2, 3):
            if i + d < len(st) and not b[st[i][1]:st[i + d][0]].count('{') and not b[st[i][1]:st[i + d][0]].count('}'):
                x, y = st[i], st[i + d]
                yield put(b[:x[0]] + b[x[1]:y[1]] + '\n' + b[x[0]:x[1]] + b[y[1]:]), 'move down'
                yield put(b[:x[0]] + b[y[0]:y[1]] + '\n' + b[x[0]:y[0]] + b[y[1]:]), 'move up'
    # put a local back into the one place that uses it
    for m in re.finditer(r'^[ \t]*(\w+) = ([^=;\n]+);\n', b, re.M):
        v = m[1]
        if m.start() < h or not re.match(r'[a-z]\w*$', v): continue
        rest = [x for x in re.finditer(r'\b%s\b' % v, b[h:]) if not m.start() <= x.start() + h < m.end()]
        if len(rest) == 1:
            q = rest[0].start() + h
            if q > m.end(): yield put(b[:m.start()] + b[m.end():q] + '(%s)' % m[2] + b[q + len(v):]), 'inline ' + v
    # which place a float argument has in the prototype changes the load order of the others, not the call itself
    for f in sorted(set(re.findall(r'\b([A-Za-z_]\w+)\(', b))):
        m = re.search(r'^[\w \*]+?\b%s\(([^;{}\n]*)\);' % f, s[:a], re.M)
        if not m or 'float' not in m[1]: continue
        ps = args(m[1])
        if len(ps) < 2 or not any('float' not in p for p in ps) or re.search(r'^[\w \*]+\b%s\([^;\n]*\)\s*\{' % f, s, re.M): continue
        kind = ['float' in p and '*' not in p for p in ps]
        for i in range(len(ps) - 1):
            if kind[i] == kind[i + 1]: continue
            r = list(range(len(ps))); r[i], r[i + 1] = r[i + 1], r[i]; t = s; p = 0
            while True:
                q = re.compile(r'\b%s\(' % f).search(t, p)
                if not q: break
                e = close(t, q.end() - 1); w = args(t[q.end():e])
                if len(w) != len(ps): p = q.end(); continue
                nw = ', '.join(w[x] for x in r); t = t[:q.end()] + nw + t[e:]; p = q.end()
            yield t, 'swap args of ' + f
    # a parameter whose signedness differs from the argument's makes SHC keep the argument in a register of its own
    for m in re.finditer(r'^[\w \*]+?\b(\w+)\(([^;{}\n]*)\);', s[:a], re.M):
        if m[1] not in b: continue
        for q in re.finditer(r'(?:(?<=[(, ])|^)(unsigned int|unsigned|int)(?= \w+\s*(?:,|$))', m[2]):
            i = m.start(2) + q.start(); new = 'unsigned int' if q[1] == 'int' else 'int'
            yield s[:i] + new + s[i + len(q[1]):], 'param of %s to %s' % (m[1], new)
    # a lone global that is really element 0 of an array: SHC then treats its address as an address constant, not as a number, and
    # hands out other registers. Works for counters (D[0]++) and for structs (car[0].pos)
    for m in re.finditer(r'^(extern (?:volatile |const |unsigned )*\w+ )([^;\n()]*);', s[:a], re.M):
        names = [x.strip() for x in m[2].split(',')]
        for g in names:
            if not re.fullmatch(r'[A-Za-z_]\w*', g) or not re.search(r'\b%s\b' % g, b): continue
            rest = [x for x in names if x != g]
            t = (m[1] + ', '.join(rest) + ';\n' if rest else '') + m[1] + g + '[];'
            tail = re.sub(r'(?<!\w)&%s\b(?!\s*[.\[]|->)' % g, g + '@', s[m.end():])
            yield s[:m.start()] + t + re.sub(r'\b%s\b(?!@)' % g, g + '[0]', tail).replace(g + '@', g), 'array ' + g
