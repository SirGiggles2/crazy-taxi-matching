"""Compile one ws-ct2 source and compare one function's whole span (code + fill + pool, up to the next function) with retail.
usage (inside a ws-ct2 copy with .env): python3 -I poolprobe.py <src.c> <function> <asm|obj> [extra shc flags...]
asm: shc -code=asm, then asmsh (the ct2-us build's path). obj: shc -code=machinecode (SHC's own object writer).
Links the object twice, at P=0E100000 with imports at 0DEAD000 and at P=0E200000 with imports at 0DEB0000;
bytes that differ between the two links are relocated address words and are masked (shown as 'reloc').
The link start is 32-aligned, so a 32-byte .ALIGN in the object lands on 32 in the image only if the function's
offset in P has the same value mod 32 as its retail address; the script prints both.
Span in ours: the function's symbol to the next function symbol in the map. Span in retail: its address to the
next function in functions.txt."""
import os, re, subprocess, sys, shutil, bisect
src, fn, mode, extra = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]
sdk = next(re.match(r'\s*SDK_PATH="?([^"\n]+)"?', l).group(1) for l in open('.env') if re.match(r'\s*SDK_PATH=', l))
T = os.path.join(sdk, 'bin'); TW = 'Z:' + T.replace('/', '\\')
tool = lambda n: next(os.path.join(T, x) for x in os.listdir(T) if x.lower() == n)
W = 'build/pp_' + fn; WB = W.replace('/', '\\')
shutil.rmtree(W, ignore_errors=True); os.makedirs(W + '/tmp')
shutil.copy(src, W + '/u.c')
env = dict(os.environ, SHC_LIB=TW, SHC_INC=TW, SHC_TMP=WB + '\\tmp')
FL = [f for f in open('tools/1-2-baseline/shc_flags.txt').read().split() if not f.startswith('-include=')] + ['-include=src']
F = {}
for l in open('functions.txt'):
    p = l.split()
    if len(p) >= 4 and p[0] == 'F':
        F[p[3]] = int(p[1], 16)
starts = sorted(set(F.values()))
exe = open('1ST_READ.BIN', 'rb').read(); base = int(open('BASE').read().strip(), 16)
run = lambda a: subprocess.run(a, env=env, capture_output=True, text=True, errors='replace')
r = run(['wibo', tool('shc.exe'), WB + '\\u.c', '-code=asm', '-object=' + WB + '\\u.s', *FL, *extra])
if not os.path.exists(W + '/u.s'): sys.exit(r.stdout + r.stderr)
if mode == 'asm':
    run(['wibo', tool('asmsh.exe'), WB + '\\u.s', '-object=' + WB + '\\u.obj', '-cpu=sh4', '-endian=little'])
else:
    run(['wibo', tool('shc.exe'), WB + '\\u.c', '-code=machinecode', '-object=' + WB + '\\u.obj', *FL, *extra])
if not os.path.exists(W + '/u.obj'): sys.exit('no object')
text = open(W + '/u.s', errors='replace').read()
imports = sorted(set(re.findall(r'\.IMPORT\s+(\w+)', text)))
def link(start, imp):
    for f in ('u.elf', 'u.bin', 'u.map'):
        if os.path.exists(W + '/' + f): os.remove(W + '/' + f)
    open(W + '/u.sub', 'w').write('\n'.join(['elf', 'start P(%08X)' % start, 'output ' + WB + '\\u.elf', 'print ' + WB + '\\u.map', 'input ' + WB + '\\u.obj'] +
                                          ['define %s(%08X)' % (n, imp + 4 * i) for i, n in enumerate(imports)] + ['exit']) + '\n')
    run(['wibo', tool('lnk.exe'), '-subcommand=' + WB + '\\u.sub'])
    run(['wibo', tool('elf2bin.exe'), '-s', '%08X' % start, WB + '\\u.elf', WB + '\\u.bin'])
    syms = {m_[0]: int(m_[1], 16) - start for m_ in re.findall(r'(_\w+)\s*\n?\s*H\'([0-9A-Fa-f]{8})', open(W + '/u.map', errors='replace').read())}
    return open(W + '/u.bin', 'rb').read(), syms
b1, s1 = link(0x0E100000, 0x0DEAD000)
b2, s2 = link(0x0E200000, 0x0DEB0000)
off = s1['_' + fn]
names = re.findall(r'^(_\w+):\s*; function:', text, re.M)
offs = sorted(set(v for k, v in s1.items() if k in names))
k = bisect.bisect_right(offs, off)
oend = offs[k] if k < len(offs) else len(b1)
ra = F[fn]
k2 = bisect.bisect_right(starts, ra)
rend = starts[k2] if k2 < len(starts) else ra + (oend - off)
print('%s [%s %s]: ours offset 0x%x (mod 32 = %d), span %d bytes; retail %08x (mod 32 = %d), span %d bytes' % (fn, mode, ' '.join(extra) or '-', off, off % 32, oend - off, ra, ra % 32, rend - ra))
mine = b1[off:oend]; mine2 = b2[off:oend]
orig = exe[ra - base: ra - base + max(rend - ra, oend - off)]
n = min(len(mine), len(orig))
diff = reloc = 0
out = []
for j in range(0, n, 2):
    if mine[j:j + 2] != mine2[j:j + 2]:
        reloc += 1; continue
    if mine[j:j + 2] != orig[j:j + 2]:
        diff += 1
        if len(out) < 12: out.append('   +%03x ours %s retail %s' % (j, mine[j:j + 2].hex(' '), orig[j:j + 2].hex(' ')))
print('\n'.join(out))
print('  half-words compared %d, relocated (masked) %d, differing %d, span lengths %s' % (n // 2, reloc, diff, 'equal' if oend - off == rend - ra else 'DIFFER'))
print('  ours tail  :', mine[-24:].hex(' '))
print('  retail tail:', exe[rend - base - 24: rend - base].hex(' '))
print('  VERDICT', 'EXACT' if diff == 0 and oend - off == rend - ra else 'DIFF')
shutil.rmtree(W, ignore_errors=True)
