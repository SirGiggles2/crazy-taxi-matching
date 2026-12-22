"""Retail scan of CT2 US 1ST_READ.BIN for the marks of SHC -extra=a= bits, per address region.
usage: python3 -I retail.py <ws-ct2 dir>
 a=400 : mov Rm,R0 (m!=0) outside a delay slot, and how many have nop (0009) right after.
 a=1000: 16-bit constants built in a register (mov #i,Rn then shll8 Rn / extu.b Rn,Rn) versus mov.w pool loads.
 a=800 : function starts on 32 bytes; fill words 0x0009 / 0x0900 in the gap before a function.
Code = each function's words from its start up to its first pool target (as fcmp --score reads it)."""
import struct, sys, os, collections
ws = sys.argv[1]
exe = open(os.path.join(ws, '1ST_READ.BIN'), 'rb').read()
base = int(open(os.path.join(ws, 'BASE')).read().strip(), 16)
F = sorted((int(p[1], 16), int(p[2]), p[3]) for p in (l.split() for l in open(os.path.join(ws, 'functions.txt'))) if len(p) >= 4 and p[0] == 'F')
def reg(a):
    return 'game' if a < 0x0C07A000 else 'nl' if a < 0x0C080000 else 'hi'
def delayed(w):
    return (w >> 12) in (0xA, 0xB) or (w & 0xF0FF) in (0x402B, 0x400B, 0x0023, 0x0003) or w in (0x000B, 0x002B) or (w >> 8) in (0x8D, 0x8F)
S = collections.defaultdict(collections.Counter)
nopfn = collections.defaultdict(set)
for a, size, name in F:
    r = reg(a)
    n = size // 2
    ws_ = struct.unpack_from('<%dH' % n, exe, a - base)
    lim = a + size
    k = 0
    for j, w in enumerate(ws_):
        pc = a + 2 * j
        if pc >= lim:
            break
        if w >> 12 == 0xD:
            t = (pc & ~3) + 4 + (w & 0xFF) * 4
            if a < t < lim: lim = t
        if w >> 12 == 0x9:
            t = pc + 4 + (w & 0xFF) * 2
            if a < t < lim: lim = t
        k = j + 1
    code = ws_[:k]
    S[r]['functions'] += 1
    S[r]['fn_on32'] += a % 32 == 0
    S[r]['fn_on4'] += a % 4 == 0
    for j, w in enumerate(code):
        prev = code[j - 1] if j else 0
        if (w & 0xF00F) == 0x6003 and (w >> 8) & 0xF == 0 and (w >> 4) & 0xF != 0 and not delayed(prev):
            S[r]['movr0'] += 1
            if j + 1 < len(code) and code[j + 1] == 0x0009:
                S[r]['movr0_nop'] += 1
                nopfn[r].add(name)
        if w >> 12 == 0x9:
            S[r]['movw_pool'] += 1
        if w >> 12 == 0xE and j + 1 < len(code):
            n_ = (w >> 8) & 0xF
            nx = code[j + 1]
            if nx == (0x4018 | n_ << 8):
                S[r]['synth_shll8'] += 1
            if nx == (0x600C | n_ << 8 | n_ << 4) and (w & 0xFF) >= 0x80:
                S[r]['synth_extub'] += 1
# gaps between functions: fill words
for (a0, s0, n0), (a1, s1, n1) in zip(F, F[1:]):
    end = a0 + s0
    if a1 > end and a1 - end < 32:
        g = struct.unpack_from('<%dH' % ((a1 - end) // 2), exe, end - base)
        r = reg(a1)
        S[r]['gaps'] += 1
        S[r]['gap_0009'] += all(x == 0x0009 for x in g)
        S[r]['gap_0900'] += all(x == 0x0900 for x in g)
        S[r]['gap_0000'] += all(x == 0 for x in g)
keys = ['functions', 'fn_on4', 'fn_on32', 'movr0', 'movr0_nop', 'movw_pool', 'synth_shll8', 'synth_extub', 'gaps', 'gap_0009', 'gap_0900', 'gap_0000']
print('region ' + ' '.join(keys))
for r in ('game', 'nl', 'hi'):
    print(r, ' '.join(str(S[r][k]) for k in keys))
for r in ('game', 'hi'):
    print('movr0_nop functions in', r, sorted(nopfn[r])[:40])
