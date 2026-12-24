> Matching C for this project? Follow the AGENTS.md in the folder above. This older, longer file only explains the build tools.

# Decompiling this game

This repo rebuilds the game's `1ST_READ.BIN` byte for byte. Keep it that way: every change ends
with `bash build.sh` printing `MATCH`.

## First: the mode

Read the mode before anything else: `grep '^MODE:' status.txt` (no `MODE:` line means `equivalent`).

- **`MODE: matching`**: game code counts as decompiled when its C **rebuilds the original bytes**: an `@unit` file in
  `src/` that the build compiles, lays out like the original and links in place, with `bash build.sh` still printing `MATCH`. Follow the
  sections marked *(matching)* and *(both)*. Ignore the ones marked *(equivalent)*: there are no test cases, no
  `tests/equivalent.txt`, no `partial/` C counted as done, and `python3 tools/progress.py` reports "done: matching C".
- **`MODE: equivalent`** (the default): game code counts as decompiled when its C **behaves like the original** (same calls, same memory writes, same
  result on every test case, checked by `tools/equiv.py`); C that also rebuilds the original bytes (Matching) is the bonus tier. Follow
  the sections marked *(equivalent)* and *(both)*.

If the mode is anything else, stop: `tools/progress.py` refuses it too.

## The steps of this decomp *(both)*

This repo follows the steps of the dc-decomp-kickoff skill: six to proven C for every function, then three to build, run and stabilise the game from it. They are the milestones of the run: say which step you are in, announce
each by its title before you start it (`=== Step N of 8: <title> ===`), and end it by printing the results
(`python3 tools/progress.py`, with generated and hand-written C apart). The user decides at each boundary whether to go on.

In `matching` mode steps 1 to 4 are the same and the rest is one step: **5. Matching C**, the *Matching* section below (one original
source file at a time; where you have the SDK's own library source, `tools/5-generated/sdk_source.py <folder>` reproduces library functions
byte for byte too). Say which step you are in, and end it with `python3 tools/progress.py`. The table is the `equivalent` mode's.

| # | Step | State in this repo |
|---|---|---|
| 1 | Decomp project setup | done by the kickoff |
| 2 | Signature-driven baseline | done by the kickoff: the build matches, names applied |
| 3 | Asset mapping | done by the kickoff |
| 4 | Opportunity-driven optional boosts | whatever the user handed over; never look into their other code for more |
| 5 | Incremental script-generated decomp | `tools/5-generated/sdk_source.py <folder>`, `python3 tools/5-generated/gen_equiv`, `python3 tools/5-generated/gen_equiv --retest` |
| 6 | Experience-driven agentic decomp | you: pocket by pocket (library without source, the game's own code, runtime routines and tables), writing cases for the branches `equiv.py` says no case ran; RAM dumps (`"dump"`) for what depends on run-time state |
| 7 | Code size reduction | `tools/7-reduction/`: `shrink.py <name> ...` writes a function again and keeps the new C only when it compiles smaller and still passes its cases; `hoist.py [--loose] [--apply] <name> ...` holds a value the C reloads at every use in a local, as the original did. The target is the room the original code had: `make c` stops at `layout` while the C does not fit |
| 8 | Build from C | `make c` (`tools/8-build/retcheck.py` first: every function's result register against its declaration; then the executable from the C, build/cbuild/game.bin), `make disc GDI="<disc>.gdi"` (a disc image with it). The steps are `tools/8-build/cbuild.py` prep, compile, prelim, unity, layout, link; the regions come from `layout.txt` (`tools/layout.py`). The check: the image has the original size, and outside the game code only the pointer words to game functions differ |
| 9 | Runtime repairs | Runs the game using Flycast GDB, locates and tracks bugs and iterates builds until the game is stable. `status.txt` records how far it gets: `[x]` reached, `[ ]` tested and not reached, `[?]` not tested yet |

If you are the session that ran the kickoff and the user chose to continue, this file is your instructions. If you are a new session,
you are a guided agent: read this file, run `python3 tools/progress.py` to see where the run stands, and start at the first step not done.

*(equivalent)* A function is only as proven as its cases: `equiv.py` prints how many of the original's instructions they ran. Aim for all of them; an
instruction no case ran is a branch nobody checked. Details: the kickoff skill's `references/equivalent-pipeline.md` and `references/agentic-decomp.md`.

## This repo's plan (step 6) *(equivalent)*

State at hand-over (2026-11-13, commit e7d204e): 3,455 functions, 944 named by SDK signatures and 481 by the Crazy Taxi 1 sibling;
3,122 of 3,272 that can be C are Equivalent (95.4%; 202 ported from CT1, the rest `gen_equiv`), 150 left (38,952 bytes), 183 have no C form;
total test coverage 55.0%; `build.sh` prints MATCH. Nothing is hand-written yet.

Work in this order. The Hitachi tools run natively on this Mac (`DC_NATIVE=1` in `.env`, set 2026-11-15; `tools/hitachi.py`, `wibo` from
`bash tools/wibo_native.sh`): 5-10x faster than the container and no stale reads. Without it they run in the x86 container
(`DOCKER_CONTEXT=colima-x86`, which `.env` also sets; never the arm64 context). Both give the same `game.bin` and the same proofs.

1. **Missed code first** (`missed.txt`, 760 candidates). Check them with `tools/1-2-baseline/missed_funcs.py` and `checksizes.py --hidden`,
   add real ones to `functions.txt` as `F <addr> <size> FUN_<addr>`, rebuild to MATCH, then let step 5 draw them. Must be done before step 8.
2. **The 150 left**, from `build/gen_failed.txt` (`remaining.py --table` is slow on the last few functions; read the file instead):
   - ~37 not drawn: 27 timeouts and 10 where the original never finishes on the cases. Needs hand cases (`gen_equiv --draw`) or a `"dump"` case
     from a RAM snapshot (`gdbsnap.py`; the user starts Flycast with GDB).
   - ~25 "DIFFERS": calls to jump-table or indirect targets (0C156D04, 0C15B25C), device accesses the C drops, runaway loops. Read with `diverge.py`, write by hand with `/* manual: <reason> */`.
   - ~15 did not compile: SHC rejects generated code (`send_message_in_current_mode(char*)` names, `@@F` labels, `&` of an expression, `_quick_evn_mvn` undefined). Fix by hand, or name the runtime routine (`map_names.py`).
   - Library (SDK) pocket: there is no SDK library source in the SDK images, so `sdk_source.py` does not apply; library functions go through the generator and hand C.
3. **Names**: 1,872 of 3,455 are still `FUN_`. Name by reading, text-map strings and `model-map/`; only on unique evidence.
4. **Coverage**: 55.0% total. After the 150, finish the `--retest` polish pass (stopped after `gen_a`..`gen_ae`, ~2 min per serial batch, 97 batches; split by name).
5. **Before step 8**: the arity check (`state/arity_scan.json`) and `retcheck.py`, as in "Building from C".

Polish pass (tested 2026-11-13): `--retest` is near its ceiling (82 functions redrawn in two batches, 1 case file changed, coverage unchanged at 54.9%). Two `--retest` processes on disjoint batches run side by side without corrupting `tests/equivalent.txt` or `docs/equivalent.md` (compiles use per-process scratch folders); the x86 VM (4 CPUs) allows 2-3. More coverage has to come from hand cases for the failing functions and `--direct`.

Struct copies (2026-11-15): `symbols.txt` names the compiler's copy helpers `_quick_evn_mvn` (0C07FDC8) and `_quick_odd_mvn`
(0C07FF00), so the generator writes a block copy as a struct assignment and `equiv.py` and the builds run the game's own helper on
both sides. No C calls `FUN_0c07ff00()` / `FUN_0c07fdc8()` by name any more (208 functions were regenerated, commit 14d243c); keep it
so: such a call is a copy the build drops. The older per-file note `@runtime _quick_odd_mvn=FUN_0c07ff00` (`src/hand_f.c`) still works.

State 2026-11-15 (step 7): every function that can be C is Equivalent (3,441; 188 have no C form); `make c` fits with 21,376
bytes below `fixed`. Open before step 8: `shrink.py` over the regenerated functions, `gdc_CoursePointLoadReq` (Stk2 for a 12-byte
vector), the `thunk_*` definitions still `(void)`, names (2,046 `FUN_`), coverage (60.3%), the 9 retcheck warnings.

Boundary: the user decides whether to go on to step 7 (size reduction) after `python3 tools/progress.py`.

## Layout *(both)*
- `functions.txt`: every function (`F <addr> <size> <name>`). The source of truth for names and
  boundaries: `asm/` is generated from it (`python3 tools/1-2-baseline/split_asm.py 1ST_READ.BIN "$(cat BASE)"
  functions.txt .`).
- `functions-eu.txt`: the European table (`ed6b3ed~1`'s `functions.txt`). Only the US side proof reads it
  (`EQUIV_TARGET=us`, `tools/equiv.py` `FUNCS`), because `tools/sim/usmap.py` carries European names and addresses
  to US ones. `functions.txt` has US addresses since `ed6b3ed` (the build, `fcmp.py`, `fill.py`, `units.py`).
- `asm/<addr>_<name>.src`: one file per function, in link order (`objects.txt`). Each starts as data
  words (`.DATA.W`), which is what makes the first build match.
- `src/<file>.c`: C for the game's code. (equivalent mode: without a header it is checked for behaviour only
  (`tools/equiv.py`) and stays out of the build; in matching mode every file has a header.) A file whose first line is `/* @unit <start>-<end> [shc options] */`
  replaces every asm file in that range (`tools/1-2-baseline/units.py`, `tools/1-2-baseline/fill.py`). A unit with constant
  data (tables, strings) adds `@data <dstart>-<dend>`: the range where the original link put that data. Its ends are
  `D <addr> 0 data_<addr>` lines in `functions.txt` (data boundaries, not counted as functions).
- `symbols.txt`: `<addr> <name>` for what the C uses that no file defines yet (RAM, data still inside
  asm); the linker gets them as defines.
- `sdk.txt`: the bundled Sega SDK's code. `python3 tools/progress.py` reports the state.
- `tests/<file>/<function>.json` *(equivalent)*: test cases for a function (a list; each gives registers, bytes to
  put in memory, return values for the calls it makes, optionally a RAM dump to start from:
  `tools/sh4sim.py`). `tests/equivalent.txt`: the functions `tools/equiv.py` found equivalent.
- `python3 tools/shdis.py <start> <end>`: SH-4 disassembly with FPU, pool values and names, to
  read the original while writing C.
- `BASE`: the address the executable is linked at. `1ST_READ.BIN`: yours, never committed.
- Names: `FUN_<addr>` is unknown; anything else came from SDK signatures or
  reading the code.

## Naming (step 2: fast, safe, worth doing first) *(both)*
Rename in `functions.txt`, delete the old `asm/<addr>_FUN_<addr>.src`, re-run `split_asm.py`, build:
still `MATCH` (names never change bytes). A function missed by the analysis (`tools/1-2-baseline/missed_funcs.py`
lists candidates) is added the same way, as `F <addr> <size> FUN_<addr>`. Its size runs to the end
of its last `rts` and delay slot before the next entry, pool included: a function with a literal
pool in the middle of its body (a stray "branch" inside the pool fools a linear sweep) is sized
that way, not by where the sweep stopped.

Optional, when RetroArch with the Flycast core is at hand: `tools/4-boosts/live.py` reads the running game
by address or by name (`python3 tools/4-boosts/live.py watch <name>`, `vec <name>+4`), so a global's
name can be checked against what the value does in play. Setup and commands: `tools/4-boosts/live.py` with
no arguments. Reading the code stays the evidence; a live value confirms it or sends you back.

## Tools to try (step 6) *(equivalent)*

Games differ, so there is no fixed order. Try a tool on a small sample, note what it gained and what it cost, keep it if it pays and drop it for this game if it doesn't. Write the result in `state/` (gitignored project state) so the next session does not repeat the experiment.

| Tool | Try it when | What to measure |
|---|---|---|
| `tools/5-generated/gen_equiv` (a try run, then the whole game) | Always first: it is the cheapest and runs in parallel | Functions gained, seconds per function, the blockers in `build/gen_failed.txt` |
| `tools/5-generated/gen_equiv --draw src/<file>.c` | You wrote C by hand and need cases | Instructions the cases ran, as `equiv.py` reports them |
| `tools/5-generated/gen_equiv --retest` | Generated functions have weak coverage | Coverage before and after |
| `tools/1-2-baseline/checksizes.py` (`--hidden`, `--merge`) | Function sizes look wrong or entries run into each other | Entries fixed; `build.sh` still prints MATCH |
| `tools/5-generated/sdk_source.py` | You have the SDK's own library source | Functions verified byte-identical |
| `tools/5-generated/classify.py`, `tools/1-2-baseline/missed_funcs.py` | Choosing what to take next, or finding code not listed as functions | Functions per class; code left unlisted |
| `tools/gdbsnap.py` | A function depends on run-time state (a loop, a dispatcher, a struct) | Struct fields or counters found |
| `tools/5-generated/gen_equiv --recheck [--rebuild]` | You fixed the checker, the compiler flags or the C writer | Kept functions that now pass, without drawing their cases again (`state/kept`) |
| `tools/5-generated/remaining.py` | Choosing what to take next | Functions and bytes per state, and per cause |
| `tools/5-generated/diverge.py <function>` | A generated function differs from the original | The first mismatching call and where each side's value came from |
| `tools/5-generated/overreads.py src/<file>.c [function ...]` | A build from C runs in the emulator but not on the console, or before trusting a file of proven C | Functions whose C differs from the original when unused RAM holds junk instead of 0 (reads memory the original does not); how many cases touched unset memory at all |
| `tools/consistency.py` (`--fix`) | After several runs overlapped, or before a commit | C defined twice, cases without C, C without a recorded pass |
| `tools/1-2-baseline/sdk_identical.py` | Functions that look like the SDK's own library code | Functions byte-identical to the compiled SDK libraries |
| Hand-written C with cases | The tools above have run dry | Functions per hour, in the order below |

## The C loop: Equivalent first (step 6) *(equivalent)*

Take the functions that unlock the most others first: many callers, a family of similar siblings, or a neighbour whose size or arguments they settle. Smallest-first is only the tiebreak.

1. **Write `src/<file>.c`**: the functions you read, in C, as the original source would have them
   (one file per original source file is the goal, but a few functions are fine to start).
   Outside names it uses come from `functions.txt`, `globals.txt` and `symbols.txt`.
2. **Write cases** in `tests/<file>/<function>.json`: the inputs that reach each branch (registers,
   memory bytes via `poke`, a RAM dump for the world state), what each call it makes returns, and
   what each case covers (`about`). Split them `{"dev": [...], "holdout": [...]}`: write the dev
   cases first and iterate on them; then write holdout cases the C was never checked against (other
   values, another RAM dump) and run once more. A function counts only when both pass.
   Before writing C, run the three checks (`references/equivalent-pipeline.md` in the kickoff skill): the
   size is right (`python3 tools/1-2-baseline/checksizes.py <name>`: a literal pool mid-body ends a listing early), the
   function can be C (`python3 tools/5-generated/classify.py <name>`: FPU register banks, `fsrra`, control registers
   other than SR cannot) and every name it uses exists (`python3 tools/6-agentic/poollist.py <name>`; `python3 tools/shdis.py --func <name>`
   prints it).
3. **Check**: `python3 tools/equiv.py src/<file>.c` (`-q`: only what is not Equivalent). Each function runs in the SH-4 interpreter
   twice per case, the original bytes and your compiled C, and must agree on calls (target and the
   arguments the callee takes, from the prototype you declare for it; the compiler's `_...` runtime helpers
   run for real; a stack address is "the stack"), memory writes and the return register (from your prototype).
   A call may fill an output slot: `"poke_arg": {"r7": "<hex>"}`. `DIFFERS` names the
   first case and what differed. A function with all cases agreeing is Equivalent: it goes into
   `tests/equivalent.txt`, and its evidence (address, size, file, case counts, what they cover)
   into `docs/equivalent.md`, one entry per function.
   Blind spot: the simulator gives 0 for RAM a case did not set, so C that reads memory the original does not passes whenever that memory is 0 (a console holds leftovers there). `python3 tools/5-generated/overreads.py src/<file>.c` reruns the cases with junk in unused RAM and lists the functions that differ; a report, it records nothing.
4. **Progress**: `python3 tools/progress.py`.

Cases are the evidence: one case proves little; cover each branch and edge (zero, negative, the
values the game really uses). A RAM dump from the running game (`tools/4-boosts/live.py`) gives real
world state to start from.

## Matching (step 5 in matching mode; the bonus tier in equivalent mode) *(both)*
1. **Find the unit.** The compiler's literal pools are shared by every function of one source file,
   and `bsr` calls only reach functions of the same file: a unit runs from just after the previous
   file's pool (and its padding) to the end of its own last pool. Both ends must be function
   boundaries in `functions.txt` (`units.py` refuses otherwise).
2. **Write `src/<unit>.c`** with the `@unit` header, every function of the unit in address order.
   Globals and data the code uses go in `symbols.txt` (C names, no leading underscore).
3. **Build.** `build.sh` compiles it (`shc` with the flags in `build.sh` plus the header's options),
   lays it out like the original (`fill.py`) and links it in place. Iterate until `MATCH`.
   Compare function by function while iterating: the first wrong function shifts everything after
   it, so a whole-file byte compare says little.
4. **Progress**: `python3 tools/progress.py`.

A unit goes in only when all of it matches. One that will not match after a fair try stays asm,
written down (what differs) for later; move on. That split asm is a stand-in, not finished work. Only a part that was assembly in
the original is finished as assembly, written as marked source (rules in the project's main `AGENTS.md`).

## Matching notes *(both)*
- Options starting with `+` in an `@unit` header go to `fill.py` or `build.sh` (the original's literal-pool layout: `+pool32`, `+pool00`,
  `+tail0900`, `+poolafter=`, `+synth16`; another `shc` flag set: `+<x>flags`; another `shc` release: `+r04`, from `SDK_R04_PATH` in `.env`;
  `@ddata`/`@bdata` pieces; a unit in a folder of `src/`), the others to `shc`. A unit that asks for none gets the default layout. What each is
  for: the kickoff skill's `references/matching-units.md`. `python3 tools/fcmp.py src/<file>.c [function ...] -v` compares a file function by
  function; `python3 tools/permute.py src/<file>.c <function>` tries rewrites that keep the meaning.
- Code overlays (a game with `overlays.tsv`): `bash build.sh --overlay <name>`, `bash build_overlays.sh`; the kickoff skill's `references/overlays.md`.
- Library-style code padded with `nop`s to 16 or 32 bytes between functions and before branch
  targets was built with `-align16`: put it in the `@unit` header.
- Gaps the compiler reserves (`.RES`) were filled with `0xEE` by the original link; padding before
  the next unit too. `fill.py` does both.
- Register choice follows how the C is written: `if ((x = f()) != 0)` versus `x = f(); if (x)`,
  `a == b` versus `b == a` (operand order of `cmp/eq`), an early `return` versus an `if` block, a
  value re-read from memory versus the one just stored (`if ((e->prev = p->prev) == 0)`).
- A difference that no rewording moves is worth checking against another compiler version before
  more rewording; if two versions give the same bytes, it is the C.
- Idioms that decide matches (details in the kickoff skill's `references/matching-c.md`):
  `x ? 1 : 0` for a bit field set from a call (not `!= 0`); one-bit fields rather than `& mask`
  tests on a flags byte (no `extu.b`); a whole-word field (`unsigned int f : 32`) when the original
  stores through a computed address (`mov.w off,r2; add rP,r2; mov.l rX,@r2`); globals read at
  constant offsets as struct members, not array indexing; if/else order decides block layout and
  stack slots (local declaration order does not); a block-scoped temporary can stay in a register
  where a function-scoped one spills; `unsigned` can change which constant register is shared.
- Compiler runtime routines (`__modls`, `__bfslu`, `__quick_evn_mvn`, `__quick_odd_mvn`, ...) are
  named in `functions.txt` with one underscore less (`_modls`): the asm exports `_<name>`, so the
  label is exactly what the compiler calls and a C unit links without `symbols.txt` entries for
  them. If one is still `FUN_...`, rename it.

## Building from C (step 8) *(equivalent)*
The libraries are not game code, so they are not built from C: before the first build, `keep` in `layout.txt` must cover the
NAOMI library and C runtime (`nl*`, sprites, textures, the `nl_objasm_*` renderer) as well as the Katana libraries. Their functions then
stay as the original bytes at their address, whatever C exists for them. The block starts at the library's first function
(`nlInitCommonTexture`, 0xA0 before `nlFreeCommonTextureAll`, or earlier: every function the library reaches by `bsrf` or `braf` at a fixed distance must be inside the block, or the call lands elsewhere once the code moves) and runs on to the end of the C runtime. Left in
`game`, the library's hand-written assembly passes state in registers and the T flag, so C for part of it breaks what the rest relies on,
and `tools/equiv.py`, which compares results, memory and calls, cannot see it.

Dropped arguments: a pass-through trampoline (a few bytes that jump on to another function, r4-r7
untouched) whose C predates the generator's count of pass-through arguments is `(void)` in C, and
`tools/equiv.py` compares its callers on that, so a call that drops the arguments still passes and the
callee reads leftovers on the console. Before the first build, list the trampolines whose C takes fewer
integer arguments than `state/arity_scan.json` gives for the original, regenerate them and their callers
(`python3 tools/5-generated/gen_equiv --regen <name> ...`), and fix by hand (`/* manual: */`) a caller
that still passes fewer than the original sets before its `jsr` (delay slot included). An entry `"pass-through"` in the scan is
a trampoline that jumps through a table (its target is read from memory): its arity is unknown, not zero, so list those too and
check each caller against the registers the original sets before the call.

## Runtime repairs (step 9) *(equivalent)*

State 2026-11-15: the disc from C (`make disc`) boots, every mode plays, city changes, the Dreamkey browser and VMU save/load work;
one passenger was drawn untextured once (not seen again). Flycast on this Mac needs `FLYCAST_NO_VMEM=1` (a local patch in the
Flycast source build: with its fast-memory path on, any disc's boot jumps to 0). Bugs found, each proven again after the fix:

- **An address stored shifted.** `FUN_0c05a8c4` set the texture files' load address 0C390000 in 4-byte units (`0x30E4000`):
  the build's relocation saw a number, so the address did not move with `bss`, textures loaded at the old place, each load
  leaked a texture slot and after 3,000 the cache flush on address -1 killed the emulator. Write such a value as the address
  (`(unsigned int)0xC390000 >> 2`): mbuild moves the literal. A scan of the C for `address >> 2/3/5` found only this one.
- **The simulator starts every register at 0**, so two things pass `equiv.py` and break on the console: C that reads a local
  never set (the generator's stand-in for a register the original reads before writing: `FUN_0c01eeda`'s r13, the file loader
  waited forever), and a call that drops an argument the original sets to 0 (`FUN_0c0281d4`'s width, declared with one
  parameter in three files: zeros written until the text pointer was overwritten). Check a caller's prototypes against the
  callee's definition, and rerun the cases with junk in the registers a case leaves unset (both sides, the same junk).

- **Calls into the middle of a function, and sizes that stop short.** `Exec_LCD` ends in a tail branch into `FUN_0c058518`;
  the generated C inlined it and called two of its branch targets as functions. `FUN_0c02303a` was listed 182 bytes long but
  branches to its own epilogue at +0x116 (316 bytes): the C called that epilogue as a function, and the simulator, seeing a
  branch past the listed end, mocked it as a call, so the proof never ran it. In a build from C such a call runs a copy of
  the original that pops a frame the C never pushed. Check: no C casts a constant that is not a function start to a function
  pointer (kept library entries the original also calls are fine), and `checksizes.py` lists no game function branching
  outside its size.
- **Cases that miss what matters.** `FUN_0c058782` (the VMU screen image) added each column onto the row base: all 36 cases
  passed because none drew a row wider than one byte. Found with `tools/6-agentic/frametest.py` on RAM snapshots taken at the
  frame loop's scene call (`tools/6-agentic/framesnap.py`, breakpoint 0C01B0CE; 13 frames: menus, both cities driving, pickup,
  passenger, drop-off, Crazy Pyramid, game over): every function of a frame, the original against the C on that state.
  After the fixes no game function differs there except in a leftover r0 nobody reads.

- **Cases from real game state** (2026-11-15): 960 holdout cases ("about": "snapshot <label> #<n>") made by
  `tools/6-agentic/snapcases.py` from the 13 frame snapshots: the state at a function's first entries in that frame, reduced to the
  bytes the original reads (pokes), the entry registers and stack words, and the real answers of its calls (only the register the
  callee returns: fr0 for float, r0 else, none for void). Kept only when the original takes the same path from the pokes as from
  the full state. Coverage 60.3% -> 63.5%, then 64.0% after six of the nine functions whose C differed on them were fixed: a
  declared result nothing uses (FUN_0c04027a, FUN_0c02e7a6, FUN_0c02be68, FUN_0c04d5fa, FUN_0c028a0c and its caller
  FUN_0c0164fc are void now) or a float parameter the original never reads (FUN_0c0469e2's f4): a leftover register was
  compared. FUN_0c042ba8 was a real bug (below). The last two are void now as well (64.2%): FUN_0c0440a4 is an event handler
  (set_event(0x12C, ...)), and nlExecuteEvent calls every handler as `ev->handler(ev)` and reads neither r0 nor fr0 after it;
  FUN_0c065170 is tail-called by the handlers FUN_0c064958, FUN_0c0649b4 and FUN_0c064f20 (table 0C10FA80, called by the
  dispatcher FUN_0c06488c, itself in table 0C10ED40 under FUN_0c06219e and the void FUN_0c0620ac): nothing on the way reads
  the value, so the three handlers are void too. No cases are held back any more.
- **Cases by mutation** (2026-11-15, `tools/6-agentic/mutcases.py`, no emulator): for the worst-covered game functions the
  original runs on its cases with a trace; at each branch with a side no case reached, the T bit is followed back (through
  registers, stores and constant-table indexes) to a byte the case can poke, an argument register (r4-r7, fr4-fr11, never r8-r14:
  no C can read them) or a mocked call's answer, and values are tried until the original reaches something new; a null object
  pointer becomes a fresh zeroed block with the field set; a value the function stored itself is reached in two steps (flip an
  earlier branch, then the input). First batch (`--top 41`): 732 mutants, game coverage 62.5% -> 72.0%. The C failed on 5, and
  two were real bugs the proofs and the 13 frame snapshots had missed: `FUN_0c063a2a` (picks a random pointer per object of a
  group, state 2) stored the pointer at value+0xE0 instead of the field address it had pushed before the call (the generator
  substituted a stale expression for the pop), and `FUN_0c0108fe` passed 90 instead of 3 or 0 to `FUN_0c057aec` (a `mov #3,r6`
  just before a shared label and a delay-slot `mov #0,r6` dropped). The others: a leftover float result (FUN_0c042ba8 void), a
  callee with placeholder parameters (FUN_0c02806c takes only r4), and mutants of r13/r14. Run: `mutcases.py --top N --write`,
  then `bash work/mut/prove.sh <log>`; `MUTDEBUG=1` prints why each branch left is stuck.
  Second batch (`--top 120`, with the two-step search): 772 mutants, game coverage 72.0% -> 82.1%. One more real bug:
  `FUN_0c061bcc` stored a stale value into bit 25 of its object's +0x60 word (the original sets r0 to 1 or 0 in the two arms of
  a `bt/s`/`bra` and the generator dropped both); scan for that shape: `if (...) goto L; goto L;` (no other hit is a drop). The
  rest were declarations: leftover results (FUN_0c061bcc and its caller FUN_0c01505c, FUN_0c02a798 void) and placeholder
  parameters (Voice_ShutUp and FUN_0c01ec7a take only r4).
  Third batch, in parallel (`bash tools/6-agentic/mutpar.sh batch3 10 --max-cov 1.0 --min-gap 5 --time 30`: 10 workers, then
  10 proofs at a time; `equiv.py` now locks its shared files, `state/equiv.lock`): 594 functions, 1,366 mutants, 7.5 minutes in
  all, game coverage 82.1% -> 91.1%. One more real bug: `FUN_0c0585ca` called `FUN_0c058782` (the VMU image) with only a4
  through a variadic prototype `(int, ...)`; the original passes the image (0C10D348 or 0C10D284 by a5), 0, 0, 1 and the port
  (`work/mut/varscan.py` lists short calls through such prototypes: none is left in game code). Also: FUN_0c027bfa had a
  placeholder a4, FUN_0c059bf2 (no caller at all) returned a leftover.
  Batch 4+5 (every game function with a gap, after five tool fixes found by `MUTDEBUG` statistics: a poke into every
  overlapping fixture, a mocked call as the writer of r0/fr0 even with an unchanged value, a frame word filled by a call as an
  input (that call's `poke_arg`), cases marked endless, and fills dropped where the mutant calls another function): 500
  mutants, game coverage 91.1% -> 95.8%. Real bug: `FUN_0c021040` compared two words before the call that fills them (the
  generator moved the compare above the `bsr`). `equiv.py`: a run cut at the step limit (endless) has no result registers to
  compare. Event handlers FUN_0c03010e and FUN_0c0300d8 (and FUN_0c02f6e8 below them) are void.
  Batch 6 (95.8% -> 96.9%): deltas through arithmetic (`r5 + r7*44 + 12 == 0` wants r5 = -12 - r7*44, mul/macl followed),
  fills of a mocked call anywhere in RAM as inputs, a callee's side effect on a global (sh4sim case format: an answer's
  `poke_mem` {addr: bytes}, written when the call returns), and a crashing mutant retried without the generated 32-byte fills.
  Real bug: `gdc_CoursePointLoadReq` called `nlLength` through an `int`-returning cast (it returns a float in fr0) and passed
  stk+52 for the vector the original reads at r15+48, its stack argument `p` (now `&p`); it is void now and has no a4, and
  FUN_0c01f95a's cases lost the r0 answers they gave that call (`work/mut/voidanswers.py`). `work/mut/castscan.py` lists casts
  whose return type contradicts the callee's definition: the other hits' results are never read.
  Batch 7: jump tables. A covered `braf`/`jmp` through a table (mov.w/mov.l @(r0,Rm)) is decoded with its bound check, every
  case target no case reached is a frontier, and the index's input gets that case number (FUN_0c016cca: case 3 of the camera
  switch on 0C177D58, 675 instructions). Also tried: a 0xFF-filled fresh block (lists ended by -1), the same answer for every
  later call of a polled function, and a null pointer's field offset taken from the pointer that becomes the block.
  `work/mut/gaps.py <fn>` lists the instructions equiv counts that no case runs, in runs, with how covered code enters each.
  Batch 8 (400 s per function: 82 minutes for 311 instructions, so the time budget was not what held the rest back): slices
  through the compiler's helpers (_modls/_divls: their r1/r0), two inputs at once, and a deadline so one long run cannot
  overrun the budget. FUN_0c03e81a had a placeholder a4. Game coverage 97.6%.
  Library (`mutcases.py --lib`, 2026-11-16): one pass over the 832 library functions with a gap: 2,221 mutants, library
  coverage 66.7% -> 92.0%. 24 functions failed on 56 mutants; those were moved aside (`work/mut/hold.py`, kept in
  `work/mut/held_lib1/`, not committed) so the rest count: possible library C bugs or inputs the C cannot match, still to
  triage (library C is not built: the build keeps the original bytes). mutcases.py now runs the original with equiv.py's own
  rules for mocked calls (fills only through the registers a callee reads), so its runs are equiv's (kmRender: +456).
  Correction (2026-11-16): commit 0aebd32 removed 84 mutants as "changing code bytes"; all of them only inherited bytes their
  parent case (a generated case that pokes a neighbour's literal pool) already set, so they were valid and are back. Only a
  code byte the mutant itself introduces makes it invalid (`work/mut/codepokes.py` checks exactly that now); mutcases.py refuses
  to introduce one (any address inside a listed function). Game 97.8%, library 93.5%.
  Last two held (2026-11-16): `_calcnpw` was the checker, not the C. Under a runtime helper that runs as the original on both
  sides (`_div64`), memset/memcpy were mocked like any call out, so `_div64`'s 16-byte buffer kept the frame's stale bytes,
  which differ because the C frame sits 8 bytes lower (a 1 in the 9th mantissa byte). sh4sim now runs `INNER_REAL`
  (memset, memcpy) for real when the outermost deep callee is in `INNER_UNDER` (equiv.py: the `_` runtime helpers); a call
  the function itself makes is still compared. `_its` with more than 19 digits (r6=0x20/0x80) is an invalid input: its
  8-byte digit slot gets 14 bytes, `_sub`/`_rsfts` overwrite the original's saved table pointer (sp+20), and the result
  depends on the frame layout. Set aside as `*.invalid-buffer-overflow-over-19-digits`; nothing held is left unresolved.
- **A function entry before its listed start** (step 9, 2026-11-16: Save / Load from the main menu crashed, "SH4 branch
  instruction in delay slot"). The menu handler at 0C03DA58 pushes r14/r13 and sets r5 = 20, r13 = 0, then runs into what
  functions.txt called FUN_0c03da60. Its only reference is a menu table word (0C0B3A74, called through FUN_0c03df88). The
  build saw a pointer into FUN_0c03d974's trailing bytes, ran a copy of them, and that copy ran on into data. The C had passed
  because the simulator starts registers at 0 (its unset r13/r5 matched). Fixed: functions.txt `F 0c03da58 170 FUN_0c03da58`.
  Scan for the class: `python3 work/fix9/gapptrs.py` (words that point between listed functions; "falls into" = code that
  runs past the gap's end). The other hits were pool constants; the unlisted whole functions it shows end in their own
  rts/jmp and the build points at exact copies of them (0C051C58 and 0C06CB08 are unreferenced, dead code).
- **A left shift by a negative amount.** The generator writes SH-4 shld/shad with a negative count as `x << (int)(-n)`,
  which C leaves undefined. SHC mostly emits the shift by a negated register (correct), but in FUN_0c042ba8 it folded
  `(-1 << k) << -k` away and tested all the bits instead of the low ones: a snapshot case of the game took the other branch
  (state 4 instead of 3, two calls more). Written as `0xFFFFFFFF >> k` now. 29 more such shifts in 15 files have a count
  known only at run time and pass their cases; rewrite one if its compiled code shows no negated shift.

## Changing the game *(equivalent)*
The boot block is not free space. The entry stub copies the start of the executable elsewhere and
runs it there (seen on a game linked at `0x0C010000`: `0x0C010100-0x0C014000` to `0x0C004000`),
and the filler after the boot code, which looks unused and has no pointer into it, can be reused
once gameplay starts: code placed there can give a black screen. Space that has worked for new
code: an unused function the game's own code already calls.
