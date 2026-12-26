#!/usr/bin/env python3
"""Fit a C file solved in one game into the other game.   python3 tools/shcmatch/port.py <tree> <src.c> [-w] [-q]     (repo root, WSL)

<src.c> sits in <tree>/src and starts with /* @unit <START>-<END> <options> */ with the START it should have in this game; END may be wrong.
The tool compiles it, places it at START, and reads the address of every import and of the C, D and B sections from Sega's literal pools
(all uses of a name must agree). Then it links again with those addresses and compares every byte with 1ST_READ.BIN.
-w writes the solved header (END, +csym/+dsym/+bsym, +abs) back.  -q leaves out the listing of the differences.
Addresses found this way are read, not proven: a name also in functions.txt must have the same address there, and the tool says when not.
"""
import collections, difflib, os, re, subprocess, sys, tempfile

tree, src = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
os.chdir(tree)
env = dict(re.findall(r'^\s*(\w+)="?([^"\n]*)"?', open('.env').read(), re.M))
HYB = [p for p, _, f in os.walk(env['SDK_PATH']) if any(x.lower() == 'asmsh.exe' for x in f)][0]
WIBO = os.path.join(env['DC_WIBO'], 'wibo')
BASE = int(open('BASE').read().strip(), 16)
exe = open('1ST_READ.BIN', 'rb').read()
text = open(src, encoding='latin1').read()
head = re.match(r'/\* (?:@unit|Partial, not a build unit yet:) (\w+)-(\w+)(?:, options)?(.*?)\.?\s*\*/', text)
if not head: sys.exit('[ERROR] line 1 of %s has no @unit or Partial range' % src)
START, opts = int(head[1], 16), [o for o in head[3].split() if not re.match(r'\+(abs|[cdb]sym)=', o)]
tmp = tempfile.mkdtemp(prefix='port_')
dos = lambda p: 'Z:' + p.replace('/', '\\')


def exe_in(d, name):
    return next(os.path.join(p, x) for p, _, f in os.walk(d) for x in f if x.lower() == name)


def run(cmd, **kw):
    r = subprocess.run(cmd, capture_output=True, text=True, errors='replace', **kw)
    return r.returncode, (r.stdout + r.stderr).replace('\r', '')


def compile_():
    shc, fset, inc, shcopt, fill = exe_in(HYB, 'shc.exe'), '', [], [], []
    for o in opts:
        if re.match(r'\+r\d\d$', o): shc = exe_in(env['SDK_R%s_PATH' % o[2:]], 'shc.exe')
        elif o.endswith('flags'): fset = '.' + o[1:-5]
        elif o.startswith('+inc='): inc.insert(0, o[5:].replace('/', '\\'))
        elif o[0] == '+': fill.append('--' + o[1:])
        elif o[0] == '-': shcopt.append(o)
        else: sys.exit('[ERROR] port.py does not do ' + o)
    flags = [f for f in open('tools/1-2-baseline/shc_flags%s.txt' % fset).read().split() if not f.startswith('-include=')]
    d = dos(os.path.dirname(shc))
    c, out = run([WIBO, shc, os.path.relpath(src).replace('/', '\\'), '-code=asm', '-object=' + dos(tmp + '/u.s'), *flags, '-include=' + ','.join(inc + ['src']), *shcopt],
                 env=dict(os.environ, SHC_LIB=d, SHC_INC=d, SHC_TMP=dos(tmp)))
    if c: sys.exit(out)
    return fill


SPAN = 0                                         # bytes the unit takes with our code


def link(fill, end, eq, secs):
    """Bytes and function offsets of the unit at START with these addresses."""
    x = ['--%ssym=%08X' % (k.lower(), v) for k, v in secs.items()] + (['--abs=' + ','.join('%s=%08X' % i for i in eq.items())] if eq else [])
    c, out = run([sys.executable, 'tools/1-2-baseline/fill.py', tmp + '/u.s', tmp + '/f.s', '%08X' % START, '%08X' % end, *fill, *x])
    if c: return out, None
    s = open(tmp + '/f.s', encoding='latin1').read()
    have = set(re.findall(r'\.EXPORT\s+(_\w+)', s))
    s = ''.join('          .EXPORT     %s\n' % n for n in sorted(set(re.findall(r'^(_[A-Za-z]\w*):(?!\s*\.EQU)', s, re.M)) - have)) + s
    open(tmp + '/f.s', 'w', encoding='latin1').write(s)
    c, out = run([WIBO, exe_in(HYB, 'asmsh.exe'), 'f.s', '-object=f.obj', '-cpu=sh4', '-endian=little'], cwd=tmp)
    if c: sys.exit(out)
    # functions of the same source file that lie behind the unit (+tail): a second object holds each name at its address
    addr = {l.split()[3]: int(l.split()[1], 16) for l in open('functions.txt') if l.startswith('F ')}
    rest = [n for n in sorted(set(re.findall(r'^\s*\.IMPORT\s+(_\w+)', s, re.M)) - set(eq)) if n[1:] in addr]
    far, front = [n for n in rest if addr[n[1:]] >= START], [n for n in rest if addr[n[1:]] < START]       # a stand-in can also be for one in front
    if far:
        open(tmp + '/g.s', 'w').write(''.join('          .SECTION    T%d,CODE,ALIGN=2\n          .EXPORT     %s\n%s:\n          NOP\n' % (i, n, n) for i, n in enumerate(far)) + '          .END\n')
        c, out = run([WIBO, exe_in(HYB, 'asmsh.exe'), 'g.s', '-object=g.obj', '-cpu=sh4', '-endian=little'], cwd=tmp)
        if c: sys.exit(out)
    open(tmp + '/l.sub', 'w').write('elf\nstart P(%08X)%s\noutput f.elf\nprint f.map\ninput f.obj%s\n%sexit\n' % (
        START, ''.join(',T%d(%08X)' % (i, max(addr[n[1:]], START + SPAN + 4 * i)) for i, n in enumerate(far)), ',g.obj' if far else '', ''.join('define %s(%08X)\n' % (n, addr[n[1:]]) for n in front)))
    c, out = run([WIBO, exe_in(HYB, 'lnk.exe'), '-subcommand=l.sub'], cwd=tmp)
    if c or 'UNDEFINED' in out: sys.exit(out)
    c, out = run([WIBO, exe_in(HYB, 'elf2bin.exe'), '-s', '%08X' % START, 'f.elf'], cwd=tmp)
    b = open(tmp + '/f.bin', 'rb').read()
    m = re.findall(r"^\s*(_\w+)\s*\n?\s*H'([0-9A-F]{8})", open(tmp + '/f.map', errors='replace').read(), re.M)
    return b, sorted((int(a, 16), n) for n, a in m if START <= int(a, 16) < START + len(b))


fill = compile_()
asm = open(tmp + '/u.s', encoding='latin1').read()
imps = sorted(set(re.findall(r'^\s*\.IMPORT\s+(_\w+)', asm, re.M)))
have = [k for k in 'CDB' if re.search(r'^\s*\.SECTION\s+%s\b' % k, asm, re.M)]
eq = {n: 0x0D000000 + (i << 12) for i, n in enumerate(imps)}
secs = {k: 0x0E000000 + (i << 20) for i, k in enumerate(have)}
msg, _ = link(fill, START + 2, eq, secs)
m = re.search(r'unit code is (\d+) bytes', msg if isinstance(msg, str) else '')
if not m: sys.exit(msg)
size = SPAN = int(m[1]); END = START + size
ours, funcs = link(fill, END, eq, secs)
sega = exe[START - BASE:END - BASE]


def tokens(b, at):
    """Halfwords; branch and pool distances masked, so a shift does not hide what is equal."""
    out = []
    for i in range(0, len(b) - 1, 2):
        w = b[i] | b[i + 1] << 8
        out.append(w & 0xFF00 if w >> 12 in (9, 13) or w >> 8 in (0xC7, 0x89, 0x8B, 0x8D, 0x8F) else w & 0xF000 if w >> 12 in (10, 11) else w)
    return out


votes = collections.defaultdict(collections.Counter)
far = exe[START - BASE:END - BASE + 256]
back = {v: k for k, v in list(eq.items()) + list(secs.items())}
A, B = tokens(ours, START), tokens(far, START)
where = {}                                       # our halfword -> Sega's, through the equal stretches
A2 = [None if any(0x0D00 <= x <= 0x0E2F for x in (A[i], A[i + 1] if i + 1 < len(A) else 0)) else A[i] for i in range(len(A))]
for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, A2, B, autojunk=False).get_opcodes():
    if tag == 'equal' or (tag == 'replace' and i2 - i1 == j2 - j1):
        where.update((i1 + k, j1 + k) for k in range(i2 - i1))
where.setdefault(0, 0)
for i in range(1, len(A)):                       # what is left (pool words): the same distance as the halfword before
    where.setdefault(i, where.get(i - 1, i - 1) + 1)
literal = {}
for i in range(-START % 4, len(ours) - 3, 4):
    v = int.from_bytes(ours[i:i + 4], 'little')
    k = v & ~0xFFF if v >> 24 == 0x0D else v & ~0xFFFFF if v >> 24 == 0x0E else None
    j = where[i // 2] * 2
    w = int.from_bytes(far[j:j + 4], 'little')
    if k in back:
        votes[back[k]][(w - (v - k)) & 0xFFFFFFFF] += 1
    elif v >> 24 in (0x0C, 0x8C, 0xAC) and w >> 24 == v >> 24 and v != w:
        literal[v] = w
for v, w in literal.items(): print('fixed address in the C: ours %08X, Sega here %08X' % (v, w))
names = {l.split()[3]: int(l.split()[1], 16) for l in open('functions.txt') if l.startswith('F ')}
for n in [*eq, *secs]:
    c = [x for x in votes[n].most_common() if x[0] >> 24 in (0x0C, 0x8C, 0xAC) or n in eq]
    if not c:
        a = names.get(n[1:], 0x0C000000)
        if votes[n] or n in secs: print('no address found for', n, {'%08X' % x: y for x, y in votes[n].items()})
    else:
        a = c[0][0]
        if len(c) > 1: print('several addresses for', n, ['%08X x%d' % x for x in c])
        if names.get(n[1:], a) != a: print('functions.txt disagrees on', n, '%08X' % names[n[1:]], 'pool says %08X' % a)
    (eq if n in eq else secs)[n] = a
ours, funcs = link(fill, END, eq, secs)
diff = [i for i in range(0, size, 2) if ours[i:i + 2] != sega[i:i + 2]]
print('%s: %d bytes at %08X-%08X, %d halfwords differ' % (os.path.basename(src), size, START, END, len(diff)))
if diff and '-q' not in sys.argv:
    where_f = lambda a: next((n for x, n in reversed(funcs) if x <= a), '?')
    B = tokens(far, START); A = tokens(ours, START)
    lst = lambda b, i, j: ' '.join('%04X' % (b[2 * k] | b[2 * k + 1] << 8) for k in range(i, min(j, i + 24)) if 2 * k + 1 < len(b))
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, A, B, autojunk=False).get_opcodes():
        if tag != 'equal' and not (i1 == len(A) and tag == 'insert'):
            print('  %-28s ours %08X [%s] | sega %08X [%s]' % (where_f(START + 2 * i1), START + 2 * i1, lst(ours, i1, i2), START + 2 * j1, lst(far, j1, j2)))
known = {l.split()[1] for l in open('symbols.txt') if len(l.split()) > 1}
missing = sorted({n for n in re.findall(r'\bD_0c[0-9a-f]{6}\b', text) if n not in known})
if missing: print('build.sh cannot link it yet: not in symbols.txt: %s (addunit.py adds them)' % ', '.join(missing))
h = '/* @unit %08X-%08X' % (START, END)
rest = [o for o in opts if o[0] == '+'] + ['+%ssym=%08X' % (k.lower(), v) if v != 0x0C000000 else '+%ssym=-' % k.lower() for k, v in secs.items()]
if eq: rest.append('+abs=' + ','.join('%s=%08X' % i for i in eq.items()))
h = ' '.join([h] + rest + [o for o in opts if o[0] == '-']) + ' */'
if '-w' in sys.argv and '@unit' not in head[0]: print('not written: a Partial file gets its @unit line when every function is exact')
elif '-w' in sys.argv:
    open(src, 'w', encoding='latin1', newline='\n').write(h + text[head.end():])
subprocess.run(['rm', '-r', tmp])
sys.exit(1 if diff else 0)
