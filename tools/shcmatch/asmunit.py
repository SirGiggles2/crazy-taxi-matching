#!/usr/bin/env python3
"""Write one range of a game as labelled SH-4 assembly, for parts that were assembly in the original.

usage: python3 tools/shcmatch/asmunit.py ct1-us 0C089460 0C089560 --why "TEXT" [--entry NAME=ADDR ...] > ct1-us/src/ct1_0c089460.src

The text comes from our own listing: mnemonics, labels, names from functions.txt and symbols.txt. Pool words that hold an address
become that name. FSRRA and FSCA are .DATA.W, because Sega's assembler does not know them. The tool stops when a word that runs
is not an instruction it knows; it never hides one as data. Only the full build decides if the file is right.
"""
import argparse, os, re, struct, sys, textwrap

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('root'); ap.add_argument('start'); ap.add_argument('end')
ap.add_argument('--why', required=True, help='why this was assembly, and where that was seen')
ap.add_argument('--entry', action='append', default=[], help='name for an address inside the range')
ap.add_argument('--align', type=int, default=4)
ap.add_argument('--data', action='append', default=[], help='START-END of a small constant table (longs; add :b for bytes)')
a = ap.parse_args()
sys.path.insert(0, os.path.join(a.root, 'tools'))
import shdis  # noqa: E402

exe = open(os.path.join(a.root, '1ST_READ.BIN'), 'rb').read()
base = int(open(os.path.join(a.root, 'BASE')).read().strip(), 16)
S, E = int(a.start, 16), int(a.end, 16)
names, funcs = {}, set()
for f, i, j in (('functions.txt', 1, 3), ('symbols.txt', 0, 1)):
    for l in open(os.path.join(a.root, f), errors='replace'):
        p = l.split()
        if l.startswith('#') or len(p) <= j or (f == 'functions.txt' and p[0] != 'F'):
            continue
        v = int(p[i], 16)
        if f == 'functions.txt':
            names[v] = p[j]; funcs.add(v)          # what the build exports wins over symbols.txt
        else:
            names.setdefault(v, p[j])
for e in a.entry:
    n, v = e.split('='); names[int(v, 16)] = n; funcs.add(int(v, 16))
half = lambda p: struct.unpack_from('<H', exe, p - base)[0]
word = lambda p: struct.unpack_from('<I', exe, p - base)[0]
DELAY = {'bra', 'bsr', 'bt/s', 'bf/s', 'jsr', 'jmp', 'rts', 'rte', 'braf', 'bsrf'}
STOP = {'bra', 'jmp', 'rts', 'rte', 'braf'}
code, pool, target, ran = {}, {}, set(), set()
table = {}                                         # address -> 4 or 1: constant tables named with --data
for d in a.data:
    r, _, b = d.partition(':'); x, y = (int(v, 16) for v in r.split('-'))
    table.update((p, 1 if b else 4) for p in range(x, y, 1 if b else 4))


FILL = 0xEE if len(exe) == 1468208 else 0    # CT1's linker filled gaps with EE, CT2's with 00


def gap(p):
    """length of the linker's filler at p"""
    q = p
    while q < E and exe[q - base] == FILL:
        q += 1
    q &= ~3                                        # a pointer behind the gap may start with the same byte
    return q - p if q - p >= 2 else 0


def walk(p):
    """follow the code from p to the end of its run"""
    todo = [p]
    while todo:
        p = todo.pop()
        while S <= p < E and p not in ran:         # a delay slot can also be a branch target, so 'code' is not enough
            ran.add(p)
            if any(q in pool for q in (p, p - 2) if q == p or pool.get(q) == 4):
                sys.exit('%08X is both code and pool' % p)
            t, q, size, to = shdis.decode(half(p), p)
            if t.startswith('.word'):
                sys.exit('%08X: %04X runs but is not a known instruction' % (p, half(p)))
            code[p] = (t, q, size, to); op = t.split()[0]
            if q is not None:
                pool[q] = size
            if op == 'mova':
                target.add(to)
            elif to is not None:
                target.add(to)
                if S <= to < E:
                    todo.append(to)
            if op in DELAY and p + 2 not in code:
                t2, q2, s2, to2 = shdis.decode(half(p + 2), p + 2); code[p + 2] = (t2, q2, s2, to2)
                if q2 is not None:
                    pool[q2] = s2
            if op in STOP or op in ('bt', 'bf') and p - 4 in code and code[p - 4][0].split()[0] == {'bt': 'bf/s', 'bf': 'bt/s'}[op]:
                break                              # BF/S x; slot; BT y always leaves: a pool may stand behind it
            p += 4 if op in DELAY else 2


for v in sorted(v for v in funcs if S <= v < E) or [S]:
    walk(v)
if S not in code and S not in pool:
    walk(S)
while True:                                        # code reached only through pointers: starts after a pool or a gap
    p, new = S, []
    while p < E:
        if p in code:
            p += 2
        elif p in pool:
            p += pool[p]
        elif p in table:
            p += table[p]
        elif gap(p):
            p += gap(p)
        elif not p & 3 and base <= word(p) < 0x0D000000:
            pool[p] = 4; p += 4                    # a pointer nobody loads, or loaded by code not walked yet
        elif half(p) in (0x0009, 0x0000) and (p & 31 or half(p) == 0x0009 and p - 2 in code):
            p += 2                                 # filler between routines
        else:
            new.append(p); p += 2
    if not new:
        break
    walk(next((p for p in new if not p & 31), new[0]))       # aligned routines first: they show which words are pools


ext, equ = set(), {}


def name(v, load=False):
    if S <= v < E:
        return '_' + names[v] if v in funcs else 'L_%08X' % v
    if v in names:
        ext.add(names[v]); return '_' + names[v]
    equ[v] = 'D_%08X' % v; return equ[v]


def text(p):
    t, q, size, to = code[p]; w = half(p); op = t.split()[0]
    if op in ('fsrra', 'fsca'):
        return '.DATA.W', "H'%04X" % w, t.upper()
    if op == 'mova':                               # a table right behind the range stays out of the file: a label at the end
        return 'MOVA', '%s,R0' % ('L_%08X' % E + ('+%d' % (to - E) if to > E else '') if to >= E else name(to)), ''
    if q is not None:
        r = t.rsplit(',', 1)[1].upper(); v = word(q) if size == 4 else struct.unpack_from('<h', exe, q - base)[0]
        if not S <= q < E:
            sys.exit('%08X loads from %08X, outside the range' % (p, q))
        return op.upper(), 'L_%08X,%s' % (q, r), ('%d' % v if size == 2 else '')
    if to is not None:
        return op.upper(), name(to), ''
    x = t.split(None, 1); return x[0].upper(), x[1].upper() if len(x) > 1 else '', ''


target |= {word(q) for q, n in [*pool.items(), *table.items()] if n == 4 and S <= q < E and S <= word(q) < E}
out, p = [], S
line = lambda op, arg, c='': ('          %-9s %s' % (op, arg)).rstrip() if not c else '          %-9s %-28s ; %s' % (op, arg, c)
while p < E:
    if p in funcs:
        out += ['', '_%s:' % names[p]]
    elif p in target or p in pool:
        out.append('L_%08X:' % p)
    g = 0 if p in code or p in pool or p in table else gap(p)
    if g:
        inside = sorted(t for t in target if p < t < p + g)
        q = inside[0] if inside else p + g         # an .ALIGN or .RES of the original, filled by its linker
        out.append(line('.DATAB.B', "%d,H'%02X" % (q - p, FILL), 'filler')); p = q
    elif p in table:
        if table[p] == 1:
            row = []
            while p < E and table.get(p) == 1 and len(row) < 8 and (not row or p not in target):
                row.append('%d' % exe[p - base]); p += 1
            out.append(line('.DATA.B', ','.join(row)))
        else:
            v = word(p); p += 4
            if 0x0C010000 <= v < 0x0D000000:
                out.append(line('.DATA.L', name(v)))
            else:
                out.append(line('.DATA.L', "H'%08X" % v, '%.9g' % struct.unpack('<f', struct.pack('<I', v))[0]))
    elif p in code:
        out.append(line(*text(p))); p += 2
    elif p in pool:
        if pool[p] == 2:
            out.append(line('.DATA.W', '%d' % struct.unpack_from('<h', exe, p - base)[0])); p += 2; continue
        v = word(p)
        if 0x0C000000 <= v < 0x0D000000:
            out.append(line('.DATA.L', name(v)))
        else:
            f = struct.unpack('<f', struct.pack('<I', v))[0]
            out.append(line('.DATA.L', "H'%08X" % v, '%.9g' % f if 1e-7 < abs(f) < 1e9 else ''))
        p += 4
    elif half(p) == 9:
        out.append(line('NOP', '')); p += 2
    else:
        out.append(line('.DATA.W', '0', 'filler')); p += 2
have = {l[:-1] for l in out if l.endswith(':')}
miss = ['L_%08X' % v for v in target if S <= v < E and v not in funcs and 'L_%08X' % v not in have]
if miss:                                           # a pointer into the middle of an instruction or a table row
    sys.exit('no place for these labels: ' + ' '.join(miss))
print('; @unit %08X-%08X' % (S, E))
print('\n'.join(textwrap.wrap('; ASM: copied from our own listing of the game (tools/shcmatch/asmunit.py), with our own labels. ' + a.why, 100,
                              subsequent_indent='; ', break_long_words=False, break_on_hyphens=False)))   # asmsh refuses long lines
print("; FSRRA and FSCA are .DATA.W: Sega's assembler does not know them. After FSCHG, FMOV.S moves a register pair.")
print('          .SECTION  P,CODE,ALIGN=%d' % a.align)
for v in sorted(funcs):
    if S <= v < E:
        print('          .EXPORT   _%s' % names[v])
for n in sorted(ext):
    print('          .IMPORT   _%s' % n)
for v, n in sorted(equ.items()):
    print("%s:%s .EQU      H'%08X" % (n, ' ' * 0, v))
print('\n'.join(out))
if any(c[0].startswith('mova') and c[3] >= E for c in code.values()):
    print('L_%08X:                      ; the table behind this part is not in the repo' % E)
print('\n          .END')
