#!/usr/bin/env python3
"""Right instructions, wrong registers? Write a wordsearch.py template that gives values second names. No AI tokens.

    python3 -W ignore tools/shcmatch/nudge.py <file.c> <function> -o <template.c> [--only a,b]     (repo root)
    python3 -W ignore tools/shcmatch/wordsearch.py ct1|ct2 <template.c> <function> -s 60 -o best.c

SHC ranks every value by its uses, so copies of a local (`v_1 = v; v_2 = v;` right after `v` is set), each read by one group of
neighbouring uses, change who gets which register, while the instructions stay the same. The template offers, for each local and parameter:
every way to split its reads into up to four groups (60 at most), `register` on any group of locals,
`i = i + 1` for `i++`, and `x = x + y` for `x += y`.
It works on plain code: one declaration per line, no initialised declaration, no local whose address is taken.
"""
import argparse, itertools, os, re, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'learn'))
if not os.path.isdir(sys.path[0]): sys.path.insert(0, os.path.join(os.getcwd(), 'tools/shcmatch/learn'))
import rules


def blank(text):
    """The same text with strings and comments replaced by spaces."""
    return re.sub(r'/\*.*?\*/|"(?:\\.|[^"\\])*"', lambda m: ' ' * len(m[0]), text, flags=re.S)


def groups(n, most=60):
    """Ways to share n reads among names: 0 is the value itself, 1.. are copies. Neighbouring reads stay together."""
    ways = [(0,) * n]
    for cuts in range(0, min(n, 4)):
        for at in itertools.combinations(range(1, n), cuts):
            label = [sum(i >= c for c in at) for i in range(n)]
            for first in (1, 0):                                  # every group a copy, or the first group the value itself
                w = tuple(x + first for x in label)
                if max(w) and w not in ways: ways.append(w)
    return ways[:most]


def template(source, function, only=(), register=False):
    a, b = rules.body_span(source, function)
    text = source[a:b]; code = blank(text)
    brace = code.index('{')
    names = {}                                                    # name -> (type with stars, where its copy can be made)
    for part in code[code.index('(') + 1:code.rindex(')', 0, brace)].split(','):
        m = re.fullmatch(r'\s*((?:\w+\s+)*\w+[\s\*]+)(\w+)\s*', part)
        if m and m[2] != 'void': names[m[2]] = (m[1].strip(), None)
    last = brace + 1; edits = []
    for m in re.finditer(r'\n    ((?:unsigned |signed )?\w+) (?!=|[-+*/|&^%]=)([\w*][^;(]*);', code):
        if m[1] in ('return', 'goto', 'else') or code[last:m.start()].strip(): break
        last = m.end()
        for item in m[2].split(','):
            n = re.fullmatch(r'\s*(\**)\s*(\w+)\s*', item)
            if n: names[n[2]] = (m[1] + ' ' + n[1], 'set')
        items = [x.strip() for x in m[2].split(',')]
        if all(re.fullmatch(r'\**\s*\w+', x) for x in items):    # one declaration each, so `register` can be tried on any group
            edits.append((m.start(), m.end(), ''.join('\n    {{|||register }}%s %s;' % (m[1], x) for x in items)))
    declare = ''
    if register: names = {}
    for name, (kind, where) in names.items():
        if only and name not in only: continue
        if re.search(r'(?<!&)&\s*%s\b(?!\s*(?:->|\[))' % name, code[last:]): continue
        uses = [m for m in re.finditer(r'(?<![\w.])(?<!->)%s\b' % name, code) if m.start() >= last]
        sets, reads = [], []
        for u in uses:
            after = code[u.end():u.end() + 4]; before = code[max(0, u.start() - 3):u.start()].rstrip()
            if re.match(r'\s*(=(?!=)|[-+*/|&^%]=|<<=|>>=|\+\+|--)', after) or before.endswith(('++', '--')): sets.append(u)
            else: reads.append(u)
        if len(reads) < 2: continue
        plain = [s for s in sets if re.match(r'\s*=(?!=)', code[s.end():s.end() + 3]) and code[:s.start()].rstrip().endswith((';', '{', '}'))]
        if len(plain) != len(sets) or (where is None and sets) or (where and len(sets) != 1): continue
        spot = last if where is None else code.index(';', sets[0].start()) + 1
        reads = [r for r in reads if r.start() >= spot]
        if len(reads) < 2: continue
        ways = groups(len(reads))
        most = max(max(w) for w in ways)
        declare += ''.join('\n    %s %s_%d;' % (kind.strip(), name, k) for k in range(1, most + 1))
        sets_ = [''.join('\n    %s_%d = %s;' % (name, k, name) for k in range(1, max(w) + 1)) for w in ways]
        edits.append((spot, spot, '{{%s:%s}}' % (name, '|||'.join(sets_))))
        for i, u in enumerate(reads):
            edits.append((u.start(), u.end(), '{{%s:%s}}' % (name, '|||'.join(name if w[i] == 0 else '%s_%d' % (name, w[i]) for w in ways))))
    taken = [(x, y) for x, y, _ in edits if y > last]
    for m in () if register else re.finditer(r'(?<![\w.>\]])(\w+)(\+\+|--)(?=\s*[;)])', code[last:]):
        x, y = m.start() + last, m.end() + last
        if not any(p < y and x < q for p, q in taken): edits.append((x, y, '{{%s|||%s = %s %s 1}}' % (m[0], m[1], m[1], m[2][0])))
    for m in () if register else re.finditer(r'(?<=[;{}\n])(\s*)(\w+) ([-+*])= ([^;{}]+);', code[last:]):
        x, y = m.start(2) + last, m.end() + last
        if not any(p < y and x < q for p, q in taken):
            edits.append((x, y, '{{%s|||%s = %s %s (%s);}}' % (text[x:y], m[2], m[2], m[3], m[4])))
    edits.append((last, last, declare))
    for x, y, new in sorted(edits, key=lambda e: (e[0], e[1], e[2] != declare), reverse=True):
        text = text[:x] + new + text[y:]
    return source[:a] + text + source[b:], text.count('{{')


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('file'); p.add_argument('function'); p.add_argument('-o', required=True); p.add_argument('--only', default='')
    p.add_argument('--register', action='store_true', help='only `register`: with up to 9 locals, wordsearch.py -s 60 tries every combination')
    p = p.parse_args()
    out, n = template(open(p.file, encoding='latin1').read(), p.function, set(filter(None, p.only.split(','))), p.register)
    if not n: sys.exit('[ERROR] nothing to change in ' + p.function)
    open(p.o, 'w', encoding='latin1', newline='\n').write(out)
    print('%d places in %s' % (n, p.o))


if __name__ == '__main__':
    main()
