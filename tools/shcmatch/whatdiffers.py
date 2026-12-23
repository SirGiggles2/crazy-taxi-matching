#!/usr/bin/env python3
"""After a build that says DIFFERS: every 32-bit word that is wrong.  python3 tools/shcmatch/whatdiffers.py ct1-us|ct2-us"""
import glob, os, struct, sys

if len(sys.argv) != 2: sys.exit('[ERROR] name the game: whatdiffers.py ct1-us or ct2-us')
os.chdir(sys.argv[1])
new = [f for f in glob.glob('src/*.c') + ['functions.txt', 'symbols.txt'] if os.path.getmtime(f) > os.path.getmtime('build/out.bin')]
if new: print('[WARN] build/out.bin is older than %s%s: did the last build fail?' % (new[0], ' and %d more' % (len(new) - 1) if len(new) > 1 else ''))
ours, sega = open('build/out.bin', 'rb').read(), open('1ST_READ.BIN', 'rb').read()
names = {int(p[1], 16): p[3] for p in (l.split() for l in open('functions.txt')) if len(p) > 3 and p[0] in 'FD'}
base = int(open('BASE').read().strip(), 16)
bad = sorted({i & ~3 for i in range(min(len(ours), len(sega))) if ours[i] != sega[i]})
print('sizes %d and %d, words that differ: %d' % (len(ours), len(sega), len(bad)))
for w in bad[:60]:
    a, b = struct.unpack_from('<I', ours, w)[0], struct.unpack_from('<I', sega, w)[0]
    print('%08X ours %08X sega %08X  %s | %s' % (w + base, a, b, names.get(a, ''), names.get(b, '')))
if len(bad) > 60:
    print('... and %d more' % (len(bad) - 60))
if len(bad) and all(struct.unpack_from('<I', ours, w)[0] >> 16 == 0xEEEE for w in bad):
    print('Only pool gaps (EEEE) are left: add +res00 to line 1, before any -option.')
