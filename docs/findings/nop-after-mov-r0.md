# The `nop` after `mov Rm,r0` in CT1 game code

Date: 2026-12-10. Closes the dk-idioms Open entry "`mov rX,r0; nop`".

## Cause

SHC option **`-extra=a=400`**. It puts a `nop` after every `mov Rm,r0`. It is not a C form.

The CT1 decomp already knew it: `crazy-taxi-decomp/docs/engine.md` (section "The compiler") says game code
(`0x0C020000-0x0C0739C0`) needs `-extra=a=400`. The engine notes cite it as a mandatory workaround in the Katana SDK
1.0B2 compiler notes. The byte-exact CT1 unit `crazy-taxi-decomp/src/psg.c` uses it in its `@unit` header, and
`tools/shcmatch/exact/ct1/psg.json` lists the flags as `-macsave=1 -extra=a=400`. The option is not in `shc -help`.

## Probes

**1. Retail scan** (US 1ST_READ.BIN, functions.txt). This counts `mov Rm,r0` with m != 0 that is not in a delay slot,
and how many have `0009` right after. Results by 64 KB block:

| CT1 block | movs | with nop |
|-----------|------|----------|
| 0C02-0C06 | 664  | 663      |
| 0C07      | 35   | 18 (game code up to ~0C071B2A; the `nl*` library up to 0C07A4A0 has none, except nlGetMatrix33/33on44; later `nl*` files have it, see below) |
| 0C01, 0C08, 0C14-0C17 (boot, runtime, SDK) | 547 | 0 |

The only game miss is `mov r15,r0` in replayChangeControl (0C04BC94): a frame address, followed by `add #48,r0`.

CT2 has 55 hits in 31 of 3276 functions. They are almost all in the `nl*` library at 0C07A000-0C07F000 (49 of 103
movs there). CT2 game code has none, so CT2 game code was built without the option.

So the option applies to whole files of CT1 game code. It is not tied to what uses r0 next: 346 of the 683 CT1 hits are
followed by `cmp/eq #imm,r0`.

**2. Compiler probe.** `int t1(int a){if(a==1)return 3;return 5;}` plus CourseTableGet, built with 5.1r03 and 5.1r11:

- Without the option: `MOV R4,R0 / CMP/EQ #1,R0`. No compiler in `hyb/` with any `-cpu` (sh1, sh2, sh2e, sh3, sh3e, sh4)
  and `-optimize=0`, `-optimize=1 -size` or `-optimize=1 -speed` gives the `nop`.
- With `-extra=a=400`: `MOV R4,R0 / NOP / CMP/EQ #1,R0`. CourseTableGet comes out in Sega's exact order
  (`mov r4,r0; nop; mov.l pool,r1; shll; mov r4,r3; add; mov.l @r1,r2; shll2; rts; add`).

**3. fcmp on the four blocked functions.** Each file had `/* @unit 0C000000-0C000000 -extra=a=400 */` added as its first line. The C
was not changed.

| Function | Source | Without | With `-extra=a=400` |
|----------|--------|---------|---------------------|
| CourseTableGet | `skills/decomp-king/dk-setup/smoke_ct1.c` | score 5 | MATCH |
| AngleR_Set | `tools/shcmatch/matched/ct1/units/game_p.c` | score 10 | MATCH |
| Psg_GetCharaKind | `small_c.c` (w-ct1-small_c-8vYIPt) | score 3 | MATCH |
| KyaCamera | `tools/shcmatch/matched/ct1/units/small_b.c` | score 1 | MATCH |

All four also PASS `tools/shcmatch/matched.py check ct1`. `-macsave=1` is not needed for these four.

**4. Whole game_p unit (123 functions), with versus without the option.** 25 better, 14 worse, 84 the same. The
functions at score 0 went from 5 to 8. The new ones are AngleR_Set, Count_Down_Clock and Pass_Rideoff. None was lost.
Most of the 14 worse moved by 1 to 3 points. callSaveData went from 3 to 95: the code laid out after its first call changed. That one
needs its own look.

## What to do

- Every CT1 game-code unit (US 0C020000 up to the `nl*` library, about 0C0739C0) needs `-extra=a=400` in its `@unit`
  header. This includes `units-ct1/*` and the saved units under `tools/shcmatch/matched/ct1/units/`.
- CT1 runtime and SDK units must not use it. They have no such `nop`.
- The CT1 `nl*` library is per file. `nlintr` (`0C07A4A0-0C07A8A0`) and `nlstrip` (`0C07FDF8-0C080684`) need it (2026-12-24, see
  `ct1-us/src/gibletto/`). In CT2 the same two files match without it. A second scan found the `nop` in nearly every
  CT1 function from `nlLineSendHeader` (`0C07AC00`) to `nlsndStreamGetParam` (`0C07F74E`), so try the option there.
- In CT2, only the `nl*` code at 0C07A000-0C07F000 shows the pattern.
- Re-score the CT1 ledger tries that failed on a `nop` after `mov Rm,r0`.
