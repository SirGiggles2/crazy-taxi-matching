---
name: dk-harvest
description: Save checked Crazy Taxi candidates and exact unit proof, rebuild the saved sources, record the result and idioms, and update the handoff. Use at the end of each wave.
---

# dk-harvest: keep what was learned

## 1. Save the match

Write a collect index with the function, worker C file full path, unit and note, separated by tabs. Set `index` to its path and run:

```bash
python3 -I tools/shcmatch/matched.py collect ct1 "$index"   # use ct2 for a CT2 set
python3 -I tools/shcmatch/matched.py verify ct1             # same game, all saved candidates
```

When a worker changed code outside the submitted functions (types, externs, prototypes, the `@unit` header),
collect saves the whole unit as `tools/shcmatch/matched/<game>/units/<unit>.c`; verify builds on it. Later work
on that unit must start from the saved unit (dk-match section 1). Collect refuses a file that changed outside code
but lost or changed an earlier saved function: the worker rebases and resubmits. A failing verify blocks harvest.
**EXACT** also needs its saved source, link recipe and unmasked comparison from dk-check.

## 2. Ledger

The worker logged every try. Add a closing line per function with `"agent": "harvest"`, the idiom tag and
`"result": "candidate"`, `"result": "exact"`, or `"result": "open"`. For exact work, include the proof path.
Keep earlier ledger lines as historical results.

## 3. Idioms

A new trick goes into dk-idioms under the right section, in the same form: the C before and after, what it changed in
the asm, the function that showed it, the wave. When the ledger shows an idiom matched in 3 or more functions:
- mark it "(seen N)" in dk-idioms;
- add it as a rewrite to the permuters: `ct2-us/tools/permute.py` (CT2) and
  `crazy-taxi-decomp/tools/7-reduction/permute.py` (CT1). Both are separate repos: commit in each.

A problem that blocked 2 or more workers goes under Open with the probe that showed it.

## 4. Findings and handoff

- Add a wave section to the current findings doc (`docs/findings/matching-*.md`): matched, not matched with reasons,
  new idioms, open problems. Plain short sentences.
- One line in `docs/HANDOFF.md` Live status: totals per game.

## 5. Commit (local, never push)

Saved matches, ledger, skill updates, findings. Then remove worker copies and claims for finished units.
