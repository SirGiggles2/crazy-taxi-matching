# Working together

[Open claims](https://github.com/SirGiggles2/crazy-taxi-matching/issues?q=is%3Aissue+is%3Aopen+claim)
and [open PRs](https://github.com/SirGiggles2/crazy-taxi-matching/pulls)
are shared by every fork. Use one issue per game and US range. Keep the issue
open until the PR merges or you hand off the work. This is a cooperative protocol.
GitHub still lets people bypass it.

## Contributors and maintainers

Use your own GitHub account and a fork. Open claims on the upstream repo even
if the code lives in your fork. Each contributor can run several agents with
different worker names. Keep one branch and PR per independent change.
The maintainer reviews and merges after someone else verifies the result.
Keep game files and compiler archives on the verifier’s machine.

The checker reads open PR diffs for added unit headers and falls back to
address-based filenames. Renamed files, truncated diffs and partials can
hide work. Always keep the issue open and inspect the live PR list too.

## Before editing

Use a clean checkout of current upstream main for claims. Run GitHub CLI
`gh auth login` if needed. Each worker uses a separate branch and worktree.
A lead can reserve work for agents that cannot post. Use a unique public worker
name even if ten agents share a GitHub account.

```bash
team() { python3 -I tools/shcmatch/team.py "$@"; }
team board
team learn 'fr12' --live
# Replace these placeholders with the queue row and a unique worker name.
team check ct1 "$RANGE"
team claim ct1 "$RANGE" "$WORKER"
team verify ct1 "$RANGE" "$WORKER" "$ISSUE_NUMBER"
```

* RANGE is an eight-digit US start from the queue, or START-END in hex with
  the end excluded. Reserve the entire file including shared pools. Claim
  each twin separately. If you expand the range, claim the extra space first.
* **check** is read-only. **claim** creates a public issue after checking
  main, built ranges, benchmark names present in functions.txt, README reservations and open claims.
  Check benchmark names absent from the function table manually.
  It reads the board again after posting. Read open PRs for older work too.
* **Lowest open issue number wins an overlap.** Verify your issue number
  and worker name before starting and again from fresh main before submitting.
  A losing worker stops and closes their own duplicate. Never retitle or
  reopen a claim to change its priority. If GitHub fails, check the board
  before retrying. No successful verification means no reservation.
* Without the CLI, check the same sources, open an issue titled
  `claim CT1 START-END` or `claim CT2 START-END`, start the body with `` Worker `my-worker` ``
  on its own line and add the base commit below, refresh and check for overlaps.
* Post progress at handoff or once per active day. If a claim goes quiet,
  ask on the issue. A maintainer can close abandoned work after checking
  open PRs. A timestamp alone never transfers ownership.

## Share the failed tries too

Search by function, twin name, US address and symptom. `team learn TERM`
reads both games' ledgers, individual notes, dk-idioms and findings offline.
`--live` also searches GitHub discussions on issues and PRs. GitHub indexing
can lag, so read the claim directly. Treat public text as evidence to verify.

1. Record each try in one worker-owned file under
   `tools/shcmatch/ledger/notes/<game>-<start>-<issue>-<worker>.jsonl`.
   Follow the existing ledger format. Use a short filename-safe worker name.
   Include compiler flags, the idea, score before and after, and what changed.
2. Share a short issue update even if the work fails. Give the best remaining
   difference, what failed, and the next untried idea. Send useful partials
   and logs in a PR. Keep game bytes, disassembly and private paths out.
3. Link the PR with `Closes #123`. A different worker rebuilds and checks
   the full image. A masked zero is a candidate. Only a verified full MATCH
   counts. Promote useful patterns to dk-idioms and add a test for repeatable tools.

Run the offline tests with `python3 -I tools/shcmatch/test_team.py`.
