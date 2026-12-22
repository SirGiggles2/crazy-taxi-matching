"""Run with python3 -I -B from reshaped/jet-set-radio fed6789, passing Taxi repo root."""
import collections, concurrent.futures, csv, json, re, sys
from pathlib import Path

root = Path(sys.argv[1]).resolve()
sys.path.insert(0, str(Path('tools').resolve()))
import native
import rof
# R32 also emits constant + (section + constant), in postfix order.
decode = rof.relocation_expression
def relocation(expr, sections, imports):
    if (len(expr)==18 and expr[:2]==b'\x03\x04' and expr[9:11]==b'\x03\x04'
            and expr[-3:]==b'\x20\x20\xff'):
        name, add = decode(expr[6:16]+b'\xff',sections,imports)
        return name, add+int.from_bytes(expr[2:6],'big')
    return decode(expr,sections,imports)
rof.relocation_expression = relocation

home = Path.home()
native.WIBO = home/'shcmatch-work/wibo'
native.R11, native.R13, native.R32 = [
    home/'shcprobe/sdk'/('shc-v'+v)/'bin' for v in ('5.1r11','5.1r13','5.0r32')]
work = Path('build/verify')
rows = list(csv.DictReader((root/'docs/findings/jsr-candidates.tsv').open(), delimiter='\t'))
games = {'ct1': (root/'crazy-taxi-decomp/us_1ST_READ.BIN').read_bytes(),
         'ct2': (root/'ct2-us/1ST_READ.BIN').read_bytes()}

def compile_source(source):
    src = Path(source)
    d = work/src
    d.mkdir(parents=True, exist_ok=True)
    asm, obj, listing = [d/('out.'+ext) for ext in ('src','obj','lis')]
    c = native.compiler(src)
    native.run(c/'shc.exe', src, f'-objectfile={asm}', '-code=asmcode', *native.flags(src),
               SHC_LIB=str(c), SHC_TMP=str(d), SHC_INC='sdk/include,sdk,sdk/shinobi,sdk/sofdec')
    native.run(native.R32/'asmsh.exe', native.dos(asm), '-object='+native.dos(obj),
               '-list='+native.dos(listing), *native.TARGET, '-sjis','-private')
    sections = rof.Object(obj.read_bytes()).sections
    labels = {}
    for line in listing.read_text(encoding='latin1').splitlines():
        m = re.search(r'\.SECTION\s+(\w+)\s*,\s*CODE',line,re.I)
        if m:
            key = m[1]
        m = re.match(r'\s*\d+\s+([0-9A-F]{8})\s+.*; function: (\w+)',line)
        if m:
            labels[m[2]] = (key,int(m[1],16))
    return sections, labels

sources = sorted({x['source'] for x in rows})
with concurrent.futures.ThreadPoolExecutor(6) as pool:
    objects = dict(zip(sources,pool.map(compile_source,sources)))
print(len(objects))
groups = collections.defaultdict(list)
for x in rows:
    source = x['source']
    sections, labels = objects[source]
    key, off = labels[x['function']]
    base = int(x['address'],16)-off
    groups[x['game'],source,key,base].append((x,off,off+int(x['span'])))
print(len(groups))
# Accommodate uppercase LNK.EXE on a case-sensitive filesystem.
bin_dir = (work/'linker').resolve()
bin_dir.mkdir(exist_ok=True)
for tool in ('lnk.exe','cnvs.exe'):
    if not (bin_dir/tool).exists():
        (bin_dir/tool).symlink_to(next(p for p in native.R32.iterdir() if p.name.lower()==tool))
native.R32 = bin_dir
manifests = collections.defaultdict(list)
def verify(item):
    (game,source,key,base), group = item
    sections, labels = objects[source]
    sec = sections[key]
    start = base-0x0c010000
    target = games[game][start:start+sec.size]
    assert len(target)==sec.size
    # A repeated import or section must have one address throughout the placement.
    votes = collections.defaultdict(collections.Counter)
    for off,(name,add) in sec.relocs.items():
        if name==key or not any(lo<=off and off+4<=hi for _,lo,hi in group):
            continue
        value = (int.from_bytes(target[off:off+4],'little')-add)&0xffffffff
        if value>>24 in (0x0c,0x8c,0xac):
            votes[name][value]+=1
    addresses = {key:base}
    for name,count in votes.items():
        if len(count)==1:
            addresses[name]=next(iter(count))
    # Resolve the remaining conflicting sites from independent placements.
    if source == 'sdk/runtime/_fmtout.c':
        # CT2 functions.txt, CT1 five other objects' memcpy pools.
        addresses['_memcpy'] = 0x0c0806f0 if game=='ct2' else 0x0c080bd8
    if game=='ct1' and source=='sdk/sofdec/adx_bsc_jgr.c':
        # adx_xpnd.c matches at this entry, also CT1 vs CT2 EXACT_ASM.
        addresses['_ADXPD_Reset'] = 0x0c17222e
    linked = sec.linked(collections.defaultdict(int,addresses),0xee if game=='ct1' else 0)
    entire = (linked == target and all(n in addresses for n,_ in sec.relocs.values()))
    if entire:
        path = work/source/'out.obj'
        obj = rof.Object(path.read_bytes())
        # Unreferenced sections have no effect on the code comparison.
        starts = {n: addresses.get(n,0x1000000*(i+1)) for i,n in enumerate(obj.sections)}
        imports = {n:addresses.get(n,0) for n in obj.imports}
        emitted = native.link(path,starts,imports,work/game/f'{base:08x}')
        for i,j in sec.reserved:
            for offset in range(i,j):
                emitted.setdefault(base+offset,0xee if game=='ct1' else 0)
        if bytes(emitted[base+i] for i in range(sec.size)) != target:
            raise ValueError(f'Hitachi linker disagrees on {source}')
        src = Path(source)
        manifests[game].append({
            'source': source, 'base': f'{base:08X}', 'end': f'{base+sec.size:08X}',
            'section': key, 'compiler': native.compiler(src).parent.name,
            'flags': native.flags(src),
            'addresses': {n: f'{v:08X}' for n,v in sorted(addresses.items())},
            'entries': {name: f'{base+off:08X}' for name,(k,off) in labels.items() if k==key},
        })
    results = []
    for x,lo,hi in group:
        assert 0<=lo<hi<=len(linked)
        refs = {name for off,(name,_) in sec.relocs.items() if lo<=off<hi and name!=key}
        unknown = refs-addresses.keys()
        skipped = {i for off,(name,_) in sec.relocs.items() if name in unknown for i in range(off,off+4)}
        diffs = [i for i in range(lo,hi) if i not in skipped and linked[i]!=target[i]]
        status = 'different' if diffs else 'unresolved' if unknown else 'inferred' if refs else 'equal'
        results.append([game,x['address'],status,hi-lo,len(diffs),f'{base+diffs[0]:08x}' if diffs else '-',
                        source,x['function'],x['status'],key,f'{base:08x}',len(linked) if entire else '-',
                        ','.join(f'{name}={addresses[name]:08x}' if name in addresses else name+'=?' for name in sorted(refs)) or '-'])
    return results

results = sorted(row for item in groups.items() for row in verify(item))
with (work/'results.tsv').open('w') as f:
    out=csv.writer(f,delimiter='\t',lineterminator='\n')
    out.writerow('game address result span differing_known_bytes first_diff source function prior section base whole_section_bytes inferred_refs'.split())
    out.writerows(results)
print(collections.Counter((x[0],x[2],x[8]) for x in results))
for g in games:
    manifest = sorted(manifests[g], key=lambda x: x['base'])
    (work/f'{g}.json').write_text(json.dumps(manifest, indent=2)+'\n')
    hits = [x for x in results if x[0]==g and x[2] in ('equal','inferred')]
    for group in ('equal','inferred'):
        print(g,group,sum(x[3] for x in hits if x[2]==group))
    print('union',len({i for x in hits for i in range(int(x[1],16),int(x[1],16)+x[3])}))

    whole = {(x[6],x[9],x[10],x[11]) for x in hits if x[11]!='-'}
    print('whole',len(whole),sum(x[3] for x in whole))
