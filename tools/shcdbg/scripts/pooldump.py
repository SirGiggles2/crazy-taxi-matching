# shcdbg script: show where SHC puts each literal pool, and by how many bytes. Any release (5.0r10-5.1r13).
#
#   python3 -I tools/shcdbg/shcdbg.py --exe shcpep.exe --script tools/shcdbg/scripts/pooldump.py --compile t.c
#
# Probed 2026-12-10 on 5.1r03 and 5.1r13 (docs/findings/shc-debugger.md); sigs.py finds the addresses in each release.
#   At every unconditional branch (RTS, BRA, JMP, BRAF; one check each, in .s order) the peephole stage tests
#       sum = pending code + pending literals + this block's code and literals (+ a small extra)
#       sum > limit, limit = 0x3fc - 0x30 = 972, or 0x1fe - 0x30 = 462 while a MOV.W literal is pending.
#   Over: the pending pool goes out after the previous branch and counting starts again.
#   Pending literals start at 0x400 in a new file, so check 1 always "dumps" an empty pool.
#   A literal used by two functions counts in each.
# Output: one line per check with the branch it belongs to (function and .s line), sum, limit and margin.
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import sigs  # noqa: E402


def on_start(ctx):
    a = sigs.pooldump(ctx.exe)
    if not a:
        ctx.log('[pooldump] no pool check found in %s (sigs.py); this release is not supported' % ctx.exe)
        ctx.stop()
        return
    ctx.vars.update(a=a, rows=[])
    ctx.bp(a['CMP'], 'check')
    ctx.bp(a['DUMP'], 'dump')
    ctx.bp(a['KEEP'], 'keep')


def on_hit(ctx, addr, label):
    a, rows = ctx.vars['a'], ctx.vars['rows']
    if label == 'check':
        total = ctx.regs[a['SUM']]
        code, lit = ctx.s32(a['PCODE']), ctx.s32(a['PLIT'])
        word = ctx.u8(a['W1']) == 1 or ctx.u8(a['W2']) == 1
        rows.append(dict(own=total - code - lit, code=code, lit=lit, sum=total, limit=ctx.regs[a['LIMIT']],
                         word=word, act='?'))
    elif rows:
        rows[-1]['act'] = 'DUMP' if label == 'dump' else 'keep'


def branches():
    """The unconditional branches of the .s in order: (line number, function). With `--` (no --compile) set
    SHCDBG_S to the -object= path."""
    out, fn = [], '?'
    try:
        with open(os.environ.get('SHCDBG_S', 'u.s'), encoding='latin-1') as f:   # SHCDBG_S: the .s in -- mode
            lines = f.read().splitlines()
    except OSError:
        return out
    for i, line in enumerate(lines, 1):
        if line.startswith('_') and ':' in line:
            fn = line.split(':')[0][1:]
        parts = line.split()
        if parts and parts[0] in ('RTS', 'BRA', 'JMP', 'BRAF') and line.startswith(' '):
            out.append((i, fn))
    return out


def on_end(ctx):
    rows = ctx.vars.get('rows', [])
    if not rows:
        return
    br = branches()
    if br and len(br) != len(rows):
        ctx.log('[pooldump] note: %d checks but %d branches in u.s; the names below may be off' % (len(rows), len(br)))
    ctx.log('[pooldump] check  branch(.s line, function)        pend_code pend_lit  own   sum limit margin  result')
    for n, row in enumerate(rows, 1):
        where = '%5d %-26s' % br[n - 1] if n <= len(br) else '%5s %-26s' % ('?', '?')
        res = row['act']
        if res == 'DUMP':
            res = 'empty start' if n == 1 else 'DUMP: pool goes after branch %d' % (n - 1)
        ctx.log('[pooldump] %5d  %s %9d %8d %4d %5d %5d %6d  %s%s' % (
            n, where, row['code'], row['lit'], row['own'], row['sum'], row['limit'], row['limit'] - row['sum'], res,
            '  (MOV.W pending)' if row['word'] else ''))
