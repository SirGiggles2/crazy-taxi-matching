"""Test regrouping: for some groups from groups.py, compile the C files that hold the group's functions as ONE file
(so SHC can emit bsr between them) and compare the group's functions with Sega's bytes, before and after.
Stdlib only. Run in WSL from the repo root: python3 -I tools/shcmatch/grouptest.py ct1|ct2 [max_groups] [release]

Method: group g spans gen files F1..Fk. Write src/grp_<g>.c = the text of F1..Fk joined (each once). Compile it with the
repo's tools/fcmp.py. Functions of other groups in those files are compiled too and ignored. The 'before' status of a function
is its status from sweep.sh (file compiled alone). Nothing in the repo changes: files are written into a private copy.
"""
import os
import re
import shutil
import subprocess
import sys

game = sys.argv[1] if len(sys.argv) > 1 else sys.exit(__doc__)
maxg = int(sys.argv[2]) if len(sys.argv) > 2 else 12
rel = sys.argv[3] if len(sys.argv) > 3 else 'shc-v5.1r03'
W = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
run = os.path.join(W, 'gt-' + game)
shutil.rmtree(run, ignore_errors=True)
shutil.copytree(os.path.join(W, 'ws-' + game), run)
open(os.path.join(run, '.env'), 'w').write('SDK_PATH="%s"\n' % os.path.join(W, 'hyb', rel))
fc = 'tools/fcmp.py' if os.path.exists(os.path.join(run, 'tools/fcmp.py')) else 'tools/common/fcmp.py'
env = dict(os.environ, PATH=W + os.pathsep + os.environ['PATH'], FCMP_DIR='build/fcx')
before = {}
for line in open(os.path.join(W, 'res-%s' % game, rel + '.fn.tsv')):
    f, fn, st = line.rstrip('\n').split('\t')
    before[fn] = (f, st)
def merge(texts):
    """Join C files. A one-line declaration at file level (struct tag, prototype, extern, global) that an earlier
    file already has, word for word, is dropped; everything else stays in order."""
    seen, out = set(), []
    for t in texts:
        depth = 0
        for line in t.split('\n'):
            s = line.strip()
            top = depth == 0
            depth += line.count('{') - line.count('}')
            if top and depth == 0 and s.endswith(';') and not s.startswith(('/*', '//')):
                key = re.sub(r'\s+', ' ', s)
                if key in seen:
                    continue
                seen.add(key)
            out.append(line)
    return '\n'.join(out)


groups = []
for line in open(os.path.join(W, 'groups-%s.tsv' % game)):
    n, a, b, cnt, files, names = line.rstrip('\n').split('\t')
    fl = [x for x in files.split(',') if x and x != '?']
    names = names.split()
    # only groups where some function currently differs and the files are known
    miss = [x for x in names if before.get(x, (0, 'x'))[1] == 'differs']
    if len(fl) >= 2 and len(fl) <= 4 and 4 <= int(cnt) <= 40 and miss:
        groups.append((int(n), fl, names))
groups = groups[:maxg]
tot_b = tot_a = tot_n = 0
print('group  files  functions  match_before  match_after   (functions that exist in the compared files)')
for n, fl, names in groups:
    body = merge([open(os.path.join(run, 'src', f + '.c'), encoding='latin1').read() for f in fl])
    cf = os.path.join(run, 'src', 'grp_%d.c' % n)
    open(cf, 'w', encoding='latin1').write(body)
    r = subprocess.run(['python3', fc, 'src/grp_%d.c' % n], cwd=run, env=env, capture_output=True, text=True, errors='replace')
    after = {}
    for line in r.stdout.splitlines():
        p = line.split()
        if len(p) >= 2 and p[1] in ('MATCH', 'differs'):
            after[p[0]] = p[1]
    inn = [x for x in names if x in after and x in before]
    mb = sum(1 for x in inn if before[x][1] == 'MATCH')
    ma = sum(1 for x in inn if after[x] == 'MATCH')
    tot_b += mb
    tot_a += ma
    tot_n += len(inn)
    err = '' if after else '  [compile failed: %s]' % ' '.join(r.stdout.split())[:90]
    print('%5d %6d %10d %13d %12d%s' % (n, len(fl), len(inn), mb, ma, err))
print('total over %d groups: functions %d, match before %d, after %d' % (len(groups), tot_n, tot_b, tot_a))
