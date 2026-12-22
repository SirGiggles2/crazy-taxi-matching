#!/usr/bin/env python3
"""Get a new @unit file ready to link: python3 tools/shcmatch/addunit.py ct2-us/src/ct2_<start>.c   (repo root)

Adds what the build needs and nothing else: a symbols.txt line for every D_<us address> global the file names, a boundary row in
functions.txt for each end of the code and @data ranges that has none, and a fresh asm/ split. Then run: cd ct2-us && bash build.sh
"""
import os, re, subprocess, sys

src = os.path.abspath(sys.argv[1]); root = os.path.dirname(os.path.dirname(src)); os.chdir(root)
text = open(src, encoding='latin1').read()
head = re.match(r'\s*/\*\s*@unit\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})(?:.*?@data\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8}))?', text.split('\n')[0])
if not head:
    sys.exit('[ERROR] line 1 must be /* @unit <start>-<end> [@data <start>-<end>] [options] */')
sym = open('symbols.txt').read()
known = {l.split()[1] for l in sym.splitlines() if len(l.split()) > 1 and l[0] != '#'}
new = sorted({'%s D_%s' % (a.upper(), a) for a in re.findall(r'\bD_(0c[0-9a-f]{6})\b', text) if 'D_' + a not in known})
if new:
    open('symbols.txt', 'a', newline='\n').write(('' if sym.endswith('\n') else '\n') + '\n'.join(new) + '\n')
lines = open('functions.txt').read().splitlines()
have = {l.split()[1] for l in lines if l[:2] in ('F ', 'D ')}
rows = ['D %s 0 data_%s' % (a, a) for a in (x.lower() for x in head.groups() if x) if a not in have]
top, body = [l for l in lines if l[:2] not in ('F ', 'D ')], [l for l in lines if l[:2] in ('F ', 'D ')] + rows
open('functions.txt', 'w', newline='\n').write('\n'.join(top + sorted(body, key=lambda l: l.split()[1])) + '\n')
subprocess.run([sys.executable, 'tools/1-2-baseline/split_asm.py', '1ST_READ.BIN', open('BASE').read().strip(), 'functions.txt', '.'], check=True)
print('symbols added: %d | boundary rows added: %d' % (len(new), len(rows)))
