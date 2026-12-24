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


def reach(ws):
    """Where the instructions stand that a function can reach, in order; None when it jumps through a table."""
    seen, todo, n = set(), [0], len(ws)
    while todo:
        j = todo.pop()
        while 0 <= j < n and j not in seen:
            seen.add(j)
            w = ws[j]
            if w & 0xF0FF in (0x0023, 0x0003):                       # braf (a table) and bsrf (a call)
                if w & 0xF0FF == 0x0023:
                    return None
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
    return [j for j in sorted(seen) if j < n]


def flow(ws):
    """The instructions a function can reach, in address order, without its literal pools. None when it jumps through a table.

    Image.code() stops at the first pool, so everything after a pool in the middle was invisible and our longer code always
    looked wrong. Both sides go through this, so the two streams are cut the same way."""
    at = reach(ws)
    return None if at is None else [ws[j] for j in at]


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


def ct2_image():
    return Image(os.path.join(WS, '1ST_READ.BIN'), int(open(os.path.join(WS, 'BASE')).read().strip(), 16))


def ct1_image():
    return Image(os.path.join(REPO, 'crazy-taxi-decomp', 'us_1ST_READ.BIN'), 0x0C010000)


def ct2_words(fn, _c={}):
    """All of Sega's words for one function, pools included."""
    if not _c:
        _c['img'], _c['fns'] = ct2_image(), ct2_functions()
    a, size = _c['fns'][fn]
    off = a - _c['img'].base
    return struct.unpack_from('<%dH' % (max(0, min(size, len(_c['img'].data) - off)) // 2), _c['img'].data, off)


def sega(fn, _c={}):
    """(instructions, whole): whole is False for a jump-table function, where only the part up to the first pool is compared."""
    if fn not in _c:
        w = ct2_words(fn)
        f = flow(w)
        a, size = ct2_functions_cached()[fn]
        _c[fn] = (tuple(f), True) if f is not None else (_image().code(a, size), False)
    return _c[fn]


def _image(_c=[]):
    if not _c:
        _c.append(ct2_image())
    return _c[0]


def ct2_functions_cached(_c=[]):
    if not _c:
        _c.append(ct2_functions())
    return _c[0]


def ours(fn, words):
    f = flow(words) if sega(fn)[1] else None
    return tuple(f) if f is not None else tuple(words)


_dist = {}


def distance(fn, mine):
    """Instructions the two sides do not have in common, addresses masked, over the whole function."""
    k = (fn, mine)
    if k not in _dist:
        a, b = mask(mine), mask(sega(fn)[0])
        _dist[k] = len(a) + len(b) - 2 * sum(x[2] for x in difflib.SequenceMatcher(None, a, b, autojunk=False).get_matching_blocks())
    return _dist[k]


def judge(r):
    """compile_unit's result with whole-function numbers: 'fns' without pools, 'score' as distance(). fcmp's own stay in 'fcmp'."""
    if 'fcmp' in r:
        return r
    out = dict(r, fcmp=r['score'], fns={}, score={})
    for fn, n in r['score'].items():
        # fcmp prints no listing for a full match: what it compared is Sega's code up to the first pool
        w = r['fns'].get(fn) or (_image().code(*ct2_functions_cached()[fn]) if n == 0 else None)
        if w:
            out['fns'][fn] = ours(fn, w)
            out['score'][fn] = distance(fn, out['fns'][fn])
    return out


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
    """Compile through the cache and judge whole functions."""
    return judge(_compile(text))


def _compile(text):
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
