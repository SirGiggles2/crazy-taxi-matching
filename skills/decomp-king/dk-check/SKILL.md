---
name: dk-check
description: Independently rebuild Crazy Taxi candidates, check masked scores and literal pools, and verify exact bytes from saved source. Use whenever a worker or sweep submits a result to save or count.
---

# dk-check: prove it, or reject it

Rebuild the worker's final source yourself. Give a verdict of **CANDIDATE**, **EXACT**, or **REJECTED** with evidence.

## 1. Rebuild and compare (WSL)

Create a private copy of the workspace as shown in dk-match. Set `submitted_unit` to the worker's final C path
and `unit` to the unit's name, then copy the submission into your workspace and rebuild it.

```bash
cp "$submitted_unit" "src/$unit.c"
FCMP_DIR=build/fc python3 "$FC" "src/$unit.c" --score  # expect SCORE 0 for every candidate
```

Where `$FC` is the workspace's `fcmp.py` (CT2 `tools/fcmp.py`, CT1 `tools/common/fcmp.py`).

## 2. Pools and runtime helpers

Run the gate from the repo root: `python3 -I tools/shcmatch/matched.py check <game> "$submitted_unit" <fn> ...`.
It needs MATCH and SCORE 0, every C address in Sega's pool, and the same SHC runtime helpers by name (fcmp masks
call targets: a char struct copy calls `_slow_mvn` and still prints MATCH against Sega's `_quick_mvn`).
Then compare each literal load with Sega's value at that use (`shdis.py --func`); the gate only tests membership.
After harvest, `python3 -I tools/shcmatch/matched.py verify <game>` must pass on the saved sources.

## 3. Exact bytes

For CT1 units with a manifest in `tools/shcmatch/exact/ct1/`: `python3 -I -B tools/shcmatch/verify_ct1_unit.py <manifest>`.
Confirm the manifest builds the saved source being reviewed. For another unit, record a recipe that links that
source at its retail addresses and compares each claimed range directly with the pinned executable. Record the
start, end and byte count for every range. Include instructions, pools and padding. Only a passing unmasked
comparison earns **EXACT**. If a unit only passes the candidate checks, save it as **CANDIDATE**.

## 4. Nothing else changed

Diff the worker's unit against `$SHCWORK/units-<game>/<unit>.c`. Only the claimed functions and the types or
prototypes they need may differ. Every other function of the unit scores no worse than before.

## 5. Source rules

- No retail bytes: no byte arrays copied from the exe, no `.incbin`, no long hex tables that mirror code.
- No inline asm in place of C. Allowed only for parts that were assembly in the original (see `AGENTS.md`), tagged with `/* ASM: ... */`.
- No change to `fcmp.py`, `matched.py`, scoring, or flags outside the unit's `@unit` header.

## 6. Ledger

The function has ledger lines for its tries, with `candidate` for the worker's best result. Older waves used `match`
for this status. Require a ledger line before accepting a result.

## Verdict

```
<game> <unit>: CANDIDATE | EXACT (<verified ranges and byte count>) | REJECTED (<reason>)
Commands run: <list>
```

Anything going into a public release gets two checkers who do not see each other's verdict.
