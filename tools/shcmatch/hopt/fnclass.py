"""Per function class by retail mov Rm,R0 + nop: all such movs have the nop / none do / no such mov. Base vs setting.
usage: python3 -I fnclass.py <ws> <base.tsv> <setting.tsv>"""
import sys, collections
sys.argv = sys.argv[:4] + ['0', 'FFFFFFFF']
exec(open(__file__.replace('fnclass.py', 'perfile.py')).read().split("per = collections")[0])
def reg(a):
    return 'game' if a < 0x0C07A000 else 'nl' if a < 0x0C080000 else 'hi'
C = collections.defaultdict(lambda: [0, 0, 0, 0, 0, 0, 0])
for k, b in B.items():
    if k not in S or k[1] not in F: continue
    m, n = movr0(k[1])
    cl = 'no-mov' if m == 0 else 'all-nop' if n == m else 'no-nop' if n == 0 else 'some-nop'
    c = C[(reg(F[k[1]][0]), cl)]
    s = S[k]
    c[0] += 1; c[1] += s < b; c[2] += s > b; c[3] += s - b; c[4] += b == 0; c[5] += s == 0
print('region class      n better worse dscore base0 set0')
for key in sorted(C):
    print('%-6s %-9s %5d %6d %5d %6d %5d %4d' % (*key, *C[key][:6]))
