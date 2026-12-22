#!/usr/bin/env python3
"""Does a function's remaining difference depend on its position in the source file?

Run in WSL from the repo root:
    python3 -I tools/shcmatch/regpos.py ct1|ct2 <C file> <function> [--max 7]

SHC picks some registers by what earlier functions in the same file used (batch 1 register probe; 2026-12-10). This compiles <C file> in a private copy of ws-<game> with 0..max filler
functions put in front, for several filler kinds, and prints fcmp's SCORE for <function> in each case:

    kind    0   1   2   3   4
    store   4   0   4   0   4   <- CT2 FUN_0c071920 (2026-12-10): matches after an odd number of storing functions

empty: `void f(void) {}`; store/store2/store3: 1-3 stores to fixed addresses; load: one load; call: one extern call.
Empty functions change nothing: SHC rotates the address-temp register (r2/r3) by what earlier functions used.
A 0 anywhere means the C is right and only Sega's file order is missing: log the result in the ledger as
`"idiom": "position"` with the kind and count, and stop changing the C. No 0 anywhere: the difference is not only
position. Read-only for the repo; the copy lives under $SHCWORK and is removed.
"""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

WORK = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
KINDS = {
    'empty': 'void dk_pad{i}(void) {{ }}\n',
    'store': 'void dk_pad{i}(int a) {{ *(int *)0x0C000100 = a; }}\n',
    'store2': 'void dk_pad{i}(int a) {{ *(int *)0x0C000100 = a; *(int *)0x0C000200 = a; }}\n',
    'store3': 'void dk_pad{i}(int a) {{ *(int *)0x0C000100 = a; *(int *)0x0C000200 = a; *(int *)0x0C000300 = a; }}\n',
    'load': 'int dk_pad{i}(void) {{ return *(int *)0x0C000100; }}\n',
    'call': 'extern void dk_ext(void);\nvoid dk_pad{i}(void) {{ dk_ext(); }}\n',
}


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('game', choices=('ct1', 'ct2'))
    parser.add_argument('source', type=Path)
    parser.add_argument('function')
    parser.add_argument('--max', type=int, default=7)
    args = parser.parse_args()
    text = args.source.read_text(encoding='latin1')
    lines = text.splitlines(keepends=True)
    # Keep an @unit header line first (fcmp reads options from line 1), then any #include lines, then the fillers.
    head = [lines.pop(0)] if lines and '@unit' in lines[0] else []
    while lines and (lines[0].lstrip().startswith('#') or not lines[0].strip()):
        head.append(lines.pop(0))
    with tempfile.TemporaryDirectory(prefix='regpos-', dir=WORK) as directory:
        run = Path(directory)
        shutil.copytree(Path(WORK, 'ws-' + args.game), run, dirs_exist_ok=True)
        (run / '.env').write_text(f'SDK_PATH="{Path(WORK, "hyb", "shc-v5.1r03")}"\n', encoding='utf-8')
        env = dict(os.environ, PATH=WORK + os.pathsep + os.environ['PATH'], FCMP_DIR='build/rp')
        fc = 'tools/fcmp.py' if (run / 'tools/fcmp.py').exists() else 'tools/common/fcmp.py'
        print('kind   ' + ' '.join(f'{k:>3}' for k in range(args.max + 1)))
        for kind, filler in KINDS.items():
            scores = []
            for count in range(args.max + 1):
                pads = ''.join(filler.format(i=i) for i in range(count))
                (run / 'src' / 'dk_regpos.c').write_text(''.join(head) + pads + ''.join(lines), encoding='latin1')
                result = subprocess.run([sys.executable, fc, 'src/dk_regpos.c', args.function, '--score'], cwd=run,
                                        env=env, capture_output=True, text=True, errors='replace')
                m = re.search(rf'^SCORE {re.escape(args.function)} (\d+)$', result.stdout, re.M)
                scores.append(m[1] if m else 'ERR')
                if not m and count == 0:
                    sys.exit(f'fcmp failed on the unchanged file: {(result.stderr or result.stdout).strip()[:400]}')
            print(f'{kind:6} ' + ' '.join(f'{s:>3}' for s in scores))


if __name__ == '__main__':
    main()
