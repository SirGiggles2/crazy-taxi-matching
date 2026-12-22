"""Count runs of fill words in CT2 US 1ST_READ.BIN code (0C010000-0C1C0000 by default) that end on a 32-byte boundary.
usage: python3 -I fillwords.py <ws dir> [end hex]
Run = 1..15 equal words of 0x0900 (bytes 00 09: SHC object-mode pad), 0x0009 (bytes 09 00: real nop, asmsh pad) or 0x0000,
whose end is on 32 and whose preceding word is not the same value."""
import struct, sys, os, collections
ws = sys.argv[1]
exe = open(os.path.join(ws, '1ST_READ.BIN'), 'rb').read()
base = int(open(os.path.join(ws, 'BASE')).read().strip(), 16)
end = int(sys.argv[2], 16) if len(sys.argv) > 2 else base + len(exe)
def reg(a):
    return 'game' if a < 0x0C07A000 else 'nl' if a < 0x0C080000 else 'hi'
C = collections.defaultdict(collections.Counter)
tot = collections.defaultdict(collections.Counter)
for b in range(base + 32, end, 32):
    o = b - base
    if o + 2 > len(exe): break
    for val in (0x0900, 0x0009):
        k = 0
        while k < 15 and struct.unpack_from('<H', exe, o - 2 * (k + 1))[0] == val:
            k += 1
        if k:
            C[reg(b)]['%04x' % val] += 1
            C[reg(b)]['%04x_words' % val] += k
for o in range(0, min(len(exe), end - base) - 1, 2):
    w = struct.unpack_from('<H', exe, o)[0]
    if w in (0x0900, 0x0009):
        tot[reg(base + o)]['%04x' % w] += 1
for r in ('game', 'nl', 'hi'):
    print(r, 'runs ending on 32:', dict(C[r]), ' all words:', dict(tot[r]))
