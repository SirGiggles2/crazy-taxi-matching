#!/usr/bin/env python3
"""Self-test for shcdbg: real SHC runs under wibo, in WSL. A few seconds per release.

    python3 -I tools/shcdbg/test_shcdbg.py [release ... | all] # default: shc-v5.1r03 shc-v5.1r13

Checks, per release: sigs.py finds both scripts' addresses; regpick.py shows the r3 -> r2 -> r1 picks of a file whose
second function leaves R2 and R3 in AVOID; pooldump.py dumps the pool of 40 three-store functions before f37 (sum 988);
no shcdbg- temp folder is left behind. Exit 0 only when all pass.
"""
import os
import re
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
WORK = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
sys.path.insert(0, HERE)
import sigs  # noqa: E402

PICKS = ('void b(void) { *(int *)0x0C000100 = 0; }\n'      # leaves R2 and R3 in AVOID
         'void c(int x) { *(int *)0x0C000300 = x; }\n')     # so its pool register is R1
SHIFT = 'void a(int x) { *(int *)0x0C000500 = x; }\n' + PICKS   # a takes R3, so b avoids it and c gets R3 again
POOL = ''.join('void f%d(int a) { %s }\n' % (i, ' '.join('*(int *)0x%08X = a;' % (0x0C000000 + (3 * i + j) * 0x100)
                                                         for j in range(3))) for i in range(40))


def shcdbg(release, script, source, exe='shcgen.exe'):
    with tempfile.NamedTemporaryFile('w', suffix='.c', delete=False) as f:
        f.write(source)
    try:
        r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'shcdbg.py'), '--release', release, '--exe', exe,
                            '--script', os.path.join(HERE, 'scripts', script), '--compile', f.name],
                           capture_output=True, text=True, timeout=300)
        return r.stdout + r.stderr
    finally:
        os.unlink(f.name)


def main():
    releases = sys.argv[1:] or ['shc-v5.1r03', 'shc-v5.1r13']
    if releases == ['all']:
        releases = sorted(d for d in os.listdir(os.path.join(WORK, 'hyb')) if d.startswith('shc-v'))
    before = {d for d in os.listdir(WORK) if d.startswith('shcdbg-')}
    fails = 0

    def check(name, ok, detail=''):
        nonlocal fails
        print('%-4s %s%s' % ('ok' if ok else 'FAIL', name, '' if ok else '\n     ' + detail))
        fails += not ok

    for rel in releases:
        b = os.path.join(WORK, 'hyb', rel, 'bin')
        check('%s sigs regpick' % rel, bool(sigs.regpick(os.path.join(b, 'shcgen.exe'))))
        check('%s sigs pooldump' % rel, bool(sigs.pooldump(os.path.join(b, 'shcpep.exe'))))
        out = shcdbg(rel, 'regpick.py', PICKS)
        got = re.findall(r'-> (R\d)', out)
        check('%s regpick r3,r2,r1' % rel, got == ['R3', 'R2', 'R1'], 'got %s' % got)
        check('%s regpick classes' % rel, 'classes R0:2 R1:2 R2:3 R3:3  -> R1' in out, out[-600:])
        check('%s .s uses R1' % rel, re.search(r"MOV\.L +L\d+\+\d+,R1 +; H'0C000300", out) is not None)
        got = re.findall(r'-> (R\d)', shcdbg(rel, 'regpick.py', SHIFT))
        check('%s regpick shift r3,r2,r1,r3' % rel, got == ['R3', 'R2', 'R1', 'R3'], 'got %s' % got)
        out = shcdbg(rel, 'pooldump.py', POOL, exe='shcpep.exe')
        dumps = re.findall(r'\]\s+(\d+)\s+\d+ (\w+)\s+\d+\s+\d+\s+\d+\s+(\d+)\s+(\d+)\s+-?\d+\s+DUMP', out)
        check('%s pooldump before f37' % rel, ('38', 'f37', '988', '972') in dumps, 'got %s' % dumps)
    for options in ('+res00', '+r01 -round=zero -extra=a=400'):     # the allocator tools: release and options come from line 1
        with tempfile.NamedTemporaryFile('w', suffix='.c', delete=False) as f:
            f.write('/* @unit 0C010000-0C010040 %s */\nextern int g(int);\nint first(int a)\n{\n    return a;\n}\n'
                    'int second(int a, int b)\n{\n    int i, n = 0;\n    for (i = 0; i < b; i++) n += g(a + i);\n    return n;\n}\n' % options)
        try:
            r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'allocsim.py'), f.name, '--func', 'second'], capture_output=True, text=True, timeout=300)
        finally:
            os.unlink(f.name)
        check('allocsim %s' % options, 'replay exact' in r.stdout and re.search(r'r1[0-4] .* n$', r.stdout, re.M) is not None, (r.stdout + r.stderr)[-600:])
    with tempfile.NamedTemporaryFile('w', suffix='.c', delete=False) as f:      # 0.0f is listed as value=0, an extern scalar as NUMBER
        f.write('/* @unit 0C010000-0C010040 +res00 */\nextern int G;\nextern int g(int);\nvoid zero(float *q)\n{\n'
                '    q[0] = 0.0f; g(G); q[1] = 0.0f; g(G); q[2] = 0.0f; g(G); q[3] = 0.0f; g(G);\n}\n')
    try:
        r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'allocsim.py'), f.name], capture_output=True, text=True, timeout=300)
        zero = re.search(r'^ *(\d+) .* float ', r.stdout, re.M)
        for want, says in (('0=fr4', 'not simulated'), ('999=r4', 'there is no web 999'), ('0=999', 'there is no web 999'), ('0', 'write WEB='),
                           ('%s=r4' % (zero[1] if zero else 'x'), 'float register')):
            x = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'allocsim.py'), f.name, '--want', want], capture_output=True, text=True, timeout=300)
            check('allocsim --want %s' % want, x.returncode == 1 and says in x.stderr and 'Traceback' not in x.stderr, x.stderr[-600:])
    finally:
        os.unlink(f.name)
    check('allocsim 0.0f is the float, not the extern', re.search(r' float .*value=0$', r.stdout, re.M) is not None
          and re.search(r' r\d+ .*&G$', r.stdout, re.M) is not None, (r.stdout + r.stderr)[-600:])
    after = {d for d in os.listdir(WORK) if d.startswith('shcdbg-')}
    check('no temp folder left', after <= before, 'left: %s' % sorted(after - before))
    print('%d failed' % fails)
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
