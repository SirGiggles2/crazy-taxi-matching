"""Which SHC release matches which function, and where in the exe. Stdlib only. Run: python3 -I tools/shcmatch/byrelease.py ct1|ct2

Reads $SHCWORK/res-<game>/<release>.fn.tsv (sweep.sh) and $SHCWORK/ws-<game>/functions.txt (address and size per function).
Prints:
  1. functions by the set of releases that match them (shows which releases differ in output, not only in count)
  2. match rate per address block of 64 KB, per release (shows whether a block was built by another release)
"""
import os
import sys
from collections import Counter, defaultdict

game = sys.argv[1] if len(sys.argv) > 1 else sys.exit(__doc__)
work = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
res = os.path.join(work, 'res-' + game)
addr = {}
for line in open(os.path.join(work, 'ws-' + game, 'functions.txt')):
    p = line.split()
    if len(p) >= 4 and p[0] == 'F':
        addr[p[3]] = int(p[1], 16)
rel = sorted(f[:-7] for f in os.listdir(res) if f.endswith('.fn.tsv'))
status = defaultdict(dict)          # (file, fn) -> release -> MATCH/differs
for r in rel:
    for line in open(os.path.join(res, r + '.fn.tsv')):
        f, fn, st = line.rstrip('\n').split('\t')
        status[(f, fn)][r] = st
short = {r: r.replace('shc-v', '') for r in rel}
print('functions compared (any release): %d' % len(status))
sets = Counter()
for k, d in status.items():
    ms = tuple(short[r] for r in rel if d.get(r) == 'MATCH')
    sets[ms] += 1
print('\n== which releases match the function (only sets with 1+ release, biggest first)')
for ms, n in sets.most_common():
    if ms:
        print('%6d  %s' % (n, ' '.join(ms)))
print('%6d  (no release matches)' % sets[()])
blk = defaultdict(lambda: defaultdict(lambda: [0, 0]))   # block -> release -> [match, total]
for (f, fn), d in status.items():
    a = addr.get(fn)
    if a is None:
        continue
    b = a >> 16
    for r, st in d.items():
        blk[b][r][1] += 1
        blk[b][r][0] += st == 'MATCH'
print('\n== match%% by 64 KB block of the exe (functions compared; n = count)')
print('block      n  ' + ' '.join('%8s' % short[r] for r in rel))
for b in sorted(blk):
    n = max(v[1] for v in blk[b].values())
    print('%08x %4d  ' % (b << 16, n) + ' '.join('%7.1f%%' % (100.0 * blk[b][r][0] / blk[b][r][1]) if blk[b][r][1] else '%8s' % '-' for r in rel))
