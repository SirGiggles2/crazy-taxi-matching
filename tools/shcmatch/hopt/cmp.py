"""Compare sweep outputs with a baseline, per region.
usage: python3 -I cmp.py <ws dir> <base.tsv> <setting.tsv>... [--list NAME]
Per region: functions scored in both, zero in base, zero in setting, gained (0 now, >0 before), lost, total score delta,
better / worse counts. Regions: game 0C010000-0C079FFF, nl 0C07A000-0C07FFFF, hi 0C080000 and up."""
import sys, os, collections
args = sys.argv[1:]
lst = None
if '--list' in args:
    i = args.index('--list'); lst = args[i + 1]; del args[i:i + 2]
ws, basef, sets = args[0], args[1], args[2:]
addr = {}
for l in open(os.path.join(ws, 'functions.txt')):
    p = l.split()
    if len(p) >= 4 and p[0] == 'F':
        addr[p[3]] = int(p[1], 16)
def reg(a):
    return 'game' if a < 0x0C07A000 else 'nl' if a < 0x0C080000 else 'hi'
def load(f):
    d = {}
    for l in open(f):
        p = l.rstrip('\n').split('\t')
        if len(p) == 3:
            d[(p[0], p[1])] = int(p[2])
    return d
B = load(basef)
print('%-14s %-5s %5s %5s %5s %6s %5s %8s %6s %6s' % ('setting', 'reg', 'n', 'z0', 'z1', 'gain', 'lost', 'dscore', 'better', 'worse'))
for s in sets:
    D = load(s)
    name = os.path.basename(s)[:-4]
    st = collections.defaultdict(collections.Counter)
    for k, v in D.items():
        if k not in B:
            continue
        r = reg(addr.get(k[1], 0)); b = B[k]
        c = st[r]
        c['n'] += 1; c['z0'] += b == 0; c['z1'] += v == 0
        c['gain'] += v == 0 and b > 0; c['lost'] += b == 0 and v > 0
        c['d'] += v - b; c['better'] += v < b; c['worse'] += v > b
        if lst == name and (v == 0) != (b == 0):
            print('   %s %s %08x base %d now %d' % (k[0], k[1], addr.get(k[1], 0), b, v))
    missing = sum(1 for k in B if k not in D)
    for r in ('game', 'nl', 'hi', 'ALL'):
        c = st[r] if r != 'ALL' else sum(st.values(), collections.Counter())
        print('%-14s %-5s %5d %5d %5d %6d %5d %8d %6d %6d' % (name, r, c['n'], c['z0'], c['z1'], c['gain'], c['lost'], c['d'], c['better'], c['worse']) + ('   (missing vs base: %d)' % missing if r == 'ALL' else ''))
