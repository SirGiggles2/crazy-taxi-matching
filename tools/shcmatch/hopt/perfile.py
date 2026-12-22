"""Per source file: base vs setting score sum and zero counts, for functions in an address range,
plus how many retail mov Rm,R0 (outside a delay slot) each function has and how many are followed by nop.
usage: python3 -I perfile.py <ws dir> <base.tsv> <setting.tsv> <lo hex> <hi hex>"""
import sys, os, struct, collections
ws, bf, sf, lo, hi = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4], 16), int(sys.argv[5], 16)
exe = open(os.path.join(ws, '1ST_READ.BIN'), 'rb').read()
base = int(open(os.path.join(ws, 'BASE')).read().strip(), 16)
F = {}
for l in open(os.path.join(ws, 'functions.txt')):
    p = l.split()
    if len(p) >= 4 and p[0] == 'F':
        F[p[3]] = (int(p[1], 16), int(p[2]))
def delayed(w):
    return (w >> 12) in (0xA, 0xB) or (w & 0xF0FF) in (0x402B, 0x400B, 0x0023, 0x0003) or w in (0x000B, 0x002B) or (w >> 8) in (0x8D, 0x8F)
def movr0(fn):
    a, size = F[fn]
    w = struct.unpack_from('<%dH' % (size // 2), exe, a - base)
    m = n = 0
    for j, x in enumerate(w):
        if (x & 0xF00F) == 0x6003 and (x >> 8) & 0xF == 0 and (x >> 4) & 0xF != 0 and not (j and delayed(w[j - 1])):
            m += 1
            n += j + 1 < len(w) and w[j + 1] == 0x0009
    return m, n
def load(f):
    return {(p[0], p[1]): int(p[2]) for p in (l.rstrip('\n').split('\t') for l in open(f)) if len(p) == 3}
B, S = load(bf), load(sf)
per = collections.defaultdict(lambda: [0, 0, 0, 0, 0, 0, 0])
for k, b in B.items():
    if k not in S or k[1] not in F or not lo <= F[k[1]][0] < hi:
        continue
    m, n = movr0(k[1])
    p = per[k[0]]
    p[0] += 1; p[1] += b; p[2] += S[k]; p[3] += b == 0; p[4] += S[k] == 0; p[5] += m; p[6] += n
print('file       fns base_sum set_sum base0 set0 movr0 movr0_nop')
for f, p in sorted(per.items(), key=lambda x: x[1][2] - x[1][1]):
    print('%-12s %3d %7d %7d %4d %4d %5d %5d' % (f, *p))
