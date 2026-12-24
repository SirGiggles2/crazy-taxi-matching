# shcdbg script: log the order in which shcmdl.exe 5.1r03 or 5.1r01 hands the webs to its register sort. Used by tools/shcdbg/allocsim.py.
# The sort is the same code in both (r03 0x417850, r01 0x417620), compared instruction by instruction on 2026-12-23.
PLACES = ((0x41623C, 0x417850, 0x452688, 0x44A684), (0x41600D, 0x417620, 0x452678, 0x44A674),
          (0x4052CC, 0x4068A0, 0x4485E8, 0x4405E4), (0x405ECC, 0x4074E0, 0x4485D8, 0x4405D4))      # 5.1r03, 5.1r01, 5.0r28, 5.0r32: call, sort, number of webs, web pointers
COUNT = ARRAY = None                                        # profit is at +8 of a web


def on_start(ctx):
    global COUNT, ARRAY
    for call, sort, count, array in PLACES:
        if ctx.read(call, 5) == b'\xe8' + (sort - call - 5).to_bytes(4, 'little', signed=True):
            COUNT, ARRAY = count, array
            ctx.bp(call, 'in')
            ctx.bp(call + 5, 'out')
            return
    ctx.log('[sortorder] not shcmdl.exe 5.1r03, 5.1r01, 5.0r28 or 5.0r32')
    ctx.stop()


def on_hit(ctx, addr, label):
    rows = [ctx.u32(ARRAY + 4 * i) for i in range(ctx.u32(COUNT))]
    ctx.log('SORT %s %s' % (label, ' '.join('%08x:%d' % (p, ctx.s32(p + 8)) for p in rows)))
