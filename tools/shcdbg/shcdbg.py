#!/usr/bin/env python3
"""shcdbg: stop Hitachi SHC (1998 Win32 exes) inside wibo and print what drives its decisions.

Run in WSL (Linux x86_64; no gdb, no root needed; ptrace of our own child):

    python3 -I tools/shcdbg/shcdbg.py [options] --compile t.c
    python3 -I tools/shcdbg/shcdbg.py [options] -- ~/shcmatch-work/wibo <exe> <args...>

How it works (probed 2026-12-10, wibo 1.1.0 release binary, see docs/findings/shc-debugger.md):
- shc.exe is a driver. It spawns shcprm.exe, shcfrt.exe, shcmdl.exe and shcgen.exe, each as a new
  `wibo --cmdline ... <exe>` process (fork + exec of wibo itself). Code generation is shcgen.exe.
- wibo is a static, non-PIE x86_64 ELF with symbols. Its host function `call_EntryProc` runs once the
  guest .exe is mapped at its ImageBase (0x400000). We follow every fork/exec, and in the process whose
  command line names --exe we plant an int3 on call_EntryProc. When it hits, the guest image is mapped
  and we plant the guest int3 breakpoints (--bp) and hardware watchpoints (--watch).
- Guest code runs as 32-bit code in the 64-bit host process, so a guest register is the low 32 bits of
  the host register (eax = rax & 0xffffffff), and guest memory is plain host memory below 4 GiB.

Breakpoint actions: the default prints the guest registers and the top of the stack. --script FILE.py may
define on_start(ctx), on_hit(ctx, addr, label), on_watch(ctx, slot, addr, eip) and on_end(ctx); see README.md.
"""
import argparse
import ctypes
import os
import re
import shutil
import signal
import struct
import subprocess
import sys
import tempfile

WORK = os.environ.get('SHCWORK', os.path.expanduser('~/shcmatch-work'))
WIBO = os.path.join(WORK, 'wibo')
FLAGS = ('-cpu=sh4 -endian=little -fpu=single -division=cpu -round=nearest -pic=0 -macsave=0 '
         '-optimize=1 -size -string=const').split()     # ws-ct2 tools/1-2-baseline/shc_flags.txt, minus -section/-include
# Options a release rejects ("3305 (F) Invalid command parameter"), probed 2026-12-10 one option at a time on every
# release under hyb/: only 5.0r10 rejects any. They are left out of that release's default flags.
REJECTS = {'shc-v5.0r10': ('-fpu=', '-round=')}

PTRACE_TRACEME, PTRACE_PEEKUSER, PTRACE_POKEUSER = 0, 3, 6
PTRACE_CONT, PTRACE_SINGLESTEP = 7, 9
PTRACE_GETREGS, PTRACE_SETREGS, PTRACE_SETOPTIONS = 12, 13, 0x4200
OPT_TRACEFORK, OPT_TRACEVFORK, OPT_TRACECLONE, OPT_TRACEEXEC, OPT_EXITKILL = 2, 4, 8, 0x10, 0x100000
EVENT_EXEC = 4
WALL = 0x40000000      # __WALL (os.__WALL would be name-mangled inside a class)
DEBUGREG = 848          # offsetof(struct user, u_debugreg) on x86_64
REGNAMES = ('r15 r14 r13 r12 rbp rbx r11 r10 r9 r8 rax rcx rdx rsi rdi orig_rax rip cs eflags rsp ss '
            'fs_base gs_base ds es fs gs').split()
GUEST = ('eax', 'ecx', 'edx', 'ebx', 'esp', 'ebp', 'esi', 'edi')

libc = ctypes.CDLL(None, use_errno=True)
libc.ptrace.restype = ctypes.c_long
libc.ptrace.argtypes = (ctypes.c_long, ctypes.c_long, ctypes.c_void_p, ctypes.c_void_p)


class Regs(ctypes.Structure):
    _fields_ = [(n, ctypes.c_ulonglong) for n in REGNAMES]


def ptrace(req, pid, addr=0, data=0):
    ctypes.set_errno(0)
    r = libc.ptrace(req, pid, ctypes.c_void_p(addr), ctypes.c_void_p(data))
    if r == -1 and ctypes.get_errno():
        e = ctypes.get_errno()
        raise OSError(e, '%s (ptrace req=%d pid=%d addr=%#x)' % (os.strerror(e), req, pid, addr))
    return r


def host_symbol(path, name):
    out = subprocess.run(['nm', path], capture_output=True, text=True, check=True).stdout
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[2] == name:
            return int(parts[0], 16)
    sys.exit('[ERROR] %s has no symbol %s (not the wibo 1.1.0 release binary?)' % (path, name))


class Ctx:
    """What a --script sees. Addresses are guest (32-bit) addresses."""

    def __init__(self, dbg):
        self._d = dbg
        self.pid = self.tid = 0
        self.exe = None          # host path of the stopped stage's .exe (set before on_start)
        self.regs = {}
        self.hits = {}           # addr -> count
        self.vars = {}           # free for scripts

    def read(self, addr, n):
        with open('/proc/%d/mem' % self.pid, 'rb', buffering=0) as f:
            f.seek(addr)
            return f.read(n)

    def u8(self, a): return self.read(a, 1)[0]
    def u16(self, a): return struct.unpack('<H', self.read(a, 2))[0]
    def u32(self, a): return struct.unpack('<I', self.read(a, 4))[0]
    def s32(self, a): return struct.unpack('<i', self.read(a, 4))[0]

    def cstr(self, a, n=128):
        return self.read(a, n).split(b'\0')[0].decode('latin-1')

    def arg(self, i):
        """i-th stack argument at a function's first instruction: [esp+4+4*i]."""
        return self.u32(self.regs['esp'] + 4 + 4 * i)

    def callers(self, words=256, lo=0x401000, hi=0x443000):
        """Likely return addresses on the guest stack, innermost first. SHC's exes keep no frame pointer
        (ebp is a plain register), so this scans the stack for words in [lo, hi) (default: .text of
        shcgen.exe; check others with objdump -h) that follow a call instruction."""
        out = []
        esp = self.regs['esp']
        for i in range(words):
            try:
                w = self.u32(esp + 4 * i)
            except OSError:
                break
            if not lo <= w < hi:
                continue
            code = self.read(w - 6, 6)
            if code[1] == 0xE8 or any(code[k] == 0xFF and code[k + 1] & 0x38 == 0x10 for k in (0, 2, 3, 4)):
                out.append((esp + 4 * i, w))
        return out

    def write(self, addr, data): self._d.poke(self.pid, addr, data)
    def bp(self, addr, label=None): self._d.add_bp(self.pid, addr, label)
    def unbp(self, addr): self._d.del_bp(self.pid, addr)
    def watch(self, addr, length=4, kind='w'): return self._d.set_watch(self.tid, addr, length, kind)
    def unwatch(self, slot): self._d.clear_watch(self.tid, slot)
    def log(self, *a): print(*a, flush=True)
    def stop(self): self._d.stop_all()

    def show(self, label=''):
        r = self.regs
        print('%-10s eip=%08x %s' % (label, r['eip'], ' '.join('%s=%08x' % (k, r[k]) for k in GUEST)), flush=True)
        words = []
        for i in range(8):
            try:
                words.append('%08x' % self.u32(r['esp'] + 4 * i))
            except OSError:          # past the top of the guest stack
                break
        print('           [esp] ' + ' '.join(words), flush=True)


class Debugger:
    def __init__(self, args, argv):
        self.args, self.argv = args, argv
        self.entry_host = host_symbol(argv[0], 'call_EntryProc')
        self.bps = {}            # pid -> {addr: (orig_byte, label)}
        self.host_bp = {}        # pid -> orig byte at call_EntryProc
        self.watches = {}        # tid -> [None]*4 of (addr, len, kind)
        self.tgid = {}
        self.ctx = Ctx(self)
        self.script = {'__file__': args.script}
        self.exe_path = {}       # pid -> host path of the guest .exe it runs
        if args.script:
            with open(args.script) as f:
                exec(compile(f.read(), args.script, 'exec'), self.script)
        self.armed = False
        self.stopped = False
        self.root = None

    # memory -------------------------------------------------------------
    def peek(self, pid, addr, n):
        with open('/proc/%d/mem' % pid, 'rb', buffering=0) as f:
            f.seek(addr)
            return f.read(n)

    def poke(self, pid, addr, data):
        with open('/proc/%d/mem' % pid, 'r+b', buffering=0) as f:
            f.seek(addr)
            f.write(data)

    def add_bp(self, pid, addr, label=None):
        table = self.bps.setdefault(pid, {})
        if addr in table:
            table[addr] = (table[addr][0], label or table[addr][1])
            return
        orig = self.peek(pid, addr, 1)
        self.poke(pid, addr, b'\xcc')
        table[addr] = (orig, label)

    def del_bp(self, pid, addr):
        orig, _ = self.bps.get(pid, {}).pop(addr, (None, None))
        if orig is not None:
            self.poke(pid, addr, orig)

    # registers ----------------------------------------------------------
    def getregs(self, tid):
        r = Regs()
        ptrace(PTRACE_GETREGS, tid, 0, ctypes.addressof(r))
        return r

    def setregs(self, tid, r):
        ptrace(PTRACE_SETREGS, tid, 0, ctypes.addressof(r))

    def set_watch(self, tid, addr, length, kind):
        slots = self.watches.setdefault(tid, [None] * 4)
        if None not in slots:
            raise RuntimeError('all 4 hardware watchpoints in use')
        i = slots.index(None)
        slots[i] = (addr, length, kind)
        ptrace(PTRACE_POKEUSER, tid, DEBUGREG + 8 * i, addr)
        self._load_dr7(tid)
        return i

    def clear_watch(self, tid, i):
        self.watches.setdefault(tid, [None] * 4)[i] = None
        self._load_dr7(tid)

    def _load_dr7(self, tid):
        dr7 = 0
        for i, w in enumerate(self.watches.get(tid, [])):
            if not w:
                continue
            _, n, kind = w
            rw = {'x': 0, 'w': 1, 'rw': 3}[kind]
            ln = 0 if kind == 'x' else {1: 0, 2: 1, 4: 3, 8: 2}[n]
            dr7 |= (1 << (2 * i)) | (rw << (16 + 4 * i)) | (ln << (18 + 4 * i))
        ptrace(PTRACE_POKEUSER, tid, DEBUGREG + 8 * 7, dr7)

    # control ------------------------------------------------------------
    def stop_all(self):
        """Kill the whole compile: the child runs in its own process group (see run)."""
        if self.root:
            try:
                os.killpg(self.root, signal.SIGKILL)
            except ProcessLookupError:
                pass
        self.stopped = True

    def reap(self):
        """Wait until every traced process is gone, so the temp folder can be removed safely."""
        while True:
            try:
                os.waitpid(-1, WALL)
            except ChildProcessError:
                return

    def step_over(self, pid, tid, addr, r):
        orig, _ = self.bps[pid][addr]
        self.poke(pid, addr, orig)
        r.rip = addr
        self.setregs(tid, r)
        ptrace(PTRACE_SINGLESTEP, tid)
        os.waitpid(tid, WALL)
        if addr in self.bps.get(pid, {}):      # the script may have removed it
            self.poke(pid, addr, b'\xcc')

    def fill_ctx(self, pid, tid, r):
        self.ctx.pid, self.ctx.tid = pid, tid
        g = {'eax': r.rax, 'ecx': r.rcx, 'edx': r.rdx, 'ebx': r.rbx, 'esp': r.rsp, 'ebp': r.rbp,
             'esi': r.rsi, 'edi': r.rdi}
        self.ctx.regs = {k: v & 0xffffffff for k, v in g.items()}
        self.ctx.regs['eip'] = r.rip & 0xffffffff

    def arm(self, pid, tid):
        self.armed = True
        self.ctx.exe = self.exe_path.get(pid)
        a = self.args
        for spec in a.bp:
            addr, _, label = spec.partition('=')
            self.add_bp(pid, int(addr, 16), label or None)
        for spec in a.count:
            with open(spec) as f:
                for line in f:
                    m = re.match(r'\s*(?:0x)?([0-9a-fA-F]+)\b', line)
                    if m:
                        self.add_bp(pid, int(m.group(1), 16), '#count')
        for spec in a.watch:
            addr, _, rest = spec.partition(':')
            n, _, kind = rest.partition(':')
            self.set_watch(tid, int(addr, 16), int(n or 4), kind or 'w')
        if 'on_start' in self.script:
            self.fill_ctx(pid, tid, self.getregs(tid))
            self.script['on_start'](self.ctx)

    def on_trap(self, pid, tid):
        r = self.getregs(tid)
        addr = r.rip - 1
        if pid in self.host_bp and addr == self.entry_host:      # guest image mapped: arm
            self.poke(pid, addr, self.host_bp.pop(pid))
            r.rip = addr
            self.setregs(tid, r)
            self.arm(pid, tid)
            return
        table = self.bps.get(pid, {})
        if addr in table:
            label = table[addr][1]
            self.fill_ctx(pid, tid, r)
            self.ctx.regs['eip'] = addr
            self.ctx.hits[addr] = self.ctx.hits.get(addr, 0) + 1
            if label != '#count':
                if 'on_hit' in self.script:
                    self.script['on_hit'](self.ctx, addr, label)
                else:
                    self.ctx.show(label or '%08x' % addr)
            if self.stopped:
                return
            if addr in self.bps.get(pid, {}):
                self.step_over(pid, tid, addr, r)
            else:
                r.rip = addr
                self.setregs(tid, r)
            if self.args.max_hits and sum(self.ctx.hits.values()) >= self.args.max_hits:
                print('[shcdbg] --max-hits reached; stopping', flush=True)
                self.stop_all()
            return
        if self.watches.get(tid):
            dr6 = ptrace(PTRACE_PEEKUSER, tid, DEBUGREG + 8 * 6)
            if dr6 & 0xf:
                ptrace(PTRACE_POKEUSER, tid, DEBUGREG + 8 * 6, 0)
                self.fill_ctx(pid, tid, r)
                for i in range(4):
                    w = self.watches[tid][i]
                    if dr6 & (1 << i) and w:
                        if 'on_watch' in self.script:
                            self.script['on_watch'](self.ctx, i, w[0], self.ctx.regs['eip'])
                        else:
                            val = self.ctx.read(w[0], w[1])
                            self.ctx.show('watch%d %08x=%s' % (i, w[0], val[::-1].hex()))

    def run(self):
        pid = os.fork()
        if pid == 0:
            os.setpgid(0, 0)
            ptrace(PTRACE_TRACEME, 0)
            os.execv(self.argv[0], self.argv)
        self.root = pid
        try:
            os.setpgid(pid, pid)      # also from this side, so killpg works however the fork races
        except OSError:
            pass
        os.waitpid(pid, WALL)
        ptrace(PTRACE_SETOPTIONS, pid, 0,
               OPT_TRACEFORK | OPT_TRACEVFORK | OPT_TRACECLONE | OPT_TRACEEXEC | OPT_EXITKILL)
        self.check_exec(pid)
        ptrace(PTRACE_CONT, pid)
        root_status = None
        while True:
            try:
                tid, status = os.waitpid(-1, WALL)
            except ChildProcessError:
                break
            if os.WIFEXITED(status) or os.WIFSIGNALED(status):
                if tid == self.root:
                    root_status = status
                continue
            if not os.WIFSTOPPED(status):
                continue
            sig, event, deliver = os.WSTOPSIG(status), status >> 16, 0
            if event == EVENT_EXEC:
                self.check_exec(tid)
            elif event or sig == signal.SIGSTOP:
                pass
            elif sig == signal.SIGTRAP:
                try:
                    self.on_trap(self.pid_of(tid), tid)
                except Exception:
                    self.stop_all()
                    self.reap()
                    raise
            else:
                deliver = sig
            try:
                ptrace(PTRACE_CONT, tid, 0, deliver)
            except OSError:
                pass
        if self.args.count:
            print('[shcdbg] hit counts (addr count):')
            for a, n in sorted(self.ctx.hits.items()):
                print('%08x %d' % (a, n))
        if 'on_end' in self.script:
            self.script['on_end'](self.ctx)
        if not self.armed:
            print('[shcdbg] warning: %s never started (is --exe right?)' % self.args.exe, file=sys.stderr)
        return os.waitstatus_to_exitcode(root_status) if root_status is not None else 1

    def pid_of(self, tid):
        if tid not in self.tgid:
            with open('/proc/%d/status' % tid) as f:
                self.tgid[tid] = int(re.search(r'^Tgid:\s+(\d+)', f.read(), re.M).group(1))
        return self.tgid[tid]

    def check_exec(self, pid):
        with open('/proc/%d/cmdline' % pid, 'rb') as f:
            parts = f.read().rstrip(b'\0').split(b'\0')
        cmd = b' '.join(parts).decode('latin-1')
        exes = [x for x in parts if x.lower().endswith(b'.exe')]   # spawned: last arg; root: wibo X.exe args
        self.exe_path[pid] = (exes[-1] if exes else parts[-1]).decode('latin-1')
        self.tgid[pid] = pid
        self.bps.pop(pid, None)
        if self.args.exe.lower() in cmd.lower() and not self.armed:
            self.host_bp[pid] = self.peek(pid, self.entry_host, 1)
            self.poke(pid, self.entry_host, b'\xcc')


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--exe', default='shcgen.exe', help='guest program to stop in (default shcgen.exe, the code generator)')
    p.add_argument('--bp', action='append', default=[], help='guest breakpoint HEXADDR[=label]; repeat')
    p.add_argument('--count', action='append', default=[], help='file of HEXADDR lines: count hits silently, print totals')
    p.add_argument('--watch', action='append', default=[], help='hardware watchpoint HEXADDR[:len[:w|rw|x]] (max 4)')
    p.add_argument('--script', help='python file with on_start/on_hit/on_watch/on_end(ctx, ...)')
    p.add_argument('--max-hits', type=int, default=0, help='kill the compile after this many breakpoint hits')
    p.add_argument('--compile', metavar='FILE.c', help='compile FILE.c with ws-ct2 flags and print the .s at the end')
    p.add_argument('--release', default='shc-v5.1r03', help='SHC release under $SHCWORK/hyb (default shc-v5.1r03)')
    p.add_argument('--flags', default='', help='extra SHC options for --compile, space separated')
    p.add_argument('--base', help='base SHC options for --compile (default: ws-ct2 flags, minus the ones the release '
                   'rejects: 5.0r10 has no -fpu or -round)')
    p.add_argument('cmd', nargs=argparse.REMAINDER, help='-- wibo exe args (instead of --compile)')
    a = p.parse_args()
    argv = [x for x in a.cmd if x != '--'] if a.cmd else None
    if a.base is None:
        a.base = ' '.join(f for f in FLAGS if not f.startswith(REJECTS.get(a.release, ())))
    tmp = None
    if a.compile:
        tmp = tempfile.mkdtemp(prefix='shcdbg-', dir=WORK)
        os.makedirs(os.path.join(tmp, 'tmp'))
        shutil.copy(a.compile, os.path.join(tmp, 'u.c'))
        if a.script:
            a.script = os.path.abspath(a.script)
        a.count = [os.path.abspath(c) for c in a.count]
        b = os.path.join(WORK, 'hyb', a.release, 'bin')
        tw = 'Z:' + b.replace('/', '\\')
        os.environ.update(SHC_LIB=tw, SHC_INC=tw, SHC_TMP='tmp')
        os.chdir(tmp)
        argv = [WIBO, os.path.join(b, 'shc.exe'), 'u.c', '-code=asm', '-object=u.s', *a.base.split(), *a.flags.split()]
    if not argv:
        p.error('give --compile FILE.c or -- <wibo> <exe> <args>')
    argv[0] = shutil.which(argv[0]) or argv[0]
    rc = 1
    try:
        rc = Debugger(a, argv).run()
        if tmp and os.path.exists('u.s'):
            print('[shcdbg] u.s:')
            with open('u.s', encoding='latin-1') as f:
                print(f.read())
    finally:
        if tmp:
            os.chdir('/')
            shutil.rmtree(tmp, ignore_errors=True)
    sys.exit(rc)


if __name__ == '__main__':
    main()
