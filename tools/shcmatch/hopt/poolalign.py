"""Retail CT2: are literal pools on 32-byte boundaries (the mark of -extra=a=800)?
usage: python3 -I poolalign.py <ws dir>
Decodes every function in functions.txt from its start for its listed size, collects the targets of pc-relative
mov.l / mov.w / mova, and clusters them into pools (targets at most 4 bytes apart). For each pool: its start mod 32,
and the words just before it (fill). Also: for each pool, the address where code resumes (the next function start
after the pool end) mod 32."""
import struct, sys, os, collections
ws = sys.argv[1]
exe = open(os.path.join(ws, '1ST_READ.BIN'), 'rb').read()
base = int(open(os.path.join(ws, 'BASE')).read().strip(), 16)
F = sorted((int(p[1], 16), int(p[2]), p[3]) for p in (l.split() for l in open(os.path.join(ws, 'functions.txt'))) if len(p) >= 4 and p[0] == 'F')
starts = sorted(a for a, _, _ in F)
def reg(a):
    return 'game' if a < 0x0C07A000 else 'nl' if a < 0x0C080000 else 'hi'
T = {}
for a, size, name in F:
    for j in range(size // 2):
        pc = a + 2 * j
        x = struct.unpack_from('<H', exe, pc - base)[0]
        if x >> 12 == 0xD or x >> 8 == 0xC7:
            T[(pc & ~3) + 4 + (x & 0xFF) * 4] = 4
        elif x >> 12 == 0x9:
            T[pc + 4 + (x & 0xFF) * 2] = 2
ts = sorted(T)
pools = []
for t in ts:
    if pools and t - pools[-1][1] <= 4:
        pools[-1][1] = max(pools[-1][1], t + T[t])
    else:
        pools.append([t, t + T[t]])
import bisect
C = collections.defaultdict(collections.Counter)
M = collections.defaultdict(collections.Counter)
R = collections.defaultdict(collections.Counter)
for s, e in pools:
    r = reg(s)
    C[r]['pools'] += 1
    M[r][s % 32] += 1
    w = struct.unpack_from('<H', exe, s - 2 - base)[0]
    C[r]['word_before_%04x' % w if w in (0x0009, 0x0900, 0) else 'word_before_other'] += 1
    k = bisect.bisect_left(starts, e)
    if k < len(starts) and starts[k] - e < 32:
        R[r][starts[k] % 32] += 1
for r in ('game', 'nl', 'hi'):
    print(r, dict(C[r]))
    print('   pool start mod 32:', dict(sorted(M[r].items())))
    print('   next function start mod 32 (within 32 bytes after the pool):', dict(sorted(R[r].items())))
print('per 64 KB block: pools, on 32, share of the 8 multiple-of-4 classes expected 12.5%')
B = collections.defaultdict(lambda: [0, 0])
for s, e in pools:
    B[s >> 16][0] += 1; B[s >> 16][1] += s % 32 == 0
for b in sorted(B):
    n, z = B[b]
    print('%08x %4d %4d %5.1f%%' % (b << 16, n, z, 100.0 * z / n))
