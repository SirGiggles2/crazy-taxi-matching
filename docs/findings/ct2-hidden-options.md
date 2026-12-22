# CT2: hidden SHC options and compiler release

Date: 2026-12-10. Question: which SHC release and which flags, hidden `-extra` values included, best match Sega's
Crazy Taxi 2 US code? Every number below comes from a probe in this doc. Scripts: `tools/shcmatch/hopt/`.

## Answer

- **Game code (0C010000-0C079FFF) and the code above 0C080000 that our C covers: 5.1, `-size`, no `-extra`.**
  This is our current baseline (`ws-ct2/tools/1-2-baseline/shc_flags.txt`). No hidden option and no other flag
  gained a single score-0 function in game code. Every `-extra` value that changes code made it worse.
- **The 5.1 release cannot be told apart.** 5.1r03, r04, r08, r11 and the real r13 give the same code for our C
  (r04, r08, r11: identical on every function they compiled; real r13: 9 of 2,434 functions move by 1 to 5 points,
  no zero gained or lost). 5.1r01 is a little worse. 5.0r31/r32 lose 7 zeros, 5.0r26/r28 lose 52.
- **The "5.1r13" we tested before was 5.0r32.** `~/shcmatch-work/hyb/shc-v5.1r13` holds 5.0r32's compiler. The old
  claim "CT2 was not built with 5.1r13" was a test of 5.0r32. See "Our 5.1r13 was 5.0r32".
- **`-extra=a=400` is not for game code.** Retail game code has no `nop` after `mov Rm,r0`. In the `nl*` library it is
  per function: it helps the functions whose retail code has the `nop` and hurts the others.
- **`-extra=a=800` (32-byte pools) is not in game code.** It is in the SDK at 0C140000-0C16FFFF (Kamui, ADX, etc.).
  fill.py's `+pool32` note ("342 of 469 source files") does not hold for CT2 game code.
- **`-extra=a=1000` is not Sega's here.** Retail game code loads 16-bit constants from the pool 1,631 times and never
  builds them with `mov #i; shll8`.

## What reshaped documents (read-only clones in `~/ext-reshaped`)

`-extra` takes nine keys: `reg`, `temp`, `asm`, `pep`, `gen`, `back`, `mdl`, `frt`, `cnt`. `a` is `asm`
(shckit `docs/inspect-evidence.md:800`). The `a` bits with a known effect:

| value | effect | source |
|---|---|---|
| `a=400` | `nop` after a `mov Rm,r0` outside a delay slot (SH-4 bug workaround) | SA1 TOOLCHAIN.md:182, shckit patches.md:566 |
| `a=800` | code, pools and the code after pools on 32 bytes (R26 and later; R10 ignores it) | SA1 TOOLCHAIN.md:181, 373 |
| `a=c00` | `a=400` + `a=800` | SA1 TOOLCHAIN.md:183 |
| `a=440` | `a=400` + bit 0x40 (SA1: `njMem.c` only) | SA1 TOOLCHAIN.md:184 |
| `a=1000` | 5.1 only: a 16-bit constant built in a register (`mov #i` then `shll8`, `extu.b`, `add`, `not`), no pool word | shckit inspect-evidence.md:268, 448, 454 |
| `a=1800` | `a=1000` + `a=800`: SA2's game code | SA2 config/compilers.mk:57 |
| `a=40` | marks records for delay slots; changes text at `-optimize=0` (R10 FSCHG work) | inspect-evidence.md:290-296 |
| `a=80` | R10 parts `FSCHG` pair stores into single moves | inspect-evidence.md:347, 371 |
| `a=8` | SHCASM's dump bit | inspect-evidence.md:491 |

Releases and routes:

| reshaped name | our folder | evidence | SA2 builds | SA1 builds |
|---|---|---|---|---|
| R08 | `hyb/shc-v5.1r08` | banner "Ver. 5.1(Release08)" | PPP LCP member | - |
| R10 | `hyb/shc-v5.0r10` | banner "Ver. 5.0(Release10)" | - | most SDK |
| R11 | `hyb/shc-v5.1r11` | banner "Ver. 5.1(Release11)" | Ninja C | - |
| R13 | `hopt/rel/shc-v5.1r13` (not `hyb/shc-v5.1r13`) | shcgen.exe banner "Ver. 5.1(Release13)" | game, runtime, rest of SDK | - |
| R26 | `hyb/shc-v5.0r26` | banner "Ver. 5.0(Release26)" | modem (`-extra=a=400`) | `ov_main.c` |
| R32 | `hyb/shc-v5.0r32` | banner "Ver. 5.0(Release32)" | asmsh, lnk | game code |

Banners: `strings shc.exe | grep 'Ver. 5'` in each folder.

Per-route flags (SA2 `config/compilers.mk`, SA1 `config/compilers.mk`):

- SA2 game: R13 `-speed -macsave=0 -extra=a=1800`. Some files `-optimize=0 -size`, `-aggressive=2`, `-noinline`.
- SA2 Kamui: R13 `-speed -noloop -macsave=0 -extra=a=800`. SA2 SDK: R13 `-size -macsave=0`. Modem: R26 `-size -macsave=0 -extra=a=400`.
- SA1 game: R32 `-fpu=single -speed -extra=a=800 -macsave=0`. Events drop `a=800`. Loader `a=c00`. Per file:
  `-noinline` (26 files), `-inline=10`, `-aggressive=2`, `-optimize=0`. SA1 SDK: R10 per member, `-double=float -size
  -macsave=0 -extra=a=400` and variants, `njMem.c` `a=440`.

Our flags (all CT2 sweeps): `-cpu=sh4 -endian=little -fpu=single -division=cpu -round=nearest -pic=0 -macsave=0
-optimize=1 -size -string=const`, each setting changes one thing.

## Our 5.1r13 was 5.0r32

`~/shcmatch-work/hyb/shc-v5.1r13/bin`: `shc.exe`, `shcfrt`, `shcgen`, `shcpep`, `shcasm`, `shcmdl`, `shcprep`,
`shcpp`, `shctil`, `shcprm` are byte-identical to `hyb/shc-v5.0r32` (sha1 per file). `shcfrt.exe` says
"Ver. 5.0(Release32)". The archive `~/shcmatch-work/sdk/shc-v5.1r13/bin/shcgen.exe` says "Ver. 5.1(Release13)".

Cause: `tools/shcmatch/fetch.sh` copies `"$d"/bin/*` with plain `cp` under `set -e`. The R13 archive has a folder
`bin/include`. `cp` fails on it and the script stops. Files after `include` in sort order never reach `hyb`. R13 is
the last release, so only it is hit. Every other `hyb` folder matches its archive file for file (probe: `cmp` of each
`sdk/<rel>/bin` file against `hyb/<rel>/bin`; only `shc-v5.1r13` mismatches). The sweep result confirms it:
`r13hyb` scores equal `r32` on all 2,685 functions. Fix for fetch.sh (not applied): skip folders in that loop.
`tools/shcmatch/hopt/mkr13.sh` builds a correct copy in `$SHCWORK/hopt/rel/shc-v5.1r13`.

## Sweeps

Every `ws-ct2/src` file compiled with each setting; `fcmp.py --score` per function. Baseline = 5.1r03 with our flags,
run the same day (2,685 functions: 1,456 game, 126 nl, 1,103 at 0C080000 and up). Columns: score-0 functions in the
baseline and with the setting, gained, lost, total score change (negative is better).

Releases:

| setting | game 0 | nl 0 | hi 0 | gained | lost | score change | note |
|---|---|---|---|---|---|---|---|
| 5.1r03 (baseline) | 164 | 5 | 102 | - | - | - | |
| 5.1r01 | 163 | 5 | 102 | 1 | 2 | +82 | |
| 5.1r04 | same | same | same | 0 | 0 | 0 | gen_a.c fails (251 functions) |
| 5.1r08 | same | same | same | 0 | 0 | 0 | gen_a.c fails |
| 5.1r11 | same | same | same | 0 | 0 | +1 | gen_a.c fails |
| 5.1r13 (real) | same | same | same | 0 | 0 | +2 | gen_a.c fails at `-size` |
| 5.0r32, 5.0r31, our old "5.1r13" | 158 | 5 | 102 | 1 | 7 | +886 | |
| 5.0r28, 5.0r26 | 131 | 5 | 84 | 1 | 52 | +4,370 | |

"same" = every function the release compiled scored as with 5.1r03. 5.1r04, r08, r11 and r13 (at `-size`) write no
output for `gen_a.c` (shc exits with nothing; probe: `fcmp.py src/gen_a.c` under r04, exit 1, no `u.s`). That one file
is the 251 functions. So the old "r04/r08/r11/r13 lost 58 functions" result is most likely a failed file too, not
worse code (not rechecked against the old run). Real r13 at `-speed` compiles gen_a.c; its total over 2,685
functions is 37 points from 5.1r03 `-speed`.

Flags and hidden options (5.1r03 unless named):

| setting | game 0 | nl 0 | hi 0 | gained | lost | score change |
|---|---|---|---|---|---|---|
| `-extra=a=40`, `a=80`, `-noloop`, `-noinline` | no change at all | | | 0 | 0 | 0 |
| `-aggressive=2` | 164 | 5 | 102 | 0 | 0 | +104 |
| `-inline=10` | 163 | 5 | 102 | 0 | 1 | +70 |
| `-macsave=1` | 164 | 5 | 100 | 0 | 2 | +256 (game -89, hi +255) |
| `-extra=a=800` | 162 | 5 | 102 | 2 | 4 | +7,688 |
| `-extra=a=400` (`a=440` gives the same) | 161 | 5 | 98 | 0 | 7 | +2,764 |
| `-extra=a=c00` | 159 | 5 | 98 | 2 | 10 | +10,561 |
| `-extra=a=1000` | 153 | 4 | 78 | 0 | 36 | +3,537 |
| `-extra=a=1800` | 150 | 4 | 79 | 2 | 40 | +10,223 |
| `-speed` | 154 | 5 | 102 | 0 | 10 | +4,961 |
| real r13 `-speed` | 154 | 5 | 102 | 0 | 10 | +4,998 |
| real r13 `-speed -extra=a=1800` (SA2 game) | 143 | 4 | 79 | 2 | 47 | +15,334 |
| real r13 `-speed -noloop -extra=a=800` (SA2 Kamui) | 152 | 5 | 102 | 2 | 14 | +12,774 |
| 5.0r32 `-speed -extra=a=800` (SA1 game) | 146 | 5 | 102 | 3 | 21 | +13,663 |
| `-optimize=0` | 9 | 0 | 0 | 1 | 263 | +183,261 |

The only gains: `kmiCopyToPVRMemory` and `kmiCopyFromPVRMemory` (0C154E1C, 0C154E32, Kamui) go from 3 to 0 under any
setting with `a=800`. `mwRnaGetFilter` (0C162A9A) goes from 8 to 0 under 5.0r32. All in the SDK.

Caveat: our C was written against 5.1r03 `-size`, and most of it is far from matching (median score in the 100s for
nl). A setting can only win clearly where the C is already close. So these sweeps show what is not Sega's; they
cannot prove a flag on files we have not matched.

## `-extra=a=400`: the retail scan, redone

`retail.py`: in each function's code (functions.txt start and size, cut at its first pool target), count
`mov Rm,r0` (m != 0) not in a delay slot, and those followed by `nop`:

| region | functions | `mov Rm,r0` | with `nop` |
|---|---|---|---|
| game 0C010000-0C079FFF | 1,700 | 535 | 1 (`nlGetMatrix33on44`, an nl function) |
| nl 0C07A000-0C07FFFF | 167 | 92 | 42 |
| 0C080000 and up | 1,409 | 501 | 0 |

(The earlier note's 49 of 103 used a slightly different range and rule; same picture.)

`fnclass.py`: the a=400 sweep against the baseline, by what retail shows per function:

| region | retail class | functions | better | worse | score change |
|---|---|---|---|---|---|
| nl | every `mov Rm,r0` has the `nop` | 19 | 11 | 7 | -33 |
| nl | none has it | 25 | 1 | 22 | +95 |
| nl | no `mov Rm,r0` | 82 | 7 | 34 | +32 |
| game | none has it | 383 | 20 | 291 | +1,122 |
| hi | none has it | 332 | 21 | 247 | +696 |

So a=400 is right only for the nl files whose retail code shows the `nop` (by file: `gen_m`, `gen_ce`, `hand_d`,
`gen_bm`, `gen_bs`, `gen_ag`, `gen_cm` improve; `gen_bi`, `gen_bw`, `gen_k` get worse). Set it per unit, from the
retail scan. No nl function reached 0: the nl C is too far off for the option alone.

## `-extra=a=800` and fill.py's `+pool32`

fill.py (`ct2-us/tools/1-2-baseline/fill.py:15-16`) says CT2 game code puts each pool on 32 bytes after word
0x0900 fill, in 342 of 469 files, and that no SHC option does this. Probed on retail bytes:

1. **Pool starts** (`poolalign.py`: all pc-relative load targets, clustered into pools). Share of pools starting on
   32 by 64 KB block. Chance for pools on 4 is 12.5%; some pools start on 2, so chance is a little lower.

   | block | pools | on 32 |
   |---|---|---|
   | 0C010000-0C09FFFF (each block) | 184-359 | 8.2%-10.9% |
   | 0C140000 | 143 | 31.5% |
   | 0C150000 | 258 | 65.9% |
   | 0C160000 | 240 | 23.3% |

   Game code pools are at chance. Only the SDK blocks are 32-aligned.
2. **Fill words** (`fillwords.py`). Bytes `00 09` (LE word 0x0900) occur 2 times in 0C010000-0C079FFF and 23 times
   above; none of them is fill before a 32-byte boundary but one (0C15D33C, after `kdInitSystem`). All the fill
   before 32-byte boundaries is bytes `09 00` (a real `nop`): 570 runs in game code, 821 above.
3. **Which tools write which fill.** Under `-extra=a=800`, `-code=asmcode` + asmsh pads with `09 00`. SHC's own object
   (`-code=machinecode`) pads with `00 09` in 5.0r32, 5.1r01 and 5.1r03, and with `09 00` in 5.1r04, r08, r11 and r13
   (`poolprobe.py src/gen_cv.c FUN_0c0316f2 obj -extra=a=800` per release, tail bytes). So no CT2 object came from
   5.0r32-5.1r03 machine code with a=800. The SDK's 32-byte fill is either asmsh's or 5.1r04 or later.
4. **Compile and compare** (`poolprobe.py`: full span from the function to the next function, relocated words
   masked by linking twice). The coordinator asked for 2-3 score-0 game functions with a pool after `09 00` fill on
   32. Retail game code has no such function: no game pool is aligned above chance. Three score-0 game functions
   with a pool after them (`FUN_0c032026`, `FUN_0c031f1c`, `FUN_0c0316f2`) were compiled plain, `a=800`, `a=1800`,
   `a=c00` (asmcode) and `a=800` (machine code). None gives retail's span: retail's pools are not on 32 (0C03209A,
   0C031F50, 0C031734) and our layout of these files puts the pools elsewhere (score 0 masks only the instructions).
   In the SDK, `kmiCopyToPVRMemory` and `kmiCopyFromPVRMemory` match their code only with `a=800`; retail puts
   `09 00` fill after `kmiCopyFromPVRMemory`'s pool up to 0C154E80. The full span still differs by one pool
   displacement, because our gen_a.c is not Sega's object.

Verdict: `+pool32` is wrong for CT2 game code. The SDK at 0C140000-0C16FFFF was built with `-extra=a=800` (or c00)
by asmsh or SHC 5.1r04+. Which `a=` value (800, c00, 1800) the SDK used is not decided: `a=1800` lost 40 zeros and
`a=c00` 10, so `a=800` alone fits best so far.

## `-extra=a=1000`

`retail.py`: `mov #i,Rn` followed by `shll8 Rn`: 0 in game code, 0 in nl, 3 above. `mov.w` pool loads: 1,631 in
game code, 188 in nl, 1,071 above. a=1000 removes such loads, so Sega did not use it. Its nl score gain (-322) comes
from far-off functions (scores 30-110) and from fcmp's function cut moving with the pools; it lost 36 zeros.

## Reproduce

In WSL, from the repo root (`/path/to/CRAZY`), with `$SHCWORK` set up by dk-setup:

```bash
bash tools/shcmatch/hopt/mkr13.sh                       # real 5.1 R13 in $SHCWORK/hopt/rel
bash tools/shcmatch/hopt/sweep.sh base_r03 shc-v5.1r03 - ALL
bash tools/shcmatch/hopt/runall.sh tools/shcmatch/hopt/settings.txt    # 25 settings
bash tools/shcmatch/hopt/runall.sh tools/shcmatch/hopt/settings2.txt   # real R13 and SA flag sets
cd "$SHCWORK/hopt"
python3 -I "$OLDPWD/tools/shcmatch/hopt/cmp.py" ../ws-ct2 out/base_r03.tsv out/*.tsv
python3 -I "$OLDPWD/tools/shcmatch/hopt/cmp.py" ../ws-ct2 out/base_r03.tsv out/r03_a800.tsv --list r03_a800
python3 -I "$OLDPWD/tools/shcmatch/hopt/fnclass.py" ../ws-ct2 out/base_r03.tsv out/r03_a400.tsv
python3 -I "$OLDPWD/tools/shcmatch/hopt/perfile.py" ../ws-ct2 out/base_r03.tsv out/r03_a400.tsv 0C07A000 0C080000
cd -
python3 -I tools/shcmatch/hopt/retail.py "$SHCWORK/ws-ct2"
python3 -I tools/shcmatch/hopt/poolalign.py "$SHCWORK/ws-ct2"
python3 -I tools/shcmatch/hopt/fillwords.py "$SHCWORK/ws-ct2" 0C1C0000
# poolprobe: inside a copy of ws-ct2 with .env (SDK_PATH=...)
python3 -I poolprobe.py src/gen_cv.c FUN_0c0316f2 obj -extra=a=800
```

A full sweep takes about 10 s with 8 compiles at once, plus up to 2 minutes when wibo hangs on one file (60 s limit,
one retry). Results of this run: `$SHCWORK/hopt/out/*.tsv`.

## Next

- Fix fetch.sh's copy loop (skip folders) and rebuild `hyb/shc-v5.1r13`. Then `-size` gen_a.c still fails under
  r04-r13; that needs its own look (split the file or find the construct).
- nl units: add `-extra=a=400` to the units whose retail code has the `nop` after `mov Rm,r0`.
- SDK units at 0C140000-0C16FFFF: try `-extra=a=800` first, with 5.1r04 or later for machine code.
- Release for game code stays open among 5.1r03-r13. Only matched C can separate them; the 9 functions where real
  r13 differs from r03 (gen_bs FUN_0c059298, FUN_0c0284f6; gen_bu FUN_0c028280; gen_gj SetBubble; gen_gp
  FUN_0c0119a0; gen_hg FUN_0c044edc, FUN_0c047624; gen_q nlPushMatrix; gen_x FUN_0c07b91c) are where to look.
