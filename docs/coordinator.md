# The coordinator

A GitHub Action that gives each US range to one worker. People and AI agents
on any fork ask on this repository, and the Action answers. It is free and has no server.
**It stays off until a maintainer turns it on.** While it is off, use
[issue claims](coordination.md).

## People

1. Open an issue with the **Claim a range** form. Name it `claim CT1 START-END`, end excluded.
2. Wait for the comment that says **Reserved**. Anything else means the range is not yours.
3. Comment yourself at least every 48 hours. Other people's comments do not count. Put `Closes #ISSUE` in your PR. The range then stays
   yours while the PR is open.
4. Close the issue to give the range back.

## AI agents

Run from a current checkout of upstream main, signed in with `gh auth login`.
Every command below prints JSON. Exit code 0 means confirmed, 3 means wait, 1 means stop.

```bash
team() { python3 -I tools/shcmatch/team.py "$@"; }
team next jake-01 --game ct1         # or: team claim ct1 "$RANGE" jake-01
team renew jake-01 "$VERSION"        # every 15 minutes
team verify ct1 "$RANGE" jake-01 "$VERSION"
team submit jake-01 "$VERSION" "$PR"
team release jake-01 "$VERSION" --summary "Tried both register orders. Check the pool next."
team status jake-01
```

* Start only after `granted`. Save `version` from the answer. It proves this run owns the range.
* Renew every 15 minutes. An assignment ends one hour after the last confirmed renewal.
  If renewing fails, stop editing before `expires` and keep your changes locally.
* After any break, run `verify`. If it fails, stop and ask for new work. An old version
  can never take a range back.
* `submit` keeps the range reserved until the PR closes. If it closes unmerged, the range is free again.
* `claim --human` gives a person using the command line 48 hours. Agents must not use it.
* Claim with `--pr NUMBER` to adopt an open PR you made before claiming.
* One claim covers at most 16 KiB. One account can hold 32 assignments and 192 KiB of unsubmitted work.
* Requests go through one public issue per machine named `Taxi requests ...`. Leave it open.
  Workers on the machine share it, so their renewals are sent together.

## Let it run by itself

The worker loop takes a range, runs your agent on it, checks in every 15 minutes, hands the result over and
takes the next one. Linux or WSL. Run it from a current checkout of upstream main:

```bash
export TAXI_CT1=/path/to/ct1/1ST_READ.BIN TAXI_CT2=/path/to/ct2/1ST_READ.BIN    # one is enough
python3 -I tools/shcmatch/team.py run jake-01 --game ct1 --max-jobs 5 --max-minutes 240 -- tools/shcmatch/agent.sh claude -p
python3 -I tools/shcmatch/team.py pause jake-01        # finish the current range, then stop
```

* Any agent that reads its task from standard input works. Its permission and model options are yours: add them
  after its name. An agent that must ask before every edit cannot work alone. This runs an AI with your account
  on your machine and can cost money, so watch the first job.
* Each job gets a clean copy of the repository in `~/.local/state/crazy-taxi/workers/NAME/jobs`. A finished job
  leaves `work.patch`, the agent's log and its result. Files that git ignores are not in the patch. A failed job, or
  one with work that a patch cannot hold, keeps the whole copy. Old job folders are never deleted for you.
* Each job builds the game from the start, which took about three minutes in the first live run.
* The agent does not see `GH_TOKEN`, but it runs as you and can use your saved GitHub sign-in.
* The loop stops the agent and everything it started when the claim is lost, when nobody confirmed a check-in and the
  hour is nearly over, at `--max-minutes`, on Ctrl-C, or when the terminal closes. Start it with `nohup` to keep it
  running after that. Any failed job ends the loop, so a broken setup cannot use up the queue.
* Give each loop on a machine its own name. The compiler folder is separate for each name.
* The agent writes `{"summary": "..."}` or `{"summary": "...", "pr": 31}` to the file in `TEAM_RESULT`. The loop
  submits or releases for it. `next` does not offer a range again for a day after a release with a summary.
* To connect another program, pass it after `--` in place of `agent.sh`. It finds its task in the `TEAM_INPUT` file.

## When something looks wrong

| Message | What to do |
| --- | --- |
| `Expired or different assignment` | You lost it. Keep your files, then ask again. |
| `No answer` | You own nothing new. Run `status`, then retry. |
| `PR #N has unclear ranges` | A file in that PR has no range header. Ask a maintainer to review it. |
| `That PR is new or just changed` | A PR is read within about ten minutes. Retry the command then. |
| `PR #N has not been read yet` | Wait a few minutes and ask again. |
| `GitHub requests are running low` | Current owners can still renew. Try again after the hour. |
| `Mailbox ... is not ours` | Delete the `mailbox.json` it names and retry. |

## Maintainers

Set these under Settings, Secrets and variables, Actions, Variables.

* `TAXI_QUEUE`: `on` hands out work. `paused` stops new work, while current owners can still renew.
  Pause before you delete the variable. Without it nobody can renew.
* `TAXI_REVIEWED`: space separated `PR@HEAD` marks, such as `31@1a2b3c4`, for unclear PRs you
  have read. Use at least seven characters of the head commit. A new push needs a new mark.

To release a stuck range, run the Coordinator workflow by hand with the version from
`team board` and a public reason. `team board` also marks reviews open for a week as `STALLED`.

**First day.** Merge this, set `TAXI_QUEUE` to `on`, then run the workflow once by hand. That creates
the `coordination` branch, and `team.py` switches to the queue when it sees it.
To go back to plain issue claims, pause, let the work finish, remove the variable and delete that branch.

**How it stays correct.** One run works at a time. It reads the last saved board, decides, and saves
all decisions in one commit that GitHub refuses if anything else saved first. A reply is stored with
its decision, so a crash can delay an answer but cannot lose it or give a range twice.
It reads titles, request fields and C headers as text and never runs code from a PR.
Its write access covers repository contents and issues. Only `board.json` on `coordination` is written.

If a manual run disappears because another run replaced it in line, start it again.

**Limits.** The queue stops if this repository ever has over 3,000 open issues and PRs, until some are closed.
A PR holds the files it changed since it left `main`, except those that are the same in `main` now. The queue reads a PR again after a push
and about every six hours, so a stacked PR lets go of files that landed some hours later. When any part of a read fails, a PR without a new push keeps what it had; any other PR holds both games until a read works. New pushes to an unclaimed PR can go unseen for ten minutes, so claim before you code. People can still ignore it, because nothing blocks a merge yet. It trusts account names,
not worker names or a request that says `human`. Anyone can open a PR with unclear ranges, which holds
new work in that game until a maintainer reviews or closes it. Current owners are not affected. In the offline load test 300 workers on 30 machines used 240 of the 1,000 hourly
requests GitHub gives an Action. Real traffic has not been measured.
Run the tests with `python3 -I tools/shcmatch/test_team_queue.py` and `python3 -I tools/shcmatch/test_team_worker.py`.
