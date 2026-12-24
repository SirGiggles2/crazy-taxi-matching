# Matching batch 1: group units and 20 workers (2026-12-09)

Follows `matching-pilot-1.md`. Question: do same-file group units and a better worker prompt raise the match rate?

## Group units (tools/shcmatch/mkunit.py, unitsweep.sh)

A group unit is one C file holding all functions that a `bsr` link ties to one Sega source file, so SHC can emit `bsr`.
CT2, SHC 5.1r03, no hand changes:

| Step | Units | Compile | Match, no rewriting |
|---|---|---|---|
| first version | 189 | 147 | 109 |
| callees from files the sweep rejected whole (they hold SH4A-only opcodes in other functions) | 203 | 168 | 139 |
| void definition takes the type its callers use | 203 | 168 | 207 |

On the 1,210 functions in compiling units, the single-file compile matched 107. The unit compile matches 140: 34 gained, 1 lost.
27 units still fail: a float-parameter function called with another arity by a different generated file. CT1: 24 of 75 units
compile (3 gained); the rest fail on struct type clashes.

## Workers

20 workers, one function each (Sonnet, 25 tries at most). Functions were the closest to a match (score 3 to 4).
Wave 1 had no unit fix: 3 of 10 matched, 3 were blocked by missing callees, 4 hit prologue or load order.
Wave 2, after the unit fix and a better prompt: 8 of 10 matched. About 60,000 to 75,000 tokens each. Every match was
re-run by me and every changed file was diffed against its unit.

15 functions are saved in `tools/shcmatch/matched/ct2/` (4 pilot, 3 wave 1, 8 wave 2). `matched.py verify ct2` puts each
back in its unit and checks SCORE 0: 15 of 15.

## Recipes that gave matches (each seen at least twice)

- Remove a leftover `register int t` and test the call result in the `if` or `while`. SHC then emits no `mov r0,r4`.
- Index a pointer, `((int *)p)[5]`, or cast to a struct pointer and use `->n`, so SHC emits `mov.l @(20,r3)` and not `add #20`.
- Call through a cast function type when Sega passes an argument the generated prototype dropped.
- Put the call in the `return` expression for a tail call (`jmp`).
- Write floats as float literals. Use local pointers for globals when Sega loads the addresses first.
- Check addresses in the pool: one generated function used a wrong global (0xC1744B0 where Sega's pool has 0xC172590).

## Open

- Argument push: Sega `mov.l r4,@-r15` after the pool loads, ours `add #-4,r15` first (3 functions, 17 tries, no fix). No SHC
  release changes it. The callee reads no stack argument.
- `FUN_0c067376`: one `jsr` where Sega has `bsr`. Guess: callee near the +/-4 KB `bsr` range. Not checked.
- `FUN_0c07d904`: a `nop` before the final `lds`, 10 variants, none changed it.
- Register choice and constant sharing (pilot workers 2 and 6).
- CT1 units, the 27 failing CT2 units, CT3.

## Wave 4 (CT2, SHC 5.1r03, ten functions with start score 1 or 2)

8 matched, 2 did not. 31 hand-matched functions are now saved in `tools/shcmatch/matched/ct2/` and all 31 verify in their units.

Matched: FUN_0c05f44c, FUN_0c06f840, syHwInit2, gdCiClose, SJMEM_Init, SJUNI_Init, ADXB_Destroy, mwlSbFreeWork.

Recipes seen again:
- Sega leaves r0 untouched at the end. Drop the `register` temp and the final `return`.
- Generated C had wrong pool addresses in SJMEM_Init and SJUNI_Init. Read the real values with `dis`.
- Call with the argument count Sega used (a 4th argument of 0 gives `bra` with `mov #0,r7` in the slot; no argument gives a bare `bsr`). A function-pointer cast turns `bsr` into `jsr`.

Not matched, both score 2 and both are register-order problems:
- nlMvSendFan3: `mov r4,r14` lands at +8, Sega has it at +2.
  Later: the CT1 function is exact with SHC 5.0 release 28 (nlmv-compiler.md).
- FUN_0c05b3ea: struct copy loads r2 before r1, Sega loads r1 before r2.

## Pool check: SCORE and MATCH do not see addresses (correction)

Probe: in the matched `SJMEM_Init`, changing one address (`0xC172448` to `0xC172450`) still printed `SCORE 0` and `MATCH`.
So `fcmp.py` compares code only, not the literal pool. Addresses are pool data.

Result: 8 of the 31 saved matches had wrong addresses (FUN_0c019d08, FUN_0c01c134, FUN_0c07d800, FUN_0c14b460,
SJUNI_Create, cvFsClose, cvFsReqWr, kmSetVSyncCallback). Their code was right, their data was not, so they were not
byte for byte. Each wrong address paired with one Sega-only pool value. I fixed all 8 from those pairs.

Fixes in the tools:
- `tools/shcmatch/matched.py verify` now also fails a function if an address in its C is not in Sega's pool.
  All 31 pass both checks.
- `tools/shcmatch/poolscan.py` lists wrong addresses across all units. 1042 of 1220 unmatched CT2 functions differ
  from Sega's pool (some are code addresses with no partner).
- `tools/shcmatch/poolfix.py` rewrote 552 functions where a wrong address had one clear partner within 0x4000.
  Log: `tools/shcmatch/poolfix/ct2.tsv`. The match count stayed 206 (207 before), as expected: the score cannot see addresses.

Offsets are not one number. In generated C against Sega: 0c1xxxxx is mostly -0x1F20 (also -0x1F00, -0x1F30),
0c2xxxxx and 0c3xxxxx mostly -0x1DA0, and one function showed -0xD20 at 0c11xxxx.

## Wave 5 (CT2, ten functions with start score 2 to 4) and the address recount

6 matched (FUN_0c061f54, FUN_0c068be8, FUN_0c065604, FUN_0c06b67a, FUN_0c06bcee, syRtcFinish), 4 did not
(ADXT_SetOutVol, FUN_0c071a60, FUN_0c0656ac, FUN_0c0293d4). All 37 saved functions pass both the SCORE check and the
pool check (`matched.py verify ct2`). `matched.py collect` no longer overwrites a saved file.

Recipes:
- Tail call with a dead push (`mov.l r4,@-r15` ... `jmp @r3` / `add #4,r15`): call the function WITHOUT `return`.
  Worked for FUN_0c065604, FUN_0c06b67a, FUN_0c06bcee. Not yet for FUN_0c071a60 or FUN_0c0656ac (retry without `return`;
  FUN_0c0656ac also has an extra `mov r5,r4`).
- Store then load order: `volatile` on the store keeps Sega's order (syRtcFinish).
- Register choice (FUN_0c0293d4: r2 vs r3) is still open.

poolscan now includes score-0 functions, because SCORE cannot see a wrong address. After poolfix, free matches with
every address in Sega's pool: 194 of 207 (was 92 of 206). About 231 of 3258 CT2 functions truly match (7%).

## Wave 6 (CT2, two retries plus eight new near-misses)

6 matched: FUN_0c0656ac, mwlSbGetDrctLvl, mwlSbGetGain, FUN_0c093fc6, FUN_0c058e82, FUN_0c05f834.
4 did not: FUN_0c071a60, FUN_0c059908, FUN_0c071920 (report not in yet), ExecRenderTexture1st.
All 43 saved functions pass SCORE and the pool check.

New recipes:
- Field past mov.l range (offset 0x5C, 0x64, 0x10 byte): access it as a struct member, e.g.
  `((struct { char p[100]; int v; } *)a4)->v`. That gives Sega's `mov #N,r0` + `mov.l @(r0,rN),r0`;
  `*(int*)(a4+N)` and `((int*)a4)[k]` give `add #N` forms.
- Loops: a plain `for (i = 0; i < 8; i++)` with no temp and no final `return` (FUN_0c05f834). Same for FUN_0c058e82.
- Tail call with a dead push: call without `return` worked again (FUN_0c0656ac).

Still open, same shape three times: a store of a value to a fixed address, or a load from one, where SHC picks a
different pool register than Sega (FUN_0c0293d4 r2 vs r3, FUN_0c059908 r3 vs r1, ExecRenderTexture1st r2 vs r1).
FUN_0c071a60 (dead push before a tail jump to a function with an ANSI prototype) is also open.

Tool fix: `matched.py` extract ignored inline `struct { ... }` braces wrongly and cut mwlSbGetGain short.

## Probe: register choice for a store to a fixed address (4 functions, all score 4)

Functions: FUN_0c0293d4 (ours r2, Sega r3), FUN_0c059908 (ours r3, Sega r1), FUN_0c071920 (ours r3, Sega r2),
ExecRenderTexture1st (ours r2, Sega r1). Same shape, only the pool register differs.

Probed on FUN_0c059908 (`*(unsigned int *)0xC2B6860 = a4;`):
- Compiled alone: r3. After 1, 2, 3, 4, 5... earlier functions in the same file: r2, r3, r2, r3, r2... It alternates
  with the number of earlier functions. So the register depends on the position of the function in its source file.
- r1 never appeared, with any number of earlier functions.
- An earlier or later function using the same address literal: no change (r2, r2, r3).
- A named extern global instead of a literal address: still r3.
- Options through the `@unit` header: default, `-speed`, `-optimize=1 -speed` all r3 and score 4; `-optimize=0` is worse (score 9).

Conclusion: not fixable by the shape of one function. The register is decided by what precedes it in Sega's real source
file. Our group units put functions from different source files together in a different order. Sega's r1 shows
something else is live or already placed. Next probe: build a unit in Sega's real source-file order, or find what
makes SHC pick r1 (a call before, a pool word shared far away: Sega's pool word here is 0x88 bytes away).

## Wave 7 (CT2, ten functions with start score 4 or 5)

4 matched: FUN_0c1626d0, FUN_0c093fc6, FUN_0c05b586, FUN_0c07d298. 6 did not. 47 saved, all pass SCORE and the pool check.

Recipes: a tail call written as one nested expression gives the dead push (`nlMultiMatrix8(FUN_0c05b55e(a4));`, FUN_0c05b586);
a loop over a byte pointer with a plain for (FUN_0c07d298); drop `return` before a tail call (FUN_0c1626d0).

Not matched, by cause:
- Register choice, not a pool word: gdCiGetStat (`mov #1,r2` vs `r3`). So the effect covers plain temps too.
- Alignment nops: nlIntrClearEvent. Sega has 4 nops (8 bytes) before the shared exit; every instruction before them matches.
- Dead push with a callee whose prototype has fewer parameters: cvFsError, FUN_0c14e0be, FUN_0c0656b6 (ours has a push Sega lacks),
  FUN_0c071a60. Probe on cvFsError: an empty prototype `int f();` plus a 5-argument call gives a full `jsr` frame (28 bytes), not
  Sega's `bra`. So widening the prototype is not the fix.
- Second pool address: FUN_0c07a2c0 (best 2). SHC computes the second address with `add #8,r4`; Sega loads it from the pool.
