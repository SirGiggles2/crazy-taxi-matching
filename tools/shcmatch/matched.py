"""Save and recheck masked SHC match candidates.

The collect index lists function, worker C file, unit and note, separated by tabs.
Worker changes must fit inside the listed function bodies. The verifier compiles
the saved definitions together in each unit. fcmp masks addresses and the pool
check only tests literal membership. fcmp also masks call targets, so the helper
check compares the SHC runtime helpers each function uses (struct copy, division,
...) with the helpers named in Sega's pool. Use a linked byte comparison for exact
proof.

    matched.py collect <game> <index>       save worker candidates
    matched.py verify <game>                recheck every saved candidate
    matched.py check <game> <C file> <fn>.. worker gate: fcmp MATCH + pool + helpers
"""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, 'matched')
work = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
C_ADDRESS = re.compile(r'\b0x(0?c[0-9a-f]{6})(?:ul{0,2}|l{1,2}u?)?\b', re.I)
NON_CODE = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', re.S)


def code_only(text):
    """Blank comments and quoted text without moving source offsets."""
    return NON_CODE.sub(lambda match: re.sub(r'[^\n]', ' ', match[0]), text)


def extract(text, name):
    """(start, end) character span of function `name`'s definition in C text, or None."""
    lines = code_only(text).split('\n')
    pos = 0
    for i, line in enumerate(lines):
        if re.match(r'^[A-Za-z_][\w\s\*]*\b%s\s*\(' % re.escape(name), line):
            depth, line_pos = 0, pos
            for body_line in lines[i:]:
                # Inline struct types on the declaration do not start the function body.
                code = re.sub(r'struct\s*\w*\s*\{[^{}]*\}', lambda m: ' ' * len(m[0]), body_line)
                declaration = code.partition('{')[0]
                if depth == 0 and (declaration.strip() == ';' or re.search(r'\)\s*;', declaration)):
                    break  # A prototype may span several lines before the semicolon.
                for brace in re.finditer(r'[{}]', code):
                    depth += 1 if brace[0] == '{' else -1
                    if depth == 0:
                        return pos, line_pos + brace.end()
                line_pos += len(body_line) + 1
        pos += len(line) + 1
    return None


def shdis_path(ws):
    """The workspace's shdis.py: CT2 keeps it in tools/, CT1 (the Europe decomp's kit) in tools/sim/."""
    for rel in ('tools/shdis.py', 'tools/sim/shdis.py'):
        if os.path.exists(os.path.join(ws, rel)):
            return rel
    raise ValueError('no shdis.py in %s (looked in tools/ and tools/sim/)' % ws)


def unit_path(game, unit):
    grouped = Path(work, 'units-' + game, unit + '.c')
    if grouped.exists():
        return grouped
    return Path(work, 'ws-' + game, 'src', unit + '.c')


def saved_unit(game, unit):
    """A whole unit saved by collect, because its matches need changes outside the function bodies
    (new types, externs, prototypes). Wave 8 (2026-12-10): 9 of 13 units needed this."""
    return Path(OUT, game, 'units', unit + '.c')


def base_unit(game, unit):
    """The unit text saved bodies are merged into: the saved whole unit if any, else the workspace's."""
    saved = saved_unit(game, unit)
    return saved if saved.exists() else unit_path(game, unit)


def index_rows(path, columns):
    for number, line in enumerate(path.read_text(encoding='utf-8').splitlines(), 1):
        if not line.strip():
            continue
        row = line.split('\t')
        if (len(row) != columns or not re.fullmatch(r'[A-Za-z_]\w*', row[0])
                or not re.fullmatch(r'[A-Za-z0-9_][A-Za-z0-9_.-]*', row[-2])):
            raise ValueError(f'{path}:{number}: invalid index row')
        yield row


def saved_index(path):
    rows = {}
    for fn, unit, note in index_rows(path, 3):
        if fn in rows:
            raise ValueError(f'{path}: duplicate saved entry for {fn}')
        rows[fn] = (unit, note)
    return rows


def body_span(text, fn, source):
    span = extract(text, fn)
    if span is None:
        raise ValueError(f'function {fn} not found in {source}')
    return span


def replace_bodies(text, replacements, source):
    edits = sorted((body_span(text, fn, source), body) for fn, body in replacements.items())
    end = 0
    parts = []
    for (start, stop), body in edits:
        if start < end:
            raise ValueError(f'overlapping function definitions in {source}')
        parts.extend((text[end:start], body))
        end = stop
    parts.append(text[end:])
    return ''.join(parts)


def collect(game, index):
    destination = Path(OUT, game)
    destination.mkdir(parents=True, exist_ok=True)
    lock = destination / '.collect.lock'
    try:
        lock.mkdir()
    except FileExistsError as exc:
        raise ValueError(f'another collection holds {lock}') from exc
    try:
        collect_locked(game, Path(index), destination)
    finally:
        lock.rmdir()


def collect_locked(game, index, destination):
    saved_path = destination / 'index.tsv'
    saved = saved_index(saved_path) if saved_path.exists() else {}
    additions = {}
    submitted = set()
    worker_units = {}
    for fn, path, unit, note in index_rows(index, 4):
        if fn in submitted:
            raise ValueError(f'{index}: duplicate submitted entry for {fn}')
        submitted.add(fn)
        key = (Path(path), unit)
        if key not in worker_units:
            worker_units[key] = (key[0].read_text(encoding='latin1'), {})
        text, names = worker_units[key]
        start, end = body_span(text, fn, path)
        body = text[start:end].rstrip() + '\n'
        names[fn] = f'/* {fn} */'
        dst = destination / (fn + '.c')
        if fn in saved and (saved[fn] != (unit, note) or not dst.exists()):
            raise ValueError(f'{fn} conflicts with its saved index entry in {saved_path}')
        if dst.exists() and dst.read_text(encoding='latin1') != body:
            raise ValueError(f'{fn} conflicts with its saved definition in {dst}')
        if fn not in saved:
            additions[fn] = (unit, note, body)

    if not submitted:
        raise ValueError(f'{index}: no functions to collect')
    unit_saves = {}
    for (path, unit), (text, names) in worker_units.items():
        if additions.keys().isdisjoint(names):
            continue
        base = base_unit(game, unit)
        before = replace_bodies(base.read_text(encoding='latin1'), names, base)
        after = replace_bodies(text, names, path)
        if before == after:
            continue
        # Outside changes: keep the whole unit. The worker must have started from the saved unit, so every
        # function saved before in this unit is still there with the same body; otherwise matches could be lost.
        for fn, (saved_in, _) in saved.items():
            if saved_in != unit or fn in names:
                continue
            span = extract(text, fn)
            old = (destination / (fn + '.c')).read_text(encoding='latin1')
            if span is None or text[span[0]:span[1]].rstrip() + '\n' != old:
                raise ValueError(f'{path}: changes outside submitted functions in {unit}, and saved {fn} differs; '
                                 f'start from {saved_unit(game, unit)} and resubmit')
        if unit in unit_saves and unit_saves[unit] != text:
            raise ValueError(f'two different files for unit {unit} change code outside their functions')
        unit_saves[unit] = text

    if additions:
        saved.update({fn: (unit, note) for fn, (unit, note, _) in additions.items()})
        with tempfile.TemporaryDirectory(prefix='.collect-', dir=destination) as directory:
            staged = Path(directory)
            staged_index = staged / 'index.tsv'
            staged_index.write_text(''.join(f'{fn}\t{unit}\t{note}\n' for fn, (unit, note) in sorted(saved.items())),
                                    encoding='utf-8', newline='\n')
            for fn, (_, _, body) in additions.items():
                if not (destination / (fn + '.c')).exists():
                    (staged / (fn + '.c')).write_text(body, encoding='latin1', newline='\n')
            (staged / 'units').mkdir()
            for unit, text in unit_saves.items():
                (staged / 'units' / (unit + '.c')).write_text(text, encoding='latin1', newline='\n')
            (destination / 'units').mkdir(exist_ok=True)
            published = []
            try:
                for source in sorted(staged.glob('*.c')) + sorted((staged / 'units').glob('*.c')):
                    dst = destination / source.relative_to(staged)
                    os.replace(source, dst)
                    published.append(dst)
                os.replace(staged_index, saved_path)
            except OSError:
                for dst in published:
                    dst.unlink()
                raise
    print(f'collected {len(additions)} new functions, {len(unit_saves)} whole units; {saved_path} now lists {len(saved)}')


def retail_asm(fn, ws):
    """shdis.py --func output for Sega's copy of fn."""
    result = subprocess.run([sys.executable, shdis_path(ws), '--func', fn],
                            cwd=ws, capture_output=True, text=True, errors='replace')
    if result.returncode:
        raise ValueError(f'shdis failed for {fn} (exit {result.returncode}): {result.stderr.strip()}')
    if not re.search(rf'^{re.escape(fn)}:\s*$', result.stdout, re.M):
        raise ValueError(f'shdis printed no disassembly for {fn} in {ws}')
    return result.stdout


def pool_wrong(c_text, fn, ws, retail=None):
    """Report numeric P0 addresses missing from Sega's pool for this function."""
    have = {int(x, 16) for x in C_ADDRESS.findall(code_only(c_text))}
    retail = retail_asm(fn, ws) if retail is None else retail
    pool = {int(x, 16) for x in re.findall(r';\s*=\s*([0-9a-f]{8})\b', retail, re.I)}
    return [f'{value:08x}' for value in sorted(have - pool)]


def our_helpers(asm, fn):
    """SHC runtime helpers listed in our asm for fn, as Sega's table spells them (__slow_mvn -> _slow_mvn).
    SHC writes them under '; used runtime library name:' after the function label."""
    m = re.search(rf'^_{re.escape(fn)}:[^\n]*\n((?:[ \t]*;[^\n]*\n)*)', asm, re.M)
    if m is None:
        raise ValueError(f'no label for {fn} in our asm')
    names, listing = set(), False
    for line in m[1].splitlines():
        text = line.strip()[1:].strip()
        if text.startswith('used runtime library name'):
            listing = True
        elif listing and re.fullmatch(r'__\w+(?:\s*,\s*__\w+)*', text):
            # One line can list several: '; __quick_mvn, __slow_mvn, __quick_odd_mvn' (probe 2026-12-10).
            names.update(n.strip()[1:] for n in text.split(','))
        else:
            listing = False
    return names


def helpers_wrong(asm, fn, retail):
    """Differences between our runtime helpers and the underscore names in Sega's pool for fn.
    Probe 2026-12-10: fcmp masks the pool, so char b[0x25B0] (_slow_mvn) passed for Sega's _quick_mvn call."""
    theirs = set(re.findall(r';\s*=\s*[0-9a-f]{8} (_[A-Za-z]\w*)\s*$', retail, re.I | re.M))
    ours = our_helpers(asm, fn)
    return sorted(f'+{n}' for n in ours - theirs) + sorted(f'-{n}' for n in theirs - ours)


def judge(fn, body, run, asm, scores, matches):
    """One function's verdict line after fcmp: (ok, reason)."""
    if scores.get(fn) != '0' or fn not in matches:
        return False, 'expected SCORE 0 and MATCH from fcmp'
    retail = retail_asm(fn, run)
    wrong = pool_wrong(body, fn, run, retail)
    if wrong:
        return False, 'wrong address ' + ', '.join(wrong)
    helpers = helpers_wrong(asm, fn, retail)
    if helpers:
        return False, 'runtime helper differs (ours +, Sega -) ' + ' '.join(helpers)
    return True, ''


def run_copy(game, directory):
    """A private copy of ws-<game> ready for fcmp; returns (run dir, env, fcmp path)."""
    run = Path(directory)
    shutil.copytree(Path(work, 'ws-' + game), run, dirs_exist_ok=True)
    env_file = run / '.env'
    old_env = env_file.read_text(encoding='utf-8') if env_file.exists() else ''
    env_lines = [line for line in old_env.splitlines() if not re.match(r'\s*SDK_PATH=', line)]
    sdk = Path(work, 'hyb', 'shc-v5.1r03')
    env_file.write_text('\n'.join([f'SDK_PATH="{sdk}"', *env_lines]) + '\n', encoding='utf-8')
    env = dict(os.environ, PATH=work + os.pathsep + os.environ['PATH'], FCMP_DIR='build/mv')
    fc = 'tools/fcmp.py' if (run / 'tools/fcmp.py').exists() else 'tools/common/fcmp.py'
    return run, env, fc


def fcmp_unit(run, env, fc, source, names):
    """Run fcmp --score on names; returns (scores, matches, our asm) or raises with fcmp's error."""
    result = subprocess.run([sys.executable, fc, source, *names, '--score'], cwd=run,
                            env=env, capture_output=True, text=True, errors='replace')
    if result.returncode:
        raise ValueError(f'fcmp failed (exit {result.returncode}): {(result.stderr or result.stdout).strip()}')
    scores = dict(re.findall(r'^SCORE (\w+) (\d+)$', result.stdout, re.M))
    matches = set(re.findall(r'^(\w+)\s+MATCH\s+\d+ bytes of code$', result.stdout, re.M))
    asm = (run / 'build' / 'mv' / 'u.s').read_text(encoding='latin-1')
    return scores, matches, asm


def check(game, c_file, names):
    """Worker gate: compile c_file as one unit in a private copy and judge each function."""
    text = Path(c_file).read_text(encoding='latin1')
    bad = 0
    with tempfile.TemporaryDirectory(prefix=f'mc-run-{game}-', dir=work) as directory:
        run, env, fc = run_copy(game, directory)
        source = 'src/dk_check.c'
        (run / source).write_text(text, encoding='latin1', newline='\n')
        scores, matches, asm = fcmp_unit(run, env, fc, source, names)
        for fn in names:
            span = body_span(text, fn, c_file)
            ok, why = judge(fn, text[span[0]:span[1]], run, asm, scores, matches)
            print(f'{fn:28} {"PASS" if ok else "FAIL"}  {why}'.rstrip())
            bad += not ok
    print(f'{len(names) - bad} of {len(names)} pass the masked candidate check')
    return int(bool(bad))


def verify(game):
    destination = Path(OUT, game)
    saved = saved_index(destination / 'index.tsv')
    if not saved:
        raise ValueError(f'no saved {game} candidates to verify')
    by_unit = {}
    for fn, (unit, _) in saved.items():
        body = (destination / (fn + '.c')).read_text(encoding='latin1').rstrip('\n')
        by_unit.setdefault(unit, {})[fn] = body
    bad = 0
    with tempfile.TemporaryDirectory(prefix=f'mv-run-{game}-', dir=work) as directory:
        run, env, fc = run_copy(game, directory)
        for unit, bodies in by_unit.items():
            base = base_unit(game, unit)
            merged = replace_bodies(base.read_text(encoding='latin1'), bodies, base)
            source = f'src/{unit}.c'
            (run / source).write_text(merged, encoding='latin1', newline='\n')
            try:
                scores, matches, asm = fcmp_unit(run, env, fc, source, list(bodies))
            except ValueError as exc:
                print(f'{unit}: {exc}')
                bad += len(bodies)
                continue
            for fn, body in bodies.items():
                ok, why = judge(fn, body, run, asm, scores, matches)
                print(f'{fn:28} {"PASS" if ok else "FAIL"}  {unit}{": " + why if why else ""}')
                bad += not ok
    print(f'{len(saved) - bad} of {len(saved)} pass the masked candidate check')
    return int(bool(bad))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    collector = commands.add_parser('collect')
    collector.add_argument('game', choices=('ct1', 'ct2'))
    collector.add_argument('index', type=Path)
    verifier = commands.add_parser('verify')
    verifier.add_argument('game', choices=('ct1', 'ct2'))
    checker = commands.add_parser('check')
    checker.add_argument('game', choices=('ct1', 'ct2'))
    checker.add_argument('source', type=Path)
    checker.add_argument('functions', nargs='+')
    args = parser.parse_args()
    try:
        if args.command == 'collect':
            collect(args.game, args.index)
            return 0
        if args.command == 'check':
            return check(args.game, args.source, args.functions)
        return verify(args.game)
    except (OSError, ValueError) as exc:
        parser.exit(1, f'{args.command} failed: {exc}\n')


if __name__ == '__main__':
    sys.exit(main())
