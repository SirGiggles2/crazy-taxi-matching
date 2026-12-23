#!/usr/bin/env python3
"""Try every mix of source variants for one function and rank them by differing instructions (WSL).

    python3 tools/shcmatch/alts.py FILE.c FUNCTION [MAX]

Write the choices in FILE.c as {{first|||second|||third}}. Each mix is compiled in parallel by the unit scorer (fcmp.py) of a workspace,
SHC_WS (default ~/shcmatch-work/ct1first/ws). Prints the best mixes and writes the best one to best_FILE.c beside FILE.c.
0 is only a candidate: pool words are ignored here, so a full link that prints MATCH is still the proof. About 100 mixes a second or two.
Worked cases: PutGridPoly 195 to 66, RailroadAreaCheck 32 to 16, ExecEndRoll to exact.
"""
import sys,os,re,itertools,random,subprocess,concurrent.futures as cf,shutil
H=os.path.expanduser('~/shcmatch-work'); os.environ['PATH']=H+':'+os.environ['PATH']
S=os.path.dirname(os.path.abspath(sys.argv[1]))+'/'
os.chdir(os.environ.get('SHC_WS',H+'/ct1first/ws'))
f,fn=os.path.basename(sys.argv[1]),sys.argv[2]; mx=int(sys.argv[3]) if len(sys.argv)>3 else 400
src=open(S+f).read()
parts=re.split(r'\{\{(.*?)\}\}',src,flags=re.S)
opts=[p.split('|||') for p in parts[1::2]]
perms=list(itertools.product(*[range(len(o)) for o in opts]))
print(len(perms),'combinations'); random.seed(1)
if len(perms)>mx: perms=random.sample(perms,mx)
def build(c): return ''.join(parts[0::2][i]+(opts[i][c[i]] if i<len(opts) else '') for i in range(len(parts[0::2])))
def run(k):
    t='prm_%d_%d'%(os.getpid(),k); c='src/%s.c'%t; o='build/fc_'+t
    open(c,'w').write(build(perms[k]))
    try: r=subprocess.run(['python3','tools/fcmp.py',c,fn,'-v'],env=dict(os.environ,FCMP_DIR=o),capture_output=True,text=True,timeout=60).stdout
    except Exception: r=''
    os.remove(c); shutil.rmtree(o,ignore_errors=True)
    if 'MATCH' in r.split('\n')[0]: return 0,perms[k]
    d=0;seen=0
    for l in r.splitlines():
        m=re.match(r'\s*>?\s*\d+\s+([0-9a-f]{4}) (.*?)\s*\|\s*([0-9a-f]{4}) (.*)',l)
        if not m: continue
        seen=1
        x,y=m.group(1),m.group(3)
        if x==y: continue
        if '(pc' in l or ',pc)' in l or re.search(r'mova|bf|bt|bra|bsr',m.group(2)):
            if x[:2]==y[:2]: continue
        d+=1
    return (d if seen else 9999),perms[k]
with cf.ThreadPoolExecutor(max(2,os.cpu_count()-2)) as ex: res=sorted(ex.map(run,range(len(perms))))
print(len(res),'tried'); 
for d,p in res[:8]: print(d,p)
open(S+'best_'+f,'w').write(build(res[0][1]))
