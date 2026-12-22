"""GCC compile_link for tools/equiv.py: KallistiOS sh-elf-gcc in place of the SDK's shc/lnk/elf2bin (ROADMAP M1).

    EQUIV_CC=gcc python3 tools/equiv.py src/<file>.c [function ...]      (or: python3 tools/equiv.py --gcc ...)

Same contract as equiv.compile_link: (code bytes linked at SCRATCH, {'_name': address}), or (None, [undefined names]).
Runs where the toolchain is (WSL / Linux): sh-elf-gcc from $SH_ELF_BIN, default ~/dc/toolchains/sh-elf/bin.

Flags: the set docs/findings/gcc-switch.md proved on carSpeedGripScale (sections 1-2) plus -fno-ipa-ra (ROADMAP M1, "use
-fno-ipa-ra and no LTO until proven safe"). shc_builtins.h (next to this file, copied from tools/usport) is force-included: it
turns the C's `_builtin_*` shc intrinsics into the SH-4 instructions shc emits. EQUIV_GCC_EXTRA appends flags (an experiment such
as -ffp-contract=fast; the set's -ffp-contract=on, fusing a*b+c only inside one expression, is chosen by the sweep in
tools/sim/README.md).

Link: sh-elf-gcc -nostdlib -Wl,-N -Wl,-Ttext=SCRATCH <obj> <defines.ld> ../../runtime/shc_div.S -lc -lgcc. Only the names the object leaves undefined
(sh-elf-nm -u) are given a game address, as `_name = 0x...;` lines in a linker-script file (no command-line length limit).
GCC's own helpers (C names starting `__`: ___movmemSI12_i4...) are left to libgcc, except the two division helpers, which
runtime/shc_div.S gives the shc runtime's results: they then lie in the
compiled code's range, where equiv.py runs them (helpers()), as it runs shc's _divls on the original's side.
"""
import os
import re
import shutil
import subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
BIN = os.path.expanduser(os.environ.get('SH_ELF_BIN', '~/dc/toolchains/sh-elf/bin'))
FLAGS = ['-ml', '-m4-single-only', '-mrenesas', '-mnomacsave', '-Os', '-std=gnu99', '-ffreestanding', '-fno-builtin',
         '-fno-strict-aliasing', '-fwrapv', '-fno-tree-loop-distribute-patterns', '-fno-math-errno', '-fno-common',
         '-fno-ipa-ra', '-ffp-contract=on']
HEADER = os.path.join(HERE, 'shc_builtins.h')
# [divzero 2026-11-29] runtime/shc_div.S: ___sdivsi3_i4i / ___udivsi3_i4i with the US shc _divls / _divlu results (divisor 0:
# 0x44E stored at 0C2CD2F8, r0 = 0; libgcc's faults on an unaligned table read). Linked before -lgcc, so it replaces libgcc's.
# EQUIV_GCC_RUNTIME='' links libgcc's helpers instead (the M1 baseline).
RUNTIME = os.environ.get('EQUIV_GCC_RUNTIME', os.path.join(HERE, '..', '..', 'runtime', 'shc_div.S'))


def flags():
    return FLAGS + os.environ.get('EQUIV_GCC_EXTRA', '').split()


def tool(name):
    return os.path.join(BIN, 'sh-elf-' + name)


def version():
    r = subprocess.run([tool('gcc'), '--version'], capture_output=True, text=True)
    return r.stdout.splitlines()[0] if r.returncode == 0 else '(no sh-elf-gcc at %s)' % BIN


IMPLICIT = ('memcpy', 'memset', 'memmove', 'memcmp')     # GCC may call these itself in freestanding code (a struct copy)


def compile_link(cfile, defines, scratch, stem, work='build/equiv-gcc'):
    """cfile: the C to build; defines: {'_name': address} the game provides; scratch: the link address.

    GCC calls memcpy / memset on its own (a 16-byte struct assignment at -Os: hand_c.c FUN_0c031460), where shc copied inline.
    Those calls are the compiler's, like ___movmemSI12_i4: they must run, not be compared as calls out. The C's own calls to
    the same names are calls out of the original too. So the C's names are renamed (-Dmemcpy=game_memcpy, only when the unit
    uses the name and does not define it) and linked at the game's address, and GCC's calls resolve to newlib's memcpy from
    the toolchain's m4-single-only libc.a, which lies in the compiled code and runs (equiv.py helpers())."""
    os.makedirs(work, exist_ok=True)
    src, obj, ld, elf, out = (os.path.join(work, stem + x) for x in ('.c', '.o', '.ld', '.elf', '.bin'))
    shutil.copyfile(cfile, src)
    renames = [n for n in IMPLICIT if '_' + n in defines]
    defines = dict({k: v for k, v in defines.items() if k[1:] not in renames}, **{'_game_' + n: defines['_' + n] for n in renames})
    try:
        r = subprocess.run([tool('gcc')] + flags() + ['-D%s=game_%s' % (n, n) for n in renames] +
                           ['-include', HEADER, '-c', src, '-o', obj], capture_output=True, text=True)
        if r.returncode:
            return None, ['(compile failed: %s)' % (r.stderr.strip().splitlines() or ['?'])[-1][:300]], r.stderr
        r = subprocess.run([tool('nm'), '-u', obj], capture_output=True, text=True)
        undef = [l.split()[-1] for l in r.stdout.splitlines() if l.strip()]
        lines, missing = [], []
        for s in undef:
            if s.startswith('___') or (s[1:] in IMPLICIT and s not in defines):
                continue                          # a GCC helper (C name __x): libgcc's; GCC's own memcpy...: libc's
            if s in defines:
                lines.append('%s = 0x%08X;' % (s, defines[s]))
            else:
                missing.append(s[1:] if s.startswith('_') else s)
        if missing:
            return None, sorted(missing), ''
        open(ld, 'w').write('\n'.join(lines) + '\n')
        r = subprocess.run([tool('gcc')] + flags() + ['-nostdlib', '-Wl,-N', '-Wl,-Ttext=0x%08X' % scratch, '-Wl,-e,0',
                                                      obj, ld] + ([RUNTIME] if RUNTIME else []) + ['-lc', '-lgcc', '-o', elf], capture_output=True, text=True)
        if r.returncode:
            und = re.findall(r"undefined reference to `_?(\w+)'", r.stderr)
            return None, sorted(set(und)) or ['(link failed: %s)' % r.stderr.strip()[-300:]], r.stderr
        r = subprocess.run([tool('objcopy'), '-O', 'binary', '-R', '.stack', '-R', '.comment', elf, out], capture_output=True, text=True)
        if r.returncode:
            return None, ['(objcopy failed: %s)' % r.stderr.strip()[-300:]], r.stderr
        r = subprocess.run([tool('nm'), elf], capture_output=True, text=True)
        syms = {}
        for l in r.stdout.splitlines():
            p = l.split()
            if len(p) == 3 and p[1] in 'TtDdBbRr' and p[2].startswith('_'):
                a = int(p[0], 16)
                if a >= scratch:
                    syms.setdefault(p[2], a)
        return open(out, 'rb').read(), syms, ''
    finally:
        if not os.environ.get('EQUIV_KEEP'):
            for p in (src, obj, ld, elf, out):
                if os.path.exists(p):
                    os.remove(p)
