"""One coordinator claim per kept function. Never edit a locked unit."""
from bisect import bisect_right
import json
from pathlib import Path
import re
import shutil
import sys
import tempfile

import pr_check
import team_ranges as ranges

OPTION = re.compile(rb'\s\+asmfunc=([^\s*]+)')


def remove(source, name):
    """Remove exactly one entry including its optional end address."""
    line, newline, rest = source.partition(b'\n')
    match, = OPTION.finditer(line)
    entries = match[1].split(b',')
    keep = [e for e in entries if e.partition(b':')[0] != name.encode('ascii')]
    if len(keep) != len(entries) - 1:
        raise ValueError('Missing or ambiguous kept function')
    prefix = line[:match.start(1)] + b','.join(keep) if keep else line[:match.start()]
    return prefix + line[match.end():] + newline + rest


def discover(root, game):
    from sortfirst import defined
    tree = root / (game + '-us')
    table = (tree / 'functions.txt').read_text(encoding='utf8')
    locks = json.loads((root / pr_check.LOCK).read_text(encoding='utf8'))['functions']
    names = set().union(*locks.values())
    protected = pr_check.protected(table, names, ranges.BASE + ranges.SIZES[game])
    missing = names - {name for _, _, name in protected}
    entries = [line.split()[:4] for line in table.splitlines() if line.startswith(('F ', 'D '))]
    starts = sorted({int(a, 16) for _, a, _, _ in entries})
    # Also protect locks recorded only in the queue.
    queue = ranges._index(root, game)[0]
    protected.update((r['start'], r['end'], 'queue') for r in queue
                     if names.intersection(r['names'].split()))
    for path in sorted((tree / 'src').rglob('*.c')):
        with path.open('rb') as f:
            first = f.readline()
        option = OPTION.search(first)
        if not option or not first.startswith(b'/* @unit '):
            continue
        text = path.read_text(encoding='latin1')
        if missing.intersection(re.findall(r'\w+', text)):
            continue
        try:
            (lo, hi), *_ = pr_check.check_lock(game, path, text, protected)
        except ValueError:
            continue
        kept = [e.partition(':')[0] for e in option[1].decode('ascii').split(',')]
        if names.intersection(kept):
            continue
        bodies = defined(text)
        target = path.relative_to(root).as_posix()
        for kind, addr, _, name in entries:
            if kind != 'F' or name not in bodies or kept.count(name) != 1:
                continue
            start = int(addr, 16)
            if not lo <= start < hi:
                continue
            i = bisect_right(starts, start)
            end = min(hi, starts[i]) if i < len(starts) else hi
            if end - start > 16384 or ranges.blocked(root, game, start, end):
                continue
            yield dict(game=game, kind='kept', source=target, target=target, lane='kept',
                       names=name, start=start, end=end, priority='queue', rate=0,
                       reason=f'kept function {name}')


def attempt(repo, folder, row, check, budget, guided, command):
    game, name = row['game'], row['names']
    if row not in discover(repo, game):
        return 'blocked or stale unit'
    tree = repo / (game + '-us')
    target = repo / row['target']
    original = target.read_bytes()
    best = folder / 'ready.c'
    tools = repo / 'tools/shcmatch'
    args = [sys.executable, tools / 'sortfirst.py', game, target, '--only', name,
            '--budget', str(budget), '-o', best]
    if guided:
        args += ['--history', folder / 'tries.jsonl']
    if command(args, repo, folder / 'sortfirst.log', check) or not best.exists():
        return 'no exact candidate'
    draft = best.read_bytes()
    # Setup may append a tail. All existing options and bounds must survive.
    header = original.splitlines()[0]
    proposal = draft.splitlines()[0]
    if b'+tail=' not in header:
        proposal = re.sub(rb'\s\+tail=\w+(?= \*/$)', b'', proposal)
    if proposal != header:
        return 'changed unit header'
    candidate = remove(draft, name)
    # Removing the option in the verification copy forces the linker to use C.
    # No copy of the previous output may satisfy this proof.
    with tempfile.TemporaryDirectory(dir=folder) as tmp:
        trial = Path(tmp) / tree.name
        def ignore(parent, files):
            return {'build', 'asm', '.git'} if Path(parent) == tree else set()
        shutil.copytree(tree, trial, ignore=ignore)
        (trial / target.relative_to(tree)).write_bytes(candidate)
        split = [sys.executable, 'tools/1-2-baseline/split_asm.py', '1ST_READ.BIN',
                 (trial / 'BASE').read_text().strip(), 'functions.txt', '.']
        if command(split, trial, folder / 'split.log', check):
            return 'split failed'
        log = folder / 'build.log'
        if command(['bash', 'build.sh'], trial, log, check, 1800):
            return 'build failed'
        lines = log.read_bytes().splitlines()
        unit = target.relative_to(tree / 'src').with_suffix('').as_posix()
        if f'  compiled C unit {unit}'.encode() not in lines:
            return 'C unit missing'
        if not any(line.startswith(b'MATCH:') for line in lines):
            return 'missing MATCH'
        if (trial / 'build/out.bin').read_bytes() != (tree / '1ST_READ.BIN').read_bytes():
            return 'image differs'
        verify = [sys.executable, tools / 'ct2exact.py', '--game', game, trial]
        if command(verify, repo, folder / 'proof.log', check):
            return 'proof failed'
        check()
        if target.read_bytes() != original or (trial / target.relative_to(tree)).read_bytes() != candidate:
            return 'source changed'
        target.write_bytes(candidate)
    return 'review'
