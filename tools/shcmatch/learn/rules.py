#!/usr/bin/env python3
"""The pilot's rules. A rule looks at one open function (its C, our instructions, Sega's) and yields rewrites to try.

Each rule names its source (dk-idioms), when it applies, when it must not, and learned_from: functions that shaped it.
Those functions never count as proof that the rule generalizes. A rewrite is only a guess: the compiler decides.
"""
import re

# Read by eye on 2026-12-22 while choosing the pilot's rules: no credit for any rule.
VIEWED = {'FUN_0c070330', 'FUN_0c06ead0', 'FUN_0c14f85c', 'FUN_0c05abf8', 'FUN_0c071db0', 'FUN_0c03e700', 'mwlSbFreeWork',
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
        return m.group(1) + e + ';' if re.match(r'\w+\(', e) else m.group(1) + ';'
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
}


def credit(rule, fn):
    return fn not in VIEWED and fn not in RULES[rule]['learned_from']
