---
name: dk-lead
description: Run a matching wave for the Crazy Taxi decomps (CT1 or CT2 US, Hitachi SHC). Picks units, hands them to parallel workers, gets each result independently checked, saves and logs matches, commits, and reports. Use when starting or continuing byte-matching work, or when asked to run workers on the decomp.
---

# dk-lead: run a matching wave

You coordinate. Workers match, checkers prove, you keep score. Read `skills/decomp-king/README.md` first.

Set `W` to `SHCWORK` (default `~/shcmatch-work`) and `G` to the game. Create the work folder if needed, then run
`mkdir "$W/lead-$G"` before changing shared files. If the claim exists, use a different `SHCWORK` or wait for it to
be released. At the end remove only the claim your wave created.

## Before the first wave on a machine

Run **dk-setup**. Its smoke test must pass. If it fails, stop and fix setup; do not hand out work.

## The wave

1. **Goal, in numbers.** Write down the game, worker count, tries per function (default 25), and target. Track
   new candidates for triage and newly verified exact bytes for progress to 100%.
2. **Triage** (dk-triage). Build the queue. Prefer whole units; to get exact bytes, target whole pool groups
   (`tools/shcmatch/poolgroups.py`), since a function that shares a pool can only be proved with its group. Skip anything listed under Open in dk-idioms unless
   the worker has a new idea for it.
3. **Sweeps first** (dk-sweeps). If a mechanical fix applies to many functions (struct copies, pools), run it before
   handing out hand work. It is cheaper.
4. **Hand out.** Follow docs/coordination.md for public claims before assigning work.
   A local mkdir only coordinates workers on this machine. Give each worker a verified issue number.
   One unit per worker. Each worker claims its unit, then follows dk-match. Give each worker the prompt
   below, filled in.
5. **Check.** A different agent runs dk-check for each result and records whether it is a candidate or exact.
6. **Harvest** (dk-harvest). Save, log, add new idioms.
7. **Improve the skills** (the owner's standing rule, 2026-12-10). For every blocker or miss in this wave, first search
   what the project already knows (`crazy-taxi-decomp/docs/`, `ct2-us/docs/`, `docs/findings/`, `AGENTS.md` files):
   wave 8 lost hours on a `nop` that `crazy-taxi-decomp/docs/engine.md` already explained (`-extra=a=400`). Then put
   the fix into the skill that should have caught it (rule, tool or check), not only into a findings note.
8. **Commit** (local only, never push): saved matches, ledger, idiom updates, findings. One commit per wave is fine.
9. **Report** to the owner (format below). Add a wave section to the current findings doc and a line to
   `docs/HANDOFF.md` Live status.
10. **Clean up.** Remove only the worker copies and claims recorded for finished units in this wave.

Save unit patches and flags before regenerating units.

## Worker prompt (fill in the brackets)

```
Use the dk-match skill (skills/decomp-king/dk-match/SKILL.md). Read dk-idioms and dk-ghidra first.
Game: [ct1|ct2]. Unit: [grp_N or file]. Functions to match: [names, with start scores].
Claim (dk-triage, Claims): W=${SHCWORK:-$HOME/shcmatch-work}; mkdir -p "$W/claims"; mkdir "$W/claims/[game]-[unit]".
If that second mkdir fails, the unit is taken: stop and say so.
Budget: [25] tries per function. Log every try to tools/shcmatch/ledger/notes/[game]-[start]-[issue]-[worker].jsonl.
Do not commit. Do not edit ct2-us/src or crazy-taxi-decomp. Create your private copy using dk-match.
Deliver: the dk-match report, with the full path of your final C file.
```

If the wave needs separate project copies, make one per worker, set the git name there, and rebuild every result from a clean clone before
it counts. `build.sh` can hang inside wibo: run it under `timeout`.

## Report to the owner

- Skill fixes made this wave (one line each).
- Wave goal and result: checked candidates out of tried and newly verified exact bytes, per game.
- New idioms (one line each), and open problems that blocked more than one worker.
- Totals: saved candidates per game and verified exact bytes across non-overlapping ranges.
- What is not done or not checked.

## Loop hygiene

- Keep the checker and scoring fixed during a wave. Change unit layout only with retail evidence and recheck the
  resulting unit with the same tools.
- If two waves in a row confirm under 20% of tries, stop and look for a missing tool or a wrong assumption
  (wrong unit grouping, wrong flags, wrong compiler release) before running a third.
- The owner decides goals. When unsure whether something counts, ask once, briefly.

## Laws (from reshaped's Sonic Adventure campaign, Kyle Mayer, 2026-10-29)

Fences, not sandboxes: workers may propose changes to their own tools and to other work, but these laws hold.
- **The lead merges all code.** Workers never commit; a checker in a different agent checks first.
- **Every experiment is recorded** (the ledger), including the ones that fail.
- **No one patches assembly after compiling.** shckit-style patches only with the owner's decision, one file at a time.
- **Never change a checker, a hash or a test to accept a mismatch.** Agents in his first attempt "would invent new
  hacks to fake a match"; a changed checker is reviewed like code.
- **Tiger team for a stuck file.** When a file blocks progress after two waves, run a research-only team: read every
  ledger line, note and session on it, compile nothing, and come back with experiments. That is how his hardest file
  (njModel.c, 16 of 87 functions after 100+ hours) was solved.
- **Goalie.** After each wave, delete what nobody needs: stale scratch, unused tools, duplicate notes.
