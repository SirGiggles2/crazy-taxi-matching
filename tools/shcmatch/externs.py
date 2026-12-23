#!/usr/bin/env python3
"""Try other declarations of the externs a function uses. No AI tokens. For when only r0-r3 or the place of an address load differ.

    python3 -W ignore tools/shcmatch/externs.py ct1|ct2 <file.c> <function> [-s seconds] [-j jobs] [-o best.c]     (repo root, WSL)

SHC picks other scratch registers for `extern int x;`, `extern int x[];` with x[0], and a struct member, although the instructions are the same.
Each run of neighbouring externs, in the order the function uses them, is tried in each form, because several often have to change together.
They get another name for the test, so the rest of the file stays as it is. (0, 0) is best: then change the real declaration, check the
file's other functions, and link. When it finds nothing, change the wording of the tests as well (`&&` chain, early returns) and run it again.
"""
import argparse, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
TYPE = r'(?:unsigned |signed )?(?:int|short|char|long|float)|unsigned'


def template(text, function):
    plain = re.sub(r'/\*.*?\*/|"(?:\\.|[^"\\\n])*"', lambda m: re.sub(r'[^\n]', ' ', m[0]), text, flags=re.S)
    m = re.search(r'(?m)^[A-Za-z_][\w \t*]*?\b%s\s*\([^;{}]*\)\s*\{' % re.escape(function), plain)
    if not m:
        sys.exit('[ERROR] no function %s in the file' % function)
    at, depth = m.end(), 1
    while depth:
        depth += {'{': 1, '}': -1}.get(plain[at], 0); at += 1
    body, declared, used = text[m.end():at], [], []
    for d in re.finditer(r'(?m)^extern\s+((?:volatile |const )*(?:%s))\s+(\w+)\s*(\[\d*\])?\s*;' % TYPE, plain):
        kind, name, array = d[1], d[2], d[3]
        uses = len(re.findall(r'\b%s\b' % name, body))
        read = r'(?:\*\s*%s\b(?!\s*[\[+-])|\b%s\s*\[\s*0\s*\])' % (name, name) if array else r'(?<!(?<!&)&)(?<!(?<!&)& )\b%s\b' % name      # &x, but not the end of &&
        if uses and len(re.findall(read, body)) == uses:            # else its address is taken, or it is really an array
            used.append((re.search(r'\b%s\b' % name, body).start(), name, read, array))
            declared.append('extern {0} {1}__v; extern {0} {1}__a[]; extern struct {{ {0} m; }} {1}__s;\n'.format(kind, name))
    if not used:
        sys.exit('[ERROR] %s uses no plain extern scalar' % function)
    used = [u[1:] for u in sorted(used)]                            # in the order the function first uses them

    def filled(change):                                             # {place in used: form}
        out = body
        for k, form in change.items():
            out = re.sub(used[k][1], lambda _: used[k][0] + form, out)
        return out
    n, bodies = len(used), [body]
    for form in ('__a[0]', '__s.m', '__v'):
        for size in range(1, n + 1):                                # every run of neighbours: one alone, two together, ... all
            for first in range(n - size + 1):
                bodies.append(filled({k: form for k in range(first, first + size) if (form == '__v') == bool(used[k][2])}))
    bodies = list(dict.fromkeys(b for b in bodies))
    return text[:m.start()] + ''.join(declared) + text[m.start():m.end()] + '\n{{' + '|||'.join(bodies) + '}}' + text[at:], [u[0] for u in used], len(bodies)


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('game', choices=('ct1', 'ct2')); a.add_argument('file'); a.add_argument('function')
    a.add_argument('-s', default='45'); a.add_argument('-j', default='3'); a.add_argument('-o', default='build/externs.c')
    a = a.parse_args()
    text, used, count = template(open(a.file, encoding='latin1').read(), a.function)
    os.makedirs(os.path.dirname(os.path.abspath(a.o)), exist_ok=True)
    t = re.sub(r'\.c$', '', a.o) + '.t.c'
    open(t, 'w', encoding='latin1', newline='\n').write(text)
    print('externs:', ' '.join(used), '|', count, 'versions', flush=True)
    return subprocess.run([sys.executable, '-W', 'ignore', HERE + '/wordsearch.py', a.game, t, a.function, '-s', a.s, '-j', a.j, '-o', a.o]).returncode


if __name__ == '__main__':
    sys.exit(main())
