# CT1 US vs CT2 US: Every Matching & Similar Function (2026-12-08)

Full cross-game match across the complete CT1 US (`crazy-taxi-decomp/us_1ST_READ.BIN`, `3,381` catalogued US functions) and CT2 US (`ct2-us/1ST_READ.BIN`, `3,845` catalogued US functions) executables and decompiled C trees, produced by `tools/ct1_vs_ct2_match.py`.

## Summary

| Scope | Catalogued CT1 | Matched Total | `EXACT_ASM` | `RELOC_ASM` | `SAME_NAME` | `HIGH_SIM` | `MODIFIED` | `RELATED` | `CT1_ONLY` |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| **Game** | 1,254 | **654 (52.2%)** | 86 | 177 | 41 | 186 | 135 | 29 | 600 |
| **SDK / Runtime** | 2,127 | **1,757 (82.6%)** | 943 | 245 | 383 | 97 | 46 | 43 | 370 |
| **Total** | **3,381** | **2,411 (71.3%)** | **1,029** | **422** | **424** | **283** | **181** | **72** | **970** |

- **Matched code volume (CT1 US):** `357,664 / 586,190` bytes (`61.0%`) overall; `137,560 / 334,516` bytes (`41.1%`) in game code.
- **CT2 US unmatched (`CT2_ONLY`):** `1,434` functions (`939` game, `495` SDK).
- **Machine-readable table:** `build/work/ct1_vs_ct2/ct1_vs_ct2_matches.tsv` (every pair with CT1/CT2 US addresses, sizes, names, scopes, class, `asm_sim`, `c_sim`, `feat_sim`, `combined_score`, and evidence).

## Match Classes

1. **`EXACT_ASM` (`1,029`: `86` game, `943` SDK):** Identical raw SH-4 machine code bytes (`raw_sha1` match). Examples: `PutGridPoly` (`0x0c034888` ↔ `0x0c02d188`), `CheckColliPoleEdge` (`0x0c033dda` ↔ `0x0c02c6ea`), `Model_Put_Sprite3D` (`0x0c057c38` ↔ `0x0c053eec`), `nlFree` (`0x0c029440` ↔ `0x0c019a98`), `DispBackupHeadInfo` (`0x0c039e78` ↔ `0x0c0319d8`).
2. **`RELOC_ASM` (`422`: `177` game, `245` SDK):** Identical normalized SH-4 instruction stream once PC-relative literal pool offsets (`mov.l`, `mov.w`, `mova`), `bra`/`bsr` offsets, and pool data are masked out. Examples: `gdc_CoursePointChk` (`0x0c02e4c4` ↔ `0x0c01f8dc`), `Init_Adv_Global_Parm` (`0x0c0568b6` ↔ `0x0c0534e6`), `MakeKyakuTakeArea` (`0x0c034f08` ↔ `0x0c02d750`), `carMultiCollision` (`0x0c042c54` ↔ `0x0c0412e0`), `GetStopPosCenter` (`0x0c025a4c` ↔ `0x0c0162d0`), `ColliWallTest` (`0x0c03456a` ↔ `0x0c02ce6a`).
3. **`SAME_NAME` (`424`: `41` game, `383` SDK):** Matching non-generic symbol names across both games (recompiled or edited). Game examples: `PutColliWall` (`0x0c034082` ↔ `0x0c02c98c`, `asm=0.982`), `MakeCollisionCellList` (`0x0c0317c2` ↔ `0x0c02a04c`, `asm=0.879`), `getNearCoursePoint` (`0x0c049156` ↔ `0x0c0469d2`, `asm=0.757`), `ReflectColliWallBox` (`0x0c033eee` ↔ `0x0c02c7fe`, `asm=0.847`).
4. **`HIGH_SIM` (`283`: `186` game, `97` SDK):** Mutual-best matches with `combined_score >= 0.70` across call-graph propagation, literal constants/strings/floats, SH-4 instruction sequences, and normalized C tokens. Examples:
   - `ExecAdvCamera` (`0x0c028972`) ↔ `FUN_0c018df2` (`0x0c018e26`, `asm=0.980`)
   - `SetObjFly` (`0x0c036ed0`) ↔ `FUN_0c02f6e8` (`0x0c02f6f4`, `asm=0.999`)
   - `colliBoxBox` (`0x0c032b58`) ↔ `FUN_0c02b3b8` (`0x0c02b3c4`, `asm=0.889`)
   - `MoveHelicopter` (`0x0c036454`) ↔ `FUN_0c02ebf0` (`0x0c02ebfc`, `asm=0.883`)
   - `carBalance` (`0x0c0431dc`) ↔ `FUN_0c041a44` (`0x0c04184c`, `asm=0.895`, `c=0.805`, `feat=1.000`)
   - `trailerExec` (`0x0c04795c`) ↔ `FUN_0c045d66` (`0x0c045b6e`, `asm=0.852`)
   - `psgTimeDispExec` (`0x0c070770`) ↔ `FUN_0c068794` (`0x0c068e94`, `asm=0.824`)
5. **`MODIFIED` (`181`: `135` game, `46` SDK):** Mutual-best matches (`0.45 <= combined_score < 0.70`) where CT2 extended or adjusted CT1's code (e.g. `pcarDrive` ↔ `FUN_0c042ba8` `asm=0.773`, `replayChangeControl` ↔ `FUN_0c048262` `asm=0.637`, `carWheelForces` ↔ `FUN_0c0120cc` `asm=0.589`, `exec_CarMain` ↔ `FUN_0c0148f4` `asm=0.555`, `ConvertSwitch` ↔ `FUN_0c01a1a0` `asm=0.601`, `ExecEffect` ↔ `FUN_0c02e7a6` `asm=0.624`, `trafficSectionControl` ↔ `FUN_0c04027a` `asm=0.549`).
6. **`RELATED` (`72`: `29` game, `43` SDK):** Lower-score (`0.35..0.45`) structural counterparts where CT2 heavily reworked the routine, notably `camUpdate` (`7538B`, `0x0c02693c`) ↔ `FUN_0c016cca` (`7734B`, `0x0c016cfe`, `asm=0.517`), `trainCarExec` (`0x0c047ed0`) ↔ `FUN_0c045284` (`0x0c04508c`), `parkingControl` (`0x0c041644`) ↔ `FUN_0c03fbd8` (`0x0c03f9e0`), `gameState0` (`0x0c02bda8`) ↔ `FUN_0c01cd78` (`0x0c01cd90`).

## Re-running

```powershell
python -I tools/ct1_vs_ct2_match.py
```
