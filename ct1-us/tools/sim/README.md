# tools/sim: the GCC proof gate (ROADMAP M1)

`tools/equiv.py` (the decomp's behaviour checker) gains two switches. With neither, it is the SHC checker it was: the SDK's
shc, the European `1ST_READ.BIN` in the repo, results in `tests/equivalent.txt` and `docs/equivalent.md`.

| switch | what it changes | file |
|---|---|---|
| `EQUIV_CC=gcc` or `--gcc` | compile and link with KallistiOS `sh-elf-gcc` 15.2.0 instead of shc / lnk / elf2bin | `gcc_cc.py` |
| `EQUIV_TARGET=us` or `--us` | the reference is the **US** original (MK-51136 V1.004); the C and the cases are carried to US addresses | `usmap.py` |

Either switch makes the run a side proof: verdicts go to `state/equiv-<target>-<cc>.tsv` (one row per function, kept
across runs), passes to `state/proof-cache-<target>-<cc>.json`. Nothing is written to `tests/` or `docs/`.

```
# in WSL (the toolchain and fcntl live there), from the repo root
EQUIV_TARGET=us EQUIV_CC=gcc python3 tools/equiv.py -q src/gen_ae.c
EQUIV_TARGET=us EQUIV_CC=gcc python3 tools/equiv.py --fresh src/gen_ae.c carSpeedGripScale
```

Inputs (defaults, relative to the repo): `EQUIV_US_EXE` = `../discdata/ct2-us/1ST_READ.BIN`, `EQUIV_US_MAP` =
`../tools/usport/out` (`eu2us.tsv`, `datamap.tsv` from `tools/usport/matcher.py`), `SH_ELF_BIN` =
`~/dc/toolchains/sh-elf/bin`. Other knobs: `EQUIV_GCC_EXTRA` (extra GCC flags, e.g. `-ffp-contract=off`), `EQUIV_KEEP=1`
(keep `build/equiv-gcc/*`), `EQUIV_COVER_OUT=<dir>` (write every address the compiled C ran, for `intrinsics.py`),
`EQUIV_US_STRETCH=0` (turn off the code-stretch carry below).

Not checked here: the SHC path itself (no SDK and no European binary on this machine; the default run still stops at
`[ERROR] no SDK_PATH`, as before). Every SHC pass in `state/proof-cache.json` hashes `equiv.py`'s source, so this edit
voids them unless `equiv.py` as it was is saved in `state/proof-key-frozen/` (see the module notes). A non-side run builds
the same proof key as before otherwise (the M1 additions enter the key only in a side proof).

## Why the US target

We have no European binary (`docs/findings/us-port.md` section 1), and the cases are inputs only: equiv.py's expected
behaviour is always the original's run. So the GCC path is checked against the US original, as
`tools/usport/usproof.py` does, but with all of equiv.py's comparison (prototype arity, frame buffers, stack arguments,
printf formats, indirect calls, SR, XMTRX) instead of usproof's simplified one. `usmap.py` ports usproof's carrying rules
with its verifier fixes, plus one addition, marked in the code:

- **code-stretch carry**: an address between two mapped functions whose US deltas are equal takes that delta (the data
  map's own rule, "the same delta on both sides", applied to the code map). It carries the float tables shc put between
  functions: `carSpeedGripScale` reads 0C012060..0C012084, in 0C010080-0C0148F4 where every mapped function is at +0.
  Without it `carSpeedGripScale` is skipped ("an address the maps cannot carry").

A function the maps cannot carry is reported as `-` with the reason (`skip: no US match (low)`, `skip: an address the maps
cannot carry`, `skip: uses X (no US address)`), never guessed. The `changed` rows (code that changed size between the
regions) are checked like the others; the European C may then truly differ from the US original.

## GCC flags and the header

`gcc_cc.FLAGS`: `-ml -m4-single-only -mrenesas -mnomacsave -Os -std=gnu99 -ffreestanding -fno-builtin
-fno-strict-aliasing -fwrapv -fno-tree-loop-distribute-patterns -fno-math-errno -fno-common -fno-ipa-ra
-ffp-contract=on`, with `shc_builtins.h` (a copy of `tools/usport/shc_builtins.h`) force-included. The set is
`docs/findings/gcc-switch.md` sections 1-2 plus `-fno-ipa-ra` (ROADMAP M1) and `-ffp-contract=on` (below). Link: `-nostdlib -Wl,-N -Wl,-Ttext=0x0E100000`, outside names as `_x = 0x..;`
lines (only those `nm -u` lists), then `-lc -lgcc`.

**memcpy / memset.** GCC calls `memcpy` on its own for a struct assignment where shc copied inline (16 bytes in
`hand_c.c` `FUN_0c031460`, 0x10-word copies in `gen_au.c` `kmiFBControl`). Those are compiler calls, like
`___movmemSI12_i4`, so they must run, not count as calls out. The C's own calls to `memcpy` / `memset` are renamed
(`-Dmemcpy=game_memcpy`) and linked at the game's address (compared as calls out, as under shc); GCC's resolve to newlib's
`memcpy` from the toolchain's `m4-single-only/libc.a`, which lies in the compiled code and runs. Both functions above
went from DIFFERS ("call 5: original saveBufferInit / C memcpy") to EQUIVALENT with this.

## Contraction (`-ffp-contract`)

`sh4sim` models `fmac` with one rounding. `cases/gen_ae/carSpeedGripScale.json` holds 4 cases (run only in a side proof,
as the set `m1`) whose fused and unfused results differ by 1 ULP, one per branch of the function plus the verifier's case
from gcc-switch.md section 5. The expected words were computed with exact rational arithmetic
(`fused` = round(a + b*c), `unfused` = round(a + round(b*c))). Result, each case alone:

| case | US original | `-ffp-contract=fast` (GCC default) | `on` | `off` |
|---|---|---|---|---|
| branch 1, `1 + [8]*m` | 3FDC1009 (= fused) | agrees | agrees | DIFFERS, 3FDC1008 (= unfused) |
| branch 2, `[14] + [18]*(m+[10])` | 405FCECA (= fused) | agrees | agrees | DIFFERS, 405FCECB |
| branch 3, `[20] + [24]*(m+[1C])` | 40861475 (= fused) | agrees | agrees | DIFFERS, 40861476 |
| verifier case | 4010757B (= fused) | agrees | agrees | DIFFERS, 4010757C |

So `off` is wrong where shc fused. Between `fast` and `on` (GCC's `fast` also fuses across statements; `on` only inside
one expression) the sweep decides. Compiled `.text` differs from `fast` in 94 units under `on` (124 under `off`); those 94
plus every unit with a DIFFERS were rerun under `on`:

| | functions |
|---|---|
| DIFFERS under `fast`, EQUIVALENT under `on` | 5: `nlTan` (fr0 C044F579 / C044F57F under fast), `nlLineCalcFogB`, `nlLineCalcFogC`, `FUN_0c05b77e`, `FUN_0c0120cc` |
| EQUIVALENT under `fast`, DIFFERS under `on` | 2: `ReflectColliWallBox`, `FUN_0c0529ec` |
| same verdict | all others |

**Decision: `-ffp-contract=on`** (in `gcc_cc.FLAGS`): 3 more functions pass, and it leaves the choice to the C, which is
how the decomp already reads: shc's `fmac` is written as one `a + b*c` expression, its `fmul` + `fadd` as two statements.
The 2 that `on` loses are where shc fused across what the C spells as two statements; they need their C joined into one
expression, not a flag. Static count (objdump, includes literal-pool noise): of 231 mapped functions with an `fmac` in
GCC's output, GCC `fast` has more `fmac` than the US original in 125, `on` in 84.

## Results (2026-11-29, US target, GCC, `-ffp-contract=on`)

All 340 units, 3,658 functions with cases:

| verdict | functions |
|---|---|
| EQUIVALENT | **3,153** (86.2%) |
| DIFFERS | 250 |
| skipped | 255: 147 use a name with no US address, 80 have no US match (low / unmapped / changed-low), 28 hold an address the maps cannot carry |

DIFFERS by first difference: calls 77, device accesses 73, return value 37, a C fault inside libgcc's division 29,
the US original stopped on the carried case 13 (no verdict; equiv.py counts it as DIFFERS), another C fault 13, writes 8.

- **Division by zero (29).** libgcc's `___sdivsi3_i4i` / `___udivsi3_i4i` read a table at an unaligned address when the
  divisor is 0 (sh4sim reports the unmasked sum, e.g. `10E10221A`; masked it is still unaligned, so the SH-4 would raise an
  address error too). Checked on its own: 7,760 nonzero-divisor runs of `a/b` and `a/b` unsigned are exact; divisor 0
  faults. With `-mdiv=call-div1` none of the 29 faults, but all 29 still DIFFER (shc's `_divls` gives other results for
  a zero divisor), so the flag set keeps GCC's default division.

  **Fixed 2026-11-29 by `runtime/shc_div.S`**, linked before `-lgcc` here (`gcc_cc.RUNTIME`; `EQUIV_GCC_RUNTIME=` turns it
  off) and in `tools/usport/usproof.py` (`USPORT_RUNTIME=`). The US shc helpers (`_divls` 0C0801EC, `_divlu` 0C0802A0,
  `_modls` 0C080348, `_modlu` 0C080410, `_divws` 0C0963CC; r1 / r0) all do the same thing on a zero divisor: store the word
  0x0000044E at 0C2CD2F8 and return r0 = 0 (pool words 0C2CD2F8 / 0000044E next to each). The file defines
  `___sdivsi3_i4i` / `___udivsi3_i4i` (r4 / r5) as that path plus shc's own div1 sequences for a nonzero divisor (the
  144- and 136-byte loop cores are byte-identical to US 0C0801F4.. and 0C0802A6..). They change only r0, r1, T (libgcc's
  change r0, r1, T, MACH, MACL). Probe (sh4sim, 4,225 pairs each, signed and unsigned, including 0x80000000 / -1, every
  register r2-r15 checked): 0 mismatches against the US helpers in r0 and writes, 0 changed registers; libgcc's agree on
  every nonzero divisor and fault on 0.
  Re-run of the 29 (`--fresh`, the functions alone): **22 EQUIVALENT**, 7 DIFFERS at a later point (getRootDistance,
  FUN_0c06aae4, SJRBF_UngetChunk, FUN_0c06c0aa, ADX_DecodeInfoWav, ADXB_EndDecode, SJRBF_GetChunk; all but
  ADX_DecodeInfoWav have `%` in their C; ADX_DecodeInfoWav case 7: the original writes 0x44E to 0C2CD2F8, the C writes
  nothing there; not read further). Not covered: GCC's `a % b` is `a - (a / b) * b`, so `a % 0`
  gives `a` where shc's `_modls` / `_modlu` give 0; no helper can change that (it needs the C to call a modulo function).
- **Device accesses (73).** Mostly stores through a null pointer of a case (address 0x00..0xFF counts as a device and is
  compared in order, so a different store order differs): the class us-port.md section 6b called a checker artifact.
- The rest are not read one by one yet.

Intrinsics exercised by passing cases (`intrinsics.py`, `fast` cover data): fabsf 37, sqrtf 27, fsrra 5, fipr 9, ftrv 14,
fsca 6, ld_ext 26, st_ext 24, get_imask 57, set_imask 66, get_cr 4, set_cr 4, get_fpscr 1, set_fpscr 1, get_vbr 4,
prefetch 13, tas 35; **trapa 0** (its 2 functions pass, but no case reaches the `trapa`).

## Intrinsics

`intrinsics.py <cover dir> [state/equiv-us-gcc.tsv]` lists, per `_builtin_*` intrinsic, the functions that pass and whose
cases actually ran an instruction of that intrinsic's form (in the function or in an out-of-line copy of the header body).

## The two inline-asm files and the thunk declarations

`src/gen_bs.c` (`iaOcbp`, `ocbp @r4`) and `src/libs_gen_cc.c` (`iaOcbwb`, `ocbwb @r4`) keep the `#pragma inline_asm` body
for shc under `#ifndef __GNUC__` and give GCC the operand form (`__asm__ volatile ("ocbp @%0" :: "r"(p) : "memory")`).
Checked: GCC's `kmiPurgeCache` is `ocbwb @r4; rts; nop`, the US original's bytes exactly (b3 04 0b 00 09 00 at 8C153B8E);
GCC's `syIntInit` has its 4 `ocbp` on r3 where the US original has them on r4, which a raw `.short 0x04A3` would have got
wrong. Both functions pass. `sh4sim` treats ocbp / ocbwb as no-ops, so the cases cannot see the cache operation itself.

`gen_ab`, `gen_ae`, `gen_cl`, `gen_v`, `gen_x`, `gen_y` now declare the `thunk_*` names they call (`int thunk_x(void);`, as
`gen_cw.c` defines them). With these and the inline-asm rewrite, all 340 files compile with GCC with implicit
declarations left as errors (was 332).
