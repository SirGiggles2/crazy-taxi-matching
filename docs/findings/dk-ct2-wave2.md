# CT2 US byte matching, wave 2

Nine more units rebuild from C (`ct2-us` `4ee58c3`), adding 2,980 bytes in 50 functions. The total rises from 178,952 to
181,932 of 1,452,148 bytes (12.5285%). This includes the three bank units and 12 wave 1 units.

| Group | US range | Bytes |
|---|---|---:|
| 35 | `0C020D58–0C020DB0` | 88 |
| 229 | `0C073ED0–0C074034` | 356 |
| 236 | `0C075690–0C0756E4` | 84 |
| 239 | `0C076130–0C076250` | 288 |
| 245 | `0C076CB0–0C076D90` | 224 |
| 339 | `0C092CB0–0C092DA8` | 248 |
| 385 | `0C149700–0C149CA8` | 1,448 |
| 496 | `0C160864–0C1608AC` | 72 |
| 501 | `0C161674–0C161720` | 172 |

## Replay

Run in `ct2-us/` in WSL with the existing SHC setup and a fresh build directory.

```bash
python3 -I tools/1-2-baseline/split_asm.py 1ST_READ.BIN "$(cat BASE)" functions.txt .
bash build.sh
sha256sum 1ST_READ.BIN build/out.bin
python3 -I ../tools/shcmatch/ct2exact.py .
```

The two images have SHA-256 `8057a8e37636ad78b1fc70ee590bd314686546b13ffe100623d86b572aec53c1`.
The clean build uses SHC 5.1r13 for the nine new units (`shc.exe` SHA-256
`6b8db1f92c53f146be06f6faec61a58212ad15669ddc1a5a48405ceb726e3987`).
The independent check compared each full range, including its addresses, pools and padding. Each compiled unit
replaces all its baseline assembly objects in the link manifest. The 2,980 bytes contain no `+asmfunc` fallback.

## Lessons and open files

- Check US literal loads before choosing an extern's address. The generated C and `symbols.txt` still hold EU addresses.
- Use `+pool00` for the observed zero gap inside group 35's pool. Groups 229 and 245 need `+res00` for reserved gaps.
- `0C0756E4` and `0C076D90` mark unit ends. The following bytes include unlisted code at `0C0756F0` and `0C076D90`.
  No direct long pointer or `bsr` to either start was found in the boundary check. Keep those bytes outside the tally.
- Groups 244, 270 and 381 still have unmatched functions. Group 337 is a hand-assembly candidate for Task 6.
- Group 385 adapts reshaped's SA2 `sdk/shinobi/pdmain.c`. Its source carries the credit and the two library versions.

## Kamui follow-up

Two more source units landed in `ct2-us` `ec6e253`. A separate clean build and independent comparison match the
same full US SHA-256. That adds 1,692 bytes across ten functions. Wave 2 adds 4,672 bytes in 11 units, bringing
the CT2 total to **183,624 exact bytes (12.6450%)**.

| Groups | US range | Bytes |
|---|---|---:|
| 427 and 428 | `0C1536C0–0C153B48` | 1,160 |
| 449 | `0C159900–0C159B14` | 532 |

The credited SA2 units use the retail notice and blank sprite via `extern` declarations. The standalone comparisons
include the full literal pools. The separate retail data stays outside the byte count. The driver build and its
original table expose the starts of `kmiInitTimer` and `kmiWaitAccurate`. `kmiMemCopy8` remains unlisted at
`0C153B60`. The retail pool at `0C159AF0` points there, and `0C153B7A` returns with its delay slot at `0C153B7C`.

The SHC 5.1r03 rescore produced scores for 3,240 distinct function names. The [refreshed queue](ct2-queue.tsv)
has 225 game, 45 SDK and 58 held rows.

## CT1 twins

Seven more standalone CT1 source units link at the US addresses and match the full ranges. The RNA pair comes
from CT2 wave 1. The six SDK units reuse reshaped's credited source already in `ct2-us/sdk_sa2/` with SHC 5.1r13.

| Recipes under `tools/shcmatch/exact/ct1/` | Code | Constants | Bytes |
|---|---|---|---:|
| `mw-rna-critical-section.json` | `0C16F558–0C16F588` | | 48 |
| `runtime-memcmp.json` | `0C080BA4–0C080BD8` | | 52 |
| `runtime-rsfts.json` | `0C088A48–0C088A9E` | | 86 |
| `runtime-strncmp.json` | `0C080C58–0C080C96` | | 62 |
| `runtime-strncpy.json` | `0C087608–0C087636` | | 46 |
| `shinobi-sy-cbl.json` | `0C14DFEC–0C14E010` | `0C1730BC–0C1730EC` | 84 |
| `shinobi-sy-mmu.json` | `0C16BF64–0C16C074` | `0C1745E0–0C174614` | 324 |

All 18 CT1 recipes replayed with zero differing bytes. Total is 2,458 bytes across 21 ranges and 29 functions.

## CT1 US baseline draft

`crazy-taxi-decomp` has local branch `us-match` at `13d5aad`. In a separate checkout of that branch, with the local
SHC 5.1r03 setup and the pinned US executable, run:

```bash
python3 -I tools/1-2-baseline/split_asm.py us_1ST_READ.BIN "$(cat BASE)" functions.txt .
IMG=us_1ST_READ.BIN bash build.sh
```

The draft table splits the original into 3,331 assembly objects. Two clean SHC toolchain builds give a full
`MATCH` and independent SHA-256 `67daaabc743ad6da0515cc25363eaf5e6624fba9353cda4dabfe2ee5c610c044`.
The C total still comes from the standalone recipes above.

Task C1 remains open. The table has 49 overlapping size claims and 867,238 bytes in gaps awaiting classification.
Startup probes show missing entries at `0C010000`, `0C020000` and `0C148960`. The behavior replay with the draft
checkout (`--sample 12 --seed 1 --guard-mock-arguments`) reproduced 12 `EQUIVALENT` verdicts from the saved
CT1 proof. Local audit reports and the generator draft are in `build/work/ct1-c1-shc-baseline/`.
