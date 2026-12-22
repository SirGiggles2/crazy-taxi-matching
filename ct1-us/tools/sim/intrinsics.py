#!/usr/bin/env python3
"""Which shc intrinsics (tools/sim/shc_builtins.h bodies) did a passing GCC case actually run? (ROADMAP M1)

    EQUIV_COVER_OUT=<dir> EQUIV_TARGET=us EQUIV_CC=gcc python3 tools/equiv.py --fresh src/<unit>.c     (per unit)
    python3 tools/sim/intrinsics.py <dir> [state/equiv-us-gcc.tsv]

An intrinsic counts as exercised by a function when all three hold:
  1. the function is EQUIVALENT (the cover file's verdict, and the results tsv's when given);
  2. its C body (src/<unit>.c) calls `_builtin_<name>(`;
  3. an instruction of the form that intrinsic's header body emits ran in one of its cases, anywhere in the unit's compiled code
     (GCC -Os often keeps the static inline bodies out of line: usp_set_imask, usp_ld_ext, usp_ftrv.constprop.0 ...).
Forms: fabsf fabs; sqrtf fsqrt; fsrra fsrra; fipr fipr; ftrv ftrv; fsca fsca; ld_ext frchg then fmov.s @rN+; st_ext frchg then
fmov.s frN,@-rN; get_imask / get_cr stc sr; set_imask stc sr and ldc rN,sr; set_cr ldc rN,sr; get_fpscr sts fpscr;
set_fpscr lds rN,fpscr; get_vbr stc vbr; prefetch pref; tas tas.b; trapa trapa. The instruction is not tied to one call site:
a function with two intrinsics of one form (get_imask and set_imask) counts for both when that form ran.
"""
import glob
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
import shdis  # noqa: E402

FORMS = {
    'fabsf': [r'^fabs '], 'sqrtf': [r'^fsqrt '], 'fsrra': [r'^fsrra '], 'fipr': [r'^fipr '], 'ftrv': [r'^ftrv '],
    'fsca': [r'^fsca '], 'ld_ext': ['LD_EXT'], 'st_ext': ['ST_EXT'], 'get_imask': [r'^stc sr,'],
    'set_imask': [r'^stc sr,', r'^ldc r\d+,sr$'], 'get_cr': [r'^stc sr,'], 'set_cr': [r'^ldc r\d+,sr$'],
    'get_fpscr': [r'^sts fpscr,'], 'set_fpscr': [r'^lds r\d+,fpscr$'], 'get_vbr': [r'^stc vbr,'], 'prefetch': [r'^pref '],
    'tas': [r'^tas\.b '], 'trapa': [r'^trapa '],
}


def bodies(path):
    text = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', open(path, errors='replace').read(), flags=re.S)
    out = {}
    for m in re.finditer(r'^(?:static\s+)?[A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;{)]*\)\s*\{', text, flags=re.M):
        depth, i = 1, m.end()
        while i < len(text) and depth:
            depth += {'{': 1, '}': -1}.get(text[i], 0)
            i += 1
        out[m.group(1)] = text[m.end():i]
    return out


def forms_ran(code, scratch, ran):
    word = lambda a: struct.unpack_from('<H', code, a - scratch)[0] if 0 <= a - scratch < len(code) - 1 else 0
    seen = set()
    for a in ran:
        t = shdis.decode(word(a), a)[0]
        if t == 'frchg':
            nxt = shdis.decode(word(a + 2), a + 2)[0]
            t = 'LD_EXT' if re.match(r'fmov\.s @r\d+\+,', nxt) else 'ST_EXT' if re.match(r'fmov\.s fr\d+,@-r\d+', nxt) else t
        seen.add(t)
    return seen


def main(argv):
    if len(argv) < 2:
        sys.exit(__doc__)
    verdict = {}
    if len(argv) > 2:
        for line in open(argv[2]):
            p = line.rstrip('\n').split('\t')
            if len(p) >= 3:
                verdict[(p[0], p[1])] = p[2]
    root = os.path.dirname(os.path.dirname(HERE))
    by_intr = {k: [] for k in FORMS}
    used_any = {k: 0 for k in FORMS}
    used_pass = {k: 0 for k in FORMS}
    for f in sorted(glob.glob(os.path.join(argv[1], '*.json'))):
        d = json.load(open(f))
        code = bytes.fromhex(d['code'])
        src = bodies(os.path.join(root, 'src', d['unit'] + '.c'))
        # a unit's own wrappers (static iaFscaC / iaFsrra ... whose body is the intrinsic) count for their callers
        direct = {n: set(re.findall(r'\b_builtin_(\w+)\s*\(', b)) & set(FORMS) for n, b in src.items()}
        for fn, c in d['fns'].items():
            body = src.get(fn, '')
            names = set(direct.get(fn, ()))
            for w, ks in direct.items():
                if ks and w != fn and w not in d['fns'] and re.search(r'\b%s\s*\(' % re.escape(w), body):
                    names |= ks
            if not names:
                continue
            ok = c['ok'] is True and verdict.get((d['unit'], fn), 'EQUIVALENT') == 'EQUIVALENT'
            ran = forms_ran(code, d['scratch'], c['ran'])
            for k in names:
                used_any[k] += 1
                if ok:
                    used_pass[k] += 1
                if ok and any(re.match(p, t) for p in FORMS[k] for t in ran):
                    by_intr[k].append('%s/%s' % (d['unit'], fn))
    print('%-10s %8s %8s %9s  examples' % ('intrinsic', 'checked', 'passing', 'exercised'))
    for k in FORMS:
        print('%-10s %8d %8d %9d  %s' % (k, used_any[k], used_pass[k], len(by_intr[k]), ', '.join(by_intr[k][:3])))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
