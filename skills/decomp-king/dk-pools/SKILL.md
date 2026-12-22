---
name: dk-pools
description: Literal pools and address constants in the Crazy Taxi matching work - why fcmp cannot see them, how to read Sega's pool values, how poolscan and poolfix pair wrong addresses, and how matched.py verify checks them. Use when a function's code matches, when generated C may hold wrong addresses, or before saving any match.
---

# dk-pools: the addresses fcmp cannot see

## Why

`fcmp` compares instructions with addresses masked. Proof: in a matched `SJMEM_Init`, changing `0xC172448` to `0xC172450`
still printed `SCORE 0` and `MATCH`. 8 of the first 31 saved CT2 matches had wrong addresses
(`docs/findings/matching-batch-1.md`, Pool check). A masked score and pool check qualify a candidate.

## Read Sega's values

In the workspace: `python3 tools/shdis.py --func <name>` (CT2; CT1 has it at `tools/sim/shdis.py`). Each pc-relative load shows the pool value (a name when known).
Check the value at each use, including symbolic references. Matching a set of addresses can miss two swapped values.
Check struct-copy sizes against r0.

## Where wrong addresses come from

- CT2 generated C used other addresses than the US exe. Measured offsets (generated minus Sega): 0c1xxxxx mostly -0x1F20
  (also -0x1F00, -0x1F30); 0c2xxxxx and 0c3xxxxx mostly -0x1DA0; one function -0xD20 at 0c11xxxx. Not one number:
  pair each address, never apply an offset blindly (batch 1).
- CT1 C comes from the Europe decomp (`crazy-taxi-decomp/`). Its globals carry EU addresses (`game_a.c` has
  `PF_PTR` at `0x0C26E310`; the US pool of `pfAddChar` holds `0x0C26C018`). CT1 offsets are not measured yet:
  run poolscan for ct1 before trusting any CT1 address.

## Tools (WSL, repo root)

```bash
export SHCWORK="${SHCWORK:-$HOME/shcmatch-work}"
game=ct1                                                     # use ct2 for CT2
bash tools/shcmatch/unitscore.sh "$game"                       # poolscan reads unitscore-<game>.tsv
python3 -I tools/shcmatch/poolscan.py "$SHCWORK" "$game"        # poolscan-<game>.tsv
python3 -I tools/shcmatch/poolfix.py "$SHCWORK" "$game"         # proposes unique nearby address pairs in units-<game>
python3 -I tools/shcmatch/matched.py verify "$game"            # saved candidates: masked score and pool membership
```

`poolfix` keeps a rewrite only after the final candidate unit rebuild preserves all baseline scores. It logs to
`tools/shcmatch/poolfix/<game>.tsv`. Confirm each changed address against the retail load before harvest.
Run it before a wave (dk-sweeps), not during one: it rewrites `units-<game>`, which workers copy.

## Not yet covered

- Pool **order and placement** (where the pool sits after the code, padding). `matched.py verify` checks values only.
  The exact CT1 units (`tools/shcmatch/verify_ct1_unit.py`) check full bytes including pools and padding.
- When a CT2 whole build differs only in a reserved gap, compare that gap in the filled assembly and US retail bytes.
  `+pool00` selects zero fill between 16-bit and 32-bit literals (`0C020D58`, wave 2). `+res00` selects zero fill
  for reserved gaps and the tail (`0C073ED0`, `0C076CB0`, wave 2). Rebuild the whole image after either change.
- When a credited SA2 SDK unit includes a disc-data initializer, declare its existing object `extern` and set its
  US address from the retail pool or pointer table with `+abs`. Use `+csym`, `+dsym` or `+bsym` where the compiler
  still emits labels in a section the retail image supplies. The wave 2 Kamui units prove this by full comparison.
- The CT1 passenger recipe also checks its constant tables. Full data coverage and BSS layout remain open.
