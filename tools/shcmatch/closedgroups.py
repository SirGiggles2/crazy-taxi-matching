"""List the open CT1 groups of functions that can be linked as one build unit today.

A group holds every bsr/bra target and every literal pool its functions use, touches no solved unit
and no benchmark function. Read only: it needs ct1-us/1ST_READ.BIN and prints addresses, sizes and names.

    python3 tools/shcmatch/closedgroups.py
"""
import bisect, glob, os, re, struct

R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '')
H = R + 'ct1-us/'
d = open(H + '1ST_READ.BIN', 'rb').read()
B = 0x0C010000
locked=set(re.findall(r'"(\w+)"',open(R+'tools/shcmatch/learn/benchmark.json').read()))
cov=[]
for f in glob.glob(H+'src/*.c'):
    m=re.match(r'/\* @unit ([0-9A-F]+)-([0-9A-F]+)',open(f,encoding='latin1').readline())
    if m: cov.append((int(m[1],16),int(m[2],16)))
F=sorted((int(p[1],16),int(p[2]),p[3]) for p in (l.split() for l in open(H+'functions.txt')) if len(p)>3 and p[0]=='F')
F=[f for f in F if 0xC020000<=f[0]<0xC075000]
st=[f[0] for f in F]
def idx(a): return bisect.bisect_right(st,a)-1
info=[]
for i,(a,n,name) in enumerate(F):
    L,U=a,a+n; tg=[]
    for p in range(a,a+n,2):
        o=struct.unpack_from('<H',d,p-B)[0]
        if o>>12 in(0xA,0xB):
            t=p+4+2*(((o&0xfff)^0x800)-0x800)
            if not a<=t<a+n: tg.append(t)
        elif o>>12==0xD: q=(p&~3)+4+4*(o&255); U=max(U,q+4)
        elif o>>12==9: q=p+4+2*(o&255); U=max(U,q+2)
    info.append((L,U,tg))
CS={f[0] for f in F if any(x<=f[0]<y for x,y in cov)}
isc=lambda a:a in CS
seen=set(); res=[]
for i,(a,n,name) in enumerate(F):
    if isc(a): continue
    l,u=a,info[i][1]
    ch=True
    while ch and u-l<9000:
        ch=False
        # pools: any function overlapping [l,u) joins; earlier functions whose pool reaches past l
        j0,j1=idx(l),idx(u-1)
        for j in range(max(0,j0-12),j1+1):
            L,U,t=info[j]
            if L<u and U>l:
                if L<l: l=L; ch=True
                if U>u: u=U; ch=True
                for q in t:
                    if q<l: l=q; ch=True
                    if q>=u: u=max(q+2,info[idx(q)][1]); ch=True
    if (l,u) in seen: continue
    seen.add((l,u))
    fs=F[bisect.bisect_left(st,l):bisect.bisect_left(st,u)]
    if u-l>=9000: continue
    if any(f[2] in locked for f in fs) or any(isc(f[0]) for f in fs): continue
    # drop supersets: keep minimal
    res.append((l,u,fs))
res=[r for r in res if not any(o is not r and o[0]>=r[0] and o[1]<=r[1] for o in res) or r[1]-r[0]<3000]
for l,u,fs in res: print('%08X-%08X %5d big %4d  %s'%(l,u,u-l,max(f[1] for f in fs),' '.join('%s:%d'%(f[2],f[1]) for f in fs))[:330])
