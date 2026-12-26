# Verified progress

Run this in a Linux or WSL clone after a merge. Supply both US images as you would for `start.sh`.

```bash
git fetch origin main
python3 -I tools/shcmatch/progress.py /path/to/ct1/1ST_READ.BIN /path/to/ct2/1ST_READ.BIN --live
```

The report uses the fetched `origin/main` commit. It exports that revision into a fresh temporary directory, copies cached compiler downloads when available and runs its `start.sh`. Both builds must pass. The byte counts must agree with the exported `ct2exact.py`, which excludes code kept with `+asmfunc`. The temporary folder is removed when the run finishes. Keep the independent review before merging.

## Reading the report

- The table gives verified exact bytes. The report also prints remaining bytes. The category split uses the game and SDK labels in `docs/findings/shared-code.tsv`. Conflicting labels, unmapped bytes and separate data count as unknown. All three categories add up to each game's exact count.
- Daily changes compare the last recorded revisions for adjacent UTC commit dates. The first date and gaps are unknown. Rebuilding the same revision adds no extra bytes. Keep the same history file across runs. The report rejects a rollback or unrelated history.
- `--live` checks GitHub for worker leases, claim issues and open PR ranges. It confirms the fetched commit still matches GitHub before saving. A GitHub read failure stops the refresh. Omit the flag to use the fetched revision without checking the live board. Active claims then show as unknown.

## Refresh the local files

Append `--write` to the command above to update these files after verification. The checkout's game trees and queue inputs must still agree with the fetched main commit.

- `build/progress/history.json` stores counts by commit. Use `--history PATH` to keep this file elsewhere.
- `README.md` gets a new totals table. Text outside the table stays intact.
- `docs/findings/open-queue.tsv` lists the coordinator's candidates for the merged commit. This generated view keeps the two input queues intact. It excludes permanent blocks and leaves live reservations to the board. Check `team.py free ct1` and claim a range before working.

Add `--handoff /path/to/docs/HANDOFF.md` with `--write` to refresh the marked section under the local Live status heading. Existing notes stay in place. The command makes no commits or GitHub writes. Review the local changes before committing documentation. Keep disc files and history local.

Run the offline tests with `python3 -I tools/shcmatch/test_progress.py`.
