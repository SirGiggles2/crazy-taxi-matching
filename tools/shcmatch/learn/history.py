"""Local metadata for bounded rewrite searches. Never store source or game bytes."""
from collections import Counter
from functools import lru_cache
import hashlib
import json
import os
from pathlib import Path
import re
import shutil


def fingerprint(*parts):
    digest = hashlib.sha256()
    for part in parts:
        data = part if isinstance(part, bytes) else part.encode('utf8')
        digest.update(len(data).to_bytes(8, 'little'))
        digest.update(data)
    return digest.hexdigest()


def compiler_path(tree):
    env = Path(tree, '.env')
    path = os.environ.get('PATH', '')
    if env.is_file():
        match = re.search(r'^\s*DC_WIBO="?([^"\n]+)', env.read_text(), re.M)
        if match:
            path = match[1] + os.pathsep + path
    return path


def compiler_key(tree, header):
    """Track the active SHC release, tool inputs and the rules producing each candidate."""
    root = Path(tree)
    tools = root / 'tools'
    local = Path(__file__).resolve().parent
    env = (root / '.env').read_text()
    paths = dict(re.findall(r'^\s*(SDK(?:_R\d+)?_PATH)="?([^"\n]+)', env, re.M))
    files = [root / name for name in ('1ST_READ.BIN', 'BASE', 'functions.txt')]
    files += [tools / 'fcmp.py', local / 'core.py', local / 'history.py',
              local.parent / 'reword.py', local.parent / 'codediff.py', local.parent / 'wordsearch.py']
    files += sorted((tools / '1-2-baseline').glob('shc_flags*.txt'))
    files += [tools / '1-2-baseline' / name for name in ('sdk_masked.py', 'fill.py')]
    files.append(Path(shutil.which('wibo', path=compiler_path(tree)) or 'wibo'))
    for key in ['SDK_PATH'] + ['SDK_R' + rel + '_PATH' for rel in re.findall(r'\+r(\d\d)\b', header)]:
        directory = paths.get(key) if key == 'SDK_PATH' else os.getenv(key) or paths.get(key)
        if directory:
            base = Path(directory) if key != 'SDK_PATH' else Path(directory) / 'bin'
            files += sorted(p for p in base.rglob('*') if p.is_file())
    options = re.sub(r'@unit\s+\S+', '@unit', header)
    return fingerprint(options, *(fingerprint(p.name, p.read_bytes()) for p in files))


@lru_cache(maxsize=2048)
def features(label):
    """Keep the kind and side of a difference. Group related SHC instructions."""
    if label.startswith(('REG ', 'ORDER ')):
        kind, body = label.split(' ', 1)
        parts = [body]
    else:
        pair = re.fullmatch(r'C\[(.*?)\] S\[(.*?)\]', label)
        if not pair:
            return None
        parts = pair.groups()
        kind = 'replace' if all(parts) else 'extra' if parts[0] else 'missing'
    tokens = set()
    for side, part in enumerate(parts):
        for insn in part.split(' / '):
            if not insn:
                continue
            op = insn.split()[0]
            if op in ('mov', 'mov.b', 'mov.w', 'mov.l', 'mova'):
                # Never treat a store as a register move or a load.
                family = 'store' if ',@' in insn else 'move'
            elif op in ('bsr', 'bsrf', 'jsr'):
                family = 'call'
            else:
                family = op
            tokens.add((side, family))
    return kind, frozenset(tokens)


def related(left, right):
    a, b = features(left), features(right)
    if not a or not b or a[0] != b[0]:
        return False
    # Permit a shorter pattern inside a larger one. A single common
    # instruction in two otherwise unrelated long patterns is insufficient.
    overlap = len(a[1] & b[1])
    return overlap > 0 and 2 * overlap >= min(len(a[1]), len(b[1]))


class History:
    def __init__(self, path, game, fn, source, compiler, seed, mismatch, baseline=False):
        self.path = Path(path) if path else None
        self.context = dict(game=game, fn=fn, source=fingerprint(source), compiler=compiler,
                            seed=seed, mismatch=mismatch)
        self.seen = set()
        self.wins = Counter()
        self.tries = Counter()
        self.near_wins = Counter()
        self.near_tries = Counter()
        if not self.path:
            return
        self.path.parent.mkdir(parents=True, exist_ok=True)
        if not self.path.exists() or baseline:
            return
        with self.path.open(encoding='utf8') as rows:
            for line in rows:
                try:
                    row = json.loads(line)
                except json.JSONDecodeError:
                    continue  # a worker may have been interrupted while appending
                if row.get('game') != game or row.get('compiler') != compiler:
                    continue
                if row['fn'] == fn and row['source'] == self.context['source']:
                    self.seen.add(row['candidate'])
                elif row['fn'] != fn and '+' not in row['rule']:
                    if row['mismatch'] == mismatch:
                        wins, tries = self.wins, self.tries
                    elif related(row['mismatch'], mismatch):
                        wins, tries = self.near_wins, self.near_tries
                    else:
                        continue
                    tries[row['rule']] += 1
                    wins[row['rule']] += row['result'] == 'better'

    def weighted(self, rules):
        # Cap influence and keep every old rule available for exploration.
        bonus = []
        for rule in dict.fromkeys(rules):
            name = rule.__name__
            if self.wins[name]:
                bonus.extend([rule] * (1 + 5 * self.wins[name] // self.tries[name]))
            elif not self.tries[name] and self.near_wins[name]:
                # Direct evidence takes priority, including failed attempts.
                # Shrink weak evidence and cap at two extra tickets per rule.
                count = 1 + int(4 * self.near_wins[name] >= self.near_tries[name] + 4)
                bonus.extend([rule] * count)
        return rules + bonus

    def record(self, candidate, rule, before, after):
        if self.path:
            result = 'nocompile' if after == 9999 else 'lost' if after == 9998 else 'better' if after < before else 'same' if after == before else 'worse'
            row = dict(self.context, candidate=candidate, rule=rule, before=before,
                       after=None if after >= 9998 else after, result=result)
            with self.path.open('a', encoding='utf8') as out:
                out.write(json.dumps(row, sort_keys=True) + '\n')
