#!/usr/bin/env python3
"""Shared parts of the learning matcher pilot: game images, masked compare, the benchmark guard, and one cached compile.

Run in WSL. Needs $SHCWORK (default ~/shcmatch-work) with ws-ct2 and hyb/shc-v5.1r03 (tools/shcmatch/README.md).
Compiling and comparing is done by ct2-us/tools/fcmp.py, unchanged. Scratch and cache: $LEARNWORK (default ~/learn).
"""
import difflib, hashlib, json, os, re, struct, subprocess, sys, threading, time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..', '..'))
W = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
L = os.environ.get('LEARNWORK', os.path.expanduser('~/learn'))
WS = os.path.join(W, 'ws-ct2')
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
        self.data, self.base = open(path, 'rb').read(), base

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


def ct2_image():
    return Image(os.path.join(WS, '1ST_READ.BIN'), int(open(os.path.join(WS, 'BASE')).read().strip(), 16))


def ct1_image():
    return Image(os.path.join(REPO, 'crazy-taxi-decomp', 'us_1ST_READ.BIN'), 0x0C010000)


def ct2_functions():
    out = {}
    for l in open(os.path.join(WS, 'functions.txt')):
        p = l.split()
        if len(p) >= 4 and p[0] == 'F':
            out.setdefault(p[3], (int(p[1], 16), int(p[2])))
    return out


# ---- benchmark guard -------------------------------------------------------------------------------------------------
_lock = None


def locked():
    global _lock
    if _lock is None:
        if not os.path.exists(LOCK):
            raise Locked('no benchmark.json: run lock.py first. Nothing may learn before the benchmark is locked.')
        _lock = json.load(open(LOCK))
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
            out.append(os.path.relpath(p, d) + ':' + hashlib.sha256(open(p, 'rb').read()).hexdigest())
    return '\n'.join(out)


_ctx = None


def context():
    """Everything besides the C text that can change the result: compiler programs, wibo, flags, comparer, image, table."""
    global _ctx
    if _ctx is None:
        one = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()
        _ctx = _sha(_tree(os.path.join(SDK, 'bin')), one(os.path.join(W, 'wibo')),
                    one(os.path.join(WS, 'tools', '1-2-baseline', 'shc_flags.txt')), one(os.path.join(WS, 'tools', 'fcmp.py')),
                    one(os.path.join(WS, '1ST_READ.BIN')), one(os.path.join(WS, 'functions.txt')))
    return _ctx


def key(text):
    """The C text holds the unit's options (first line) and every function around the one under test."""
    if re.search(r'^\s*#\s*include', text, re.M):
        raise ValueError('includes are not in the key yet: inline them')
    return _sha(context(), text)


_tl, _n, _nlock = threading.local(), [0], threading.Lock()


def _dir():
    if not hasattr(_tl, 'd'):
        with _nlock:
            _n[0] += 1
            k = _n[0]
        d = os.path.join(L, 'w', '%d-%d' % (os.getpid(), k))
        os.makedirs(os.path.join(d, 'src'), exist_ok=True)
        for x in ('tools', '1ST_READ.BIN', 'BASE', 'functions.txt'):
            if not os.path.lexists(os.path.join(d, x)):
                os.symlink(os.path.join(WS, x), os.path.join(d, x))
        open(os.path.join(d, '.env'), 'w').write('SDK_PATH="%s"\n' % SDK)
        _tl.d = d
    return _tl.d


def compile_unit(text):
    """{'ok', 'fns': {name: [words]}, 'score': {name: n}, 'secs', 'cached'}; secs is the time of the real compile."""
    k = key(text)
    p = os.path.join(L, 'cache', k[:2], k + '.json')
    if os.path.exists(p):
        r = json.load(open(p))
        r['cached'] = True
        return r
    d = _dir()
    open(os.path.join(d, 'src', 'u.c'), 'w', encoding='latin1').write(text)
    t = time.time()
    env = dict(os.environ, PATH=W + ':' + os.environ['PATH'], FCMP_DIR='build/fc')
    try:
        q = subprocess.run(['python3', 'tools/fcmp.py', 'src/u.c', '--score', '-v'], cwd=d, env=env, capture_output=True,
                           text=True, errors='replace', timeout=60)
        out, err = q.stdout, q.stderr
    except subprocess.TimeoutExpired:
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
    os.makedirs(os.path.dirname(p), exist_ok=True)
    tmp = p + '.%d.%d' % (os.getpid(), threading.get_ident())
    json.dump(r, open(tmp, 'w'))
    os.replace(tmp, p)
    r['cached'] = False
    return r


def spots(mine, orig):
    """The separate places two instruction streams differ, addresses masked: (mine lo, hi, orig lo, hi)."""
    a, b = mask(tuple(mine)), mask(tuple(orig))
    return [(i1, i2, j1, j2) for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes()
            if tag != 'equal']
