#!/usr/bin/env python3
"""Rebuild the CT2 US nlLocate proof with Hitachi SHC in WSL."""

import argparse
import hashlib
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[4]
SOURCE = Path(__file__).with_name('nllocate.c')
FLAGS = ROOT / 'ct2-us' / 'tools' / '1-2-baseline' / 'shc_flags.txt'
RETAIL_SHA256 = '8057a8e37636ad78b1fc70ee590bd314686546b13ffe100623d86b572aec53c1'
IMAGE_BASE = 0x0C010000
LINK_START = 0x0C071C60
ENTRIES = {'nlLocate': 0x0C071F90, 'FUN_0c071920': 0x0C072020, 'nlPrintf': 0x0C072030}
RANGES = (
    ('nlLocate, setter and padding', 0x0C071F90, 0x0C072030),
    ('shared literal pool', 0x0C07206C, 0x0C0720AC),
)
IMPORTS = {
    'vsprintf': 0x0C091784,
    'nlLocX': 0x0C2B9A84,
    'nlLocY': 0x0C2B9A88,
    'nlLocW': 0x0C2B9A8C,
    'nlLocH': 0x0C2B9A90,
    'nlLocX0': 0x0C2B9A94,
    'nlLocMode': 0x0C145450,
    'nlLocF8': 0x0C1454C4,
    'nlLocF0': 0x0C1454BC,
    'nlLocFC': 0x0C1454C8,
    'nlLocS': 0x0C2BDB50,
}


def rebuild(work, directory):
    tools = work / 'hyb' / 'shc-v5.1r03' / 'bin'
    windows_tools = 'Z:' + str(tools).replace('/', '\\')
    env = dict(os.environ, SHC_INC=windows_tools, SHC_LIB=windows_tools, SHC_TMP='tmp')

    def run(tool, *args):
        result = subprocess.run([str(work / 'wibo'), str(tools / tool), *args], cwd=directory, env=env,
                                capture_output=True, text=True, errors='replace')
        output = result.stdout + result.stderr
        if result.returncode or (tool == 'lnk.exe' and 'undefined' in output.lower()):
            raise ValueError(f'{tool} failed\n{output}')

    shutil.copyfile(SOURCE, directory / 'unit.c')
    (directory / 'tmp').mkdir()
    flags = FLAGS.read_text(encoding='ascii').split()
    run('shc.exe', 'unit.c', '-code=asm', '-object=unit.s', *flags, '-align16', '-macsave=1')
    assembly = (directory / 'unit.s').read_text(encoding='latin-1')
    imports = set(re.findall(r'^\s*\.IMPORT\s+_(\w+)', assembly, re.MULTILINE))
    if imports != IMPORTS.keys():
        raise ValueError(f'compiler imports differ: {sorted(imports ^ IMPORTS.keys())}')
    run('asmsh.exe', 'unit.s', '-object=unit.obj', '-cpu=sh4', '-endian=little')
    (directory / 'link.sub').write_text('\n'.join([
        'elf', f'start P({LINK_START:08X})', 'output unit.elf', 'print unit.map', 'input unit.obj',
        *(f'define _{name}({addr:08X})' for name, addr in IMPORTS.items()), 'exit', '',
    ]), encoding='ascii')
    run('lnk.exe', '-subcommand=link.sub')
    link_map = (directory / 'unit.map').read_text(encoding='latin-1')
    for name, addr in ENTRIES.items():
        if not re.search(rf"^_{name}\s+H'{addr:08X}\s", link_map, re.MULTILINE):
            raise ValueError(f'link did not place {name} at {addr:08X}')
    run('elf2bin.exe', '-s', f'{LINK_START:08X}', 'unit.elf', 'unit.bin')
    return (directory / 'unit.bin').read_bytes()


def main():
    work = Path(os.environ.get('SHCWORK', Path.home() / 'shcmatch-work')).expanduser().resolve()
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--image', type=Path, default=work / 'ws-ct2' / '1ST_READ.BIN')
    args = parser.parse_args()
    try:
        retail = args.image.read_bytes()
        if hashlib.sha256(retail).hexdigest() != RETAIL_SHA256:
            raise ValueError('expected the pinned CT2 US 1ST_READ.BIN')
        with tempfile.TemporaryDirectory(prefix='ct2-nllocate-') as path:
            data = rebuild(work, Path(path))
        for name, start, end in RANGES:
            actual = data[start - LINK_START:end - LINK_START]
            expected = retail[start - IMAGE_BASE:end - IMAGE_BASE]
            if len(actual) != end - start:
                raise ValueError(f'linked section does not cover {name}')
            if actual != expected:
                offset = next(i for i, (a, b) in enumerate(zip(actual, expected)) if a != b)
                raise ValueError(f'{start + offset:08X}: rebuilt {actual[offset]:02X}, retail {expected[offset]:02X}')
            print(f'{name} {start:08X}–{end:08X}: {end - start} bytes, 0 differences')
    except (OSError, ValueError) as exc:
        sys.exit(f'CT2 nlLocate proof failed: {exc}')


if __name__ == '__main__':
    main()
