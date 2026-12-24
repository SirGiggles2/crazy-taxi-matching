#!/usr/bin/env python3
"""Try the other argument orders of every callee that takes both floats and non-floats.

    python3 tools/shcmatch/argorder.py ct1 draft.c [callee ...] [--max 60]

Whole-number arguments go in r4-r7 and floats in fr4-fr11, counted separately. So f(int *p, float x) and
f(float x, int *p) use the same registers, and a wrong order shows only as a load in the wrong place.
The order inside each kind is fixed by the registers, so only the interleavings are tried.
Two orders can both give 0 (f(x, &a, y) and f(x, y, &a) did for carBodyTilt): look at other callers to choose.
Not valid when both kinds are too many for the registers (over 4 whole numbers and over 8 floats).
One callee is changed at a time. Prints the sum of differing instructions, draft first, then every order
that is better. Nothing is written: change the prototype and the calls by hand. Exact bytes still need the link."""
import itertools, os, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))


def blank(text):
    """The same text with comments turned into spaces, so that a call in a comment is not read as code."""
    return re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.S)


def close(text, start):
    """Index of the parenthesis that closes the one at start."""
    depth = 0; quote = None; i = start
    while i < len(text):
        c = text[i]
        if quote:
            if c == "\\": i += 1
            elif c == quote: quote = None
        elif c in "\"'": quote = c
        elif c == "(": depth += 1
        elif c == ")":
            depth -= 1
            if not depth: return i
        i += 1
    raise ValueError("no closing parenthesis")


def split(args):
    """Split an argument list at its top-level commas."""
    out = []; depth = 0; quote = None; last = 0; i = 0
    while i < len(args):
        c = args[i]
        if quote:
            if c == "\\": i += 1
            elif c == quote: quote = None
        elif c in "\"'": quote = c
        elif c in "([{": depth += 1
        elif c in ")]}": depth -= 1
        elif c == "," and not depth:
            out.append(args[last:i].strip()); last = i + 1
        i += 1
    return out + [args[last:].strip()]


def is_float(param):
    return bool(re.match(r"(const\s+)?(float|double)\b[^*(\[]*$", param.strip()))


def orders(params):
    """All interleavings of the float and the other parameters, as index tuples; the order inside each kind stays."""
    f = [i for i, p in enumerate(params) if is_float(p)]; n = [i for i, p in enumerate(params) if not is_float(p)]
    for places in itertools.combinations(range(len(params)), len(f)):
        a, b = iter(f), iter(n)
        yield tuple(next(a) if k in places else next(b) for k in range(len(params)))


def reorder(text, name, order):
    """Reorder prototype, definition and calls of name. None when a use has another number of arguments."""
    out = []; i = 0
    for m in re.finditer(r"\b%s\s*\(" % re.escape(name), text):
        if m.start() < i: return None                      # a call inside its own argument list
        e = close(text, m.end() - 1); a = split(text[m.end():e])
        if len(a) != len(order): return None
        out.append(text[i:m.end()] + ", ".join(a[k] for k in order)); i = e
    return "".join(out) + text[i:]


def callees(text):
    """Prototypes at the start of a line that take both kinds."""
    got = {}
    for m in re.finditer(r"(?m)^(?:extern\s+)?[A-Za-z_][\w \t*]*?\b(\w+)\s*\(", text):
        e = close(text, m.end() - 1)
        if not re.match(r"\s*;", text[e + 1:]): continue
        p = split(text[m.end():e])
        if any(map(is_float, p)) and not all(map(is_float, p)) and "..." not in p: got[m[1]] = p
    return got


def total(game, path, work):
    env = dict(os.environ, CODEDIFF_DIR="build/" + work)
    r = subprocess.run([sys.executable, HERE + "/codediff.py", game, path, "-q"], capture_output=True, text=True, env=env)
    shutil.rmtree(os.path.join(HERE, "..", "..", game + "-us", "build", work), ignore_errors=True)
    s = [int(x) for x in re.findall(r"^CODE \S+ (\d+)", r.stdout, re.M)]
    return sum(s) if s else None


def main():
    a = sys.argv[1:]; most = 60
    if "--max" in a: k = a.index("--max"); most = int(a[k + 1]); del a[k:k + 2]
    game, path, only = a[0], a[1], a[2:]; text = open(path, encoding="latin1").read()
    first, rest = text.partition("\n")[::2]; text = first + "\n" + blank(rest)      # line 1 holds the options
    jobs = [("draft", text)]
    for name, params in callees(text).items():
        if only and name not in only: continue
        for o in orders(params):
            if o == tuple(range(len(params))): continue
            t = reorder(text, name, o)
            if t is None: print("skipped %s: a use has another number of arguments" % name); break
            jobs.append(("%s(%s)" % (name, ", ".join(params[k] for k in o)), t))
    if len(jobs) > most + 1: print("only %d of %d orders tried (--max)" % (most, len(jobs) - 1)); jobs = jobs[:most + 1]
    with tempfile.TemporaryDirectory() as d:
        def run(k):
            p = "%s/a%d.c" % (d, k); open(p, "w", encoding="latin1").write(jobs[k][1])
            return total(game, p, "ao%d_%d" % (os.getpid() % 1000, k))
        with ThreadPoolExecutor(6) as pool: got = list(pool.map(run, range(len(jobs))))
    if got[0] is None: sys.exit("[ERROR] the draft does not compile or has no score")
    print("%5d draft" % got[0])
    for s, n in sorted((s, n) for s, (n, _) in zip(got[1:], jobs[1:]) if s is not None and s < got[0]): print("%5d %s" % (s, n))


if __name__ == "__main__": main()
