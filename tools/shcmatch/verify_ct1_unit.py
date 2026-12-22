#!/usr/bin/env python3
"""Compile and link one CT1 US source unit at its retail address, then compare every byte."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'ct1us'))
from build_us import ORIG_BIN, ORIG_SHA256

DECOMP = ROOT / 'crazy-taxi-decomp'
BASE = 0x0C010000


def compile_unit(unit, ranges, toolchain, directory):
    tools = toolchain / 'hyb' / unit['compiler'] / 'bin'
    windows_tools = 'Z:' + str(tools).replace('/', '\\')
    env = dict(os.environ, SHC_INC=windows_tools, SHC_LIB=windows_tools, SHC_TMP='tmp')
    wibo = str(toolchain / 'wibo')

    def run(command):
        result = subprocess.run(command, cwd=directory, env=env, capture_output=True, text=True, errors='replace')
        if result.returncode:
            raise ValueError(f'{Path(command[0]).name} failed: {result.stdout}{result.stderr}')
        return result.stdout + result.stderr

    source = ROOT / unit['source']
    (directory / 'tmp').mkdir()
    shutil.copyfile(source, directory / 'unit.c')
    layout = DECOMP / 'tools' / '1-2-baseline'
    flags_file = ROOT / unit['flags_file'] if 'flags_file' in unit else layout / 'shc_flags.txt'
    flags = flags_file.read_text(encoding='ascii').split()
    include_dirs = []
    for index, include_dir in enumerate(unit.get('include_dirs', [])):
        name = f'include{index}'
        shutil.copytree(ROOT / include_dir, directory / name)
        include_dirs.append(name)
    if include_dirs:
        flags.append('-include=' + ','.join(include_dirs))
    run([wibo, str(tools / 'shc.exe'), 'unit.c', '-code=asm', '-object=unit.s', *flags, *unit['flags']])
    fill = [sys.executable, str(layout / 'fill.py'), 'unit.s', 'padded.s', *unit['code']]
    objects = ['padded']
    if 'data' in unit:
        fill.extend(['data.s', *unit['data'], 'unit'])
        objects.append('data')
    run(fill)
    if 'data' in unit:
        data_file = directory / 'data.s'
        # fill.py uses P for each split object. Give the constants a separate
        # section so LNK can place their range independently of the code.
        text = data_file.read_text(encoding='latin-1')
        text, count = re.subn(r'(^[ \t]*\.SECTION\s+)P\b', r'\g<1>C', text, flags=re.MULTILINE)
        if count != 1:
            raise ValueError('expected one section in the constant data object')
        data_file.write_text(text, encoding='latin-1')
    for name in objects:
        run([wibo, str(tools / 'asmsh.exe'), f'{name}.s', f'-object={name}.obj', '-cpu=sh4', '-endian=little'])

    text = (directory / 'unit.s').read_text(encoding='latin-1')
    imports = set(re.findall(r'^\s*\.IMPORT\s+(_\w+)', text, re.MULTILINE))
    defined = {'_' + name for name in unit['imports']}
    if imports != defined:
        raise ValueError(f'link imports differ: missing {sorted(imports - defined)}, extra {sorted(defined - imports)}')
    definitions = [f'define _{name}({addr})' for name, addr in unit['imports'].items()]
    placements = ','.join(f'{name}({start:08X})' for name, (start, _) in ranges.items())
    (directory / 'link.sub').write_text('\n'.join([
        'elf', f'start {placements}', 'output unit.elf', 'print unit.map',
        *(f'input {name}.obj' for name in objects), *definitions, 'exit', '',
    ]), encoding='ascii')
    link_output = run([wibo, str(tools / 'lnk.exe'), '-subcommand=link.sub'])
    if 'undefined' in link_output.lower():
        raise ValueError(f'linker left an undefined symbol: {link_output}')
    image_start = min(start for start, _ in ranges.values())
    run([wibo, str(tools / 'elf2bin.exe'), '-s', f'{image_start:08X}', 'unit.elf', 'unit.bin'])

    map_text = (directory / 'unit.map').read_text(encoding='latin-1')
    for name, (start, end) in ranges.items():
        pattern = rf"^{name}[ \t]+H'{start:08X}\s+-\s+H'{end - 1:08X}\s+H'{end - start:08X}\s*$"
        if not re.search(pattern, map_text, re.MULTILINE):
            raise ValueError(f'link map does not place section {name} at {start:08X}–{end:08X}')
    for name, addr in unit['entries'].items():
        if not re.search(rf"^_{re.escape(name)}\s+H'{addr}\s", map_text, re.MULTILINE):
            raise ValueError(f'link map does not place {name} at {addr}')
    return (directory / 'unit.bin').read_bytes()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('manifest', type=Path)
    parser.add_argument('--image', type=Path, default=ORIG_BIN, help='original US v1.004 1ST_READ.BIN')
    parser.add_argument('--out', type=Path, help='save the flat linked binary to a new file')
    args = parser.parse_args()
    toolchain = Path(os.environ.get('SHCWORK', Path.home() / 'shcmatch-work')).expanduser().resolve()
    try:
        unit = json.loads(args.manifest.read_text(encoding='utf-8'))
        original = args.image.read_bytes()
        if hashlib.sha256(original).hexdigest() != ORIG_SHA256:
            raise ValueError('input must be the original CT1 US v1.004 executable')
        code = tuple(int(addr, 16) for addr in unit['code'])
        ranges = {'P': code}
        if 'data' in unit:
            ranges['C'] = tuple(int(addr, 16) for addr in unit['data'])
        ordered = sorted(ranges.values())
        previous = BASE
        for start, end in ordered:
            if not previous <= start < end <= BASE + len(original):
                raise ValueError('unit ranges overlap or lie outside the original executable')
            previous = end
        image_start = ordered[0][0]
        with tempfile.TemporaryDirectory(prefix='ct1-shc-unit-') as path:
            rebuilt = compile_unit(unit, ranges, toolchain, Path(path))
        if len(rebuilt) != ordered[-1][1] - image_start:
            raise ValueError('linked file length does not cover the expected address span')
        checks = []
        for name, (start, end) in ranges.items():
            result = rebuilt[start - image_start:end - image_start]
            expected = original[start - BASE:end - BASE]
            if result != expected:
                offset = next(i for i, (a, b) in enumerate(zip(result, expected)) if a != b)
                raise ValueError(f'{start + offset:08X}: rebuilt {result[offset]:02X}, retail {expected[offset]:02X}')
            checks.append((name, start, end, hashlib.sha256(result).hexdigest()))
        if args.out is not None:
            with args.out.open('xb') as output:
                output.write(rebuilt)
    except (OSError, ValueError, KeyError, TypeError) as exc:
        parser.exit(1, f'CT1 unit proof failed: {exc}\n')
    for name, start, end, digest in checks:
        print(f'{args.manifest.stem} {name}: {start:08X}–{end:08X}, {end - start} bytes, 0 differences')
        print(f'SHA-256 {digest}')


if __name__ == '__main__':
    main()
