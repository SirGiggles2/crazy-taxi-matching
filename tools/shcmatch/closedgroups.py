"""List the open groups of functions that can be linked as one build unit today.   python3 tools/shcmatch/closedgroups.py [ct1|ct2] [all]

A group holds every bsr/bra target and every literal pool its functions use and has no benchmark function. By default only
groups that must be joined with a solved neighbour unit are printed (they were missed before); `all` prints the rest too.
Read only: it needs <game>-us/1ST_READ.BIN and prints addresses, sizes, the units to join and the open functions.
"""
import bisect,glob,os,re,struct,sys,json
G=sys.argv[1] if len(sys.argv)>1 else "ct1"
R=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))+"/"
H=R+G+"-us/"
lo,hi={"ct1":(0xC020000,0xC0A0000),"ct2":(0xC010000,0xC170000)}[G]
d=open(H+'1ST_READ.BIN','rb').read(); B=0x0C010000
locked=set(json.load(open(R+"tools/shcmatch/learn/benchmark.json"))["functions"][G])
cov=[]
for f in glob.glob(H+'src/**/*.c',recursive=True):
    m=re.match(r'/\* @unit ([0-9A-Fa-f]+)-([0-9A-Fa-f]+)',open(f,encoding='latin1').readline())
    if m: cov.append((int(m[1],16),int(m[2],16),os.path.basename(f)))
F=sorted((int(p[1],16),int(p[2]),p[3]) for p in (l.split() for l in open(H+'functions.txt',encoding='latin1')) if len(p)>3 and p[0]=='F' and int(p[1],16)-B+int(p[2])<len(d))
F=[f for f in F if lo<=f[0]<hi]; st=[f[0] for f in F]
idx=lambda a:max(0,bisect.bisect_right(st,a)-1)
info=[]
for a,n,name in F:
    U=a+n; tg=[]
    for p in range(a,a+n-1,2):
        o=struct.unpack_from('<H',d,p-B)[0]
        if o>>12 in(0xA,0xB):
            t=p+4+2*(((o&0xfff)^0x800)-0x800)
            if not a<=t<a+n: tg.append(t)
        elif o>>12==0xD: U=max(U,(p&~3)+8+4*(o&255))
        elif o>>12==9: U=max(U,p+6+2*(o&255))
    info.append((a,U,tg))
def unit(a): return next((c for c in cov if c[0]<=a<c[1]),None)
out={}
for i,(a,n,name) in enumerate(F):
    if unit(a): continue
    l,u=a,info[i][1]; ch=True
    while ch and u-l<12000:
        ch=False
        for c in cov:
            if c[0]<u and c[1]>l and (c[0]<l or c[1]>u): l=min(l,c[0]); u=max(u,c[1]); ch=True
        for j in range(max(0,idx(l)-12),idx(u-1)+1):
            L,U,t=info[j]
            if L<u and U>l:
                if L<l: l=L; ch=True
                if U>u: u=U; ch=True
                for q in t:
                    if not lo<=q<hi: continue
                    if q<l: l=q; ch=True
                    if q>=u: u=max(q+2,info[idx(q)][1]); ch=True
    if u-l>=12000: continue
    fs=[f for f in F if l<=f[0]<u]
    if any(f[2] in locked for f in fs): continue
    op=[f for f in fs if not unit(f[0])]; un=[c[2] for c in cov if l<=c[0]<u]
    out[(l,u)]=(op,un)
ks=sorted(out)
ks=[k for k in ks if not any(o!=k and o[0]>=k[0] and o[1]<=k[1] for o in ks) or sum(f[1] for f in out[k][0])<2500]
for l,u in ks:
    op,un=out[(l,u)]
    if "all" in sys.argv or un: print("%08X-%08X open %5d"%(l,u,sum(f[1] for f in op)),"joins",un[:6]," ".join("%s:%d"%(f[2],f[1]) for f in op[:14]))
