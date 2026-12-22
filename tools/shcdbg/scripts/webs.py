# shcdbg script: turn on the register allocator's own printout in shcmdl.exe 5.1r03 (bit 2 of the byte at 0x449c67).
# Used by tools/shcdbg/webs.py. The printout goes to the compiler's stdout.
FLAG, TEST = 0x449C67, 0x403C21          # TEST: `test byte [FLAG],3`, before the first use


def on_start(ctx):
    if ctx.read(TEST, 7) != bytes.fromhex('f605679c440003'):
        ctx.log('[webs] not shcmdl.exe 5.1r03: use --exe shcmdl.exe --release shc-v5.1r03')
        ctx.stop()
        return
    ctx.bp(TEST, 'webs')


def on_hit(ctx, addr, label):
    ctx.write(FLAG, bytes([ctx.u8(FLAG) | 2]))
    ctx.unbp(addr)
