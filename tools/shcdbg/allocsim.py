#!/usr/bin/env python3
"""Replay SHC's register allocation outside the compiler, and solve for the change that gives Sega's registers (SHC 5.1r03, WSL).

    python3 -I tools/shcdbg/allocsim.py t.c                          # every web in the order it was coloured; says if the replay is exact
    python3 -I tools/shcdbg/allocsim.py t.c --want 41=r5 --want 60=r4    # which priori changes (one web, then two) give these registers
    python3 -I tools/shcdbg/allocsim.py t.c --want 41=60             # ... put webs 41 and 60 in the same register or stack slot

A web is named by its number in the printed list (the order SHC made the webs in, close to the order of first use). t.c is cut the same way
as for webs.py, with --func N for the N-th function (-1 = the last). KEEP the definitions of functions whose address yours takes: a prototype in their place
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
    cmd = [sys.executable, '-I', HERE + '/shcdbg.py', '--exe', 'shcmdl.exe', '--script', HERE + '/scripts/sortorder.py']
    r = subprocess.run(cmd + (['--flags=' + flags] if flags else []) + ['--compile', path], capture_output=True, text=True, errors='replace')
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
        self.learn()

    def learn(self):
        """Which registers each web may take is read back from what SHC did; a web of another register file is left where it is."""
        done, free = {}, {}
        for i in self.order:
            used = {done[c] for c in self.clash[i] if c in done}
            reg = self.web[i]['reg']
            if reg > 0 and reg in used:             # already taken by a clashing web: this one is in the float registers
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

    def colour(self, pri):
        reg = [w['reg'] if k == 'fixed' else None for w, k in zip(self.web, self.kind)]
        for i, _ in quicksort(list(enumerate(self.profits(pri)))):
            if self.kind[i] == 'fixed':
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
    p.add_argument('--func', type=int, default=0)
    p.add_argument('--flags', default='')
    p.add_argument('--want', action='append', default=[], metavar='WEB=REG|WEB')
    p.add_argument('--top', type=int, default=20)
    a = p.parse_args()
    f = Function(a.file, a.flags, a.func)
    got = f.colour(f.pri)
    bad = [i for i, (x, y) in enumerate(zip(got, f.actual)) if x != y]
    print('%d webs; replay %s' % (len(f.web), 'exact' if not bad else 'WRONG on ' + ', '.join(f.show(i) for i in bad[:8])))
    if a.want:
        if bad:
            sys.exit('the replay must be exact before it can answer')
        wants = []
        for w in a.want:
            left, right = w.split('=')
            wants.append((int(left), NUMBER[right], False) if right in NUMBER else (int(left), int(right), True))
        return solve(f, wants, a.top)
    print('  web profit priori  place      life  name')
    prof = f.profits(f.pri)
    for i in f.order:
        w = f.web[i]
        place = 'float' if f.float[i] else NAME.get(w['reg']) or ('-' if w['reg'] == 0 else 'stack %d' % -w['reg'])
        print('%5d %6d %6d  %-9s %5d  %s' % (i, prof[i], w['pri'], place, w['life'][0], w['name'][:60]))


if __name__ == '__main__':
    main()
