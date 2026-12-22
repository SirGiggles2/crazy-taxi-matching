# Decomp King wave 8: 20 CT1 struct-copy functions (2026-12-10)

First full wave run through the Decomp King skills: lead, 5 workers, one independent checker, harvest.
Workers and checker were Claude subagents. Ledger: `tools/shcmatch/ledger/ct1.jsonl` (agents `claude-w1` to `claude-w5`,
`harvest`).

## Numbers

| | |
|---|---|
| Functions tried | 20 (smallest CT1 functions that call a struct-copy helper, from `qmvnscan.py`, not saved or logged before) |
| Candidates (fcmp MATCH, `matched.py check` PASS, checker per-load review) | 16 (80%) |
| Saved (`matched.py collect`) | 15. Drv_CallActionStart held (see below) |
| Open | 4: AngleR_Set, Psg_GetCharaKind, KyaCamera (`mov rX,r0; nop`), MultiRot4Vec (score 6) |
| Already matching but never saved | 2 (vsklRotate, GetRotVec) |
| Tries | 105 in total; 67 of them on the 4 open functions and Drv_CallActionStart |
| Wall time | workers 2.3 to 13.4 min each, in parallel; checker 5.7 min; about 25 min from claim to harvest |
| Exact bytes | none new. These units have no link manifest in `tools/shcmatch/exact/ct1/` |
| Saved CT1 candidates | 2 before, 17 after; `matched.py verify ct1`: 17 of 17 |

Easy struct copies (1 or 2 tries each): Init_EEPROM, InitBookkeep, pedStand, camGetOnScript, InitHomingAngle,
InitHomingVector, SetAdvCamera, getReplayPoint. The struct-copy rule (helper decides member type) plus taking every
address from Sega's pool was enough.

## What the wave found

- **CT1 workspace C holds JP/EU addresses.** 8 units had wrong addresses that fcmp masks. The pool check caught them.
- **Harvest gap, fixed.** 9 of 13 units needed changes outside the function bodies (types, externs). `collect` could
  only save bodies. It now saves the whole unit as `tools/shcmatch/matched/ct1/units/<unit>.c` and refuses a stale file
  that would drop an earlier saved function (tested in a sandbox, both ways).
- **Gate bug, fixed.** SHC lists several runtime helpers on one comment line, comma separated. `matched.py check`
  read only one; camSave failed until the parser split the list.
- **CT1 permuter crashed on every run** (`spans` called before its definition). Fixed in crazy-taxi-decomp `c546fc9`.
- **Held: Drv_CallActionStart.** The function checks out, but in the mixed group unit small_c its shorter code moves
  the unit's shared pool into carSpeedGripScale (36 to 79, confirmed by the checker with two rebuilds). Saving the
  unit would make that function worse for the next worker. Worker copy: `~/shcmatch-work/w-ct1-small_c-8vYIPt`.
- **Solved after the wave: `mov rX,r0; nop`** (4 functions with CourseTableGet) is SHC's undocumented `-extra=a=400`,
  which CT1 game code needs ([findings](nop-after-mov-r0.md)). AngleR_Set and KyaCamera were then saved (19 total).
  Psg_GetCharaKind and Drv_CallActionStart pass too but stay held with small_c.
- **Exact proofs:** only InitHomingAngle (60 bytes) could be proved alone. The other 14 share a literal pool with
  neighbouring functions; each needs its whole pool group (`poolgroups.py`) matched first.
- New idioms are in dk-idioms (wave 8 tags): initialized local arrays, separate externs, extern arrays of structs,
  chained struct assignment, `void` instead of returning the stored value, and the r1-before-r2 struct-copy order.
- Unverified names: InitArrow and camSave use extern names that are not in `tools/usport/out/ct1/ct1us.sym`
  (`ArrowPos`..., `Cam_Tgt`, `save_*`). The checker confirmed each address against Sega's pool; the names are labels.

## Checker notes

- The rtk hook in Git Bash rewrote `diff` and reported different files as identical. Run `diff` inside WSL.
- KyaCamera's partial work (24 to 1) is inside the saved small_b unit; it is logged as open.
