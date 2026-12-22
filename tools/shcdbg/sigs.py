#!/usr/bin/env python3
"""Find the shcdbg script addresses in any SHC release's shcgen.exe / shcpep.exe by byte pattern.

    python3 -I tools/shcdbg/sigs.py            # table for every release under $SHCWORK/hyb

SHC's releases were built by two different C compilers, so the same SHC logic has two code shapes
(5.0r10..5.1r03 and 5.1r04..5.1r13). The patterns allow both: registers and addresses are left open.
Probed on 5.1r03 and 5.1r13 (docs/findings/shc-debugger.md). A release that matches nothing gets None,
and the scripts refuse it.
"""
import os
import re
import struct
import sys

WORK = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
REGS = ('eax', 'ecx', 'edx', 'ebx', 'esp', 'ebp', 'esi', 'edi')


def load(path):
    """(bytes of .text, its virtual address)."""
    with open(path, 'rb') as f:
        data = f.read()
    pe = struct.unpack_from('<I', data, 0x3c)[0]
    nsec = struct.unpack_from('<H', data, pe + 6)[0]
    opt = struct.unpack_from('<H', data, pe + 20)[0]
    base = struct.unpack_from('<I', data, pe + 52)[0]
    sec = pe + 24 + opt
    for i in range(nsec):
        name, vsize, va, rsize, raw = struct.unpack_from('<8sIIII', data, sec + 40 * i)
        if name.rstrip(b'\0') == b'.text':
            return data[raw:raw + rsize], base + va
    raise ValueError('no .text in ' + path)


def u32(b):
    return struct.unpack('<I', b)[0]


def one(pattern, text):
    hits = list(re.finditer(pattern, text, re.S))
    return hits[0] if len(hits) == 1 else None


def call_targets(text):
    """Offsets in text that some `call rel32` targets."""
    out = set()
    for m in re.finditer(rb'\xe8(....)', text, re.S):
        t = m.end() + struct.unpack('<i', m.group(1))[0]
        if 0 <= t < len(text):
            out.add(t)
    return out


def regpick(path):
    """Addresses for scripts/regpick.py in this shcgen.exe, or None.

    CLASS = the class function: class(reg, busy, table) -> 2..6 for one candidate register.
    LAST  = byte, the register the picker returned last.  AVOID = word, registers to avoid.
    """
    text, va = load(path)
    # cmp table_reg,FPTABLE; [pop]; jne +3; add reg,0x10; movsx r,byte[LAST]; cmp; jcc;
    # ... cmp table_reg,FPTABLE; je; movsx r,word[AVOID]
    m = one(rb'\x81[\xf8-\xff](....).{0,2}\x75\x03\x83[\xc0-\xc7]\x10\x0f\xbe[\x05\x0d\x15\x1d\x35\x3d](....)'
            rb'.{2,10}?\x81[\xf8-\xff]\1\x74.\x0f\xbf[\x05\x0d\x15\x1d\x35\x3d](....)', text)
    if not m:
        return None
    starts = [t for t in call_targets(text) if m.start() - 0x80 <= t <= m.start()]
    if not starts:
        return None
    return dict(CLASS=va + max(starts), FPTABLE=u32(m.group(1)), LAST=u32(m.group(2)), AVOID=u32(m.group(3)))


def pooldump(path):
    """Addresses for scripts/pooldump.py in this shcpep.exe, or None.

    CMP = `cmp sum,limit` (limit is already 0x3fc-0x30 or 0x1fe-0x30); SUM/LIMIT = its registers;
    DUMP/KEEP = where the two outcomes go; PCODE/PLIT = pending code / literal bytes; W1/W2 = word-literal flags.
    """
    text, va = load(path)
    lim = one(rb'\x80\x3d(....)\x01\x74.(?:\x80\x3d(....)\x01|\xa0(....))'
              rb'[\xb8-\xbf]\xfc\x03\x00\x00(?:\x3c\x01)?\x75.[\xb8-\xbf]\xfe\x01\x00\x00', text)
    if not lim:
        return None
    cmp = re.compile(rb'\x3b([\xc0-\xff])\x7f(.)\x83\x3d....\x01\x74.', re.S).search(text, lim.end(), lim.end() + 64)
    # pending literals = 0x400 at file start (several sites, all the same variable)
    inits = {m.group(1) for m in re.finditer(rb'\xc7\x05(....)\x00\x04\x00\x00', text, re.S)}
    if not cmp or len(inits) != 1:
        return None
    plit = u32(inits.pop())
    modrm = cmp.group(1)[0]
    dump = cmp.start() + 4 + struct.unpack('b', cmp.group(2))[0]
    store = re.compile(rb'\xa3(....)', re.S).search(text, dump, dump + 24)    # first store after DUMP: pending code
    if not store:
        return None
    return dict(CMP=va + cmp.start(), SUM=REGS[(modrm >> 3) & 7], LIMIT=REGS[modrm & 7], DUMP=va + dump,
                KEEP=va + cmp.end(), PCODE=u32(store.group(1)), PLIT=plit,
                W1=u32(lim.group(1)), W2=u32(lim.group(2) or lim.group(3)))


def main():
    hyb = os.path.join(WORK, 'hyb')

    def fmt(d):
        return ' '.join('%s=%s' % (k, v if isinstance(v, str) else '%x' % v) for k, v in d.items()) if d else 'None'
    for rel in sorted(os.listdir(hyb)):
        b = os.path.join(hyb, rel, 'bin')
        try:
            g, p = regpick(os.path.join(b, 'shcgen.exe')), pooldump(os.path.join(b, 'shcpep.exe'))
        except OSError as e:
            print('%-12s %s' % (rel, e))
            continue
        print('%-12s regpick:  %s\n%-12s pooldump: %s' % (rel, fmt(g), '', fmt(p)))


if __name__ == '__main__':
    sys.exit(main())
