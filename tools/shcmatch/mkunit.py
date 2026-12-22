"""Build one C file per source-file group, so SHC can emit bsr between a group's functions. Stdlib only.
Run: python3 -I tools/shcmatch/mkunit.py ct1|ct2

Needs groups-<game>.tsv (groups.py), the workspace (workspace.sh) and sweep results (to know which of our files holds
each function). Writes $SHCWORK/units-<game>/grp_<n>.c and units-<game>/index.tsv.

A unit holds only the group's functions, in address order. Header part, built from the files they came from:
  - misc items (typedef, struct tag, global) once each, exact repeats dropped;
  - one prototype per name: a name defined in the unit gets the one from its own definition; other names keep their
    signature when every file agrees, else `RET name();` with the return type of the first file (parameters left open,
    because each of our files guessed its own);
Definitions are copied unchanged. Nothing in the repo changes.
"""
import os
import re
import sys
from collections import OrderedDict, defaultdict

game = sys.argv[1] if len(sys.argv) > 1 else sys.exit(__doc__)
work = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
src = os.path.join(work, 'ws-' + game, 'src')
outd = os.path.join(work, 'units-' + game)
os.makedirs(outd, exist_ok=True)
for f in os.listdir(outd):
    os.remove(os.path.join(outd, f))

HDR = re.compile(r'([A-Za-z_]\w*)\s*\(([^()]*)\)\s*$')
PROTO = re.compile(r'^(?!typedef)([\w\s\*]+?)\s*\**\s*([A-Za-z_]\w*)\s*\(([^()]*)\)\s*;\s*$')


def items(text):
    """Top-level items of a C file: (kind, name, text). kind: def, proto, misc."""
    out, cur, depth = [], [], 0
    for line in text.split('\n'):
        if not cur and (not line.strip() or line.lstrip().startswith(('/*', '//', '*'))) and depth == 0:
            continue
        cur.append(line)
        depth += line.count('{') - line.count('}')
        s = line.rstrip()
        if depth == 0 and (s.endswith(';') or s.endswith('}')):
            t = '\n'.join(cur)
            cur = []
            head = t.split('{', 1)[0].strip() if '{' in t else t.strip()
            if '{' in t:
                m = HDR.search(head)
                if m and not head.startswith(('typedef', 'struct')) or (m and re.match(r'^(struct|union)\s+\w+\s*\*', head)):
                    out.append(('def', m.group(1), t))
                    continue
                out.append(('misc', None, t))
            else:
                m = PROTO.match(t.strip())
                if m and '=' not in t:
                    out.append(('proto', m.group(2), t.strip()))
                else:
                    out.append(('misc', None, t))
    return out


def sig_of(header):
    """Normalised (return, params) of a prototype or definition header."""
    m = HDR.search(header.strip().rstrip(';'))
    ret = re.sub(r'\s+', ' ', header.strip().rstrip(';')[:m.start()]).strip()
    params = ','.join(re.sub(r'\s+', ' ', re.sub(r'\b[A-Za-z_]\w*$', '', p.strip()).strip() if re.search(r'[\s\*]\s*[A-Za-z_]\w*$', p.strip()) else p.strip()) for p in m.group(2).split(',') if p.strip() and p.strip() != 'void')
    return ret, params


def resolve_gnuc(text):
    """Keep what SHC sees: __GNUC__ is not defined. Handles #ifdef/#ifndef __GNUC__ [#else] #endif, no nesting."""
    out, keep, mode = [], True, None
    for line in text.split('\n'):
        s = line.strip()
        if s in ('#ifdef __GNUC__', '#ifndef __GNUC__'):
            mode = s
            keep = s.startswith('#ifndef')
            continue
        if mode and s == '#else':
            keep = not keep
            continue
        if mode and s == '#endif':
            mode, keep = None, True
            continue
        if keep:
            out.append(line)
    return '\n'.join(out)


cache = {}


def parsed(f):
    if f not in cache:
        raw = open(os.path.join(src, f + '.c'), encoding='latin1').read().replace('\r', '')
        raw = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group(0).count('\n'), raw, flags=re.S)   # SHC input has no comment text we need
        cache[f] = items(resolve_gnuc(raw))
    return cache[f]


file_of = {}
resdir = os.path.join(work, 'res-' + game)
rel = sorted(x for x in os.listdir(resdir) if x.endswith('.fn.tsv'))[0]
for line in open(os.path.join(resdir, rel)):
    u, fn, _ = line.rstrip('\n').split('\t')
    file_of.setdefault(fn, u)

# Functions of files the sweep rejected (asm-reject: other functions in them use SH4A-only opcodes) are still
# plain C. Take function -> file from the C text itself, sweep results first for the three names defined twice.
added = 0
for f in sorted(x[:-2] for x in os.listdir(src) if x.endswith('.c')):
    for kind, name, t in parsed(f):
        if kind == 'def' and name not in file_of:
            file_of[name] = f
            added += 1
print('%s: %d functions found only in the C text (files the sweep could not compile whole)' % (game, added))

index = []
nunits = 0
for line in open(os.path.join(work, 'groups-%s.tsv' % game)):
    n, a, b, cnt, files, names = line.rstrip('\n').split('\t')
    names = names.split()
    have = [x for x in names if x in file_of]
    if len(have) < int(os.environ.get('MKUNIT_MIN', '2')):     # MKUNIT_MIN=1: one-function files too
        continue
    fl = sorted({file_of[x] for x in have})
    defs = OrderedDict()
    misc, seen_m = [], set()
    sigs = defaultdict(OrderedDict)
    for f in fl:
        for kind, name, t in parsed(f):
            if kind == 'def' and name in have and name not in defs and file_of[name] == f:
                defs[name] = t
            elif kind == 'proto':
                sigs[name].setdefault(sig_of(t), t)
            elif kind == 'misc':
                key = re.sub(r'\s+', ' ', t).strip()
                if key not in seen_m:
                    seen_m.add(key)
                    misc.append(t)
    # A defined name that other files declared with another signature: other files' calls disagree with this
    # definition. Write the definition in K&R style (no prototype for the call checks) when every parameter is int-like;
    # K&R int parameters give the same code. Float parameters would be widened, so those stay as written.
    # A void definition whose value other files use (`t = f();`, `return f();`): give it the non-void type the callers
    # expect. A body that never sets a return value gives the same code under either type.
    for name in list(defs):
        d = sigs.get(name, {})
        nv = [k[0] for k in d if k[0].replace('extern', '').strip() != 'void']
        if nv and re.match(r'^\s*void\b', defs[name]):
            defs[name] = re.sub(r'^\s*void\b', max(set(nv), key=nv.count), defs[name], count=1)
    knr = {}
    for name in list(defs):
        if len(sigs.get(name, {})) > 0:
            hd = defs[name].split('{', 1)[0].strip()
            m = HDR.search(hd)
            parms = [p.strip() for p in m.group(2).split(',') if p.strip() and p.strip() != 'void']
            if parms and all(re.match(r'^(unsigned |signed |const )*(int|short|char|long|void ?\*|[A-Za-z_]\w* ?\*+)\s*\**\s*[A-Za-z_]\w*$', p) and 'float' not in p and 'double' not in p and '(' not in p for p in parms):
                names_t = []
                for p in parms:
                    mm = re.match(r'^(.*?[\s\*])([A-Za-z_]\w*)$', p)
                    names_t.append((mm.group(1).strip(), mm.group(2)))
                kr = hd[:m.start(2) - 1] + '(' + ', '.join(n for _, n in names_t) + ')\n' + '\n'.join('%s %s;' % (t, n) for t, n in names_t)
                defs[name] = kr + '\n{' + defs[name].split('{', 1)[1]
                knr[name] = re.sub(r'\s+', ' ', hd[:m.start()]).strip()
    protos = []
    for name, ret in knr.items():
        protos.append('%s %s();' % (ret, name))
    for name, d in sigs.items():
        if name in defs:
            continue
        if len(d) == 1:
            protos.append(next(iter(d.values())))
        else:
            rets = [k[0] for k in d]
            nv = [r for r in rets if r.replace('extern', '').strip() != 'void']
            ret = max(set(nv or rets), key=(nv or rets).count)
            protos.append('%s %s();' % (ret, name))
    body = []
    for x in have:
        if x in defs and x not in knr:
            hd = defs[x].split('{', 1)[0].strip()
            body.append(hd + ';')
    text = '/* group %s %s-%s: %s */\n' % (n, a, b, ' '.join(fl)) + '\n'.join(misc) + '\n' + '\n'.join(protos) + '\n' + '\n'.join(body) + '\n\n' + '\n\n'.join(defs[x] for x in have if x in defs) + '\n'
    open(os.path.join(outd, 'grp_%s.c' % n), 'w', encoding='latin1').write(text)
    index.append('%s\t%d\t%d\t%s' % (n, len(defs), len(names), ' '.join(fl)))
    nunits += 1
open(os.path.join(outd, 'index.tsv'), 'w').write('\n'.join(index) + '\n')
print('%s: %d units written to %s' % (game, nunits, outd))
