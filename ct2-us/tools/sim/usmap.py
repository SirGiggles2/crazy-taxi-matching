"""The US target for tools/equiv.py: the European C and cases, carried to US addresses, checked against the US original.

    EQUIV_TARGET=us EQUIV_CC=gcc python3 tools/equiv.py src/<file>.c [function ...]     (or --us --gcc)

There is no European 1ST_READ.BIN (docs/findings/us-port.md section 1), so the reference side is the US original. Inputs:
  EQUIV_US_EXE    the US 1ST_READ.BIN (MK-51136 V1.004), default <repo>/../discdata/ct2-us/1ST_READ.BIN, linked at 0C010000
  EQUIV_US_MAP    the folder with eu2us.tsv and datamap.tsv (tools/usport/matcher.py), default <repo>/../tools/usport/out
What is carried, the same way as tools/usport/usproof.py (the prototype this ports; every rule here is one of its rules):
  - functions: a European name maps to its US address and size through eu2us.tsv rows of confidence high / medium / block /
    changed; the compiler runtime helpers (`_` names) and shc's struct-copy helpers FUN_0c07ff00 / FUN_0c07fdc8 whatever their
    confidence when they sit at exactly +0x700 (usproof verifier fix 1);
  - data names (globals.txt, symbols.txt) and the C's hex literals in 0C010000-0C310000 through the code map (high / medium /
    changed) and the learned data deltas (datamap.tsv: points with >= 2 votes and a majority, a point whose US target another point
    shares dropped: behave.py verifier fix); an address between two points of different deltas is carried with the US function's
    own pool (the one delta that lands on a word it loads) or not at all: such a function is skipped, never guessed;
  - case words (registers, poke addresses, 4-byte words of poke data, call answers) the same way (behave.Translator).
"""
import bisect
import collections
import json
import os
import re
import struct

IMG_LO, IMG_HI = 0x0C010000, 0x0C310000
US_BASE = 0x0C010000
USABLE = ('high', 'medium', 'block', 'changed')
STRETCH = os.environ.get('EQUIV_US_STRETCH', '1') != '0'
HEXLIT = re.compile(r'(?<![\w.])0x([0-9A-Fa-f]{7,8})\b')
DEF_RE = re.compile(r'^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*\n\{', re.M)


def repo_root():
    return os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def us_exe():
    return os.environ.get('EQUIV_US_EXE') or os.path.join(repo_root(), '..', 'discdata', 'ct2-us', '1ST_READ.BIN')


def map_dir():
    return os.environ.get('EQUIV_US_MAP') or os.path.join(repo_root(), '..', 'tools', 'usport', 'out')


def load_map(out):
    """rows {eu address: (eu size, name, us address, us size, confidence)}, data points [(eu address, delta)] (behave.load_map)."""
    rows = {}
    for line in open(os.path.join(out, 'eu2us.tsv')):
        if line.startswith('#'):
            continue
        p = line.rstrip('\n').split('\t')
        rows[int(p[0], 16)] = (int(p[1]), p[2], int(p[3], 16) if p[3] != '-' else None,
                               int(p[4]) if p[4] != '-' else None, p[5])
    pts, target = [], collections.Counter()
    for line in open(os.path.join(out, 'datamap.tsv')):
        if line.startswith('#'):
            continue
        p = line.rstrip('\n').split('\t')
        n, tot = map(int, p[2].split('/'))
        target[int(p[0], 16) + int(p[1])] += 1
        if n >= 2 and n * 2 > tot:
            pts.append((int(p[0], 16), int(p[1])))
    pts = sorted((a, d) for a, d in pts if target[a + d] == 1)
    return rows, pts


class Translator:
    """European RAM-image address -> US address (behave.Translator)."""

    def __init__(self, rows, pts):
        self.code = {a: r[2] for a, r in rows.items() if r[2] is not None and r[4] in ('high', 'medium', 'changed')}
        self.code_sorted = sorted(self.code)
        self.pts = pts
        self.keys = [p[0] for p in pts]
        self.missed = 0

    def data_delta(self, a):
        k = bisect.bisect_right(self.keys, a)
        if k == 0:
            return None
        left = self.pts[k - 1]
        right = self.pts[k] if k < len(self.pts) else None
        if left[0] == a:
            return left[1]
        if right is not None and right[1] == left[1]:
            return left[1]
        return None

    def addr(self, v):
        c = (v & 0x1FFFFFFF) | 0x0C000000
        hi = v & 0xE0000000
        if c in self.code:
            return hi | (self.code[c] & 0x1FFFFFFF)
        d = self.data_delta(c)
        if d is None and STRETCH:
            d = self.code_delta(c)
        return None if d is None else hi | ((c + d) & 0x1FFFFFFF)

    def code_delta(self, a):
        """[M1 addition, not in usproof] An address between two mapped functions (high / medium / changed) whose deltas are the
        same: that delta. The data map's own rule (the same learned delta on both sides) applied to the code map's points; it
        carries the float tables shc put between functions (carSpeedGripScale reads 0C012060..0C012084, between functions that
        all sit at +0 in 0C010080-0C0148F4: us-port.md section 2). EQUIV_US_STRETCH=0 turns it off."""
        k = bisect.bisect_right(self.code_sorted, a)
        if k == 0 or k >= len(self.code_sorted):
            return None
        lo, hi_ = self.code_sorted[k - 1], self.code_sorted[k]
        dl, dh = self.code[lo] - lo, self.code[hi_] - hi_
        return dl if dl == dh else None

    def word(self, v):
        if IMG_LO <= (v & 0x1FFFFFFF) | 0x0C000000 < IMG_HI and v >> 29 in (0, 4, 5):
            t = self.addr(v)
            if t is None:
                self.missed += 1
                return v
            return t
        return v

    def case(self, case):
        c = json.loads(json.dumps(case))
        regs = c.get('regs', {})
        for k, v in list(regs.items()):
            if k.startswith('r') and isinstance(v, str):
                regs[k] = '%08X' % self.word(int(v, 16))
        poke = {}
        for a, hexbytes in c.get('poke', {}).items():
            ai = int(a, 16)
            b = bytearray.fromhex(hexbytes)
            if len(b) % 4 == 0 and ai % 4 == 0:
                for o in range(0, len(b), 4):
                    w = int.from_bytes(b[o:o + 4], 'little')
                    b[o:o + 4] = self.word(w).to_bytes(4, 'little')
            poke['%08X' % self.word(ai)] = b.hex()
        c['poke'] = poke
        for call in c.get('calls', []):
            for k, v in list(call.items()):
                if k.startswith('r') and isinstance(v, str):
                    call[k] = '%08X' % self.word(int(v, 16))
        c.pop('entry', None)
        c.pop('end', None)
        return c


class US:
    def __init__(self):
        self.exe_path = os.path.abspath(us_exe())
        self.exe = open(self.exe_path, 'rb').read()
        self.rows, self.pts = load_map(map_dir())
        self.tr = Translator(self.rows, self.pts)
        self.by_name = {r[1]: (a, r) for a, r in self.rows.items()}

    def functions(self):
        """{name: (US address, US size)} of the European functions the map carries."""
        out = {}
        for a, (size, name, u, usize, conf) in self.rows.items():
            if u is None:
                continue
            if conf in USABLE or (u - a == 0x700 and (name.startswith('_') or name in ('FUN_0c07ff00', 'FUN_0c07fdc8'))):
                out[name] = (u, usize or size)
        return out

    def names(self, eu_names, funcs):
        """The equiv.names() table in US addresses: functions by the map, every other name (data) by the translator; a name
        neither carries is left out (a C that uses it cannot be linked at a true address)."""
        out = {n: u for n, (u, _) in funcs.items()}
        for n, a in eu_names.items():
            if n in out or n in self.by_name:
                continue
            t = self.tr.addr(a) if IMG_LO <= (a & 0x1FFFFFFF) | 0x0C000000 < IMG_HI else a
            if t is not None:
                out[n] = t
        return out

    def pool_words(self, u, size):
        import shdis
        word = lambda pc: struct.unpack_from('<H', self.exe, pc - US_BASE)[0]
        refs = set()
        reach = shdis.reachable(self.exe, US_BASE, u, u + size)
        for pc in sorted(x for x in reach if u <= x < u + size):
            _, pool, psize, _ = shdis.decode(word(pc), pc)
            if pool is not None and psize == 4 and US_BASE <= pool and pool + 4 <= US_BASE + len(self.exe):
                refs.add((struct.unpack_from('<I', self.exe, pool - US_BASE)[0] & 0x1FFFFFFF) | 0x0C000000)
        return refs

    def carry_c(self, text):
        """The C text with its RAM-image hex literals carried to US addresses; one the maps cannot carry is marked UNCARRIED.
        Comments go first (an address in a comment is not code), keeping the line count."""
        text = re.sub(r'/\*.*?\*/', lambda mo: '\n' * mo.group(0).count('\n'), text, flags=re.S)
        text = re.sub(r'//[^\n]*', '', text)

        def carry(mo):
            v = int(mo.group(1), 16)
            c = (v & 0x1FFFFFFF) | 0x0C000000
            if IMG_LO <= c < IMG_HI and v >> 29 in (0, 4, 5):
                t = self.tr.addr(v)
                return '0x%s /*UNCARRIED*/' % mo.group(1) if t is None else '0x%X' % t
            return mo.group(0)
        text = HEXLIT.sub(carry, text)
        return self.carry_local(text)

    def carry_local(self, text):
        unc = re.compile(r'0x([0-9A-Fa-f]{7,8}) /\*UNCARRIED\*/')
        out, pos = [], 0
        for m in DEF_RE.finditer(text):
            end = text.find('\n}', m.end())
            body = text[m.end():end]
            row = self.by_name.get(m.group(1))
            if 'UNCARRIED' in body and row and row[1][2] is not None:
                refs = self.pool_words(row[1][2], row[1][3] or row[1][0])

                def fix(mo):
                    v = (int(mo.group(1), 16) & 0x1FFFFFFF) | 0x0C000000
                    k = bisect.bisect_right(self.tr.keys, v)
                    ds = {self.tr.pts[j][1] for j in (k - 1, k) if 0 <= j < len(self.tr.pts)}
                    hits = [v + d for d in ds if v + d in refs]
                    return '0x%X' % hits[0] if len(hits) == 1 else mo.group(0)
                body = unc.sub(fix, body)
            out.append(text[pos:m.end()])
            out.append(body)
            pos = end
        out.append(text[pos:])
        return ''.join(out)


def bodies(text):
    """{name: body text} of the functions a (carried) C text defines."""
    out = {}
    for m in re.finditer(r'^(?:static\s+)?[A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;{)]*\)\s*\{', text, flags=re.M):
        depth, i = 1, m.end()
        while i < len(text) and depth:
            depth += {'{': 1, '}': -1}.get(text[i], 0)
            i += 1
        out[m.group(1)] = text[m.end():i]
    return out
