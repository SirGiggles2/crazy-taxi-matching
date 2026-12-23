# shcdbg script: turn on the register allocator's own printout in shcmdl.exe 5.1r03 or 5.1r01 (bit 2 of one byte, FLAG).
# Used by tools/shcdbg/webs.py. The printout goes to the compiler's stdout.
PLACES = ((0x403C21, 0x449C67), (0x403BE1, 0x449C57))      # TEST, FLAG in 5.1r03 and 5.1r01. TEST: `test byte [FLAG],3`, before the first use
FLAG = None


def on_start(ctx):
    global FLAG
    for test, flag in PLACES:
        if ctx.read(test, 7) == b'\xf6\x05' + flag.to_bytes(4, 'little') + b'\x03':
            FLAG = flag
            ctx.bp(test, 'webs')
            return
    ctx.log('[webs] not shcmdl.exe 5.1r03 or 5.1r01: use --exe shcmdl.exe --release shc-v5.1r03')
    ctx.stop()


def on_hit(ctx, addr, label):
    ctx.write(FLAG, bytes([ctx.u8(FLAG) | 2]))
    ctx.unbp(addr)
