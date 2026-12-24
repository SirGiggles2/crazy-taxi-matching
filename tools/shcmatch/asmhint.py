#!/usr/bin/env python3
"""asmhint.py ct1|ct2 [all] : functions that may have been inline assembly in the original source.

SHC ends an inline assembly block with .ALIGN 4, and writes RTS with an empty NOP slot after it. So such a function has
RTS at a multiple of 4, a NOP in the slot, and often one stray NOP right before RTS. In C, SHC usually fills the slot,
and a NOP before RTS is rare (the empty slot of a branch, or a row of padding NOPs; both are left out here).
  sure    a stray NOP before an aligned RTS + NOP, and the instruction before that NOP could have filled the slot
  likely  no stray NOP, but the function also uses fschg, frchg, ftrv, fipr, pref, ocbwb, ldc or stc.
          Weak: about one in three of the solved ones is plain C
Prints: kind, address, size, name, open or solved. Without "all" only the open ones."""
import re, struct, sys, pathlib
g = sys.argv[1]; ROOT = pathlib.Path(__file__).resolve().parents[2] / (g + '-us')
I = (ROOT / '1ST_READ.BIN').read_bytes(); B = 0x0C010000
w = lambda a: struct.unpack_from('<H', I, a - B)[0]
def special(x):
    return x in (0xF3FD, 0xFBFD) or x & 0xF3FF == 0xF1FD or x & 0xF0FF == 0xF0ED or x & 0xF0FF in (0x0083, 0x0093, 0x00A3, 0x00B3) \
        or x & 0xF00F in (0x400E, 0x4007, 0x0002, 0x4003) and (x >> 4) & 15 < 5
def branch(x): return x >> 12 in (0xA, 0xB) or x >> 8 in (0x89, 0x8B, 0x8D, 0x8F) or x & 0xF0FF in (0x400B, 0x402B, 0x0003, 0x0023) or x in (0x000B, 0x002B)
U = []
for p in (ROOT / 'src').rglob('*.c'):
    m = re.match(r'/\* @unit (\w+)-(\w+)', p.read_text(encoding='latin1'))
    if m: U.append((int(m[1], 16), int(m[2], 16)))
n = {}
for l in (ROOT / 'functions.txt').read_text(encoding='latin1').splitlines():
    f = l.split()
    if len(f) < 4 or f[0] != 'F' or not int(f[2]): continue
    a, size, name = int(f[1], 16), int(f[2]), f[3]
    ends = [x for x in range(a, a + size, 2) if w(x) == 0x000B]
    if len(ends) != 1: continue
    x = ends[0]
    if x % 4 or w(x + 2) != 9 or x - 4 < a: continue
    if w(x - 2) == 9 and w(x - 4) != 9 and not branch(w(x - 4)) and not branch(w(x - 6)): kind = 'sure'
    elif any(special(w(y)) for y in range(a, x, 2)): kind = 'likely'
    else: continue
    solved = any(p <= a < q for p, q in U); k = (kind, solved); n[k] = [n.get(k, [0, 0])[0] + 1, n.get(k, [0, 0])[1] + size]
    if not solved or 'all' in sys.argv: print('%-7s %08X %5d %s %s' % (kind, a, size, name, 'solved' if solved else 'open'))
print({'%s %s' % (k[0], 'solved' if k[1] else 'open'): '%d functions, %d bytes' % tuple(v) for k, v in sorted(n.items())})
