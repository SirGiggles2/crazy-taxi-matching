#!/usr/bin/env python3
"""List functions whose original code calls SHC's struct-copy runtime (_quick_mvn, _quick_odd_mvn, _quick_evn_mvn).

Such a call is a C struct assignment in Sega's source: r0 = byte count, r1 = destination, r2 = source
(docs/findings/ghidra-pilot.md). Generated C usually unrolls it, so these functions are cheap matches.

Run in WSL from the repo root:  python3 -I tools/shcmatch/qmvnscan.py ct1|ct2 [--helper <hexaddr>=<name> ...]
Reads $SHCWORK/ws-<game>/1ST_READ.BIN, BASE and functions.txt. Read-only.
Helpers come from functions.txt by name, or from --helper. Both workspace tables name all four helpers
(CT2's from tools/shcmatch/ct2-pinned.txt, added by workspace.sh; 2026-12-10).
_slow_mvn is matched by name too; its register use is not checked yet. Prints, tab separated:
    function  address  helper  r0  r1  r2
r0/r1/r2 are values loaded by mov.l/mov.w from the pool or mov #imm and known on every path followed to the call.
'-' means unknown (a register copy, the stack, a parameter, or a conflicting value): read shdis.py --func.
The scan follows direct branches and stops at computed jumps.
Negative values print in decimal.
"""
import os
from pathlib import Path
import runpy
import struct
import sys

HELPERS = ('_quick_mvn', '_quick_odd_mvn', '_quick_evn_mvn', '_slow_mvn')
CALLS = {'bsr', 'jsr', 'bsrf'}
CONDITIONAL = {'bt', 'bf', 'bt/s', 'bf/s'}
JUMPS = {'bra', 'braf', 'jmp'}
RETURNS = {'rts', 'rte'}
DELAYED = CALLS | JUMPS | RETURNS | {'bt/s', 'bf/s'}
STOP = {'.word', 'sleep', 'trapa'}
INVALID_IN_SLOT = DELAYED | CONDITIONAL | STOP | {'mova'}


def load_decoder(game):
    root = Path(__file__).resolve().parents[2]
    path = 'crazy-taxi-decomp/tools/sim/shdis.py' if game == 'ct1' else 'ct2-us/tools/shdis.py'
    return runpy.run_path(str(root / path))['decode']


def written(op):
    """General registers an instruction may write, other than by the tracked literal loads."""
    hi, n, m, lo = op >> 12, (op >> 8) & 15, (op >> 4) & 15, op & 15
    if hi in (0x5, 0x6, 0x7):  # mov.l @(d,Rm),Rn; mov/ext/neg/not/swap/@Rm+; add #imm
        return {n, m} if hi == 0x6 and lo in (4, 5, 6) else {n}
    if hi == 0x3:  # arithmetic; comparisons and multiply do not write Rn
        return set() if lo in (0, 2, 3, 5, 6, 7, 13) else {n}
    if hi == 0x2:  # stores; @-Rn and and/or/xor/xtrct write Rn
        return {n} if lo in (4, 5, 6, 9, 10, 11, 13) else set()
    if hi == 0x4:
        if (op & 0xFF) in (0x07, 0x0E):  # loading SR can switch register banks
            return set(range(8)) | {n}
        return {n, m} if lo == 15 else {n}  # mac.w @Rm+,@Rn+; shifts, dt, pre/post update, ...
    if hi == 0x0:
        if lo == 15:  # mac.l @Rm+,@Rn+
            return {n, m}
        if lo in (2, 10, 12, 13, 14) or (op & 0xFF) == 0x29:  # stc, sts, indexed loads, movt
            return {n}
    if hi == 0x8 and n in (4, 5):  # @(disp,Rm) loads
        return {0}
    if hi == 0xC and n in (4, 5, 6, 7, 9, 10, 11):  # @(disp,GBR) loads, mova, logical immediates
        return {0}
    if hi == 0xF:  # fmov.s @Rm+ / FRm,@-Rn update a general register
        return {m} if lo == 9 else ({n} if lo == 11 else set())
    return set()


def scan_function(exe, base, start, size, helpers, decode):
    """Yield proven helper targets and their known input registers, in call-site order."""
    image_end = base + len(exe)
    end = min(start + size, image_end)
    if not (base <= start and start % 2 == 0 and start + 2 <= end):
        return

    def instruction(pc):
        op = struct.unpack_from('<H', exe, pc - base)[0]
        text, pool, pool_size, target = decode(op, pc)
        return op, text.split(maxsplit=1)[0], pool, pool_size, target

    def step(insn, regs):
        op, _, pool, pool_size, _ = insn
        n = (op >> 8) & 15
        if pool is not None:
            if base <= pool and pool + pool_size <= image_end:
                regs[n] = struct.unpack_from('<I' if pool_size == 4 else '<h', exe, pool - base)[0]
            else:
                regs.pop(n, None)
        elif op >> 12 == 0xE:  # mov #imm,Rn
            imm = op & 0xFF
            regs[n] = imm - 256 if imm & 0x80 else imm
        else:
            for register in written(op):
                regs.pop(register, None)

    def transfer(pc, regs):
        op, kind, _, _, dest = insn = instruction(pc)
        if kind in STOP:
            return None
        after = regs.copy()
        if kind in {'bsrf', 'jsr'}:
            dest = regs.get((op >> 8) & 15)
            if dest is not None and kind == 'bsrf':
                dest = (pc + 4 + dest) & 0xFFFFFFFF
        if kind in DELAYED:
            if pc + 4 > end:
                return None
            slot = instruction(pc + 2)
            if slot[1] in INVALID_IN_SLOT or slot[2] is not None:
                return None
            step(slot, after)
            return kind, dest, pc + 4, after
        if kind not in CONDITIONAL:
            step(insn, after)
        return kind, dest, pc + 2, after

    incoming = {start: {}}
    pending = [start]

    def propagate(pc, regs):
        if pc is None or not (start <= pc and pc % 2 == 0 and pc + 2 <= end):
            return
        previous = incoming.get(pc)
        if previous is not None:
            regs = {r: value for r, value in previous.items() if regs.get(r) == value}
        if regs != previous:
            incoming[pc] = regs
            pending.append(pc)

    while pending:
        pc = pending.pop()
        result = transfer(pc, incoming[pc])
        if result is None:
            continue
        kind, dest, next_pc, after = result
        if kind == 'bra' or kind in CONDITIONAL:
            propagate(dest, after)
        if kind not in JUMPS | RETURNS:
            propagate(next_pc, {} if kind in CALLS else after)

    # Report after all predecessors have had a chance to invalidate a register value.
    for pc in sorted(incoming):
        result = transfer(pc, incoming[pc])
        if result is not None:
            kind, dest, _, regs = result
            if kind in CALLS and dest in helpers:
                yield helpers[dest], regs


def show(regs, r):
    if r not in regs:
        return '-'
    value = regs[r]
    return str(value) if value < 0 else '0x%x' % value


def main():
    args = sys.argv[1:]
    extra = {}
    while '--helper' in args:
        i = args.index('--helper')
        a, _, n = args[i + 1].partition('=')
        extra[int(a, 16)] = n
        del args[i:i + 2]
    if len(args) != 1 or args[0] not in ('ct1', 'ct2'):
        sys.exit(__doc__)
    ws = os.path.join(os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work')), 'ws-' + args[0])
    exe = open(os.path.join(ws, '1ST_READ.BIN'), 'rb').read()
    base = int(open(os.path.join(ws, 'BASE')).read().split()[0], 16)
    funcs = []
    for line in open(os.path.join(ws, 'functions.txt')):
        p = line.split()
        if len(p) >= 4 and p[0] == 'F':
            funcs.append((int(p[1], 16), int(p[2]), p[3]))
    helper_addr = {a: n for a, s, n in funcs if n in HELPERS}
    helper_addr.update(extra)
    if not helper_addr:
        sys.exit('no _quick_*mvn helpers named in functions.txt')

    decode = load_decoder(args[0])
    hits = 0
    for start, size, name in funcs:
        if name in HELPERS or start in helper_addr:
            continue
        for helper, regs in scan_function(exe, base, start, size, helper_addr, decode):
            print('\t'.join([name, '%08x' % start, helper, show(regs, 0), show(regs, 1), show(regs, 2)]))
            hits += 1
    print('# %d calls to struct-copy helpers' % hits, file=sys.stderr)


if __name__ == '__main__':
    main()
