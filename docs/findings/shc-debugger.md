# SHC debugger (shcdbg) and SHC's address-temp register choice

2026-12-10. Tool: `tools/shcdbg/` (README has the commands). Everything below is from probes run that day.

## The tool

- A ptrace debugger in Python, run in WSL. No gdb (not installed, no root to install it), no wibo rebuild.
- It runs the wibo 1.1.0 release binary (sha256 `b9ab9f2c5eb014bc79a97f1a2bee9a7ab177d905a7d2f637da5735820021c40c`).
  wibo is a static, non-PIE x86_64 ELF with symbols. Guest code runs as 32-bit code inside it, so guest registers are
  the low halves of the host registers and guest memory is host memory.
- `shc.exe` spawns every stage as a new `wibo` process (fork + exec). The tool follows them and, in the stage named by
  `--exe`, plants an int3 on wibo's `call_EntryProc` (host 0x703ca73c). When that hits, the guest .exe is mapped and the
  guest breakpoints (int3) and hardware watchpoints (debug registers) go in.
- Stages, in order (`WIBO_DEBUG=1` log): shcprm, shcfrt, shcmdl, shcgen, shcpep, shcasm, shctil. shcgen writes the
  `.sua` code file; shcpep writes `.lit` (literals) and `.sub`; shcasm writes the `.s`.
- Runs are deterministic: the same input gives the same heap addresses, so a watchpoint address found in one run works
  in the next.

## Where SHC 5.1r03 picks the address-temp register

All addresses are shcgen.exe of 5.1r03 (sha256 `9e633efad15b36eb0fecbc7e55dbdfaaeaf87a4b9be487ce229174fb95151c35`).
Every release's shcgen.exe has a different hash. `tools/shcdbg/sigs.py` finds the same code by byte pattern in all 11
releases (5.0r10 to 5.1r13), so the scripts run on any of them. 5.0r10-5.1r03 share one code shape and 5.1r04-5.1r13
another (the releases were built by two different compilers). 5.1r13: class fn 0x414610, LAST 0x468178, AVOID
0x468194. 5.0r10: 0x41ead0, 0x459b3c, 0x459b3e. The `v3` test (`*(int*)A = 0;` then a store) gives R3, R2, then R1 on
5.0r10, 5.1r03 and 5.1r13 alike, so the rule below holds in every release tried.

Found by data flow, test file `pad0` (store to 0x0C000100) then `target` (store to 0x0C000300): R3 then R2.

1. `.sua` already holds the register (`08 03` for pad0, `08 02` for target), so shcgen decides it, not shcpep.
2. Watch on the `.sua` write buffer -> record copied by 0x4300d0 from an operand node -> node built by 0x430030,
   called at 0x433ec7 with `reg = byte [[edi+0x28] + 0x34 + vreg]`: a per-function vreg -> register table.
3. Watch on that table entry -> written at 0x40da62 with the result of `0x4028c0`, the register picker.

The picker `0x4028c0(busy, a1, a2)`:
- Pass 1 tries R4..R14, pass 2 tries R3, R2, R1, R0. Each candidate gets a class from `0x402e60`; the lowest class wins,
  and on a tie the first one tried.
- `0x402e60` class for R0..R3 not busy: 2, or 4 if the register's record in the table at 0x46ac00 is live. Then +1 if
  the register is byte **LAST** (0x46abd8), else +1 if its bit is set in word **AVOID** (0x46abf4).
- LAST = the register the picker returned last (0x402a9e). It is reset to 0xff at each function start (0x4115fa), so it
  only matters inside one function.
- **AVOID carries from one function to the next.** At a function's end, 0x40a8b4 (or 0x40e5ed in another path) sets
  AVOID = the registers in the function's tables at ctx+0x2c and ctx+0x34, plus 0x416d20(ctx+0x68), masked to R0..R3.
  If that is all four (0xf), it is rebuilt from ctx+0x68 and the last entry. A function with no picks does not run it,
  so it leaves AVOID alone (this is why empty fillers change nothing in `regpos.py`).

So the next function's first address temp is the highest of R3, R2, R1, R0 that the previous function did not leave in
AVOID. This is the r3/r2 alternation with file position.

## Experiments (`regpick.py`, previous function then `void target(int a){*(int*)0x0C000300 = a;}`)

| previous function | AVOID at target's pick | target |
|---|---|---|
| none | 0000 | R3 |
| `*(int*)0x0C000100 = a;` | 0008 | R2 |
| `*(int*)0x0C000100 = a; *(int*)0x0C000200 = a;` | 0004 | R3 |
| `*(int*)0x0C000100 = *(int*)0x0C000200;` | 000e | R0 |
| `*(int*)0x0C000100 = 0;` | 000c | **R1** |
| `*(int*)0x0C000100 = *(int*)0x0C000200 + *(int*)0x0C000300;` | 000c | **R1** |
| `g(*(int*)0x0C000200);` | 0004 | R3 |

R1 comes when the previous function leaves R2 and R3 in AVOID but not R1. This explains Sega's r1: it is set by the
previous function in Sega's file, not by the function's own C.

## Real example: FUN_0c059908 (ours R3, Sega R1)

File in Sega's order: our C for its predecessor FUN_0c059858 (ws-ct2 `src/gen_i.c`), `thunk_FUN_0c05995e`
(`src/gen_c.c`), then FUN_0c059908 (`src/gen_c.c`). `regpick.py` shows, at FUN_0c059908's pick:

    [pick 49] from 0040d7c8 busy=0010 a1=0000 a2=0  LAST=ff AVOID=0000
    [pick 49]   classes R0:2 R1:2 R2:2 R3:2  -> R3

- Our FUN_0c059858 ends with AVOID 0000 (set at 0x40e6e7). Sega's R1 needs AVOID 000c or 000d there.
- Our thunk compiles to `MOV.L ...,R3; JMP @R3`; Sega's thunk at 0c05a004 is `BRA 0c05a05e; NOP`: it picks no register,
  so it leaves AVOID alone. Why SHC made a BRA there is not probed yet.
- So the fix is in the predecessor, not in FUN_0c059908: FUN_0c059858's C must end with R2 and R3 in its tables.

## Where SHC 5.1r03 puts a literal pool

shcpep.exe of 5.1r03 decides it (`tools/shcdbg/scripts/pooldump.py`). Found from the range constants 0x3fc and 0x1fe
in its code (0x4057c9), then traced live.

- At every unconditional branch (RTS, BRA, JMP, BRAF), in `.s` order, 0x4057b9 tests
  `pending code + pending literals + this block's code and literals > limit`.
- limit = 0x3fc - 0x30 = **972**, or 0x1fe - 0x30 = **462** while a MOV.W literal is pending.
- If over, the pending pool goes out after the **previous** branch (0x405846) and counting restarts.
- Counters: 0x427e0c (this block's code - 2), [esp+0x18] + 0x427e10 (this block's literals + 2), 0x427e14 (pending
  code), 0x427e18 (pending literals; 0x400 at file start, so check 1 is an empty dump). A literal used by two functions
  counts in each (f4 reusing f3's word still adds 2). An extra term (ebx) was 0 or 4 in the runs; 0x3c or 0xe are added
  only under option flags at [0x42cb88]+0x13d / +0x14b.
- Check counts match: 40 checks for 40 RTS (g40), 12 for small_c's 12 RTS/BRA.

Proofs: 40 functions of 3 stores each (12 code + 12 literal bytes): the check before f37 sums
444 + 518 + 26 = 988 > 972, and the `.s` has the pool after f36. Then again before f74.

**Real case: the held small_c unit (CT1, wave 8).** `pooldump.py` on both versions:

| check (branch) | old C: sum / limit | worker's matched Drv_CallActionStart |
|---|---|---|
| 9 (1st RTS of carSpeedGripScale) | 464 / 462 -> pool after Psg_GetCharaKind | 460 / 462 -> keep |
| 10 | - | 516 / 462 -> pool inside carSpeedGripScale |

The matched Drv_CallActionStart counts 4 bytes less (code + literals 84 vs 88), so the margin went from -2 to +2 and the
pool moved one branch later. The functions of small_c are far apart in Sega's binary (Drv_CallActionStart 0c06126a,
Psg_GetCharaKind 0c06fea4, carSpeedGripScale 0c021836), so small_c is not a Sega file and its pool spot is our own
grouping's. Build such units in Sega's real order (`poolgroups.py`) and read the margin with `pooldump.py`.

**small_c in Sega's real order.** `poolgroups-ct1.tsv` puts Drv_CallActionStart in pool group pg_185 (0c061088-0c061328):
Drv_Init, Drv_StartAction, Drv_CallActionStart, Drv_StartDrive. Sega's binary has a pool inside Drv_Init (after the
`bra` at 0c06116c) and the next one after Drv_StartDrive's `rts` (0c0612ca); none between. The unit built from ws-ct1
C for the other three and each Drv_CallActionStart, compiled with `-extra=a=400`:

| check | branch | old Drv_CallActionStart | worker's new one |
|---|---|---|---|
| 2 | Drv_Init's 2nd | 466 / 462 -> pool after branch 1 | same |
| 6 | Drv_StartDrive's `rts` | **464 / 462 -> pool after Drv_CallActionStart** | 460 / 462 -> keep |

So in Sega's real group the old C adds a pool Sega does not have, and the new C keeps Sega's layout. The new
Drv_CallActionStart is safe to release on pool grounds. Psg_GetCharaKind is in no multi-function pool group: Sega puts
its pool right after its own `rts` (0c06fec6), so its position cannot move it either.

## The other open r1/r2/r3 functions (CT2, files in Sega's order)

Each file is our ws-ct2 C for the function Sega puts just before the target, then the target (`regpick.py`, 5.1r03).
All three predecessors are unmatched (not in `matched-index.tsv`).

| target | Sega's predecessor (ours from) | AVOID at target's pick | ours | Sega | Sega needs |
|---|---|---|---|---|---|
| FUN_0c0293d4 | FUN_0c028a0c, 2504 bytes (`gen_gk.c`) | 0008 | R2 | R3 | R3 not in AVOID |
| FUN_0c071920 | nlLocate (`gen_q.c`), set at 0x40e6dc | 0001 | R3 | R2 | R3 in AVOID, R2 not |
| ExecRenderTexture1st | FUN_0c030f66 (`gen_fl.c`) | 0000 | R2 | R1 | R2 in AVOID, R1 not (R3 is busy here) |

ExecRenderTexture1st's own code is otherwise Sega's (same instructions as 0c031076 apart from the register). In all
three the fix is the predecessor's C, as with FUN_0c059908: match the predecessor first, then re-run `regpick.py`.

**Confirmed (2026-12-11, workers checked by a second agent).** Rewriting only the predecessor fixed the target with
no change to the target's C:
- FUN_0c059858 rewritten as a `switch` (its 72 instructions now equal Sega's): FUN_0c059908 4 -> 0, takes r1.
- nlLocate rewritten (code equal to retail): FUN_0c071920 4 -> 0, takes r2.
Both are saved candidates. In the real-order unit `grp_61` our thunk already compiles to `BRA; NOP`, so the
`MOV.L/JMP` thunk above came from the small three-function test file, not from the real unit.

## MultiRot4Vec (CT1 gen_amu, score 6)

Sega (0c035582) after the first call: `mov.l` of 0c0ec7f8 (= `&MultiMat.r[1]`, its own pool word) into r4, struct copy
to r4, `add #16,r4`, copy to r4, `add #-32,r4`, `jmp nlMultiMatrix8`. It steps one register from row 1 to row 2 to row
0. The worker's best C (`MultiMat.r[1].v = v[1]; MultiMat.r[2].v = v[0]; nlMultiMatrix8(&MultiMat)`) keeps `_MultiMat`
in r4 and adds 16 and 32 into r1 instead. Compiled (5.1r03, `-extra=a=400`):

| C | result |
|---|---|
| worker's best | base `_MultiMat`, `add #16,r1` / `add #32,r1` |
| first call's address numeric, or another extern | same (the base stays offset 0) |
| all four addresses numeric | no shared base: three separate pool words |
| `struct mrow *p = &MultiMat.r[1]; p->v = v[1]; p++; p->v = v[0]; p -= 2; nlMultiMatrix8((int)p);` | Sega's pool word and both `add`s, but `p` lives in r13 (saved): 3 extra instructions |

Pointer-typed locals all went to r13 (`struct mrow *`, `register`, a block-local, `struct mv3 *`); none of them
passes through the picker 0x4028c0 (its 4 calls return r3, r3, r3, r2). **An `int` local does stay in r4:**

    int p;
    nlOuterProduct((int)v + 12, (int)v, (int)&MultiMat, f4, f5, f6);
    p = (int)&MultiMat.r[1];
    *(struct mv3 *)p = v[1];
    p += 16;
    *(struct mv3 *)p = v[0];
    p -= 32;
    nlMultiMatrix8(p);

This is Sega's 26 instructions: fcmp `SCORE 0`, `MATCH 52 bytes`, matched.py check PASS. The pool words are `_MultiMat`
and `_MultiMat+16`, so `MultiMat` must be the label for 0C0EC7E8 (not in ct1us.sym yet).
