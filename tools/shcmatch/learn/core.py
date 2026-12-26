#!/usr/bin/env python3
"""Shared parts of the learning matcher pilot: game images, masked compare, the benchmark guard, and one cached compile.

Run in WSL. Needs $SHCWORK (default ~/shcmatch-work) with ws-ct1 or ws-ct2 and hyb/shc-v5.1r03 (tools/shcmatch/README.md).
Compiling and comparing is done by each game's tools/fcmp.py, unchanged. Scratch and cache: $LEARNWORK (default ~/learn).
"""
from functools import lru_cache
from pathlib import Path
from bisect import bisect_right
import difflib, hashlib, json, os, re, struct, signal, subprocess, sys, tempfile, threading, time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..', '..'))
W = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
L = os.environ.get('LEARNWORK') or os.path.expanduser('~/learn')


def workspace(game):
    if game not in ('ct1', 'ct2'):
        raise ValueError(game)
    return os.path.join(W, 'ws-' + game)


SDK = os.path.join(W, 'hyb', 'shc-v5.1r03')
LOCK = os.path.join(HERE, 'benchmark.json')


class Locked(Exception):
    pass


def _masker():
    sys.path.insert(0, os.path.join(REPO, 'ct2-us', 'tools'))
    import toolpath  # noqa: F401
    old, sys.argv = sys.argv, ['x']
    try:
        import sdk_masked as M
    finally:
        sys.argv = old
    return M.mask


mask = _masker()


class Image:
    def __init__(self, path, base):
        self.data, self.base = Path(path).read_bytes(), base

    def code(self, addr, size):
        """A function's instruction words, up to its first literal pool: the same limit fcmp.py --score uses."""
        off = addr - self.base
        size = max(0, min(size, len(self.data) - off))
        ws = struct.unpack_from('<%dH' % (size // 2), self.data, off)
        lim, n = addr + size, 0
        for j, w in enumerate(ws):
            pc = addr + 2 * j
            if pc >= lim:
                break
            if w >> 12 == 0xD:
                t = (pc & ~3) + 4 + (w & 0xFF) * 4
                if addr < t < lim:
                    lim = t
            n = j + 1
        return tuple(ws[:n])


def switch_targets(ws, j, address):
    # SHC bounded word table: mov #count,Rn / cmp/hs Rn,R0 / bt default /
    # shll R0 / mov R0,Rn / mova table,R0 / mov.w @(R0,Rn),R0 / braf R0.
    if j < 7 or j + 1 >= len(ws) or ws[j] != 0x0023:
        return None
    count, cmp, bt, shift, copy, mova, load = ws[j-7:j]
    reg = (count >> 8) & 15
    if (count >> 12 != 0xE or not 0 < count & 255 < 128 or not reg
            or cmp != 0x3002 | reg << 4 or bt >> 8 != 0x89 or shift != 0x4000
            or copy != 0x6003 | reg << 8 or mova >> 8 != 0xC7 or load != 0x000D | reg << 4):
        return None
    start = (((address + 2 * (j - 2)) & ~3) + 4 + 4 * (mova & 255) - address) // 2
    end = start + (count & 255)
    if start < j + 2 or end > len(ws):
        return None
    entries = ws[start:end]
    targets = [j + 2 + d // 2 for d in entries]
    if any(d & 1 or d >= 0x8000 for d in entries) or not all(end <= t < len(ws) for t in targets):
        return None
    return targets


def flow(ws, address=0):
    """The instructions a function can reach, in address order, without its literal pools. None for unknown indirect jumps.

    Image.code() stops at the first pool, so everything after a pool in the middle was invisible and our longer code always
    looked wrong. Both sides go through this, so the two streams are cut the same way."""
    seen, todo, n = set(), [0], len(ws)
    while todo:
        j = todo.pop()
        while 0 <= j < n and j not in seen:
            seen.add(j)
            w = ws[j]
            if w & 0xF0FF in (0x0023, 0x0003):                       # braf (a table) and bsrf (a call)
                if w & 0xF0FF == 0x0023:
                    targets = switch_targets(ws, j, address)
                    if targets is None:
                        return None
                    seen.add(j + 1)
                    todo.extend(targets)
                    break
            if w >> 8 in (0x89, 0x8B, 0x8D, 0x8F):                   # bt bf bt/s bf/s
                d = w & 0xFF
                todo.append(j + 2 + (d - 0x100 if d & 0x80 else d))
            elif w >> 12 == 0xA:                                     # bra
                d = w & 0xFFF
                seen.add(j + 1)
                todo.append(j + 2 + (d - 0x1000 if d & 0x800 else d))
                break
            elif w == 0x000B or w & 0xF0FF == 0x402B or w == 0x002B:  # rts, jmp, rte
                seen.add(j + 1)
                break
            j += 1
    return [ws[j] for j in sorted(seen) if j < n]


def effects(ws):
    """(calls, stores outside the stack)."""
    calls = sum(w & 0xF0FF in (0x400B, 0x402B, 0x0003) or w >> 12 == 0xB for w in ws)
    st = 0
    for w in ws:
        t, rn, lo = w >> 12, w >> 8 & 15, w & 15
        st += rn != 15 and (t == 1 or t == 2 and lo < 3 or t == 0 and lo in (4, 5, 6) or t == 15 and lo in (7, 10)) \
            or w >> 8 in (0xC0, 0xC1, 0xC2) or w >> 8 in (0x80, 0x81) and w >> 4 & 15 != 15
    return calls, st


def lost(before, after, orig):
    """True when a rewrite dropped a call or a store that Sega has: a better score that way is not progress."""
    return any(a < b and a < o for b, a, o in zip(effects(before), effects(after), effects(orig)))


def read_image(directory):
    root = Path(directory)
    return Image(root / '1ST_READ.BIN', int((root / 'BASE').read_text().strip(), 16))


def ct1_image():
    # lock.py reads the original game directly, before the compare workspace exists.
    return read_image(os.path.join(REPO, 'ct1-us'))


@lru_cache(maxsize=2)
def image(game):
    return read_image(workspace(game))


def ct2_image():
    return image('ct2')


@lru_cache(maxsize=2)
def functions(game):
    out = {}
    with open(os.path.join(workspace(game), 'functions.txt')) as rows:
        for line in rows:
            p = line.split()
            if len(p) >= 4 and p[0] == 'F':
                out.setdefault(p[3], (int(p[1], 16), int(p[2])))
    # Some size estimates overlap the next function. A tail branch to that
    # entry must not pull its body into the current function.
    starts = sorted({a for a, _ in out.values()})
    for name, (addr, size) in out.items():
        i = bisect_right(starts, addr)
        if i < len(starts):
            out[name] = (addr, min(size, starts[i] - addr))
    return out


def ct2_functions():
    return functions('ct2')


@lru_cache(maxsize=None)
def sega(fn, game='ct2'):
    """Reachable instructions, or the prefix before the first pool for a jump table."""
    img = image(game)
    a, size = functions(game)[fn]
    off = a - img.base
    if off < 0 or off >= len(img.data):
        raise ValueError(f'{game} {fn} outside image')
    words = struct.unpack_from('<%dH' % (min(size, len(img.data) - off) // 2), img.data, off)
    f = flow(words, a)
    return (tuple(f), True) if f is not None else (img.code(a, size), False)


def ours(fn, words, game='ct2'):
    f = flow(words, functions(game)[fn][0]) if sega(fn, game)[1] else None
    return tuple(f) if f is not None else tuple(words)


@lru_cache(maxsize=65536)
def distance(fn, mine, game='ct2'):
    """Instructions the two sides do not have in common, addresses masked, over the whole function."""
    a, b = mask(mine), mask(sega(fn, game)[0])
    return len(a) + len(b) - 2 * sum(x[2] for x in difflib.SequenceMatcher(None, a, b, autojunk=False).get_matching_blocks())


def judge(r, game='ct2'):
    """Preserve fcmp's prefix score and also score the reachable instructions after pools."""
    if 'fcmp' in r:
        if r['game'] != game:
            raise ValueError('result belongs to another game')
        return r
    out = dict(r, game=game, fcmp=r['score'], fns={}, score={})
    for fn, n in r['score'].items():
        w = r['fns'].get(fn) or (image(game).code(*functions(game)[fn]) if n == 0 else None)
        if w:
            out['fns'][fn] = ours(fn, w, game)
            out['score'][fn] = distance(fn, out['fns'][fn], game)
    return out


# ---- benchmark guard -------------------------------------------------------------------------------------------------
_lock = None


def locked():
    global _lock
    if _lock is None:
        if not os.path.exists(LOCK):
            raise Locked('no benchmark.json: run lock.py first. Nothing may learn before the benchmark is locked.')
        _lock = json.loads(Path(LOCK).read_text())
    return _lock


def guard(fn, game='ct2', allow=()):
    """Raise Locked when a function belongs to a benchmark set. allow: set names a benchmark run may open."""
    r = locked()['functions'][game].get(fn)
    if r and r['set'] not in allow:
        raise Locked('%s %s is locked (%s, %s)' % (game, fn, r['set'], r['why']))
    return fn


# ---- compile + compare, cached on the whole compiler context ----------------------------------------------------------
def _sha(*parts):
    h = hashlib.sha256()
    for p in parts:
        h.update(p if isinstance(p, bytes) else p.encode('latin1', 'replace'))
        h.update(b'\0')
    return h.hexdigest()


def _tree(d):
    out = []
    for r, _, fs in sorted(os.walk(d)):
        for f in sorted(fs):
            p = os.path.join(r, f)
            out.append(os.path.relpath(p, d) + ':' + hashlib.sha256(Path(p).read_bytes()).hexdigest())
    return '\n'.join(out)


@lru_cache(maxsize=2)
def releases(game):
    """Alternate SHC versions configured by start.sh, with the same overrides as fcmp.py."""
    settings = {}
    for env in (Path(REPO, game + '-us', '.env'), Path(workspace(game), '.env')):
        if env.is_file():
            settings.update(re.findall(r'^\s*(SDK_R\d+_PATH)="?([^"\n]+)', env.read_text(), re.M))
    settings.update((k, v) for k, v in os.environ.items() if v and re.fullmatch('SDK_R[0-9]+_PATH', k))
    return sorted(settings.items())


@lru_cache(maxsize=2)
def context(game='ct2'):
    """Fingerprint the game, compiler, all selectable flag sets, comparer and inputs."""
    root = Path(workspace(game))
    flags = sorted((root / 'tools/1-2-baseline').glob('shc_flags*.txt'))
    return _sha(game, _tree(os.path.join(SDK, 'bin')), Path(W, 'wibo').read_bytes(),
                *(key + _tree(path) for key, path in releases(game)),
                *(p.name.encode() + p.read_bytes() for p in flags),
                *((root / f).read_bytes() for f in ('tools/fcmp.py', 'tools/1-2-baseline/sdk_masked.py',
                                                     'BASE', '1ST_READ.BIN', 'functions.txt')))


def key(text, game='ct2'):
    """The C text holds the unit's options (first line) and every function around the one under test."""
    if re.search(r'^\s*#\s*include', text, re.M):
        raise ValueError('includes are not in the key yet: inline them')
    return _sha(context(game), text)


_tl = threading.local()


def _dir(game):
    if not hasattr(_tl, 'dirs'):
        _tl.dirs = {}
    if game not in _tl.dirs:
        root = Path(L, 'w', game)
        root.mkdir(parents=True, exist_ok=True)
        tmp = tempfile.TemporaryDirectory(dir=root)
        d = Path(tmp.name)
        (d / 'src').mkdir()
        for x in ('tools', '1ST_READ.BIN', 'BASE', 'functions.txt'):
            (d / x).symlink_to(Path(workspace(game), x).resolve())
        settings = [('SDK_PATH', SDK)] + releases(game)
        (d / '.env').write_text(''.join(f'{key}="{value}"\n' for key, value in settings))
        _tl.dirs[game] = tmp
    return _tl.dirs[game].name


def compile_unit(text, game='ct2'):
    """Compile through the cache and judge whole functions."""
    return judge(_compile(text, game), game)


def _compile(text, game):
    """{'ok', 'fns': {name: [words]}, 'score': {name: n}, 'secs', 'cached'}; secs is the time of the real compile."""
    k = key(text, game)
    p = os.path.join(L, 'cache', game, k[:2], k + '.json')
    if os.path.exists(p):
        r = json.loads(Path(p).read_text())
        r['cached'] = True
        return r
    d = _dir(game)
    # Only the compiler needs a temporary @unit line for Partial options.
    from codediff import with_options
    Path(d, 'src', 'u.c').write_text(with_options(text) or text, encoding='latin1')
    t = time.time()
    env = dict(os.environ, PATH=W + ':' + os.environ['PATH'], FCMP_DIR='build/fc')
    # SHC can wait for input or outlive fcmp. Stop the whole private group on timeout.
    with subprocess.Popen([sys.executable, 'tools/fcmp.py', 'src/u.c', '--score', '-v'],
                          cwd=d, env=env, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE, text=True, errors='replace', start_new_session=True) as child:
        try:
            out, err = child.communicate(timeout=60)
        except subprocess.TimeoutExpired:
            os.killpg(child.pid, signal.SIGKILL)
            child.communicate()
            out, err = '', 'timeout'
    r = {'ok': False, 'fns': {}, 'score': {}, 'secs': round(time.time() - t, 3)}
    fn = None
    for l in out.splitlines():
        m = re.match(r'SCORE (\S+) (\d+)$', l)
        if m:
            fn = m.group(1)
            r['score'][fn], r['fns'][fn] = int(m.group(2)), []
            continue
        m = re.match(r'  [> ]\s*\d+  ([0-9a-f]{4}) ', l)
        if m and fn:
            r['fns'][fn].append(int(m.group(1), 16))
    r['ok'] = bool(r['score'])
    if not r['ok']:
        r['err'] = (out + err)[-600:]
        r['cached'] = False
        return r  # transient failures must be retryable
    os.makedirs(os.path.dirname(p), exist_ok=True)
    tmp = p + '.%d.%d' % (os.getpid(), threading.get_ident())
    Path(tmp).write_text(json.dumps(r))
    os.replace(tmp, p)
    r['cached'] = False
    return r


def spots(mine, orig):
    """The separate places two instruction streams differ, addresses masked: (mine lo, hi, orig lo, hi)."""
    a, b = mask(tuple(mine)), mask(tuple(orig))
    return [(i1, i2, j1, j2) for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes()
            if tag != 'equal']
