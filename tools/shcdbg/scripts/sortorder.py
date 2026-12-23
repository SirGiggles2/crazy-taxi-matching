# shcdbg script: log the order in which shcmdl.exe 5.1r03 hands the webs to its register sort. Used by tools/shcdbg/allocsim.py.
SORT, PRE = 0x41623C, 0x416241          # before and after the call of the quicksort at 0x417850
COUNT, ARRAY = 0x452688, 0x44A684       # number of webs, array of web pointers; profit is at +8 of a web


def on_start(ctx):
    ctx.bp(SORT, 'in')
    ctx.bp(PRE, 'out')


def on_hit(ctx, addr, label):
    rows = [ctx.u32(ARRAY + 4 * i) for i in range(ctx.u32(COUNT))]
    ctx.log('SORT %s %s' % (label, ' '.join('%08x:%d' % (p, ctx.s32(p + 8)) for p in rows)))
