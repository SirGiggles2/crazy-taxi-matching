#!/usr/bin/env python3
"""Which functions share a Sega source file, from shared literal pools? Stdlib only. Read-only.

Run in WSL from the repo root:  python3 -I tools/shcmatch/poolgroups.py ct1|ct2

SHC writes a file's literal pool after its functions, and several small functions can share one pool at the end
(probe 2026-12-10: US CT2 FUN_0c059908, FUN_0c05990e, FUN_0c059954 and FUN_0c05995e all load from the pool at
0c05a07c-0c05a0b0, after the last of them; our SHC compile of the same five functions also emits one shared pool).
So a pc-relative load (mov.l/mov.w @(disp,pc), mova) from function A to a word past A's end puts A, the word, and
every function in between in one file. Union of those intervals = file groups, like groups.py does with bsr.

Writes $SHCWORK/poolgroups-<game>.tsv:  group  start  end  functions  names...   (only groups of 2 or more)
and prints counts. Use it to build units in Sega's real order (register choice depends on file position, dk-idioms).
"""
import os
import sys

game = sys.argv[1] if len(sys.argv) > 1 and sys.argv[1] in ('ct1', 'ct2') else sys.exit(__doc__)
work = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
ws = os.path.join(work, 'ws-' + game)
base = int(open(os.path.join(ws, 'BASE')).read().split()[0], 16)
exe = open(os.path.join(ws, '1ST_READ.BIN'), 'rb').read()
fns, seen = [], set()
for line in open(os.path.join(ws, 'functions.txt')):
    p = line.split()
    if len(p) >= 4 and p[0] == 'F' and int(p[1], 16) not in seen:
        seen.add(int(p[1], 16))
        fns.append((int(p[1], 16), int(p[2]), p[3]))
fns.sort()

def code_addresses(start, end):
    """Instruction addresses reached from start by following control flow inside [start, end).
    Linear decoding is wrong here: table sizes can include pool data, and pool words decode as fake loads
    (CT1 GetAverageAngle, probe 2026-12-10)."""
    todo, done = [start], set()
    while todo:
        pc = todo.pop()
        while start <= pc < end and pc not in done:
            done.add(pc)
            op = int.from_bytes(exe[pc - base:pc - base + 2], 'little')
            disp8 = op & 0xFF if op & 0x80 == 0 else (op & 0xFF) - 0x100
            disp12 = op & 0xFFF if op & 0x800 == 0 else (op & 0xFFF) - 0x1000
            if op >> 8 in (0x89, 0x8B, 0x8D, 0x8F):     # bt, bf, bt/s, bf/s
                todo.append(pc + 4 + disp8 * 2)
            elif op >> 12 == 0xA or op == 0x000B or op == 0x002B or (op & 0xF0FF) in (0x0023, 0x402B):
                if op >> 12 == 0xA:                     # bra: follow the target
                    todo.append(pc + 4 + disp12 * 2)
                done.add(pc + 2)                        # delay slot, then this path ends
                break
            pc += 2
    return sorted(a for a in done if start <= a < end)


intervals = []
for start, size, name in fns:
    end = start + size
    for pc in code_addresses(start, end):
        op = int.from_bytes(exe[pc - base:pc - base + 2], 'little')
        if op >> 12 == 0xD or op >> 8 == 0xC7:          # mov.l @(disp,pc),Rn / mova @(disp,pc),r0
            target = (pc & ~3) + 4 + (op & 0xFF) * 4
        elif op >> 12 == 0x9:                           # mov.w @(disp,pc),Rn
            target = pc + 4 + (op & 0xFF) * 2
        else:
            continue
        # Only a word past this function's end links files; a word inside it is its own pool.
        if target >= end:
            intervals.append((start, target))

intervals.sort()
merged = []
for a, b in intervals:
    if merged and a <= merged[-1][1]:
        merged[-1][1] = max(merged[-1][1], b)
    else:
        merged.append([a, b])

rows = []
for a, b in merged:
    names = [n for s, _, n in fns if a <= s <= b]
    if len(names) >= 2:
        rows.append((a, b, names))
out = os.path.join(work, f'poolgroups-{game}.tsv')
with open(out, 'w') as f:
    for i, (a, b, names) in enumerate(rows):
        f.write(f'pg_{i}\t{a:08x}\t{b:08x}\t{len(names)}\t' + '\t'.join(names) + '\n')
covered = sum(len(n) for _, _, n in rows)
print(f'{game}: {len(rows)} pool groups of 2+ functions, {covered} of {len(fns)} functions; wrote {out}')
