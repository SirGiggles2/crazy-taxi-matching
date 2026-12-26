#!/usr/bin/env python3
"""Reword one function by itself and keep the wordings whose code is closer to the game's. No template, no AI tokens.

    python3 -W ignore tools/shcmatch/reword.py ct1|ct2 <file.c> <function> -o best.c [-s seconds] [-j jobs] [--seed N]     (repo root, WSL)

Line 1 gives the compiler options, as for wordsearch.py. Each try applies one to four small rewrites to one of the best wordings so far: swapped
operands and comparisons, moved statements and declarations, a new or a removed local, an inner declaration, `for` as `while`, `if`/`else` turned round.
The other functions of the file are cut to prototypes when that does not change the score, which makes a try several times faster.
At the end every rewrite the score does not need is taken back, so the printed difference is short.

--max-compiles N counts the initial compile and every trial. In bounded mode, always compile the entire file and skip reduction.
--history PATH writes local JSONL, skips tried candidates and prefers past wins on other functions. --baseline ignores prior rows.
Read the result before you use it: moving a statement can change what the code does. The literal pool is not scored: link it, and compare the constants.
Start from C that is a few words off. When a run ends without a gain, try another --seed once, then look at the difference yourself.
"""
import argparse, concurrent.futures, difflib, itertools, os, random, re, shutil, signal, sys, tempfile, threading, time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path[:0] = [os.path.join(ROOT, 'tools/shcmatch'), os.path.join(ROOT, 'tools/shcmatch/learn')]
import codediff, core, history, wordsearch

# one name, and one name with members or a number
ID=r'[A-Za-z_]\w*'; AT=r'(?:%s(?:->\w+|\.\w+|\[\w+\])*|\d+(?:\.\d+f)?)'%ID
def pick(rx,s): 
    q=list(re.finditer(rx,s,re.M)); return random.choice(q) if q else None
def rep(s,m,x): return s[:m.start()]+x+s[m.end():]
def decls(s):
    L=s.split('\n'); i=[k for k,l in enumerate(L) if re.match(r'\s+(?:unsigned |const |struct |volatile )?\w+ [^=()]*(?:=[^;]*)?;$',l) and not re.match(r'\s+(return|goto|break|continue|else)\b',l)]
    return L,i

def M_decl(s):                 # move a declaration
    L,i=decls(s); p=[k for k in i if k+1 in i]
    if not p: return s
    k=random.choice(p); j=random.choice([x for x in i if abs(x-k)<6 and x!=k] or [k+1]); x=L.pop(k); L.insert(j,x); return '\n'.join(L)

def M_dsplit(s):                 # two locals of one declaration get one each
    m = pick(r'^( +)((?:unsigned )?\w+) (\**\w+), ([^;=()]+);',s); return rep(s,m,'%s%s %s;\n%s%s %s;'%(m[1],m[2],m[3],m[1],m[2],m[4])) if m else s

def M_dswap(s):                 # other order in one declaration
    m = pick(r'^( +(?:unsigned )?\w+ )((?:\**\w+(?: = \w+)?, )+\**\w+(?: = \w+)?);',s)
    if not m: return s
    x=m[2].split(', '); random.shuffle(x); return rep(s,m,m[1]+', '.join(x)+';')

def M_comm(s):                 # swap + * & |
    m = pick(r'(%s) ([+*&|]) (%s)(?=[;,)\s])'%(AT,AT),s); return rep(s,m,'%s %s %s'%(m[3],m[2],m[1])) if m else s

def M_cmp(s):                 # swap a comparison
    m = pick(r'(?<=[(&| ])(%s) (==|!=|<|>|<=|>=) (-?%s)(?=[;)&| ])'%(AT,AT),s)
    r={'==':'==','!=':'!=','<':'>','>':'<','<=':'>=','>=':'<='}; return rep(s,m,'%s %s %s'%(m[3],r[m[2]],m[1])) if m else s

def M_inc(s):                 # i++ in another spelling
    m = pick(r'(?<=[; (])(%s)\+\+(?=[;,)])'%ID,s); return rep(s,m,random.choice(['%s += 1','%s = %s + 1','++%s']).replace('%s',m[1])) if m else s

def M_op(s):                 # x op= y written out
    m = pick(r'^( +)(%s) ([-+*|&])= ([^;]+);'%AT,s); return rep(s,m,'%s%s = %s %s (%s);'%(m[1],m[2],m[2],m[3],m[4])) if m else s

def M_op2(s):                 # x = x op y shortened
    m = pick(r'^( +)(%s) = \2 ([-+*|&]) ([^;]+);'%AT,s)
    if not m or not (re.fullmatch(AT,m[4]) or re.fullmatch(r'\([^()]*\)',m[4])): return s     # x - a - b is not x -= a - b
    return rep(s,m,'%s%s %s= %s;'%(m[1],m[2],m[3],m[4]))

def M_idx(s):                 # a[i].f as (a + i)->f
    m = pick(r'(%s)\[(\w+)\]\.(\w+)'%ID,s); return rep(s,m,'(%s + %s)->%s'%(m[1],m[2],m[3])) if m else s

def M_swap(s):                 # two neighbour statements change places
    L=s.split('\n'); i=[k for k in range(1,len(L)-1) if L[k].endswith(';') and L[k+1].endswith(';') and re.match(r' +',L[k])[0]==re.match(r' *',L[k+1])[0] and not re.search(r'\b(return|break|goto|continue|case|else)\b',L[k]+L[k+1])] if len(L)>3 else []
    if not i: return s
    k=random.choice(i); L[k],L[k+1]=L[k+1],L[k]; return '\n'.join(L)

def M_line(s):                 # break a line: the compiler numbers code by line
    m = pick(r'(?<=[;{}] )(?=\w[^;(){}]* = )|(?<=; )(?=\w+\()',s); return s[:m.start()]+'\n        '+s[m.start():] if m else s

def M_chain(s):                 # a = v; b = v; as a = b = v;
    m = pick(r'^( +)(%s) = (%s);\n +(%s) = \3;'%(AT,AT,AT),s); return rep(s,m,'%s%s = %s = %s;'%(m[1],m[2],m[4],m[3])) if m else s

def M_unchain(s):                 # a = b = v; taken apart
    m = pick(r'(%s) = (%s) = ([^;=]+);'%(AT,AT),s); return rep(s,m,random.choice(['%s = %s; %s = %s;'%(m[1],m[3],m[2],m[3]),'%s = %s; %s = %s;'%(m[2],m[3],m[1],m[3]),'%s = %s = %s;'%(m[2],m[1],m[3])])) if m else s

def M_not(s):                 # x == 0 and !x
    m = pick(r'\((%s) == 0\)|\(!(%s)\)'%(AT,AT),s); return rep(s,m,'(!%s)'%m[1] if m[1] else '(%s == 0)'%m[2]) if m else s

def M_nz(s):                 # if (x) as if (x != 0)
    m = pick(r'if \((%s)\)'%AT,s); return rep(s,m,'if (%s != 0)'%m[1]) if m else s

def M_tern(s):                 # if/else assignment as ?:
    m = pick(r'if \(([^()]*(?:\([^()]*\)[^()]*)*)\) (%s) = ([^;]+);\s+else \2 = ([^;]+);'%AT,s); return rep(s,m,'%s = (%s) ? %s : %s;'%(m[2],m[1],m[3],m[4])) if m else s

def M_untern(s):                 # ?: as if/else
    m = pick(r'^( +)(%s) = ([^;?]+) \? ([^;:]+) : ([^;]+);'%AT,s); return rep(s,m,'%sif (%s) %s = %s; else %s = %s;'%(m[1],m[3],m[2],m[4],m[2],m[5])) if m else s

def M_type(s):                 # int and unsigned
    m = pick(r'^( +)(unsigned int|int)( \w+(?:, \w+)*;)',s); return rep(s,m,m[1]+('int' if m[2]!='int' else random.choice(['unsigned int','long','short'][:2]))+m[3]) if m else s

def M_dinit(s):                 # an initialiser as a statement
    m = pick(r'^( +)([\w ]+? \**)(\w+) = ([^;,]+);',s)
    if not m: return s
    L,i=decls(s); e=s.index('\n\n') if '\n\n' in s else -1
    if e<0 or m.start()>e: return s
    x=s[:e]+'\n\n    %s = %s;'%(m[3],m[4])+s[e+1:]; return x.replace(m[0],'%s%s%s;'%(m[1],m[2],m[3]),1)

def M_tmp(s):                 # brackets
    m = pick(r'(?<=[(, ])(%s(?:->\w+|\.\w+|\[\w+\])+)(?=[,);])'%ID,s)
    return rep(s,m,'(%s)'%m[1]) if m else s

def M_cast(s):                 # drop a cast
    m = pick(r'\((?:int|float)\)(?=%s)'%ID,s); return rep(s,m,'') if m else s

def M_paren(s):                 # a + b + c as a + (b + c)
    m = pick(r'(%s) ([+-]) (%s) ([+-]) (%s)(?=[;,)])'%(AT,AT,AT),s); return rep(s,m,'%s %s (%s %s %s)'%(m[1],m[2],m[3],m[4] if m[2]=='+' else {'+':'-','-':'+'}[m[4]],m[5])) if m else s

def M_unparen(s):                 # and back
    m = pick(r'(%s) \+ \((%s) ([+-]) (%s)\)'%(AT,AT,AT),s); return rep(s,m,'%s + %s %s %s'%(m[1],m[2],m[3],m[4])) if m else s

def M_loop(s):                 # another end test
    m = pick(r'for \((\w+) = 0; \1 < (\w+); \1\+\+\)',s); return rep(s,m,random.choice(['for (%s = 0; %s <= %s - 1; %s++)'%(m[1],m[1],m[2],m[1]),'for (%s = 0; %s > %s; %s++)'%(m[1],m[2],m[1],m[1]),'for (%s = 0; %s != %s; %s++)'%(m[1],m[1],m[2],m[1])])) if m else s
def blk(s,k):
    # index past the } that closes the { at k
    d=0
    for j in range(k,len(s)):
        if s[j]=='{': d+=1
        elif s[j]=='}':
            d-=1
            if d==0: return j+1
    raise ValueError
def bodydecl(s,line):
    k=s.index('{')+1; return s[:k]+'\n    '+line+s[k:]
NEG={'==':'!=','!=':'==','<':'>=','>=':'<','>':'<=','<=':'>'}
def neg(c):
    m=re.fullmatch(r'(%s) (==|!=|<|>|<=|>=) (-?%s)'%(AT,AT),c)
    if m: return '%s %s %s'%(m[1],NEG[m[2]],m[3])
    if re.fullmatch(AT,c): return random.choice(['!%s'%c,'%s == 0'%c])
    if re.fullmatch('!'+AT,c): return c[1:]
    return '!(%s)'%c

def M_ifelse(s):                 # turn if/else round
    m = pick(r'\bif \(([^\n{}]*)\) \{',s); a=m.end()-1; b=blk(s,a); r=re.match(r'\s*else \{',s[b:])
    if not r: return s
    c=b+r.end()-1; d=blk(s,c); return s[:m.start()]+'if (%s) %s else %s'%(neg(m[1]),s[c:d],s[a:b])+s[d:]

def M_temp(s):                 # a new local for a value
    m = pick(r'(?<=[=(,+\-*] )(%s(?:->\w+|\.\w+|\[\w+\])+)(?=[ ,);])|(?<=\()(%s(?:->\w+|\.\w+|\[\w+\])+)(?=[ ,)])'%(ID,ID),s); e=m[0]
    n='t_%d'%random.randrange(100,999); ls=s.rfind('\n',0,m.start())+1; ind=re.match(r' *',s[ls:])[0]
    if re.match(r'\s*(for|while|else|case)\b',s[ls:]) or s[:ls].rstrip()[-1:] not in ';{}': return s
    le=s.index('\n',m.start()); l=s[ls:le]
    l2=l.replace(e,n) if random.random()<.5 else l[:m.start()-ls]+n+l[m.end()-ls:]
    if re.match(r'\s*%s\s*[-+*/]?='%re.escape(n),l2): return s
    return bodydecl(s[:ls]+ind+'%s = %s;\n'%(n,e)+l2+s[le:],random.choice(['int','float','unsigned int','int'])+' %s;'%n)

def M_untemp(s):                 # put a local's value in its place
    m = pick(r'^ +(\w+) = ([^;=?]+);\n',s); v=m[1]
    if len(re.findall(r'\b%s\b\s*(?:[-+*/|&]?=(?!=)|\+\+|--)'%v,s))!=1 or re.search(r'&%s\b'%v,s): return s
    return s[:m.start()]+re.sub(r'\b%s\b'%v,'(%s)'%m[2] if ' ' in m[2] else m[2],s[m.end():])

def M_inner(s):                 # declare a local in the block that uses it
    m = pick(r'^    ((?:unsigned )?\w+ \**)(\w+);\n',s); v=m[2]; r=s[:m.start()]+s[m.end():]
    ps=[k.start() for k in re.finditer(r'\{',r) if k.start()>r.index('{')]; random.shuffle(ps)
    for k in ps:
        e=blk(r,k); 
        if re.search(r'\b%s\b'%v,r[:k]) or re.search(r'\b%s\b'%v,r[e:]) or not re.search(r'\b%s\b'%v,r[k:e]): continue
        return r[:k+1]+'\n        %s%s;'%(m[1],v)+r[k+1:]
    return s

def M_outer(s):                 # declare an inner local at the top
    m = pick(r'^ {8,}((?:unsigned |const )?\w+ \**\w+);\n',s); 
    return bodydecl(s[:m.start()]+s[m.end():],m[1]+';')

def M_and(s):                 # if (a && b) as two ifs
    m = pick(r'if \(([^()\n]*) && ([^()\n]*)\) \{',s); b=blk(s,m.end()-1)
    if re.match(r'\s*else',s[b:]): return s
    return s[:m.start()]+'if (%s) {\n if (%s) '%(m[1],m[2])+s[m.end()-1:b]+'\n    }'+s[b:]

def M_andswap(s):                 # swap && or ||
    m = pick(r'([\w.>\-\[\]!= <]+?) (&&|\|\|) ([\w.>\-\[\]!= <]+)(?=\))',s); return rep(s,m,'%s %s %s'%(m[3],m[2],m[1]))

def M_while(s):                 # for as while, do or an open for
    m = pick(r'\bfor \(([^;\n]*); ([^;\n]*); ([^;\n]*)\) \{',s); b=blk(s,m.end()-1); bd=s[m.end():b-1]
    if 'continue' in bd: return s
    f=random.choice(['%s;\n    while (%s) {%s%s;\n    }','%s;\n    do {%s%s;\n    } while (%s);','for (%s; %s; ) {%s%s;\n    }'])
    x=f%((m[1],bd,m[3],m[2]) if f.startswith('%s;\n    do') else (m[1],m[2],bd,m[3])); return s[:m.start()]+x+s[b:]

def M_ptrinc(s):                 # p++ as p = &p[1]
    m = pick(r'^( +)(\w+)\+\+;\n',s); return s[:m.start()]+'%s%s = &%s[1];\n'%(m[1],m[2],m[2])+s[m.end():]

def M_minus(s):                 # a - b turned round
    m = pick(r'(%s) - (%s)(?=[;,)])'%(AT,AT),s); return rep(s,m,random.choice(['-%s + %s','(%s - %s)'][:1]+['-(%s - %s)'])%(m[2],m[1]))

def M_mulsplit(s):                 # x = a + b in two steps
    m = pick(r'^( +)(%s) = ([^;=]+?) ([+*]) ([^;=+*()]+);'%AT,s)
    if re.search(r'[?<>&|^]',m[3]+m[5]) or m[4]=='*' and re.search(r'[-+/%]',m[3]+m[5]) or m[2] in m[5]: return s     # a + b * c is not (a + b) * c, a * b / c not a * (b / c)
    return rep(s,m,'%s%s = %s;\n%s%s %s= %s;'%(m[1],m[2],m[3],m[1],m[2],m[4],m[5]))

def M_stmtmove(s):                 # move a statement a few lines
    L=s.split('\n'); i=[k for k in range(1,len(L)-1) if re.match(r' +[^(]*=[^;]*;$',L[k]) or re.match(r' +\w+\(.*\);$',L[k])]; k=random.choice(i); x=L.pop(k); j=max(2,min(len(L)-2,k+random.choice((-3,-2,2,3)))); L.insert(j,x); return '\n'.join(L)

REWRITES = [v for k, v in list(globals().items()) if k.startswith('M_')]
REWRITES += [M_decl, M_decl, M_dswap, M_dswap, M_swap, M_swap, M_comm]          # these decide registers most often
BODY = r'^((?:static )?\w[\w \*]*\b(\w+)\([^;{]*\))\s*\{.*?^\}\n'


def rewrite(text, n, rules=REWRITES, trace=None):
    """The function after n random rewrites. A rewrite that finds no place leaves the text as it is."""
    for _ in range(n):
        try:
            rule = random.choice(rules)
            updated = rule(text)
            if trace is not None and updated != text:
                trace.append(rule.__name__)
            text = updated
        except (AttributeError, TypeError, ValueError, IndexError):     # no such place here
            pass
    return text


def split(text, name):
    """The file before the function, the function, and the file after it."""
    found = [m for m in re.finditer(r'^\w[\w \*]*\b%s\([^;{]*\)\s*\{' % re.escape(name), text, re.M)]
    if not found: sys.exit('[ERROR] %s is not defined in this file (its first line must start in column 0)' % name)
    a = found[-1].start()
    b = text.index('\n}\n', a) + 3
    return text[:a], text[a:b], text[b:]


def prototypes(text, keep):
    """The other functions as prototypes, but for the names in keep."""
    text = re.sub(BODY, lambda m: m[0] if m[2] in keep else re.sub(r'^static ', '', m[1]) + ';\n', text, flags=re.M | re.S)
    return re.sub(r'^static (?=[^=\n]*\);)', '', text, flags=re.M)


def reduce(start, best, score, limit):
    """best without the changes against start that its score does not need."""
    a, b, target = start.split('\n'), best.split('\n'), score(best)
    again = True
    while again and time.time() < limit:
        again = False
        for op, a1, a2, b1, b2 in reversed(difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes()):
            if op == 'equal': continue
            tries = [b[:b1] + a[a1:a2] + b[b2:]]
            if a2 - a1 == b2 - b1 > 1: tries += [b[:b1 + k] + [a[a1 + k]] + b[b1 + k + 1:] for k in range(a2 - a1) if a[a1 + k] != b[b1 + k]]
            good = next((c for c in tries if score('\n'.join(c)) <= target), None)
            if good: b, again = good, True; break
    return '\n'.join(b)


def main():
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(1))
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('game', choices=('ct1', 'ct2')); p.add_argument('file'); p.add_argument('function'); p.add_argument('-o')
    p.add_argument('-s', type=float, default=90); p.add_argument('-j', type=int, default=6); p.add_argument('--seed', type=int, default=1)
    p.add_argument('--history', help='local search history (JSONL)')
    p.add_argument('--max-compiles', type=int)
    p.add_argument('--baseline', action='store_true')
    a = p.parse_args()
    if a.j < 1 or (a.max_compiles is not None and a.max_compiles < 1):
        p.error('jobs and compiler budget must be positive')
    core.guard(a.function, a.game)
    bounded = a.max_compiles is not None or a.history is not None
    random.seed(a.seed)
    with open(a.file, encoding='latin1') as f:
        source = f.read()
    first = source.split('\n', 1)[0]
    before, start, after = split(codediff.with_options(source) or source, a.function)
    tree = os.path.join(ROOT, a.game + '-us')
    if a.history and re.search(r'^\s*#\s*include', source, re.M):
        p.error('inline includes before using history so a changed header cannot suppress a new trial')
    tool_path = history.compiler_path(tree)
    work = tempfile.mkdtemp(prefix='rw_', dir=tree + '/src')
    local, number, seen = threading.local(), itertools.count(), {}
    why = []
    original = []

    def off(text):
        """Instructions that differ in the whole file `text`, 9999 when it does not compile."""
        if not hasattr(local, 'n'): local.n = next(number)
        path = '%s/%d.c' % (work, local.n)
        with open(path, 'w', encoding='latin1', newline='\n') as f:
            f.write(text)
        env = dict(os.environ, PATH=tool_path, FCMP_DIR='build/%s_%d' % (os.path.basename(work), local.n))
        out = wordsearch.run([sys.executable, 'tools/fcmp.py', os.path.relpath(path, tree), a.function, '--score', '-v'], 8, cwd=tree, env=env)
        words = out and wordsearch.halfwords(out[0])
        if words is None:
            why[:] = ''.join(out).strip().splitlines()[-2:] if out else ['the compiler hangs']
            return 9999
        if not words[0]: return 0
        if bounded and not original:
            original.extend(words)
        n = codediff.compare(*words)[0]
        if bounded and original and core.lost(core.flow(original[0]) or original[0],
                                              core.flow(words[0]) or words[0], core.flow(words[1]) or words[1]):
            return 9998  # dropped a call or store
        x, y = core.flow(words[0]), core.flow(words[1])
        return n if n or not (x and y) else sum(p != q and p >> 12 != 0xB for p, q in zip(x, y))

    try:
        base = off(before + start + after)
        if base == 9999: sys.exit('[ERROR] the file does not compile, or %s has no address in the table\n%s' % (a.function, '\n'.join(why)))
        names = [m[2] for m in re.finditer(BODY, before + after, re.M | re.S)]
        keep = {n for n in names if re.search(r'\b%s\b' % n, start)}
        short = lambda text: prototypes(before, keep) + re.sub(r'^static ', '', text) + prototypes(after, keep)
        mismatch = 'none'
        if original:
            import survey
            left, right = original
            spots = core.spots(left, right)
            mismatch = survey.label(left, right, spots[0]) if spots else 'masked'
        key = history.compiler_key(tree, before.splitlines()[0] if before else '') if a.history else ''
        log = history.History(a.history, a.game, a.function, source, key, a.seed, mismatch, a.baseline)
        rules = log.weighted(REWRITES)
        shift = 9999 if bounded else off(short(start)) - base                        # the pool may fall elsewhere: a constant number of words
        fast = shift < 5000
        if not fast and not bounded: print('[NOTE] the other functions have to stay: slower')
        lowest = [base]

        def score(text):
            if not fast: return off(before + text + after)
            n = off(short(text)) - shift
            if n > 5000 or shift == 0: return n
            if n >= lowest[0] and n > 0: return n
            n = off(before + text + after)                     # a gain must hold in the whole file
            lowest[0] = min(lowest[0], n)
            return n

        began, pool = time.time(), [(base, start)]
        seen[start] = base
        print('start', base, flush=True)
        with concurrent.futures.ThreadPoolExecutor(a.j) as ex:
            while time.time() - began < a.s and pool[0][0] > 0:
                remaining = a.max_compiles - len(seen) if a.max_compiles is not None else a.j * 3
                if remaining <= 0: break
                batch = []
                trials = []
                for _ in range(500):
                    parent, body = random.choice(pool)
                    trace = []
                    text = rewrite(body, random.choice((1, 1, 1, 2, 2, 3, 4)), rules, trace)
                    if text in seen: continue
                    candidate = history.fingerprint(text) if a.history else ''
                    if candidate in log.seen: continue
                    trials.append((candidate, '+'.join(trace), parent))
                    seen[text] = 9999
                    batch.append(text)
                    if len(batch) == min(a.j * 3, remaining): break
                if not batch: break
                was = pool[0][0]
                for text, n, trial in zip(batch, ex.map(score, batch), trials):
                    log.record(*trial, n)
                    seen[text] = n
                    pool.append((n, text))
                random.shuffle(pool); pool.sort(key=lambda x: x[0])      # equal wordings change places, so a plateau is walked
                low = pool[0][0]
                pool = [x for x in pool if x[0] == low][:30] + [x for x in pool if low < x[0] <= low + 3][:15]
                if low < was: print('%5.0fs %6d tries: %d' % (time.time() - began, len(seen), low), flush=True)
        print('best %d after %d tries, %.0fs' % (pool[0][0], len(seen), time.time() - began), flush=True)
        if pool[0][0] < base:
            best = pool[0][1] if bounded else reduce(start, pool[0][1], lambda text: off(before + text + after), time.time() + 120)
            print('\n'.join(list(difflib.unified_diff(start.split('\n'), best.split('\n'), lineterm='', n=0))[2:]))
            if a.o: open(a.o, 'w', encoding='latin1', newline='\n').write(first + '\n' + (before + best + after).split('\n', 1)[1])
    finally:
        shutil.rmtree(work)
        for n in range(a.j + 2): shutil.rmtree('%s/build/%s_%d' % (tree, os.path.basename(work), n), ignore_errors=True)


if __name__ == '__main__':
    main()
