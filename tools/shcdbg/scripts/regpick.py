# shcdbg script: show every general-register pick SHC's shcgen.exe makes, and why. Any release (5.0r10-5.1r13).
#
#   python3 -I tools/shcdbg/shcdbg.py --script tools/shcdbg/scripts/regpick.py --compile t.c [--release shc-v5.1r13]
#
# Probed 2026-12-10 on 5.1r03 and 5.1r13 (docs/findings/shc-debugger.md); sigs.py finds the addresses in each release.
#   The picker tries R4..R14, then R3, R2, R1, R0. For each it asks CLASS(reg, busy, table) for a class; the lowest
#   class wins, the first one tried on a tie. For R0..R3 not busy: 2, or 4 if the register is live; then +1 if
#   reg == LAST, else +1 if bit reg is set in AVOID.
#   LAST  = byte: the register the picker returned last. Reset to 0xff at each function start.
#   AVOID = word: R0..R3 the previous function with register picks left in its tables. It carries from one function
#           to the next, so it is why the register depends on file position.
# FR picks use the same class function with table FPTABLE; they are skipped (general registers only).
# Output: per pick, the classes of R0..R3 and the result (the new LAST); every change of AVOID with its code address.
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import sigs  # noqa: E402


def on_start(ctx):
    a = sigs.regpick(ctx.exe)
    if not a:
        ctx.log('[regpick] no register picker found in %s (sigs.py); this release is not supported' % ctx.exe)
        ctx.stop()
        return
    ctx.vars.update(a=a, n=0, cls={}, avoid=ctx.u16(a['AVOID']), last=ctx.u8(a['LAST']), open=False)
    ctx.bp(a['CLASS'], 'class')
    ctx.vars['last_slot'] = ctx.watch(a['LAST'], 1, 'w')   # a user --watch may hold slot 0
    ctx.watch(a['AVOID'], 2, 'w')
    ctx.log('[regpick] %s: class fn %08x LAST %08x AVOID %08x' % (os.path.basename(ctx.exe), a['CLASS'], a['LAST'],
                                                                 a['AVOID']))


def reg(v):
    return 'R%d' % v if v < 16 else '%02x' % v


def on_hit(ctx, addr, label):
    v = ctx.vars
    if label == 'class':
        if ctx.arg(2) == v['a']['FPTABLE']:      # the FR picker shares the class fn (table 3rd arg); skip its picks
            return
        r = ctx.arg(0) & 0xffff
        if not v['open']:
            v.update(open=True, n=v['n'] + 1, cls={})
            ctx.log('[pick %d] busy=%04x LAST=%s AVOID=%04x' % (v['n'], ctx.arg(1) & 0xffff, reg(ctx.u8(v['a']['LAST'])),
                                                                ctx.u16(v['a']['AVOID'])))
        v['reg'] = r
        ret = ctx.u32(ctx.regs['esp'])
        v['ret'] = ret
        ctx.bp(ret, 'class-ret')
    elif label == 'class-ret':
        ctx.unbp(addr)
        if v.get('reg', 99) <= 3:
            v['cls'][v['reg']] = ctx.regs['eax'] & 0xffff


def on_watch(ctx, slot, addr, eip):
    v = ctx.vars
    last, avoid = ctx.u8(v['a']['LAST']), ctx.u16(v['a']['AVOID'])
    wrote_last = slot == v['last_slot']
    v['last'] = last
    if wrote_last and v['open'] and last < 16:          # the picker stores its result even when unchanged
        cls = ' '.join('R%d:%d' % kv for kv in sorted(v['cls'].items()))
        ctx.log('[pick %d]   classes %s  -> %s' % (v['n'], cls or '(none)', reg(last)))
        v['open'] = False
    if avoid != v['avoid']:
        v['avoid'] = avoid
        ctx.log('[state] AVOID=%04x  set at %08x callers %s' % (
            avoid, eip, ' '.join('%08x' % w for _, w in ctx.callers(hi=0x450000)[:3])))
