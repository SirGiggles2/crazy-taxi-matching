#!/usr/bin/env python3
"""Replay SHC's register allocation outside the compiler, and solve for the change that gives Sega's registers (SHC 5.1r03 and 5.1r01, WSL).

    python3 -I tools/shcdbg/allocsim.py t.c                          # every web in the order it was coloured; says if the replay is exact
    python3 -I tools/shcdbg/allocsim.py t.c --want 41=r5 --want 60=r4    # which priori changes (one web, then two) give these registers
    python3 -I tools/shcdbg/allocsim.py t.c --want 41=60             # ... put webs 41 and 60 in the same register or stack slot
    python3 -I tools/shcdbg/allocsim.py t.c --want i=r14 --want 14=r12 --register    # which locals to declare `register` for that

--register tries every group of up to five locals and parameters in seconds, without compiling. `register` adds 65,535 to each web of a local; one that
has it already counts as without. A name in --want stands for all webs of that local.
--order asks two other questions: which web, created earlier or later, gives the wanted registers (ties go by that order; a local is created where
it is first used, so `q = sq = x` for `sq = x; q = sq` moves sq), and which one extra web does (one more local or constant, live nowhere else).

A web is named by its number in the printed list (the order SHC made the webs in, close to the order of first use). t.c is cut the same way
as for webs.py, with --func <name>, or N for the N-th function (-1 = the last). Line 1 gives release and options. KEEP the definitions of functions whose address yours takes: a prototype in their place
adds a constant and shifts every tie. The replay: profit = priori - floor(clashing priori / clashes), SHC's own unstable quicksort, then each
web takes the first free register (r4..r7 when no call is crossed, else r14 down to r8); nothing free = a stack colour, or a constant that is
loaded each time. Method and worked example: docs/findings/shc-webs.md.
"""
import argparse, importlib.util, itertools, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
_s = importlib.util.spec_from_file_location('webs', HERE + '/webs.py')
webs = importlib.util.module_from_spec(_s)
_s.loader.exec_module(webs)

NAME = {1: 'r4', 2: 'r5', 3: 'r6', 4: 'r7', 5: 'r14', 6: 'r13', 7: 'r12', 8: 'r11', 9: 'r10', 10: 'r9', 11: 'r8'}
NUMBER = {v: k for k, v in NAME.items()}


def quicksort(items):
    """shcmdl 0x417850: highest profit first, not stable. items: [(id, profit)]."""
    a = [None] + list(items)

    def run(at, lo, hi):
        while hi >= lo:
            left, right, pivot = lo, hi, a[at][1]
            while True:
                met = False
                while a[lo][1] > pivot:
                    if hi <= lo:
                        met = True
                        break
                    lo += 1
                if met:
                    break
                while a[hi][1] <= pivot:
                    if hi <= lo:
                        met = True
                        lo -= 1
                        break
                    hi -= 1
                if met:
                    break
                a[lo], a[hi] = a[hi], a[lo]
                if hi < lo:
                    break
            if met:
                a[lo], a[at] = a[at], a[lo]
            run(at, left, lo)
            at, lo, hi = hi, hi + 1, right
    run(1, 2, len(items))
    return a[1:]


def created(path, flags, func):
    r = subprocess.run(webs.command(path, flags, 'sortorder.py'), capture_output=True, text=True, errors='replace')
    rows = re.findall(r'SORT (in|out) (.*)', r.stdout + r.stderr)
    if not rows:
        sys.exit('no sort seen:\n' + (r.stdout + r.stderr)[-1500:])
    pairs = list(zip(rows[::2], rows[1::2]))
    return [[(p, int(v)) for p, v in (x.split(':') for x in side[1].split())] for side in pairs[func]]


class Function:
    def __init__(self, path, flags='', func=0):
        table = webs.parse(webs.dump(path, flags))[func]
        before, after = created(path, flags, func)
        at = {p: i for i, (p, _) in enumerate(before)}
        self.web = [table[p] for p, _ in before]
        self.pri = [w['pri'] for w in self.web]
        self.clash = [[at[c] for c in w['clash'] if c in at] for w in self.web]
        self.other = [sum(table[c]['pri'] for c in w['clash'] if c not in at) for w in self.web]
        self.count = [len(w['clash']) for w in self.web]
        self.order = [at[p] for p, _ in after]
        value = [re.match(r'NUMBER CONST.*value=(-?\d+)', w['name']) for w in self.web]
        self.const = ['CONST' in w['name'] for w in self.web]
        self.float = [bool(v) and abs(int(v[1])) > 0x30000000 for v in value]
        self.zero = [re.match(r'NUMBER CONST,\s*value=0$', w['name']) is not None for w in self.web]     # 0 or 0.0f, the list does not say
        self.learn()
        text = open(path, encoding='latin1').read()
        for i, w in enumerate(self.web):            # float locals look like any other web: the declaration tells
            n = w['name'].strip()
            if re.fullmatch(r'[A-Za-z_]\w*', n) and re.search(r'\bfloat\s+(?:[^;(){}*]*,\s*)?%s\s*[,;=)]' % n, text) \
               and not re.search(r'\b(?:int|short|char|long|unsigned)\s+(?:[^;(){}]*,\s*)?%s\s*[,;=)]|\*\s*%s\s*[,;=)]' % (n, n), text): self.float[i] = True
        self.learn()
        wrong = self.wrong()
        while wrong:                                # what is left, for example a float temp: the one that explains most
            start, best = list(self.float), None
            for i in range(len(self.web)):
                if start[i] or self.const[i] and not self.zero[i]: continue
                self.float = list(start); self.float[i] = True; self.learn()
                if best is None or self.wrong() < best[0]: best = (self.wrong(), list(self.float))
            if not best or best[0] >= wrong: self.float = start; self.learn(); break
            wrong, self.float = best; self.learn()

    def wrong(self):
        return sum(x != y for x, y in zip(self.colour(self.pri), self.actual))

    def learn(self):
        """Which registers each web may take is read back from what SHC did; a web of another register file is left where it is."""
        done, free = {}, {}
        for i in self.order:
            used = {done[c] for c in self.clash[i] if c in done}
            reg = self.web[i]['reg']
            if reg > 0 and reg in used:             # already taken by a clashing web: one of the two is in the float registers
                zero = [c for c in self.clash[i] if done.get(c) == reg and self.zero[c]]
                if zero and not self.zero[i]:
                    self.float[zero[0]] = True
                    return self.learn()
                self.float[i] = True
            free[i] = [r for r in range(1, 12) if r not in used]
            if not self.float[i]:
                done[i] = reg
        self.kind = []
        for i, w in enumerate(self.web):
            low, saved = any(r < w['reg'] for r in free[i]), any(r >= 5 for r in free[i])
            if self.float[i] or (w['reg'] == 0 and (saved or not self.const[i])):
                self.kind.append('fixed')
            elif w['reg'] < 0:
                self.kind.append('stack' if saved else 'saved')
            else:
                self.kind.append('saved' if w['reg'] == 0 or low else 'any')
        self.actual = [w['reg'] for w in self.web]
        self.likes = [None] * len(self.web)         # an argument that stays where it arrived, not in the first free register
        for i, (x, y) in enumerate(zip(self.colour(self.pri), self.actual)):
            if x != y and 1 <= y <= 4:
                self.likes[i] = y

    def profits(self, pri):
        return [p - (sum(pri[c] for c in self.clash[i]) + self.other[i]) // self.count[i] if self.count[i] else p for i, p in enumerate(pri)]

    def colour(self, pri, order=None, extra=None):
        """order: the webs in another order of creation. extra: (place, profit) of a web that is not there."""
        reg = [w['reg'] if k == 'fixed' else None for w, k in zip(self.web, self.kind)]
        profit = self.profits(pri)
        items = [(i, profit[i]) for i in order or range(len(pri))]
        if extra: items.insert(extra[0], (-1, extra[1]))
        for i, _ in quicksort(items):
            if i < 0 or self.kind[i] == 'fixed':
                continue
            used = {reg[c] for c in self.clash[i] if not self.float[c]} - {0}
            pick = self.likes[i] if self.likes[i] and self.likes[i] not in used else None if self.kind[i] == 'stack' else next((r for r in range(5 if self.kind[i] == 'saved' else 1, 12) if r not in used), None)
            if pick is None:
                pick = 0 if self.const[i] else next(r for r in itertools.count(-1, -1) if r not in used)
            reg[i] = pick
        return reg

    def show(self, i):
        w = self.web[i]
        return '%d:%s@%d' % (i, w['name'][:34], w['life'][0])


REGISTER = 65535


def groups(f, wants, keep, most=5):
    """Which locals to declare `register` so that the wanted webs get their registers."""
    local = {}
    for i, w in enumerate(f.web):
        if re.fullmatch(r'[A-Za-z_]\w*', w['name'].strip()): local.setdefault(w['name'].strip(), []).append(i)
    pri = [p - REGISTER if p > REGISTER else p for p in f.pri]
    now = {n for n, ws in local.items() if any(f.pri[i] > REGISTER for i in ws)}
    f.kind = ['saved' if not f.float[i] and (k == 'stack' or k == 'fixed') else k for i, k in enumerate(f.kind)]   # these may get a register now
    hits, best = [], (0, None)
    for size in range(min(most, len(local)) + 1):
        for group in itertools.combinations(sorted(local), size):
            q = list(pri)
            for n in group:
                for i in local[n]: q[i] += REGISTER
            reg = f.colour(q)
            ok = sum(reg[a] == (reg[b] if same else b) for a, b, same in wants)
            if ok == len(wants): hits.append(group)
            if ok > best[0]: best = (ok, group)
        if hits and size > len(hits[0]): break      # the smallest groups, and one size more
    show = lambda g: 'register ' + ', '.join(g) if g else 'no register at all'
    print('%d locals; `register` now on: %s' % (len(local), ', '.join(sorted(now)) or 'none'))
    if not hits: print('no group of up to %d gives all %d; best gives %d: %s' % (most, len(wants), best[0], show(best[1] or ())))
    for g in hits[:keep]: print('  ' + show(g))


def moves(f, wants, keep):
    """Which web to create earlier or later, or which extra web, gives the wanted registers."""
    n, good = len(f.web), lambda reg: all(reg[a] == (reg[b] if same else b) for a, b, same in wants)
    print('as it is: %s' % ('all wanted registers are there' if good(f.colour(f.pri)) else 'not yet'))
    hits = []
    for i in range(n):
        rest = [x for x in range(n) if x != i]
        at = [k for k in range(n) if k != i and good(f.colour(f.pri, rest[:k] + [i] + rest[k:]))]
        if at: hits.append((min(abs(k - i) for k in at), i, at))
    for _, i, at in sorted(hits)[:keep]: print('  create %s at place %s' % (f.show(i), ', '.join(map(str, at[:12])) + (' ...' if len(at) > 12 else '')))
    if not hits: print('  no single move does it')
    for profit in range(-9, 13):
        at = [k for k in range(n + 1) if good(f.colour(f.pri, None, (k, profit)))]
        if at: print('  one extra web of profit %d at place %s' % (profit, ', '.join(map(str, at[:12])) + (' ...' if len(at) > 12 else '')))


def solve(f, wants, keep):
    base = f.colour(f.pri)

    def good(change):
        pri = list(f.pri)
        for i, d in change:
            pri[i] += d
            if pri[i] < 1:
                return None
        reg = f.colour(pri)
        if any(reg[a] != (reg[b] if same else b) for a, b, same in wants):
            return None
        return sum(x != y for x, y in zip(reg, base) if x >= 0 or y >= 0)

    steps = [(i, d) for i in range(len(f.web)) if f.count[i] for d in (-3, -2, -1, 1, 2, 3)]
    hits = [(n, (s,)) for s in steps for n in [good((s,))] if n is not None]
    if not hits:
        print('no single change does it; trying pairs')
        steps = [s for s in steps if abs(s[1]) < 3]
        hits = [(n, p) for p in itertools.combinations(steps, 2) if p[0][0] != p[1][0] for n in [good(p)] if n is not None]
    print('%d ways; fewest other registers moved first:' % len(hits))
    for n, change in sorted(hits, key=lambda h: (h[0], len(h[1])))[:keep]:
        print('  moves %2d   %s' % (n, '   '.join('%s priori %d %+d' % (f.show(i), f.pri[i], d) for i, d in change)))


def main():
    p = argparse.ArgumentParser()
    p.add_argument('file')
    p.add_argument('--func', default='0')
    p.add_argument('--flags', default='')
    p.add_argument('--want', action='append', default=[], metavar='WEB=REG|WEB')
    p.add_argument('--register', action='store_true', help='find the locals to declare register')
    p.add_argument('--order', action='store_true', help='find the web to create earlier or later, or one extra web')
    p.add_argument('--top', type=int, default=20)
    a = p.parse_args()
    a.func = webs.number(a.file, a.func)
    f = Function(a.file, a.flags, a.func)
    got = f.colour(f.pri)
    bad = [i for i, (x, y) in enumerate(zip(got, f.actual)) if x != y]
    print('%d webs; replay %s' % (len(f.web), 'exact' if not bad else 'WRONG on ' + ', '.join(f.show(i) for i in bad[:8])))
    if a.want:
        if bad and not ((a.register or a.order) and len(bad) * 10 <= len(f.web)):
            sys.exit('the replay must be exact before it can answer')
        if bad: print('[NOTE] the replay is not exact: take the answers as hints and compile them')
        wants = []
        for w in a.want:
            left, _, right = w.partition('=')
            webs_ = [int(left)] if left.isdigit() else [i for i, x in enumerate(f.web) if x['name'].strip() == left]
            if not webs_: sys.exit('no web of ' + left)
            if right not in NUMBER and not right.isdigit():
                sys.exit('--want %s: write WEB=r4..r14 or WEB=WEB. Float registers and r0 to r3 are not simulated' % w)
            for i in webs_ + ([] if right in NUMBER else [int(right)]):
                if i >= len(f.web): sys.exit('--want %s: there is no web %d, the last one is %d' % (w, i, len(f.web) - 1))
                if f.float[i]: sys.exit('--want %s: web %s lives in a float register, which is not simulated' % (w, f.show(i)))
            wants += [(i, NUMBER[right], False) if right in NUMBER else (i, int(right), True) for i in webs_]
        return (groups if a.register else moves if a.order else solve)(f, wants, a.top)
    print('  web profit priori  place      life  name')
    prof = f.profits(f.pri)
    for i in f.order:
        w = f.web[i]
        place = 'float' if f.float[i] else NAME.get(w['reg']) or ('-' if w['reg'] == 0 else 'stack %d' % -w['reg'])
        print('%5d %6d %6d  %-9s %5d  %s' % (i, prof[i], w['pri'], place, w['life'][0], w['name'][:60]))


if __name__ == '__main__':
    main()
