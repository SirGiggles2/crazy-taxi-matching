# shcdbg: watch SHC make a code-generation decision

`shcdbg.py` runs Hitachi SHC under wibo in WSL and stops it at guest addresses you choose. It needs no gdb, no root
and no wibo rebuild: it is a small ptrace debugger in Python. It runs the upstream wibo 1.1.0 release binary
(`~/shcmatch-work/wibo`, sha256 `b9ab9f2c…c40c`).

Why: when a register, a pool position or an instruction order differs from Sega's, read the state SHC used to
decide, instead of trying C spellings. Findings: `docs/findings/shc-debugger.md`.

## Commands (WSL, repo root)

    cd "/path/to/crazy-taxi-matching"

Show every register pick and why (any release 5.0r10-5.1r13; `sigs.py` finds the addresses):

    python3 -I tools/shcdbg/shcdbg.py --script tools/shcdbg/scripts/regpick.py --compile t.c

Output for a function after one that used R2 and R3 (`void pad(void){*(int*)0x0C000100 = 0;}`):

    [pick 3] busy=0000 LAST=ff AVOID=000c
    [pick 3]   classes R0:2 R1:2 R2:3 R3:3  -> R1
    [state] AVOID=0002  set at 0040a966 callers 00424c52 0043266b 004031d2
              MOV.L       L237+6,R1  ; H'0C000300

`[state]` lines are every change of AVOID, the R0-R3 mask a function leaves for the next one.
Only general-register picks are shown: FR picks share the class function (table `FPTABLE`) and are skipped.
A pick header may show `LAST=13` after an FR pick. Local variables (r8-r14) are not chosen by this picker.

Show where SHC puts each literal pool and how close every other spot was (any release):

    python3 -I tools/shcdbg/shcdbg.py --exe shcpep.exe --script tools/shcdbg/scripts/pooldump.py --compile t.c

One line per RTS/BRA/JMP: pending code and literal bytes, `sum`, `limit` (972, or 462 while a MOV.W literal is
pending) and `margin`. A negative margin puts the pool after the branch before. Example (CT1 small_c, old C):

    [pooldump]     9    213 carSpeedGripScale   100   314   50   464   462   -2  DUMP: pool goes after branch 8

Build the unit in Sega's real order first (`tools/shcmatch/poolgroups.py` lists the groups) and pass the unit's
`-extra` option (`--flags=-extra=a=400`). A pool spot in a unit Sega never had proves nothing.

Show every variable's rank for registers and stack slots, and what would swap two of them (5.1r03 only;
`docs/findings/shc-webs.md`):

    python3 -I tools/shcdbg/webs.py t.c --flip i o

Stop at any guest address and print the registers and stack:

    python3 -I tools/shcdbg/shcdbg.py --bp 4028c0=pick --max-hits 3 --compile t.c

Hardware watchpoint (who writes this byte, word or dword):

    python3 -I tools/shcdbg/shcdbg.py --watch 46abf4:2:w --compile t.c

Count hits of many addresses (one hex address per line in a file):

    python3 -I tools/shcdbg/shcdbg.py --count addrs.txt --compile t.c

Another stage or release:

    --exe shcpep.exe        # stop in the peephole stage instead of shcgen.exe
    --release shc-v5.1r13   # compiler under ~/shcmatch-work/hyb/<release>/bin
    --flags=-speed          # extra SHC options (the base flags are ws-ct2's shc_flags.txt); use = when it starts with -
    --base "..."            # replace the base flags (default drops what a release rejects: 5.0r10 -fpu, -round)

Any program and arguments, no `--compile`:

    python3 -I tools/shcdbg/shcdbg.py --exe shcgen.exe -- ~/shcmatch-work/wibo <path>/shc.exe u.c -code=asm ...

`--compile` copies the C file into a temporary folder under `~/shcmatch-work`, sets `SHC_LIB`, `SHC_INC` and
`SHC_TMP`, prints the `.s` at the end and deletes the folder (also after a script error: the compile runs in its own
process group and is killed and reaped first). It does not pass `-include`: put the declarations a
test needs into the file itself.

From Git Bash on Windows, run a script file with `MSYS_NO_PATHCONV=1 wsl -e bash script.sh`. Plain
`wsl bash -lc '...'` goes through the login shell first and expands `$VAR` too early.

## SHC's stages

`shc.exe` is only a driver. It runs, each as its own `wibo` process, in this order (probed with `WIBO_DEBUG=1`):
shcprm, shcfrt (front end), shcmdl, **shcgen** (code generation, register allocation), **shcpep** (peephole; it
writes the `.lit` literal file), shcasm (writes the `.s` text), shctil. They pass temporary files in `SHC_TMP`.
`--exe` picks the stage to stop in (default `shcgen.exe`).

## Scripts

`--script FILE.py` may define:

- `on_start(ctx)`: the stage's .exe is mapped, before its first instruction. Plant breakpoints here.
- `on_hit(ctx, addr, label)`: a breakpoint hit, before the instruction at `addr` runs.
- `on_watch(ctx, slot, addr, eip)`: a watched address was written; `eip` is the instruction after the store.
- `on_end(ctx)`: the compile finished.

`ctx` gives: `exe` (host path of the stage's .exe, for `sigs.py`), `regs` (eax ecx edx ebx esp ebp esi edi eip), `read(a, n)`, `u8/u16/u32/s32(a)`, `cstr(a)`,
`arg(i)` (stack argument i at a function's first instruction), `callers()` (likely return addresses on the stack,
innermost first; SHC keeps no frame pointer), `bp(a, label)`, `unbp(a)`, `watch(a, len, 'w'|'rw'|'x')` (4 at
most), `unwatch(slot)`, `log(...)`, `stop()`, `hits` and `vars` (a dict for the script).

To stop when a function returns: in `on_hit` at its first instruction, `ctx.bp(ctx.u32(ctx.regs['esp']), 'ret')`.

To catch a Win32 import (for example every `WriteFile`): read its IAT slot (`objdump -p <exe>` lists the slots;
shcgen 5.1r03: WriteFile 0x46e15c, CreateFileA 0x46e16c) in `on_start` and put a breakpoint on the address in it.

## How to find the code behind a byte of output (the method that found the register picker)

The heap is the same in every run of the same input, so addresses found in one run work in the next.

1. Break on the stage's `WriteFile` thunk and log the buffer: find the byte you care about and its address.
2. `--watch` that address: the writer's `eip` and `callers()` show the code that stored it.
3. If the writer is a copy (`rep movs`, a word loop), watch the source it copied from. Repeat.
4. When the writer computes the value, `objdump -d -M intel` the function and break on it to print its inputs.

## Finding the addresses in any release (`sigs.py`)

Every release's exes differ (two code shapes: 5.0r10-5.1r03 and 5.1r04-5.1r13, built by different compilers).
`sigs.py` finds the register picker's class function, LAST and AVOID in shcgen.exe, and the pool check, its sum and
limit registers, DUMP, KEEP and the counters in shcpep.exe, by byte pattern. Both match exactly once in all 11
releases. `python3 -I tools/shcdbg/sigs.py` prints the table. A script stops with a message when a pattern is missing.

## Self-test

    python3 -I tools/shcdbg/test_shcdbg.py                    # 5.1r03 and 5.1r13, a few seconds
    python3 -I tools/shcdbg/test_shcdbg.py all                # every release under hyb/
    python3 -I tools/shcdbg/test_shcdbg.py shc-v5.1r08        # any releases

Checks sigs, the R3/R2/R1 picks, the f37 pool dump and that no temporary folder is left.

## Limits

- A breakpoint is stepped over in one thread. SHC's stages are single-threaded, so this has not mattered.
- An exception in a script kills the compile, so the `.s` is then missing.
