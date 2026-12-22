"""Does a function that Sega's code calls with `bsr` ever match when we compile it alone? Stdlib only.
Run: python3 -I tools/shcmatch/bsrstat.py ct1|ct2 [release]

bsr (opcode Bnnn) is a direct relative call. SHC uses it only for a callee in the same source file.
Counts functions by (matches, differs) x (original contains a bsr or not). Reads the per-function results of sweep.sh,
the US function table and the US exe from the workspace made by workspace.sh.
"""
import os
import struct
import sys

game = sys.argv[1] if len(sys.argv) > 1 else sys.exit(__doc__)
rel = sys.argv[2] if len(sys.argv) > 2 else 'shc-v5.1r03'
work = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
ws = os.path.join(work, 'ws-' + game)
base = int(open(os.path.join(ws, 'BASE')).read().strip(), 16)
exe = open(os.path.join(ws, '1ST_READ.BIN'), 'rb').read()
tbl = {}
for line in open(os.path.join(ws, 'functions.txt')):
    p = line.split()
    if len(p) >= 4 and p[0] == 'F':
        tbl[p[3]] = (int(p[1], 16), int(p[2]))
res = {}
for line in open(os.path.join(work, 'res-%s' % game, rel + '.fn.tsv')):
    f, fn, st = line.rstrip('\n').split('\t')
    res[fn] = st


def has_bsr(addr, size):
    off = addr - base
    for w in struct.unpack_from('<%dH' % (size // 2), exe, off):
        if w >> 12 == 0xB:
            return True
    return False                  # literal pool words can look like bsr: a rough count, same bias for both sides


cnt = {}
for fn, st in res.items():
    if fn not in tbl:
        continue
    b = has_bsr(*tbl[fn])
    cnt[(st, b)] = cnt.get((st, b), 0) + 1
print('%s %s' % (game, rel))
print('                      has bsr   no bsr   share with bsr')
for st in ('MATCH', 'differs'):
    a, b = cnt.get((st, True), 0), cnt.get((st, False), 0)
    print('%-8s %17d %8d   %5.1f%%' % (st, a, b, 100.0 * a / max(1, a + b)))
