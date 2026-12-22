#!/usr/bin/env python3
"""The pilot's rules. A rule looks at one open function (its C, our instructions, Sega's) and yields rewrites to try.

Each rule names its source (dk-idioms), when it applies, when it must not, and learned_from: functions that shaped it.
Those functions never count as proof that the rule generalizes. A rewrite is only a guess: the compiler decides.
"""
import re

# Read by eye on 2026-12-22 while choosing the pilot's rules: no credit for any rule.
VIEWED = {'FUN_0c05a338', 'FUN_0c02f698', 'FUN_0c07dbe0', 'FUN_0c01af9e', 'FUN_0c160598', 'FUN_0c018c2a', 'FUN_0c048fd6', 'FUN_0c07a2c0',
          'FUN_0c0281a4', 'FUN_0c0584ea', 'FUN_0c018cd6', 'FUN_0c0339c0', 'FUN_0c05b586', 'FUN_0c1605fc',    # step 2 sample, no-rule group
          'FUN_0c070330', 'FUN_0c06ead0', 'FUN_0c14f85c', 'FUN_0c05abf8', 'FUN_0c071db0', 'FUN_0c03e700', 'mwlSbFreeWork',
          'FUN_0c03155a', 'FUN_0c018b00', 'FUN_0c07d904', 'FUN_0c14fbe8', 'GetRotVec4Ang', 'nlCreateVertexBuffer'}


class Ctx:
    """One function under test. text: the whole file; body: the function; calls: names Sega reaches by bsr or an outside bra."""

    def __init__(self, text, fn, near_calls=(), orig=()):
        self.text, self.fn, self.near_calls, self.orig = text, fn, list(near_calls), orig
        self.span = body_span(text, fn)
        self.body = text[self.span[0]:self.span[1]] if self.span else None

    def with_body(self, body, tail=''):
        return self.text[:self.span[0]] + body + self.text[self.span[1]:] + tail


def body_span(text, fn):
    m = re.search(r'^[^\n;#]*\b%s\([^;{]*\)\s*\{.*?^\}' % re.escape(fn), text, re.M | re.S)
    return m.span() if m else None


def near_calls(orig, addr, size, by_addr):
    """Functions Sega calls with bsr, or leaves to with a bra out of the function: they sit in the same source file."""
    out = []
    for j, w in enumerate(orig):
        if w >> 12 in (0xA, 0xB):
            d = w & 0xFFF
            t = addr + 2 * j + 4 + 2 * (d - 0x1000 if d & 0x800 else d)
            if (w >> 12 == 0xB or not addr <= t < addr + size) and t in by_addr and by_addr[t] not in out:
                out.append(by_addr[t])
    return out


def sets_result(orig):
    """Sega's ending puts a value in r0 on purpose (mov Rn,r0 or mov #n,r0 in or right before the register restores)."""
    is_set = lambda w: w & 0xFF0F == 0x6003 or w >> 8 == 0xE0
    restore = lambda w: w & 0xF0FF == 0x60F6 or w == 0x4F26 or w >> 8 == 0x7F or w & 0xF0FF == 0xF0F9 or w == 0x0009
    for j, w in enumerate(orig):
        if w == 0x000B:                                               # rts
            if j + 1 < len(orig) and is_set(orig[j + 1]):
                return True
            k = j - 1
            while k >= 0 and restore(orig[k]):
                k -= 1
            if k >= 0 and is_set(orig[k]):
                return True
    return False


def _uses(body, name):
    return len(re.findall(r'\b%s\b' % re.escape(name), body))


def _drop_decl(body, name):
    """Remove the declaration of a local that nothing uses any more."""
    if _uses(body, name) == 1:
        return re.sub(r'\n[ \t]*register [\w \*]*?\b%s;' % re.escape(name), '', body)
    return body


def _call_statement(body, t):
    """`t = f(x);` as `f(x);`; a value that is not a call becomes nothing."""
    def one(m):
        e = m.group(2).strip()
        while e.startswith('(') and e.endswith(')') and _balanced(e[1:-1]):
            e = e[1:-1].strip()
        return m.group(1) + e + ';' if _calls(e) else m.group(1) + ';'          # an indirect call is a call too
    return re.sub(r'(\n[ \t]*)%s = ([^;]*);' % re.escape(t), one, body)


def _balanced(s):
    d = 0
    for c in s:
        d += (c == '(') - (c == ')')
        if d < 0:
            return False
    return d == 0


def returned_temp(c):
    m = re.search(r'\n[ \t]*return (t\d+);(\s*\})$', c.body)
    if not m or not re.search(r'\bregister [\w \*]*\b%s;' % m.group(1), c.body):
        return
    t = m.group(1)
    noret = c.body[:m.start()] + m.group(2)
    reads = _uses(noret, t) - len(re.findall(r'\n[ \t]*%s = [^;]*;' % t, noret)) - 1      # 1: the declaration
    if sets_result(c.orig):
        pass                                                          # dropping the return would lose a value Sega returns
    elif reads == 0:
        yield 'no-temp-no-return', c.with_body(_drop_decl(_call_statement(noret, t), t))
    else:
        yield 'no-return', c.with_body(noret)
    direct = re.sub(r'(\n[ \t]*)%s = ([^;]*);(?=\s*\}(?:\s*\})*(?:\s*else\b|\s*$))' % t, r'\1return \2;', noret)
    if direct != noret:
        yield 'return-the-call', c.with_body(_drop_decl(direct, t))


def _stub(text, name):
    """An empty definition with the file's own prototype, so the compiler sees the callee in this file."""
    m = re.search(r'^(?:extern )?([\w \*]*?)\b%s\(([^;{}]*)\);' % re.escape(name), text, re.M)
    if not m or re.search(r'^[^\n;#]*\b%s\([^;{]*\)\s*\{' % re.escape(name), text, re.M):
        return None
    typ, args = m.group(1).strip(), m.group(2).strip()
    if '...' in args:
        return None
    if args not in ('', 'void'):
        args = ', '.join('%s a%d' % (re.sub(r'\b[a-zA-Z_]\w*$', '', p.strip()).strip() if len(p.split()) > 1 and p.split()[-1] not in
                                     ('int', 'char', 'short', 'long', 'float') and not p.strip().endswith('*') else p.strip(), i)
                         for i, p in enumerate(args.split(',')))
    return '\n%s %s(%s)\n{\n%s}\n' % (typ or 'int', name, args, '' if typ == 'void' else '    return 0;\n')


def same_file_callee(c):
    stubs = [s for s in (_stub(c.text, n) for n in c.near_calls if n != c.fn and re.search(r'\b%s\(' % re.escape(n), c.body)) if s]
    if stubs:
        yield 'stub-after', c.with_body(c.body, ''.join(stubs))


def assign_in_test(c):
    for m in re.finditer(r'(\n[ \t]*)(t\d+) = ([^;]*\([^;]*\));\s*(if|while) \(([^{}]*)\) \{', c.body):
        t, call, cond = m.group(2), m.group(3), m.group(5)
        if not re.search(r'\b%s\b' % t, cond):
            continue
        inside = re.sub(r'\b%s\b' % t, lambda _: '(%s = %s)' % (t, call), cond, count=1)
        yield 'assign', c.with_body(c.body[:m.start()] + '%s%s (%s) {' % (m.group(1), m.group(4), inside) + c.body[m.end():])
        rest = c.body[:m.start()] + c.body[m.end():]
        if _uses(cond, t) == 1 and _uses(rest, t) == 1:
            direct = re.sub(r'\b%s\b' % t, lambda _: '(%s)' % call, cond, count=1)
            yield 'call', c.with_body(_drop_decl(c.body[:m.start()] + '%s%s (%s) {' % (m.group(1), m.group(4), direct) + c.body[m.end():], t))


def load_in_test(c):
    """The same as assign_in_test for a value read from memory. The temp must be read once, in the test, or 'assign' keeps it."""
    for m in re.finditer(r'(\n[ \t]*)(t\d+) = ([^;]*);(?:\s*;)*\s*(if|while) \(([^{}]*)\) \{', c.body):
        t, val, cond = m.group(2), m.group(3), m.group(5)
        if re.search(r'\w+\(', re.sub(r'\bstruct\b', '', val)) or not re.search(r'\*|->', val) or not re.search(r'\b%s\b' % t, cond):
            continue
        head, tail = c.body[:m.start()] + '%s%s (' % (m.group(1), m.group(4)), ') {' + c.body[m.end():]
        if _uses(cond, t) == 1 and _uses(c.body[:m.start()] + c.body[m.end():], t) == 1:
            yield 'value', c.with_body(_drop_decl(head + re.sub(r'\b%s\b' % t, lambda _: '(%s)' % val, cond, count=1) + tail, t))
        else:
            yield 'assign', c.with_body(head + re.sub(r'\b%s\b' % t, lambda _: '(%s = %s)' % (t, val), cond, count=1) + tail)


# ---- step 2 (2026-12-22): habits of the generated C, found in the functions no pilot rule touched ------------------------
_TEMP = r'[tu]\d+'
_ASSIGN = re.compile(r'(\n[ \t]*)(%s) = ([^;]*);' % _TEMP)


def _decl_type(body, t):
    m = re.search(r'\n[ \t]*(?:register )?([\w \*]*?)\b%s;' % t, body)
    return m.group(1).strip() if m else None


def _calls(s):
    """How many calls a piece of C makes, casts and keywords left out."""
    s = re.sub(r'\(\*\)\s*\([^()]*\)', '', s)
    s = re.sub(r'\(\s*(?:(?:unsigned|signed|struct \w+|int|char|short|long|float|void)\b[\s\*]*)+\)', '', s)
    s = re.sub(r'\b(?:if|while|for|switch|return|sizeof)\s*\(', '(', s)
    return len(re.findall(r'\b[A-Za-z_]\w*\(|\)\(', s))


def _as(typ, val):
    """val with the type it had while it sat in the temp."""
    if typ == 'int' and re.match(r'\(*\*\(unsigned int \*\)|\(*unsigned int\)', val.replace('((unsigned', '(unsigned')):
        return '((int)(%s))' % val
    return '(%s)' % val


def _inline_one(body, t):
    """Every value put in t is read once, by the very next statement: write it there and drop t. None when that is not so."""
    typ = _decl_type(body, t)
    if typ is None:
        return None
    sets = [m for m in _ASSIGN.finditer(body) if m.group(2) == t]
    if not sets or _uses(body, t) != 1 + 2 * len(sets):
        return None
    for m in reversed(sets):
        val, rest = m.group(3), body[m.end():]
        n = re.match(r'(?:\s*;)*(\s*)([^;{}]*)([;{])', rest)
        if not n or _uses(n.group(2), t) != 1 or re.match(r'(while|for|do|case|default|else)\b', n.group(2)):
            return None
        st = n.group(2)
        if '&&' in st or '||' in st or '?' in st or (typ == 'float') != ('float' in val or bool(re.match(r'u\d+$', val.strip()))):
            return None
        reads = '*' in val or '->' in val or _calls(val)
        if reads and _calls(re.sub(r'\b%s\b' % t, 't', st)) > 1:
            return None                                               # another call could now run first
        body = body[:m.start()] + n.group(1) + re.sub(r'\b%s\b' % t, lambda _: _as(typ, val), st) + n.group(3) + rest[n.end():]
    return _drop_decl(body, t)


def inline_temp(c):
    names = sorted(set(re.findall(r'\n[ \t]*(?:register )?[\w \*]*?\b(%s);' % _TEMP, c.body)), key=lambda x: (x[0], int(x[1:])))
    one = {t: b for t in names for b in [_inline_one(c.body, t)] if b}
    body = c.body
    for t in names:
        body = _inline_one(body, t) or body
    if body != c.body:
        yield 'all', c.with_body(body)
    if len(one) > 1:
        for t in list(one)[:6]:
            yield 'one ' + t, c.with_body(one[t])


def merge_assign(c):
    """`x = a; x = x op b;` as `x = a op b;`."""
    body, at = c.body, 0
    while True:
        m = _ASSIGN.search(body, at)
        if not m:
            break
        at = m.start() + 1
        t, val = m.group(2), m.group(3)
        n = re.match(r'(\s*)%s = ([^;]*);' % t, body[m.end():])
        if n and _uses(n.group(2), t) == 1 and not (_calls(val) or _calls(n.group(2))) and (_decl_type(body, t) != 'int' or 'float' not in val):
            body = body[:m.start()] + '%s%s = %s;' % (m.group(1), t, re.sub(r'\b%s\b' % t, lambda _: '(%s)' % val, n.group(2))) + body[m.end() + n.end():]
            at = m.start()
    if body != c.body:
        yield 'all', c.with_body(body)


def tail_void(c):
    m = re.search(r'(\n[ \t]*)return ([^;]*);(\s*\})$', c.body)
    if not m or sets_result(c.orig):
        return
    e = m.group(2).strip()
    d = 0
    for i, ch in enumerate(e):                                        # the whole expression must be one call
        d += (ch == '(') - (ch == ')')
        if d == 0 and ch == ')' and i < len(e) - 1 and e[i + 1] != '(':
            return
    if e.endswith(')') and _calls(e) and (re.match(r'[A-Za-z_]\w*\(', e) or re.match(r'\(\([\w ]+\(\*\)', e)):
        yield 'drop', c.with_body(c.body[:m.start()] + m.group(1) + e + ';' + m.group(3))


_G = r'\*\((unsigned |)(int|short|char) \*\)(0x[0-9A-Fa-f]+)'


def rmw_global(c):
    """Read, change and store of one fixed address in three steps, as one compound assignment."""
    for m in re.finditer(r'(\n[ \t]*)(t\d+) = (%s);\s*(%s) = \(?\2 ([-+|&^]) (\w+)\)?;' % (_G, _G), c.body):
        ind, t, lhs, op, k = m.group(1), m.group(2), m.group(7), m.group(11), m.group(12)
        if m.group(6) != m.group(10) or m.group(5) != m.group(9):
            continue
        rest, val = c.body[m.end():], r'\(?%s %s %s\)?' % (t, re.escape(op), k)
        head = c.body[:m.start()]
        if _uses(head, t) != 1:
            continue
        if _uses(rest, t) == 0:
            yield 'compound', c.with_body(_drop_decl(head + '%s%s %s= %s;' % (ind, lhs, op, k) + rest, t))
            continue
        r = re.match(r'\s*return %s;' % val, rest)
        if r and _uses(rest[r.end():], t) == 0:
            yield 'compound', c.with_body(_drop_decl(head + '%sreturn %s %s= %s;' % (ind, lhs, op, k) + rest[r.end():], t))
            continue
        q = re.match(r'(\s*)\*\((unsigned |)(char|short|int) \*\)\(+%s \+ %s\) - %s\) \+ 0x0\)+ = ([^;]*);' % (t, k, k), rest)
        if q and op == '+' and int(k, 0) == {'char': 1, 'short': 2, 'int': 4}[q.group(3)] and _uses(rest[q.end():], t) == 0 and _uses(q.group(4), t) == 0:
            yield 'postinc', c.with_body(_drop_decl(head + '%s*(*(%s%s **)%s)++ = %s;' % (ind, q.group(2), q.group(3), m.group(6), q.group(4)) + rest[q.end():], t))


_FIELD = r'\(?\(\(struct o([0-9A-Fa-f]+)_(uint|int|float|short|ushort|char|uchar) \*\)(0x[0-9A-Fa-f]{7,8})\)->v\)?'
_PLAIN = r'\*\(((?:unsigned )?(?:int|short|char)|float) \*\)(0x[0-9A-Fa-f]{7,8})\b'
_LONG = {'uint': 'unsigned int', 'ushort': 'unsigned short', 'uchar': 'unsigned char'}


def _globals(body):
    """Every read or write of a fixed address: (start, end, base, offset, type)."""
    out = []
    for m in re.finditer(_FIELD, body):
        a, b = m.span()
        if body[a:b].startswith('(((') != body[a:b].endswith('v)'):   # an outer bracket that belongs to something else
            a, b = (a + 1, b) if body[a:b].startswith('(((') else (a, b - 1)
        out.append((a, b, int(m.group(3), 16), int(m.group(1), 16), _LONG.get(m.group(2), m.group(2))))
    for m in re.finditer(_PLAIN, body):
        out.append((m.start(), m.end(), int(m.group(2), 16), 0, m.group(1)))
    return sorted(out)


def _rewrite(body, spots, how):
    for a, b, base, off, typ in sorted(spots, reverse=True):
        body = body[:a] + how(base, off, typ) + body[b:]
    return body


def split_globals(c):
    """Each fixed address as its own extern: SHC folds nearby numbers into one register plus an offset, never two symbols."""
    g = _globals(c.body)
    if not g:
        return
    typ = {}
    for _, _, base, off, t in g:
        typ.setdefault(base + off, t)
    name = lambda x: 'X_%08x' % x
    how = lambda base, off, t: name(base + off) if typ[base + off] == t else '*(%s *)&%s' % (t, name(base + off))
    decl = ''.join('extern %s %s;\n' % (t, name(x)) for x, t in sorted(typ.items()) if not re.search(r'\b%s\b' % name(x), c.text))
    yield 'extern', c.with_body(decl + _rewrite(c.body, g, how))


def base_shift(c):
    """A lone global is often a member far inside a bigger struct. Sega's own displacement says how far."""
    disp = set()
    for j, w in enumerate(c.orig):
        if w >> 12 in (1, 5):
            disp.add((w & 15) * 4)
        elif w >> 8 in (0xE0,) and w & 0xFF < 0x80:
            disp.add(w & 0xFF)
        elif w >> 8 in (0x80, 0x84):
            disp.add(w & 15)
        elif w >> 8 in (0x81, 0x85):
            disp.add((w & 15) * 2)
    g = _globals(c.body)
    for base in sorted({x[2] for x in g})[:3]:
        mine = [x for x in g if x[2] == base]
        offs = {x[3] for x in mine}
        fits = [k for k in sorted({d - min(offs) for d in disp}) if k > 0 and k % 4 == 0 and all(o + k in disp for o in offs)]
        for k in fits[:3]:
            how = lambda b, off, t: '((struct { char p[%d]; %s v; } *)0x%x)->v' % (off + k, t, b - k)
            yield str(k) if len({x[2] for x in g}) == 1 else '%x+%d' % (base, k), c.with_body(_rewrite(c.body, mine, how))


def drop_register(c):
    b = re.sub(r'(\n[ \t]*)register ', r'\1', c.body)
    if b != c.body:
        yield 'all', c.with_body(b)


def macsave(c):
    """Sega saves MACL here: the file was built with -macsave=1. It is a setting of the whole file, so every neighbour has to agree."""
    if 0x4F12 not in c.orig or '-macsave=1' in c.text[:200]:
        return
    m = re.match(r'\s*/\*\s*@unit\s+\S+', c.text)
    if m:
        yield 'file', c.text[:m.end()] + ' -macsave=1' + c.text[m.end():]
    else:
        yield 'file', '/* @unit 00000000-00000000 -macsave=1 */\n' + c.text


def _close(s, i):
    """Index of the bracket that closes the one at s[i], or -1."""
    a, b, d = s[i], {'(': ')', '{': '}'}[s[i]], 0
    for k in range(i, len(s)):
        d += (s[k] == a) - (s[k] == b)
        if d == 0:
            return k
    return -1


def _ifs(body):
    """Every `if (cond) { block }`: (start, indent, cond, block, end)."""
    for m in re.finditer(r'\n([ \t]*)if \(', body):
        k = _close(body, m.end() - 1)
        n = re.match(r'\s*\{', body[k + 1:]) if k > 0 else None
        e = _close(body, k + n.end()) if n else -1
        if e > 0:
            yield m.start(), m.group(1), body[m.end():k], body[k + 1 + n.end():e], e + 1


def _leaves(block):
    """The block's last statement leaves the function on every path that reaches it."""
    return bool(re.search(r'(?:^|[;{}])\s*return\b[^;{}]*;\s*$', block))


def _split_top(cond, op):
    out, d, a = [], 0, 0
    for i, ch in enumerate(cond):
        d += (ch == '(') - (ch == ')')
        if d == 0 and cond.startswith(op, i):
            out.append(cond[a:i].strip())
            a = i + len(op)
    return out + [cond[a:].strip()]


def _each(c, edits):
    """edits: [(start, end, new text)], none overlapping. All of them at once, and each alone when there are several."""
    def put(es):
        b = c.body
        for a, z, new in sorted(es, reverse=True):
            b = b[:a] + new + b[z:]
        return c.with_body(b)
    kept, end = [], -1
    for e in sorted(edits):
        if e[0] >= end:
            kept.append(e)
            end = e[1]
    if kept:
        yield 'all', put(kept)
    if len(kept) > 1:
        for i, e in enumerate(kept[:6]):
            yield 'one %d' % i, put([e])


def split_or(c):
    """`if (a || b) { return K; }` as two ifs. A separate return restarts SHC's r3/r2 choice, || goes on with it."""
    out = []
    for a, ind, cond, block, z in _ifs(c.body):
        parts = _split_top(cond, '||')
        if len(parts) > 1 and re.fullmatch(r'\s*return\b[^;{}]*;\s*', block) \
                and not re.match(r'\s*else\b', c.body[z:]) and len(_split_top(cond, '&&')) == 1:
            out.append((a, z, ''.join('\n%sif (%s) {%s}' % (ind, x, block) for x in parts)))
    yield from _each(c, out)


def else_return(c):
    """`if (c) { return A; } else { B }` with and without the else: the same program, another r3/r2 choice."""
    drop, add = [], []
    for a, ind, cond, block, z in _ifs(c.body):
        if not _leaves(block):
            continue
        m = re.match(r'\s*else\s*\{', c.body[z:])
        if m:
            e = _close(c.body, z + m.end() - 1)
            inner = c.body[z + m.end():e]
            if e > 0 and not re.search(r'\bregister\b', inner):
                drop.append((z, e + 1, inner.rstrip()))
        elif not re.match(r'\s*else\b', c.body[z:]):
            r = re.match(r'(\s*return\b[^;{}]*;)(?=\s*\})', c.body[z:])
            if r:
                add.append((z, z + r.end(), ' else {%s\n%s}' % (r.group(1), ind)))
    for v, t in _each(c, drop):
        yield 'drop ' + v, t
    for v, t in _each(c, add):
        yield 'add ' + v, t


def swap_returns(c):
    """`if (c) { return A; } return B;` as `if (!(c)) { return B; } return A;`; also with a longer block before its return."""
    out = []
    for a, ind, cond, block, z in _ifs(c.body):
        r = re.match(r'(\s*return\b[^;{}]*;)(?=\s*\})', c.body[z:])
        if r and _leaves(block):
            out.append((a, z + r.end(), '\n%sif (!(%s)) {%s\n%s}%s' % (ind, cond, r.group(1), ind, block.rstrip())))
    yield from _each(c, out)


def split_sum(c):
    """`x = x - a + b;` as `x = x - a; x = x + b;`: gives Sega's fmac order."""
    out = []
    for m in re.finditer(r'(\n[ \t]*)(\w+) = \(\(?\2 ([-+]) ([^;]*)\);', c.body):
        t, op, rest, d = m.group(2), m.group(3), m.group(4), 0
        if c.body[m.end(2) + 3:].startswith('(('):                    # ((x op a) op2 b)
            for i, ch in enumerate(rest):
                d += (ch == '(') - (ch == ')')
                if d < 0:
                    q = re.match(r'\) ([-+]) (.*)$', rest[i:], re.S)
                    a, b = rest[:i], q and q.group(2)
                    if q and _balanced(b) and not (_uses(a, t) or _uses(b, t) or _calls(a) or _calls(b)):
                        out.append((m.start(), m.end(), '%s%s = (%s %s %s);%s%s = (%s %s %s);' % (m.group(1), t, t, op, a, m.group(1), t, t, q.group(1), b)))
                    break
    yield from _each(c, out)


RULES = {
    'returned-temp': dict(
        fn=returned_temp, source='dk-idioms: Return value and temps',
        when='the C ends in `return tN;` and tN is a register temp',
        never="dropping the return when Sega's ending sets r0 (sets_result): the score drops but the meaning is lost",
        learned_from={'pedStand', 'FUN_0c061f54', 'FUN_0c068be8', 'FUN_0c05f834', 'FUN_0c058e82'}),
    'same-file-callee': dict(
        fn=same_file_callee, source='dk-idioms: Calls and tail calls; docs/findings/matching-decomp-plan.md (unit grouping)',
        when='Sega reaches a callee by bsr, or by a bra out of the function, and our file does not define it',
        never='a callee whose prototype takes ...; the stub is a stand-in, the real callee must join the unit before bytes count',
        learned_from=set()),
    'assign-in-test': dict(
        fn=assign_in_test, source='dk-idioms: Conditions; Return value and temps',
        when='`tN = call;` stands right before an if or while that tests tN', never='-',
        learned_from={'FUN_0c061f54', 'FUN_0c068be8'}),
    'load-in-test': dict(
        fn=load_in_test, source='learned 2026-12-22 from the match of FUN_0c020b54 (pilot1 leftover, solved by hand)',
        when='`tN = <memory read>;` stands right before an if or while that tests tN', never='-',
        learned_from={'FUN_0c020b54', 'FUN_0c0228cc', 'FUN_0c065fe6', 'Pause_ExecRenderTexture2nd', 'mwRnaFlush', 'FUN_0c0611e0',
                      'FUN_0c066052'}),                     # all shown on the page the rule was written from
    'inline-temp': dict(
        fn=inline_temp, source='step 2 sample of 14 functions no pilot rule touched, 2026-12-22',
        when='every value of a temp is read once, by the next statement',
        never='loop tests, && || ?:, or when a second call in that statement could run first', learned_from=set()),
    'merge-assign': dict(
        fn=merge_assign, source='step 2 sample of 14 functions no pilot rule touched, 2026-12-22',
        when='`x = a; x = x op b;`',
        never='calls in either half', learned_from=set()),
    'tail-void': dict(
        fn=tail_void, source='dk-idioms: Calls and tail calls (call without return)',
        when='the C ends in `return f(...);`',
        never="Sega's ending sets r0 (sets_result)", learned_from=set()),
    'rmw-global': dict(
        fn=rmw_global, source='step 2 sample of 14 functions no pilot rule touched, 2026-12-22',
        when='one fixed address is read, changed and stored in three steps',
        never='the old value is needed later', learned_from=set()),
    'split-globals': dict(
        fn=split_globals, source='dk-idioms: Separate extern globals vs numeric addresses',
        when='the C reaches fixed addresses by number',
        never='-', learned_from=set()),
    'base-shift': dict(
        fn=base_shift, source='step 2 sample of 14 functions no pilot rule touched, 2026-12-22',
        when="Sega's displacements fit the C's offsets plus one constant",
        never='-', learned_from=set()),
    'drop-register': dict(
        fn=drop_register, source='permute.py m_register, applied to all locals at once',
        when='locals carry `register`',
        never='-', learned_from=set()),
    'macsave': dict(
        fn=macsave, source='AGENTS.md: Tricks that finished 0C066234',
        when='Sega pushes MACL',
        never='a file where any neighbour gets worse', learned_from=set()),
    'split-or': dict(
        fn=split_or, source='round 2 worker w7, nl math library, 2026-12-22',
        when='`if (a || b) { return K; }`',
        never='an else, or a condition that also has &&', learned_from={'FUN_0c070780', 'nlLog'}),
    'else-return': dict(
        fn=else_return, source='round 2 worker w7, nl math library, 2026-12-22',
        when='an if block that ends in return, with or without an else after it',
        never='-', learned_from={'nlRoundUp', 'FUN_0c070810'}),
    'swap-returns': dict(
        fn=swap_returns, source='round 2 worker w7, nl math library, 2026-12-22',
        when='`if (c) { ... return A; } return B;`',
        never='-', learned_from={'nlSin', 'nlFloor', 'nlRoundOff'}),
    'split-sum': dict(
        fn=split_sum, source='round 2 worker w7, nl math library, 2026-12-22',
        when='`x = ((x - a) + b);`',
        never='a or b reads x, or holds a call', learned_from={'nlSinfReduce'}),
}


def credit(rule, fn):
    return fn not in VIEWED and fn not in RULES[rule]['learned_from']
