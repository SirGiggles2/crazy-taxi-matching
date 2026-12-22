#!/usr/bin/env python3
"""Build a US-address function table for ct2-us (CT2 plan Task 1b). Stdlib only. Read-only: prints the table.

    python -I tools/shcmatch/ct2ustable.py > <scratch>/functions.us.txt      (from the repo root)

Sources, in order of trust (the first one to claim an address wins):
  1. ct2-us/functions.txt lines inside a matched @unit range or at its ends (D lines too): built from C, so US.
  2. ct2-us/functions.txt lines already at their US address (the address equals eu2us.tsv's us_addr).
  3. tools/shcmatch/ct2-pinned.txt (runtime helpers proven by bytes).
  4. eu2us.tsv rows rated high, or any rating whose function is EQUIVALENT in tools/usport/out/usproof.full.tsv
     (its C behaves like the US code at that address), when the US bytes agree: the address is a bsr target, a
     pointer in the image points at it, or it is placed like an entry (after rts/jmp/braf/bra and its slot, after
     0xEEEE padding, after a run of nop/zero/0xEEEE padding that follows such an ending, a register push, a
     pool-load-and-rts leaf). Rows that fail are listed on stderr ("dropped").
  5. An old entry between two high-rated eu2us rows with the same EU-to-US shift, moved by that shift, when the
     US address is a bsr target or is pointed to and placed like an entry.
  7. Gap scan: ct2-us/tools/1-2-baseline/missed_funcs.py on the table so far; its candidates that are the target of a bsr inside a
     listed function's body, a register push or a leaf are added as US_<addr> (no clash with an old FUN_<european addr>). Its stack-
     reservation (7Fxx) starts are not used: an independent check found them matching pool and float words.
  8. Every rts or jmp and its slot straight followed by a register push, outside the @unit ranges, as US_<addr>.
(Source 6, the same-length stretch rule with no entry pattern, was dropped: the check found 2 of its 10 wrong.)
Old entries still without a place (the shift changes between their neighbours) are listed on stderr.
Overlaps (an entry starting inside the previous one's analysed size) are only reported: the old table has 34,
and split_asm.py cuts each function at the next entry.
"""
import bisect, csv, glob, os, re, struct, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
CT2 = os.path.join(ROOT, 'ct2-us')
HEAD = re.compile(r'\s*/\*\s*@unit\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})(?:\s+@data\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8}))?')


def unit_spans():
    spans, ends = [], set()
    for c in glob.glob(os.path.join(CT2, 'src', '**', '*.c'), recursive=True):
        line = open(c, errors='replace').readline()
        m = HEAD.match(line)
        if not m:
            continue
        spans.append((int(m.group(1), 16), int(m.group(2), 16)))
        for g in m.groups():
            if g:
                ends.add(int(g, 16))
        for a, b in re.findall(r'@[db]data\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})', line):
            ends.update((int(a, 16), int(b, 16)))
    return spans, ends


def main():
    spans, ends = unit_spans()
    in_unit = lambda a: a in ends or any(s <= a < e for s, e in spans)
    m, eu = {}, {}
    for r in csv.reader(open(os.path.join(ROOT, 'tools', 'usport', 'out', 'eu2us.tsv')), delimiter='\t'):
        if len(r) > 5 and not r[0].startswith('#') and r[3] not in ('', '-'):
            m[r[2]] = (int(r[3], 16), int(r[4]), r[5])
            eu[r[2]] = int(r[0], 16)
    verdict = {}
    for l in open(os.path.join(ROOT, 'tools', 'usport', 'out', 'usproof.full.tsv')):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 3:
            verdict[p[1]] = p[2]

    out = {}          # addr -> (kind, size, name, source)

    def put(a, kind, size, name, src):
        if a not in out:
            out[a] = (kind, size, name, src)

    old = [l.split() for l in open(os.path.join(CT2, 'functions.txt')) if l[:2] in ('F ', 'D ')]
    left = []
    for p in old:
        a, size, name = int(p[1], 16), int(p[2]), p[3]
        if in_unit(a):
            put(a, p[0], size, name, 1)
        elif p[0] == 'F' and name in m and m[name][0] == a:
            put(a, 'F', size, name, 2)
        else:
            left.append(p)
    for l in open(os.path.join(ROOT, 'tools', 'shcmatch', 'ct2-pinned.txt')):
        p = l.split()
        if len(p) >= 4 and p[0] == 'F':
            put(int(p[1], 16), 'F', int(p[2]), p[3], 3)
    names = {v[2] for v in out.values()}
    exe = open(os.path.join(CT2, '1ST_READ.BIN'), 'rb').read()
    base, end = 0x0C010000, 0x0C010000 + len(exe)
    hw = lambda x: struct.unpack_from('<H', exe, x - base)[0]
    bsr, ptr = set(), set()
    for i in range(0, len(exe) - 1, 2):
        w = struct.unpack_from('<H', exe, i)[0]
        if w >> 12 == 0xB:
            d = w & 0xFFF
            bsr.add(base + i + 4 + 2 * (d - 0x1000 if d & 0x800 else d))
    for i in range(0, len(exe) - 3, 4):
        t = (struct.unpack_from('<I', exe, i)[0] & 0x1FFFFFFF) | (base & 0xE0000000)
        if base <= t < end and not t & 1:
            ptr.add(t)
    push = {0x4F22} | {0x2F06 | (r << 4) for r in range(8, 15)} | {0xFF0B | (r << 4) for r in range(12, 16)}
    ending = lambda op: op == 0x000B or op & 0xF0FF in (0x402B, 0x0023) or op >> 12 == 0xA
    leaf = lambda x: hw(x) >> 12 == 0xD and hw(x + 2) == 0x000B

    def pattern(x):           # placed like an entry: after rts/jmp/braf/bra and its slot, after 0xEEEE padding,
        if not base + 4 <= x < end - 2:       # a register push, or a pool-load-and-rts leaf
            return False
        if ending(hw(x - 4)) or hw(x - 2) == 0xEEEE or hw(x) in push or leaf(x):
            return True
        y = x                                 # after padding (nop, zero, 0xEEEE) that follows an ending branch and
        while y > base + 4 and hw(y - 2) in (0x0009, 0x0000, 0xEEEE):   # its slot (a jsr's slot does not count)
            y -= 2
        return y < x and (ending(hw(y - 2)) or ending(hw(y - 4)))   # the slot was a nop in the run, or not

    def entry(x):             # independent US evidence that x starts a function
        return x in bsr or x in ptr or pattern(x)

    names = {v[2] for v in out.values()}
    dropped = []
    for name, (ua, usz, conf) in m.items():
        if name in names:
            continue
        if conf == 'high' or verdict.get(name) == 'EQUIVALENT':
            if entry(ua):
                put(ua, 'F', usz, name, 4)
                names.add(name)
            else:
                dropped.append((ua, name))

    pairs = sorted((eu[n], ua) for n, (ua, usz, conf) in m.items() if conf == 'high')
    eus = [e for e, u in pairs]
    still = []
    for p in left:
        if p[3] in names or p[0] != 'F':
            continue
        a = int(p[1], 16)
        i = bisect.bisect_left(eus, a)
        u = a + pairs[i][1] - pairs[i][0] if 0 < i < len(eus) else None
        if u is not None and pairs[i - 1][1] - pairs[i - 1][0] == pairs[i][1] - pairs[i][0] and \
                (u in bsr or (u in ptr and pattern(u))):
            put(u, 'F', int(p[2]), p[3], 5)
            names.add(p[3])
        else:
            still.append(p)

    def table():
        return ['%s %08x %d %s' % (out[a][0], a, out[a][1], out[a][2]) for a in sorted(out)]

    with tempfile.TemporaryDirectory() as d:
        f = os.path.join(d, 'functions.txt')
        open(f, 'w').write('\n'.join(table()) + '\n')
        r = subprocess.run([sys.executable, '-I', os.path.join(CT2, 'tools', '1-2-baseline', 'missed_funcs.py'),
                            os.path.join(CT2, '1ST_READ.BIN'), '%08x' % base, f], capture_output=True, text=True)
        if r.returncode:
            sys.exit(r.stderr)
    body = sorted((a, a + v[1]) for a, v in out.items() if v[0] == 'F' and v[1] > 0)
    starts = [b[0] for b in body]
    code_bsr = set()                          # bsr words inside a listed function's analysed body (data words
    for i in range(0, len(exe) - 1, 2):       # that decode as bsr gave false targets)
        w, x = struct.unpack_from('<H', exe, i)[0], base + i
        if w >> 12 == 0xB:
            j = bisect.bisect_right(starts, x) - 1
            if j >= 0 and x < body[j][1]:
                d = w & 0xFFF
                code_bsr.add(x + 4 + 2 * (d - 0x1000 if d & 0x800 else d))
    for l in r.stdout.splitlines()[1:]:       # not missed_funcs' stack-reservation (7Fxx) starts: they hit pool words
        x = int(l.split()[0], 16)
        if in_unit(x) or hw(x - 2) in push:   # never inside a matched unit; never in the middle of a prologue
            continue
        if x in code_bsr or leaf(x) or (hw(x) in push and (hw(x) & 0xF000 != 0xF000 or ending(hw(x - 4)))):
            put(x, 'F', 0, 'US_%08x' % x, 7)
    for x in range(base + 4, end - 2, 2):      # an rts and its slot straight followed by a register push
        if (hw(x - 4) == 0x000B or hw(x - 4) & 0xF0FF == 0x402B) and hw(x) in push and x not in out and not in_unit(x):
            put(x, 'F', 0, 'US_%08x' % x, 8)
    for ua, name in dropped:
        print('dropped: %s at %08X: no bsr, pointer or entry pattern there' % (name, ua), file=sys.stderr)

    keep, last_end, last_name = [], 0, None
    for a in sorted(out):
        kind, size, name, src = out[a]
        if kind == 'F' and a < last_end:          # sizes are analysed sizes, not spans: the old table has 34
            print('overlap: %s at %08X starts inside %s (ends %08X)' % (name, a, last_name, last_end),
                  file=sys.stderr)                 # such overlaps too; split_asm cuts at the next entry
        keep.append('%s %08x %d %s' % (kind, a, size, name))
        if kind == 'F':
            last_end, last_name = max(last_end, a + size), name
    for p in still:
        print('not placed: %s %s %s %s' % tuple(p[:4]), file=sys.stderr)
    src = {}
    for v in out.values():
        src[v[3]] = src.get(v[3], 0) + 1
    print('sources: ' + ', '.join('%d=%d' % kv for kv in sorted(src.items())), file=sys.stderr)
    print('\n'.join(keep))


if __name__ == '__main__':
    main()
