---
name: dk-triage
description: Choose the next Crazy Taxi functions or units to match, ranked by expected matches per hour, and manage claims so parallel workers never take the same unit. Use when building a work queue for a matching wave or when a worker needs its next unit.
---

# dk-triage: what to match next

## Inputs (all in `$SHCWORK`, WSL)

| File | Columns | Made by |
|---|---|---|
| `score-<game>-shc-v5.1r03.tsv` | file, function, score (instructions not in common; 0 = match) | `tools/shcmatch/score.sh` |
| `unitres-<game>.tsv` | unit, function, MATCH/differs, or unit FAIL error | `tools/shcmatch/unitsweep.sh` |
| `unitscore-<game>.tsv` | unit, function, score, our bytes, original bytes | `tools/shcmatch/unitscore.sh` |
| `poolscan-<game>.tsv` | unit, function, score, DIFF/same/NOFUNC, C-only and Sega-only addresses | `tools/shcmatch/poolscan.py` |
| `ws-<game>/functions.txt` | `F <addr> <size> <name>` | `tools/shcmatch/workspace.sh` |
| `tools/shcmatch/matched/<game>/index.tsv` (repo) | function, unit, note | saved candidates to include in unit proofs |
| `tools/shcmatch/ledger/<game>.jsonl` (repo) | every past try | read before re-trying anything |

Refresh the score tables after any sweep or new matches; stale scores send workers to done work.
For CT1, `unitscore-ct1.tsv` and `poolscan-ct1.tsv` may not exist yet: build them with dk-setup step 2.

## Check the edges before assigning

The queue's start and end are guesses. For each file check, with `shdis.py`:
- **Code the table misses**: add up the sizes in `functions.txt`. If much of the range is not covered, there are unnamed functions in it
  (0C076A20 listed 1 function; it holds at least 6 and runs past its listed end).
- **Pools across the edge**: a `mov.l @(disp,pc)` that lands after the end, or one from before the start that lands inside, means the
  real file is longer. Give the worker the bigger range.

- Follow the code when you look for such loads. A plain scan also decodes pool data as `mov.l` and raises false alarms: the "5 loads past the end" of
  0C074EB0 were data. 0C076A20, 0C074670 and 0C070E30 did have a wrong edge, and all four files had functions missing from the table (2026-12-22).
- **Look for hand-written assembly inside the range** (`fschg`, `pref` between `ftrv`). C cannot make it, and SHC emits a `bra` only to a function in the same
  file, so such a file cannot match from C alone (0C075580, called from 0C074E20). The owner decided on 2026-12-23: a part that was assembly in the original is written as
  tagged inline assembly (`AGENTS.md`). Port the whole file, with the assembly in its original place.

## Pick by bytes, not by count

Most open bytes are in files of 2,000 to 8,000 bytes (56%, 2026-12-22); files under 600 bytes hold 9%. Prefer files of 1,500 to
4,500 bytes made of many small functions, with no function over about 700 bytes, and with most of their bytes alike in the other game
(`docs/findings/shared-code.tsv`): one solution then pays twice. A file counts only when every function in it is exact.

## Ranking (highest first)

1. **Whole units close to an exact proof**. Use saved candidates and prioritize units that can verify the most bytes.
   Before assigning one, check where its direct `bsr` calls and PC-relative literal loads land. If neighboring
   code shares its constant pool, check the larger unit boundary first. CT1 collision trial
   `python3 -I tools/shcmatch/poolgroups.py <game>` lists every run of functions that share a pool, so share a Sega
   file, in address order (`$SHCWORK/poolgroups-<game>.tsv`).
2. **Mechanical batches** (dk-sweeps): struct copies, wrong pool addresses, tail calls with a dead push.
3. **Near misses in a compiling unit**: score 1 to 4. Batch 1 found 8 candidates out of 10 at this range.
4. **Neighbours of matched or exact units**: same compiler flags are likely. Exact CT1 units: `tools/shcmatch/exact/ct1/`.
5. **Small leaf functions** (no calls), by size from `functions.txt`.
6. Everything else, smallest first.

**Skip** unless there is a new idea: functions whose only difference is the pool register of a store or load to a fixed
address (dk-idioms, Open), and anything the ledger marks `open` twice.

**Units that fail to compile** (`FAIL` rows) are their own task: fix the unit's types and prototypes first
(`tools/shcmatch/protoconf.py` lists prototype conflicts). Give one worker the whole unit.

## The queue

Write `$SHCWORK/queue-<game>.tsv`: `rank  unit  function(s)  start score  reason`. One row per unit for whole-unit work.

## Claims (no two workers on one unit)

```bash
W=${SHCWORK:-$HOME/shcmatch-work}; mkdir -p "$W/claims"
mkdir "$W/claims/<game>-<unit>" 2>/dev/null && echo "<agent> $(date -Is)" > "$W/claims/<game>-<unit>/owner" || echo TAKEN
```

The second `mkdir` (no `-p`) is atomic, so this is safe with many workers. The lead removes the claim when the unit is harvested or given up.
A claim older than a day with no ledger entries is stale: the lead may remove it.
