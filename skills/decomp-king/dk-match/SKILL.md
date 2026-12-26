---
name: dk-match
description: Worker playbook for byte-matching one Crazy Taxi unit or function with Hitachi SHC 5.1r03 - private workspace, asm and Ghidra draft, the one-hypothesis try loop with fcmp, pool check, ledger logging, stop rule, and the report the checker needs. Use when assigned a unit or function to match.
---

# dk-match: match one unit

Verify the public claim per docs/coordination.md before editing. You own one claimed unit (dk-triage). You do not commit and you do not check your own result: dk-check does.
Read dk-idioms and dk-ghidra before the first try.

## 1. Private copy (WSL)

```bash
W=${SHCWORK:-$HOME/shcmatch-work}; export PATH="$W:$PATH"
G=ct1; U=grp_12                                   # your game and unit
R=$(mktemp -d "$W/w-$G-$U-XXXXXX")
cp -r "$W/ws-$G/"* "$R/"; cd "$R"
echo "SDK_PATH=\"$W/hyb/shc-v5.1r03\"" > .env
if [ -f "$W/units-$G/$U.c" ]; then cp "$W/units-$G/$U.c" "src/$U.c"; fi  # standalone units are already in src/
S="/path/to/crazy-taxi-matching/tools/shcmatch/matched/$G/units/$U.c"
if [ -f "$S" ]; then cp "$S" "src/$U.c"; fi        # a saved whole unit (dk-harvest) wins: start from it
FC=$(ls tools/fcmp.py tools/common/fcmp.py 2>/dev/null | head -1)          # CT2: tools/, CT1: tools/common/
SD=$(ls tools/shdis.py tools/sim/shdis.py 2>/dev/null | head -1)           # CT1: tools/sim/
PM=$(ls tools/permute.py tools/7-reduction/permute.py 2>/dev/null | head -1) # CT1: tools/7-reduction/
```

Record the new `$R` in your report so the lead can clean it up.

Several workers may share one Windows scratch folder: keep all your files in a subfolder with your own name. On 2026-12-22 one worker's
`a.c` overwrote another's source.

## 2. Read before writing

- **Asm**: `python3 $SD --func <name>`. Pool loads show their values; calls show their targets.
- **Ghidra draft**: dk-ghidra.
- **Ledger**: `python3 tools/shcmatch/team.py learn "<name>" --live`. Do not repeat a logged try.
- **Baseline**: `FCMP_DIR=build/fc python3 $FC src/$U.c --score` for every function of the unit. Keep it.

**A function missing from `functions.txt` makes codediff.py wrong.** The row in front of it then covers both, and exact code looks different (Exec_Fog hid ExecFogChange). When a size
is larger than the code up to its `rts` and pool, fix the rows first.

**After a pull or merge that changes `functions.txt`, split `asm/` again** (`python3 tools/1-2-baseline/split_asm.py 1ST_READ.BIN "$(cat BASE)" functions.txt .` in the game folder). With the old split a correct
main fails to link with undefined names such as `__bfslu`.
## 3. The try loop

```bash
FCMP_DIR=build/fc python3 $FC src/$U.c <name> -v       # side by side: yours | Sega's, first difference marked
FCMP_DIR=build/fc python3 $FC src/$U.c <name> --score  # SCORE n (0 = code matches)
```

**Fresh C first.** Write the whole file from the asm with real structs and types, then compile. In Voice, 5 of 6 functions matched on
the first compile that way; reshaping old generated C rarely does. One hypothesis per try. Name it before you edit ("tail call without return", "struct copy of 0x25B0 bytes").
Change only the function under work, plus types or prototypes it needs. After the try, log it (section 5).

Order of attack:
1. Wrong shape that Ghidra shows (struct copy helper, store order, re-read, comparison form).
2. Idioms from dk-idioms that fit the first difference `fcmp -v` marks.
3. Register-only difference at a fixed-address load or store (r2 vs r3): from the repo root run
   `python3 -I tools/shcmatch/regpos.py $G "$R/src/$U.c" <name>`. A 0 in its table means the C is right and only
   Sega's file position is missing (dk-idioms, Open). Log it and stop. To see why (r1 included), compile the function
   after Sega's real predecessor with `tools/shcdbg/scripts/regpick.py` (README in `tools/shcdbg/`): it prints the
   AVOID mask the predecessor leaves and each register's class.
   A pool in the wrong place: run `tools/shcdbg/scripts/pooldump.py` on the unit (in Sega's order) for each
   branch's margin to the limit. Do not change C to move a pool in a unit Sega never had.
   **Locals swapped in r8-r14 or on the stack, all else right:** put the function alone in a file and run
   `python3 -I tools/shcdbg/webs.py one.c --flip A B`. It names the smallest rank change that swaps them, in half a second
   (`docs/findings/shc-webs.md`). Do this before any blind sweep.
4. `python3 $PM src/$U.c <name>` when you are down to register or order noise.
5. Unit options in the `@unit` header (dk-idioms, Compiler options), only with a reason.
   **CT1 game code (US 0C020000-0C0739C0): put `/* @unit 0C000000-0C000000 -extra=a=400 */` on line 1 before the
   first try** unless the unit already has a header. Without it every `mov Rm,r0` misses Sega's `nop`.

Every other function in the unit must score no worse than the baseline. Re-run `--score` on the whole unit before you stop.

**Judge tries with `python3 tools/shcmatch/codediff.py ct1|ct2 <file.c> [function ...]`** (repo root). It leaves the literal pools out: all 149 functions of six
matched files show 0, `fcmp` shows 0 for 111 of them. With a pool in the middle the `fcmp` score can rise while the code gets better, so it parks functions that
are getting closer. codediff does not check constants or addresses: the build does.

**A partial file must not have `@unit` on line 1.** `build.sh` and `addunit.py` take every file that does.

**The other game's half:** finish one game, then make the second file from it with a script (map the names by lining up the two listings), run
`tools/shcmatch/port.py`, and edit only where the code differs. The traffic car file took 45 tries in CT2 and 18 in CT1 (2026-12-22).
**Switch games early when stuck**: a function that resists in one game is often exact in the other after a few tries, and its C shows the shape.

**codediff 0 is not a match.** Wrong constants, pool order and missing empty functions do not show. Link it, then run `whatdiffers.py`. It can also list
identical pairs when two pools sit in different places (CT1 getRootDistance shows 8, every instruction equal).
Before you call a function done, run `python3 tools/shcmatch/port.py <game folder> <file.c>` too: it found an inverted branch, a wrong branch target and two swapped
instructions in the CT2 train file, all at codediff 0 (2026-12-22).

**One function blocks a finished file?** If the exact functions before it end on a clean pool boundary, link them as their own `@unit` and keep the rest as a partial
file. That gave 1,436 bytes of the CT1 name entry screen. Score both halves again: some functions of the second half can get worse, a sign that Sega had one file.

**After a big change, test the small choices again** (store order, declaration order): what failed before can be right now.

**`fcmp` stops at the first literal pool.** With a pool in the middle of a function the score is wrong both ways: exact functions showed up to 159
(nlExp). Judge those with the linked build and `whatdiffers.py`. `fcmp` also prints `MATCH` with wrong float constants or strings in the wrong order (five functions of CT2
0C0534D8): a function counts only after the build.

## 4. Candidate check

`fcmp` masks addresses and call targets. A wrong global address or the wrong struct-copy helper can still print
`MATCH`. Run the gate from the repo root (WSL) on your unit copy:

```bash
cd "/path/to/crazy-taxi-matching" && python3 -I tools/shcmatch/matched.py check $G "$R/src/$U.c" <fn> ...
```

Only PASS functions are candidates. Then compare each use with the retail pool value shown by `$SD --func`, and hand
the unit to dk-check. Exact coverage requires a linked, unmasked byte comparison.

## 5. Ledger (every try)

Make the folder first if it is missing (`mkdir -p tools/shcmatch/ledger/notes`).
Append one JSON line to `tools/shcmatch/ledger/notes/<game>-<start>-<issue>-<worker>.jsonl` in the repo:

```json
{"t": "2026-12-09T22:10:00", "game": "ct1", "unit": "grp_12", "fn": "pfAddChar", "agent": "codex-3", "try": 4, "idea": "store pointer back before byte store", "score_before": 3, "score_after": 0, "result": "candidate", "idiom": "store-order"}
```

`result`: `candidate`, `better`, `same`, `worse`, `nocompile`, `open` (giving up). `idiom`: a short tag from dk-idioms, or `new`.
Write it on one line. Append only; never edit old lines.

## 6. Stop rule

**Every compiled variant is one try, also inside a batch.** Eight variants of one function without a better score: park it, log `open`,
and go on with the next function. Come back only when the rest of the file is done. (Round 1, 2026-12-22: three of four workers
overran because they counted a batch as one try. Round 3: three of four overran again, up to 59 tries, because they restarted the count at each better score or
after a change of tool. **The count never restarts.**)

**Instructions right, only registers or order wrong?** Before hand tries, let two scripts look (no tokens, about a minute each):

- `python3 -W ignore tools/shcmatch/floatpos.py ct1|ct2 <file.c>`: every place for the float parameters of the functions it calls.
- `python3 -W ignore tools/shcmatch/climb.py ct1|ct2 <file.c> <function> -o best.c`: makes small rewrites by itself, no template. Use it from a score of
  about 60 down, `--strict` when only load order or registers are left. Read what it changed and write it again cleanly from the listing.
- `python3 -W ignore tools/shcmatch/nudge.py <file.c> <function> -o t.c`, then `wordsearch.py` on `t.c`: second names for locals, `register` groups,
  `i = i + 1`. Checked on 2026-12-23: it solves FUN_0c02e7a6 and Check2DAreaDX from their old near misses in under 5 seconds, takes SetSpark only from 177
  to 86, and brought nothing on 8 other near misses. If the shape of the code is wrong it cannot help.
- **Every function at codediff 0 and the link still differs in pool words: move the statement that loads the constant first.** codediff does not see the
  order of a pool. pfPutc: `p = header;` behind `q = sq = queue;` instead of in front of it, still 0, and 808 more bytes linked. Check such variants with
  `port.py`, which counts the real differences.
- A caller whose callee is in the same file but not written yet: compile a stand-in body at its real distance. If the caller then scores 0, its C is right
  (CT2 GoiTool, 24 -> 0). Too close, SHC writes `bra` for `jmp`.
- codediff.py now stops on a `partial` line 1 it cannot read: with the default options exact functions had looked wrong (crowdSpawn 133, really 0).
- **For CT1 the simulator now runs the right compiler.** `allocsim.py <file.c> --func <name>`: `+r01` on line 1 selects SHC 5.1r01.
- Scores of later functions depend on the size of the earlier ones (pool distance): fix a function of the wrong size first. colliObjPairHit went from 146
  to 46 when ExecColliObj in front of it got its right size.
- A function with a `switch` can be exact and still score above 0: codediff.py counts the jump table and its pool (SklPlay shows 62). `port.py` decides.
- **Exact in every function and still not linkable? Look for `bsr` and shared pools across the unit's edge.** The part in front may be linked by someone else: join
  both into one file (0C0714B8 + 0C071750, 2,132 bytes that no unit of their own could hold).
- `nudge.py ... --register` offers only `register`; with up to nine locals `wordsearch.py -s 60` then tries every combination. Done on 2026-12-23 for the open
  near misses outside CT1 0C030CC4 and CT2 0C02BE74: none got better (10 of 16 functions had places to try), so do not repeat it on the same wording.
- Read the winning wording before you believe it: `wordsearch.py` also accepts C that reads a variable before it is set, and that can score low.
- **All at 0 but nothing links? Take the code in front or behind and join.** A `bsr`, a tail `bra` or a shared pool that leaves your file proves one source file. The fare display
  (0C053F48) had eight finished functions and 0 linked bytes; with the functions in front written too, 0C05296C-0C054A18 matched on the first link (+5,740 bytes, about 70,000 tokens).
- A codediff score in a draft depends on the length of the functions around it: a small score can come and go although that function did not change.
- Wrong argument registers or load order at a call: put the float parameters first in the prototype (HomingPosX, fcvCalcPosition) before you tune registers.
- `port.py <game folder> <file.c>` also reads a Partial file. Run it before you call a function done: ndPeriCheck2 had codediff 0 with wrong registers, and
  nd_Exec_Puru2 had 24 with equal code.

- **First thing to run on a near miss: `reword.py`.** `python3 -W ignore tools/shcmatch/reword.py ct1|ct2 <file.c> <function> -o best.c` (repo root, WSL).
  It needs no template: it rewrites the function by itself (moved statements and declarations, swapped operands and tests, new and removed locals, `for` as
  `while`), 20 to 70 tries a second, and takes back every change the score does not need. On 2026-12-25 it solved colliObjPairHit (23 off, 852 bytes),
  carGearbox (3 off, 718 bytes, about 2,500 tries), windowNameEntry and nlMvClipEdge (both in under 50 tries); all four had been given up by hand.
  About 20 other near misses did not finish. Read the result: a moved statement can change the meaning.
- **A float that is one or two units off in the last place is a product.** With `-round=zero` SHC cuts, it does not round. carGearbox held 0.034299992, which
  is `0.035f * 0.98f` and not `0.0343f`. codediff and reword.py do not see it; the link does.
- **Wordings that ended a stuck function (2026-12-25, CT1 game functions).** Try them before a long search:
  - A global struct used as `D_x.f` keeps loading its address; `extern T D_x[]; D_x->f` keeps it in one register and gives `@(r0,rN)`.
    PutKyakuStopArea went from 149 to 28 with this alone, InitArrow from 13 to 0.
  - A local that is needed only inside one branch can be the same variable as the result buffer of a later call. Look at the stack offset:
    trainCarDrive counts its stations in the word that getSteering later writes to.
  - A bound that sits behind a pointer (`mov r13,r9; add #8,r9`, then `mov.l @r9,r3` in the loop) is `for (n = &p->num; i < *n; ...)`.
  - Order of the lines in front of a loop, of the declarations, and of `a = b->x; c = b->y;` decides ties. Generate every order, do not guess.
  - `p->a = p->b = 0;` and two separate lines give different orders. So do `if (a || b)` and two `if`s with the same body (ExecArrow, 28 to 1).
  - `n = f * 0.1f; g(n, 0);` and `g((int)(f * 0.1f), 0);` load the arguments in a different order.
  - `(char)((n - 59) * 12)`: SHC does the whole sum in a byte and extends once at the end. The place of `exts.b` tells where the cast is.
- `bsr` to a function in the next file proves one source file: put the new functions in front of that file, one unit.

- From the customers' file (`ct1_0c024710.c`, 14 functions, 2026-12-25):
  - `X t[34]` narrows the index math (`exts.w` after the multiply), `X t[]` does not. `extern X D; &D` and `extern X D[]` load the address differently.
  - Nested `if`s start the turn of the scratch registers again, `&&` does not. The same two calls in `if`/`else` instead of `f(a ? 0 : 1)` moved a counter to another register.
  - Only the scratch registers are turned from one place on: the original has a block boundary there that left no code (an empty debug macro).
    `if (0) f(0);` at that place makes one. It ended `kyakuTaskPut` (21 to 0).
  - Two float registers are swapped in a chain of comparisons: one more test of the same pair in the last `else` changes how often each is used.
    A test the compiler can drop costs no code: `else if (70.0f > y || 1)`. It ended `kyakuTaskExec` (5 to 0, 3,476 bytes).
  - A loop end that tests a value in a fresh register instead of r2/r3: put it in a variable first, `f = q->flag; } while (f);`.
  - `n = -b; n += a; n += c;` as three lines gives `neg/add/add`; one expression gives `sub`.
  - Swap two parameters when the function's first moves come in the wrong order. The call sites tell nothing when one is a float.

**What codediff cannot see:** a wrong branch target or constant scores 0, and after a constant pool in the middle of a function it can list differences
that are not there. Link, then `port.py`.
**Down to a few words? Let a script try the combinations:** `python3 -W ignore tools/shcmatch/wordsearch.py ct1|ct2 <template.c> <function> -s 60 -o best.c`
(repo root). Copy the C file and mark 2 to 8 wordings at each place near the difference, `{{i++||i = i + 1}}`. If a wording holds C's own `||`,
put `|||` between all wordings of that place. One minute gives about 1,000 tries and costs no
AI tokens; log a run as one ledger line with the number of tries in `idea`. It solved CT2 InitEffect in a second after 33 tries by hand. For swapped registers
run `webs.py` first and offer wordings that change the rank. Stop when two one-minute runs bring nothing (2026-12-22).

Stop a function at the budget (default 25 tries), or earlier when the only difference is an Open problem in dk-idioms.
Log `open` with what still differs (offset, ours vs Sega's instruction). Move to the next function of the unit.

## 7. Report (to the lead)

```
Unit: <game> <unit>  Copy: <full path to the private unit source>
Candidates (fcmp MATCH + per-load check): <names>
Open: <name>: <first difference, ours | Sega's>, tries <n>, why stopped
Other functions of the unit: no worse than baseline (yes/no, list any change)
New idioms: <one line each, with the function that showed it>
```

Do not delete your copy until the checker is done; the lead cleans up.
