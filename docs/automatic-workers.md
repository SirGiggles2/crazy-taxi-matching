# Automatic matching workers

Run in Linux or WSL from a clean clone. Use the normal [setup](../README.md) first. Each worker needs Git identity settings, the coordinator and a signed-in GitHub CLI for public requests. Planning and tests work offline.

## Preview after a merge

Refresh the checkout to current main and rerun the preview. It scans both games, starting with CT1.

```bash
python3 -I tools/shcmatch/auto_worker.py --game both --limit 12
```

Each row shows the range, proposed source and reason. An eligible draft needs a whole partial file or a matching donor in the other game. The worker reads the same shared-code table as shared.py. It skips reserved, covered and locked ranges. Real claims and PR holds are checked by the coordinator. A preview cannot reserve work.

Priority stays ready, shared, then regular queue. Within each group, prior linked bytes per recorded attempt for the same game, lane and draft type break ties. Ties retain queue order. This is a scheduling hint. The [verified report](progress.md) alone tracks merged progress.

## Dispatch

The next command **posts public claims, renewals and releases**. Run only when authorized, after the tools have landed on main. It defaults to one file, one worker and 25 rewrite compiles. Use a unique name for each running group.

```bash
python3 -I tools/shcmatch/auto_worker.py --dispatch taxi-local --game ct1
```

Once a pilot passes review, add `--workers 2 --limit 4 --game both` in place of `--game ct1`. The limits are eight workers, 32 jobs and 1,000 rewrite compiles per job. Link checks and full verification builds have separate timeouts. A lane moves on after a failed attempt or a busy range. It stops when it has a review commit. A new invocation scans again. No background service is installed.

Each grant creates a separate branch and checkout. The worker checks the lease during compilation and before committing. It requests renewal after 14 minutes. Loss of ownership or a changed main stops work. Recheck with `python3 -I tools/shcmatch/team.py status taxi-local-1`. On interruption, rerun with the same settings and worker name. The worker preserves interrupted files, rechecks ownership and starts from clean source. Inspect any interrupted commit before proceeding. Follow [coordinator recovery](coordinator.md) for expired leases or unanswered requests.

## Review a result

Look in the printed job directory under `~/.local/state/crazy-taxi/auto` or a private `--state` path. Keep it outside Git. It can contain compiler output and local game files.

- `lease.json` records the version. `result.json` records the source revision, attempts, result and any local review commit.
- `draft.err` reports uncertain addresses. `port.log` checks the entire range. A successful job must also pass `build.sh` and `ct2exact.py`. See `build.log` and `proof.log`.
- A different reviewer checks the exact commit from a clean checkout with their own files. Compare the whole executable and count verified bytes. Follow the coordinator instructions to renew during review, submit an authorized PR or release the range. The worker never pushes or merges.
- Failed jobs keep logs and the last draft when available. A repeated scan skips completed inputs. Changing the source, rules, compiler context, game tables, budget or search mode can make a job eligible again.

## Sort first

`--sort-first` replaces the even search by `sortfirst.py`: leave functions alone that agree, put empty stand-ins behind the unit for functions of the same Sega file, then search what is left, the nearest function first. It works on one file without the worker too:

```bash
python3 -W ignore tools/shcmatch/sortfirst.py ct1 ct1-us/src/FILE.c -o best.c --budget 100
```

Measured on 2026-12-26 with 100 compiles per file, against the even search:

- Solved functions cut out of their files (84 in 36 files): 40 solved. The even search solved 1, and 1 when it only got the open functions.
- 58 functions that were open in linked units, three seeds: 0, 2 and 2 solved. The even search solved 0, 0 and 0, and 0, 2 and 2 when it only got the open functions.
- Whole path (search, link check, build) on `ct1_0c05a4cc.c` and `ct2_0c073300.c` with their hand-made stand-ins removed: MATCH for both, none with the even search.

The first set favours the file setup, because each function was cut out on purpose. On the open functions the file setup solved nothing: the gain there comes from not spending tries on functions that agree. The worker still skips files with `+asmfunc`, so run `sortfirst.py` on those yourself.

## Compare learning with the default

Use `--guided` to try previous successful rewrites earlier. Without it workers record results and use the original ordering. The log separates games and compiler inputs and stores fingerprints and outcomes. A failed compile and a lost operation are separate results.

For a fair test, run reword.py on the same claimed, unlocked draft twice with `-j 1 --max-compiles 25 --seed 1`. Give each run a private copy of the same history with `--history PATH`. Add `--baseline` to one run. Keep the test function out of the training history. Compare linked matches and bytes, recording actual tries if either run stops early. Keep guidance optional until it wins on unseen files. Never use the locked final exam for tuning.

The standalone rule sweep also takes `--game ct1` or `--game ct2` in learn/runner.py and learn/versus.py. Use a fresh tag for each sweep. These searches produce suggestions for review.

## Stop or roll back

Stop dispatching to return to manual claims. Use the board to release outstanding work. Omit `--guided` to turn off learned preferences. Report refreshes are separate from the worker and require `--write` to edit local files.

## Local validation on c872422

The real CT1 and CT2 builds both printed MATCH. Replaying nlScaleUnitVector from each game into the other reproduced 64 bytes in each direction. These were previously credited bytes. The public coordinator was simulated in tests.

All 31 live learning tests passed with the US images and SHC. The original assertion in Flow.test_every_proven_function_judges_as_zero remains unchanged. Four linked functions needed correct instruction boundaries. Five scores came from unlinked Partial drafts and four from helper bodies omitted by +tail. Only the compiler copy now gets a temporary @unit header.

The probes used the WSL workspace from workspace.sh and the listing in build/fc/u.s generated by fcmp.py. In CT2, functions.txt puts the next entries at 0C0200F8 and 0C05748E, before the reported sizes end. The listing for nlMvObjPutUseViewMatrix ends at the private label for nlMvObjPutSub. FUN_0c04b4c4 uses a bounded word switch. The scorer now follows its cases and retains the fallback for unknown indirect jumps.

After changing fcmp.py, regenerate both local workspaces before running the live suite.

```bash
bash tools/shcmatch/workspace.sh ct1
bash tools/shcmatch/workspace.sh ct2
python3 tools/shcmatch/learn/test_learn.py
```
