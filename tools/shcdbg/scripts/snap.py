# shcdbg script: when the stage named by --exe starts, copy SHC_TMP's whole tree to $SNAP_DEST (that stage's inputs).
# SHC 5.1r13 writes into a subfolder (tmp/SHCxxxx); 5.1r03 writes into tmp itself.
import os, shutil


def on_start(ctx):
    src = os.environ['SHC_TMP'].replace('\\', '/')
    dest = os.environ['SNAP_DEST']
    shutil.copytree(src, dest, dirs_exist_ok=True)
    n = sum(len(fs) for _, _, fs in os.walk(dest))
    ctx.log('[snap] %s: %d files from %s -> %s' % (os.path.basename(ctx.exe), n, src, dest))
