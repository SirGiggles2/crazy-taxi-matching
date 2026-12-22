# CT1 and CT2 US byte-matching implementation plan

Updated 2026-12-10. Trilogy design, goal 18
and the live handoff set the priority.

**First goal.** Rebuild both US `1ST_READ.BIN` files from source with **zero differing bytes**. CT1 and CT2 can run
in parallel. Start whichever verified unit is ready. Each complete game can finish as soon as its own checks pass.

**Approach.** Match with original Hitachi SHC and use the debugger to explain stuck matches. In parallel, test one
piece of modern SHC against the original compiler. Stock SHC stays the reference for compiler parity and the game
builds can proceed while the pilot runs. CT3's Xbox decomp, Dreamcast port and the Trilogy merge follow CT1 and CT2.

**Done means.** A clean checkout and the player's US disc reproduce the whole executable byte for byte. Every range
has a recorded source, declared non-code disc data, or a proven linker fill rule. Handwritten assembly is marked and
written from a listing. A masked function match, a behavior test, and a build that reassembles raw retail words are
useful progress checks. The release gate counts only independently rebuilt, unmasked bytes from source at retail
addresses. A fresh rebuild and an independent review are required for each game.

## Working rules

- Follow [Decomp King](../../skills/decomp-king/README.md). `dk-lead` claims and coordinates waves, `dk-match` does
  the work, and a different agent runs `dk-check`. Use independent scratch directories and one worker per unit.
- Verify permission for the intended use of SDK material, including running tools, tracing or reconstructing them,
  and redistribution. A link or possession of an SDK alone leaves permission unverified. Keep unverified material
  out of the workflow. Use only authorized local inputs and permitted references. The Kochise link below is for
  reference review. Record the compiler release and hash for authorized tools. Keep SDK files and game data out of git.
- Credit reshaped's SA2 SDK C under the existing permission. Check that permission covers the intended distribution
  before any public release. Commit reviewed work locally. The owner decides when to publish.
- Pin compiler flags per unit. Preserve stock CT2 handling and cities. A merged disc must pass the three stock CT2
  drives with zero differing frames. Run `slotfix_build.py` as the last code layer on any console disc.

## Game work

### 1. Rebuild the known matches and pick the next whole units

- [ ] Use the [CT1 exact recipes](../../tools/shcmatch/README.md#exact-ct1-us-ranges) and run
  `python3 -I -B tools/shcmatch/exact/ct2/verify_nllocate.py` in WSL. Both should reproduce their documented ranges.
  In the configured `ct2-us` tree, run `DC_LOCAL=1 bash build.sh` with `SDK_PATH`, `SDK_R13_PATH`, and wibo on
  `PATH`. Check that the comparison image is the US executable before counting `MATCH` for the 117 SA2 SDK units.
  Track which ranges come from recovered source.
- [ ] Queue whole source files using retail direct calls, shared constants, and file boundaries. Use `poolgroups.py`
  and `groups.py` together. Start with a CT1 group covered by the known `-extra=a=400` flag or finish CT2's open
  `nlLocate` group, including `nlPrintf` and the shared constants. Either game can move first.
- [ ] Compare authorized Katana R9 libraries with CT1 US when the local copy is available. Record the compiler banner
  and SHA-256 before compiling. Start with library symbols and signatures. The European CT1 project already got
  112 extra names from R9. Verify each candidate against US call targets and bytes before taking the name or match.
  Use the existing CT2 SDK work and the [corrected CT2 flag sweep](ct2-hidden-options.md) as its starting point.

### 2. Match and link one whole file at a time

- [ ] Draft missing C with Ghidra and read it against `shdis.py` output. Fix types and prototypes at file level.
  Use `fcmp` and `permute.py` to find instruction matches. Use `shcdbg` when the same register or constant-placement
  mismatch survives reasonable source edits. Rebuild the entire unit at its retail addresses before counting bytes.
- [ ] Independently check code, constants, call targets, padding and data together. Rerun the relevant behavior case
  when game code changes. The checker must reject a changed call target or constant pointer even if the masked
  instructions match. Add exact ranges to the ledger once and track what remains across the full executable.
- [ ] Link growing standalone builds and run the existing linked-image and hidden Flycast checks. Use the
  CT1 native link notes for retained relative calls and the open ten-cent fare difference.
  Confirm stock parity with the same driver. Follow the CT2 linkage pilot
  for CT2. Apply the repo's one-live-proof-per-track rule and keep the full three-drive check for merged discs.

### 3. Prove the complete executables

- [ ] Account for the entire file, including data, shared constants, gaps and linker fill. Inspect every remaining
  retail-code fallback and replace it with recovered source. Add a documented `make check` entry point, or use one
  equivalent command already provided by the build, to run the full `1ST_READ.BIN` comparison and fail on any byte
  difference. Record compiler hashes, the clean-build command, and the result for both games.
- [ ] Have a separate reviewer reproduce each full executable from a clean checkout with their US disc and the
  pinned tools. Check the public build guide, progress table, credits and license notices. Do a boot and gameplay
  smoke test. Compare results with each retail disc. Once both games clear this gate, resume CT3. Identify its Xbox
  toolchain from retail evidence before setting an exact rebuild target for `default.xbe`. Then continue with the
  Dreamcast port and merge in the Trilogy plan.

## Modern SHC pilot

- [x] **Capture the stock result first.** Start with SHC **5.1r13**, which builds the selected SA2 and CT2 SDK
  units. Check the release banner and hash before running `python3 -I tools/shcdbg/test_shcdbg.py` in WSL. Pick
  whole files with verified stock output, including shared constants, a 16-bit constant load and a pool placement
  near a size limit. Use the original flags for each file. Keep some whole SA2 and CT2 files aside for the final
  comparison.
  Done 2026-12-10: five exact SDK units, two runs each, stage files saved. r13 capture
- [ ] **Rebuild the constant-placement rule in `shcpep`.** Trace stock `shcpep.exe` with `pooldump.py`. Save its
  actual intermediate inputs and outputs in private scratch. Implement the confirmed rule in readable C and feed it
  the same inputs. Compare where it emits pools and the bytes it writes. Carry the rule through the stock downstream
  stages and compare the sections and relocations of the assembled object. Repeat runs must agree. Use existing
  5.1r03 CT1 and `nlLocate` proofs for a second-release check once the r13 pilot works.
- [ ] **Decide how far to take it.** Review after the first focused session. Show a byte-identical result on real
  files or the smallest input that still differs. Call the rule a match only after independent comparison on files
  held aside from development. Call it a drop-in stage only after all its relevant outputs and final objects match
  on the chosen corpus. Measure build time and record which live game mismatch the work helped explain before
  expanding the pilot. Keep results for the rule, the full stage and a native port distinct.

## Tools and references

| Tool or reference | What it does here |
|---|---|
| Hitachi SHC, `asmsh`, `lnk`, Katana SDKs including R9 | Original compiler, assembler, linker, and library reference. Use authorized copies and record exact tool versions. [SHC setup and checks](../../tools/shcmatch/README.md) · [Katana release catalog](https://segakatana.com/software.php?cat=katanasdk) · [R9 Europe compiler reference](https://skills.cat/skills/consolesplayingconsoles/dc-decomp-kickoff) |
| Kochise's Dreamcast docs | SDK documentation, headers and samples to check for permitted reference use. The R10.1 guide explains listing and link-map output. [Repository](https://github.com/Kochise/dreamcast-docs/tree/master) · [SDK directory](https://github.com/Kochise/dreamcast-docs/tree/master/SDK) · [Getting Started](https://github.com/Kochise/dreamcast-docs/blob/master/SDK/EXES/INSTALL%20KATANA%20SDK/INPUT/R10.1_000518/GetStart.txt) |
| wibo, WSL, decomp.me | wibo runs the old Windows compiler in WSL. decomp.me is a reference for identifying compiler releases. [wibo](https://github.com/decompals/wibo) · [decomp.me](https://decomp.me/) |
| `shcdbg`, `regpick.py`, `pooldump.py`, `sigs.py` | Shows why stock SHC picked a register or placed a constant. Runs on the existing setup. [Debugger commands](../../tools/shcdbg/README.md) · [Traced rules](shc-debugger.md) |
| Ghidra, `shdis.py`, `fcmp.py`, `permute.py` | Draft C, read SH-4 instructions, compare candidates, and try small C rewrites. [Ghidra pilot](ghidra-pilot.md) · [Decomp King tool map](../../skills/decomp-king/README.md#where-things-live) |
| `groups.py`, `poolgroups.py`, `regpos.py`, `matched.py`, exact recipes | Find source-file groups, probe the effect of file order, recheck candidates and verify claimed byte ranges. [Tools](../../tools/shcmatch/) · [CT2 pool example](nllocate-pool-order.md) |
| reshaped's Sonic Adventure and Sonic Adventure 2 | Examples of whole executables that match and test files for the compiler pilot. SA2 also supplies the credited CT2 SDK C through `tools/sa2sdk/`. [SA1](https://github.com/reshaped/sonic-adventure) · [SA2](https://github.com/reshaped/sonic-adventure-2) · Local findings · [CT2 SDK comparison](sa2-sdk-vs-ct2.md) |
| Kyle Mayer's `shckit` | Inspects SH assembly, checks delay slots, and translates Hitachi assembly for GNU `as` where supported. Follow `dk-lead` for any proposal to patch compiler output. [shckit](https://github.com/reshaped/shckit) |
| Gibletto's SHC 5.0r26 project | Example of rebuilding four compiler stages from Ghidra output and comparing them with stock for CPS3. [SHC 5.0r26](https://github.com/gibletto/shc-5r26-decomp-sf3) |
| IDO static recompilation and matching decomp | Examples of getting a legacy compiler to run natively and recovering readable compiler code. [Native IDO](https://github.com/decompals/ido-static-recomp) · [IDO source project](https://github.com/decompals/ido-matching-decomp) |
| GCC/binutils, Flycast, `regress.py`, `carlog_cmp.py`, `slotcheck.py` | Development links and game checks. Use these to prove gameplay, frame parity, and Dreamcast delay-slot safety. Regression suite · Delay-slot finding |
| Unicorn and `tools/ct3map/` | CT3's Xbox function checks and structural matching for the later work. CT3 status |
| SH4ZAM | An option for new Dreamcast code and allowed CT3 port work after matching. Stock CT2 handling and physics keep Sega's math. Trilogy design |

## Earlier measurements and findings

### Initial sweep (2026-12-09)

Compiler: Sega's SHC, run on Linux with wibo. Releases come from decomp.me's compiler archive. The wibo download
matched its pinned SHA-256. The SHC archives publish no hashes. Recorded SHA-256s are in the session scratch folder.

Each result below is the share of compared functions whose instructions equal Sega's (addresses masked), with one
flag set and no tuning:

| Game | Files compared | Functions compared | Best release | Matching |
|---|---|---|---|---|
| CT1 US | 829 | 1,015 | 5.1r03 and later | 123 (12.1%) |
| CT2 US | 340 | 2,661 | 5.1r03 | 271 (10.2%) |

Not measured: literal pools, data, function order, the SDK library code, which compiler Sega used, and function
behavior (that is already proven separately). SHC 5.0r10 cannot build our flags. 149 CT1 files and 41 CT2 files gave
no result, and 47 and 18 hit compiler errors. Raw per-file results: `~/shcprobe/res_ct1`, `res_ct2` in WSL.

### Initial compiler sweep and correction (2026-12-09 and 2026-12-10)

Method: for each function, which releases reproduce Sega's instructions (`tools/shcmatch/byrelease.py`). A release
that fails on a function another release matches cannot be the one that built that function.

- CT1 US: 5 functions match only on 5.1r01 and later, and 27 miss on 5.0r26 and 5.0r28. So the game code was not
  built with 5.0r26 to 5.0r32. Releases 5.1r01 to 5.1r13 give identical results, so CT1 cannot tell them apart yet.
- CT2 US: the first batch reported 58 fewer matches for 5.1r04, r08, r11 and r13 than for 5.1r01 and 5.1r03.
  It initially favored 5.1r01 (270 matches) or 5.1r03 (271). See the correction below before using these numbers.
- No block of the exe prefers an older release. The match rate per 64 KB block moves together across releases.
- Fix found on the way: the 5.1r01 and 5.1r08 archives use UPPERCASE file names. The first sweep mixed their files
  with 5.0r32 helper tools, so those two results were invalid. `fetch.sh` now lowercases them.

The [corrected sweep](ct2-hidden-options.md) supersedes the initial CT2 version exclusions above. The actual 5.1r13
archive behaves much like 5.1r03 for the tested CT2 game code. Use 5.1 `-size -macsave=0` for that game-code baseline,
with the per-library flags and releases from the measured results. CT1 game code needs [`-extra=a=400`](nop-after-mov-r0.md).

### Why functions differed in the first sweep (2026-12-09)

- Distance: with the crude score (instructions not in common) 71% of CT1 and CT2 differing functions are 21 or more
  instructions off, but the score overstates it, because one shifted instruction counts everything after it. Three
  hand-read examples were small: an address built another way, two float registers swapped, a different stack frame.
- The repo's `permute.py` had never run: it called `spans()` before defining it (fixed in `ct2-us`). On a pilot of
  24 CT2 functions scoring 3 to 20 it improved 2 and fixed 0. Most tiny functions had no rewrite it could try (it knows
  about a dozen moves), so the pilot says the tool is too narrow, not that automation fails.
- **Biggest systematic cause: unit grouping.** SHC emits `bsr` (direct relative call) only to a callee in the same
  source file. `tools/shcmatch/bsrstat.py`: functions whose original code contains a `bsr`: CT2 0 of 271 matching, 898 of
  2,410 differing (37.3%); CT1 2 of 122 matching, 332 of 892 differing (37.2%). Our C is grouped in generated batch
  files (`gen_*.c`), not in Sega's source files, so those calls compile as `jsr`. About 4 in 10 misses are blocked
  until functions are compiled together in Sega's file groups. The `@unit` header and the pool layout (see
  `ct2-us/AGENTS.md`, "Matching") are how the build already expects it.

**Correction (same day).** The 37% is the share of misses that contain a `bsr`, not the share caused by it.
Functions without `bsr` match only 15% (CT2: 271 of 1,783) and 18% (CT1: 120 of 680). If grouping fixed every `bsr`
function as well as that, CT2 would gain about 136 matches and CT1 about 58: roughly 5% of functions. Grouping is
necessary but not the main wall.

- Groups from `tools/shcmatch/groups.py`: CT1 136 groups covering 1,338 of 2,312 functions (63 groups already sit in
  one of our files); CT2 207 groups covering 2,021 of 3,258 (3 groups sit in one file).
- Regroup test (`grouptest.py`, 12 CT2 groups): joining the files of a group failed to compile in 10 of 12. The batch
  files define the same function with different signatures ("Prototype mismatch"), and the same struct tags (fixed by
  dropping repeated one-line declarations). 2 groups compiled; none of their functions matched.
- Hand rewrite probe: `kmSetCullingRegister` (9 instructions), 3 variants, no match. Rewriting is real work per function.
- The main wall: our C was generated from the machine code. Each function has to be rewritten in the style Sega's
  compiler was fed, one at a time, with fcmp as the check.

Ranked next steps (value, not ease): (1) rebuild Sega's source-file groups from the exe (bsr links, literal-pool
ends) and compile whole groups; (2) rerun the sweep per group and re-measure; (3) only then rewrite what is left, with a
wider permuter; (4) SDK compiler check; (5) data, pools, layout.

### Ghidra as a first draft (2026-12-09)

Ghidra-guided C matched 4 of 5 CT1 functions that our generated C missed. Two were struct copies our C
unrolled. Use Ghidra's C as the first draft for rewrites; `fcmp` still decides. See [Ghidra pilot](ghidra-pilot.md).
