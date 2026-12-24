#!/usr/bin/env python3
"""Count US @unit code and @data ranges after a clean matching build.

usage: python3 -I tools/shcmatch/ct2exact.py [ct2-us dir]
       python3 -I tools/shcmatch/ct2exact.py --game ct1 build/ct1-us-match
Use --include-recipes only after replaying all standalone CT1 proofs.
"""
import argparse, glob, json, os, re
from pathlib import Path

FILE_SIZE = 1452148   # US 1ST_READ.BIN, sha256 8057a8e3...
HEAD = re.compile(r'\s*/\*\s*@unit\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})'
                  r'(?:\s+@data\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8}))?')   # as ct2-us/tools/1-2-baseline/units.py

ASM_HEAD = re.compile(r'\s*;\s*@unit\s+([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})()()\s*$')   # src/<name>.src: assembly in the original


def sources(root):
    """every C and assembly file under src/"""
    return sorted(c for x in ('c', 'src') for c in glob.glob(os.path.join(root, 'src', '**', '*.' + x), recursive=True))


def header(path):
    """the match of a unit's first line, or None: start, end, data start, data end"""
    with open(path, errors='replace') as f:
        return (ASM_HEAD if path.endswith('.src') else HEAD).match(f.readline())


def units(root):
    out = []
    for c in sources(root):
        m = header(c)
        if m:
            data = (int(m.group(3), 16), int(m.group(4), 16)) if m.group(3) else None
            out.append((os.path.relpath(c, root), int(m.group(1), 16), int(m.group(2), 16), data))
    return out


def count(us):
    spans = sorted([(s, e, n) for n, s, e, _ in us] + [(d[0], d[1], n) for n, _, _, d in us if d])
    for (s1, e1, n1), (s2, e2, n2) in zip(spans, spans[1:]):
        if s2 < e1:
            raise ValueError('overlap: %s and %s at %08X' % (n1, n2, s2))
    return sum(e - s for _, s, e, _ in us), sum(d[1] - d[0] for *_, d in us if d)


def recipes(folder):
    for path in sorted(folder.glob('*.json')):
        item = json.loads(path.read_text(encoding='utf-8'))
        start, end = (int(a, 16) for a in item['code'])
        data = tuple(int(a, 16) for a in item['data']) if 'data' in item else None
        yield path.name, start, end, data


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--game', choices=('ct1', 'ct2'), default='ct2')
    parser.add_argument('--include-recipes', action='store_true')
    parser.add_argument('root', nargs='?')
    args = parser.parse_args()
    if args.include_recipes and args.game != 'ct1':
        parser.error('standalone recipes are only available for CT1')
    root = args.root or ('ct2-us' if args.game == 'ct2' else 'ct1-us' if Path('ct1-us').is_dir() else 'build/ct1-us-match')
    if not (Path(root) / 'src').is_dir():
        parser.error(f'no src directory in {root}')
    built, retail = Path(root) / 'build' / 'out.bin', Path(root) / '1ST_READ.BIN'
    if not (built.is_file() and retail.is_file() and built.read_bytes() == retail.read_bytes()):
        parser.exit(1, '[ERROR] no count: build/out.bin is missing or differs from 1ST_READ.BIN. Bytes count only after MATCH.\n')
    newer = [f for f in sources(root) if os.stat(f).st_mtime > built.stat().st_mtime]
    if newer:
        parser.exit(1, '[ERROR] no count: %s changed after the last finished build. Build again first.\n' % newer[0])
    size = FILE_SIZE if args.game == 'ct2' else 1468208
    ranges = units(root)
    if args.include_recipes:
        proofs = list(recipes(Path(__file__).parent / 'exact' / 'ct1'))
        print('including %d standalone recipe bytes' % sum(count(proofs)))
        ranges.extend(proofs)
    c, d = count(ranges)
    print('exact code %d data %d of %d (%.4f%%)' % (c, d, size, 100.0 * (c + d) / size))
    print('assembly units: %d bytes of that' % sum(e - s for n, s, e, _ in ranges if n.endswith('.src')))
