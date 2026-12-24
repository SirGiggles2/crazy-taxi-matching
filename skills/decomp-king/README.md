# Decomp King: skills for byte-matching the Crazy Taxi decomps

These skills turn CT1 and CT2 US into matching decomps: the original code, C where it was C and assembly where it was assembly,
that Sega's own tools build into the exact same bytes.
They work for Codex and Claude. Each skill is one folder with a `SKILL.md` (and `agents/openai.yaml` for Codex).

Start with **dk-lead**. It runs a wave and calls the others.

| Skill | Who uses it | Job |
|---|---|---|
| [dk-lead](dk-lead/SKILL.md) | lead | Run a wave: triage, hand out units, check, harvest, commit, report |
| [dk-setup](dk-setup/SKILL.md) | everyone, once per machine | Toolchain, workspace, Ghidra, and a smoke test that must pass |
| [dk-triage](dk-triage/SKILL.md) | lead | Pick the next work by expected matches per hour; claims so workers never collide |
| [dk-ghidra](dk-ghidra/SKILL.md) | worker | Get Ghidra's C as a first draft and read it correctly |
| [dk-match](dk-match/SKILL.md) | worker | Match one unit or function: the try loop, stop rule, deliverables |
| [dk-idioms](dk-idioms/SKILL.md) | worker | Every C idiom that moved SHC output, plus the open problems not to burn tries on |
| [dk-pools](dk-pools/SKILL.md) | worker, lead | Literal pools and addresses: what `fcmp` cannot see |
| [dk-sweeps](dk-sweeps/SKILL.md) | lead | Mechanical fixes over many functions at once (struct copies, tail calls, pools, flags) |
| [dk-check](dk-check/SKILL.md) | checker (never the worker) | Independent proof before anything counts |
| [dk-harvest](dk-harvest/SKILL.md) | lead | Save the match, log it, grow the idiom list |

## Install

- In this repo, nothing to install: `AGENTS.md` points here, and an agent can read the files directly.
- Codex skill picker: copy or link each `dk-*` folder into `~/.codex/skills/` (the owner does this).
- Claude Code skill picker: copy or link each `dk-*` folder into `.claude/skills/`.

## Rules every skill follows

- **Never guess.** Every address, size, flag, register or value comes from a probe: `shdis.py`, the binary, `fcmp`, Ghidra
  plus the asm. Cite it.
- **Candidate** means `fcmp` scores zero and the pool address check passes. Use this to pick and save work.
- **Exact** means an independent rebuild of the saved source produces identical unmasked bytes at their retail
  addresses. Compare the whole claimed range, including pools and padding. Count only these bytes toward 100%.
  CT1 has examples in `tools/shcmatch/exact/ct1/` and `tools/shcmatch/README.md`.
- **Never copy retail bytes into source** (no byte arrays, no `.incbin` of the exe). Hand asm is allowed only when tagged,
  written from our own listing.
- **One worker per unit.** Claim it first (dk-triage).
- **One lead per game and `SHCWORK`.** Only that lead refreshes shared tables, runs sweeps, and harvests.
  Use a separate `SHCWORK` for a second wave in the same game. Workers and checkers build in private copies.
- **The worker never checks its own work.** dk-check runs in a different agent.
- **Log every try** to the ledger (dk-match). Nothing learned is thrown away.
- Commit locally in this repo, never push. `ct2-us/` is its own repo. Clean scratch copies when done.
- Plain short sentences in docs. Record the owner's test results only in their own words.

## Where things live

| What | Where |
|---|---|
| Matching tools | `tools/shcmatch/` (README there), `ct2-us/tools/fcmp.py`, `shdis.py`, `permute.py` |
| Ghidra | `tools-ext/ghidra_12.2_PUBLIC` (git-ignored), driver `tools/ghidra/decomp.py` |
| Work folder (WSL) | `$SHCWORK`, default `~/shcmatch-work`: `ws-<game>/` workspaces, `units-<game>/grp_N.c`, score tables |
| Struct-copy list | `tools/shcmatch/qmvnscan.py` (dk-sweeps A) |
| Saved candidates | `tools/shcmatch/matched/<game>/<function>.c` + `index.tsv` |
| Exact CT1 units | `tools/shcmatch/exact/ct1/*.json`, checked by `verify_ct1_unit.py` |
| Ledger | `tools/shcmatch/ledger/<game>.jsonl` (append only) |
| Findings | `docs/findings/matching-*.md`, `docs/findings/ghidra-pilot.md` |

## CT2 table note

`ct2-us/functions.txt` holds **US** addresses since `856de53`. `workspace.sh` uses that table for `ws-ct2`.
The side proof keeps `functions-eu.txt` for the European names and addresses. `symbols.txt` still has European
addresses. Check each imported address against the US retail pool before linking a unit.
The US struct-copy helpers are `0c0804c8` `_quick_evn_mvn`, `0c080544` `_quick_mvn`, `0c080600`
`_quick_odd_mvn` and `0c080674` `_slow_mvn`. The US CT2 block `0C0804C8-0C0806AC` (484 bytes) matches CT1's
helper block byte for byte (2026-12-10).

## Gaps (tools not built yet, ranked)

The [SHC debugger](../../tools/shcdbg/README.md) now runs under wibo. Use it to trace register picks and where SHC
places constants. The [matching plan](../../docs/findings/matching-decomp-plan.md#modern-shc-pilot) describes the
separate modern SHC pilot.

1. **Byte map**: one table covering all of `1ST_READ.BIN` (code, pool, data, padding). Until it exists, add up only
   independently proved, non-overlapping ranges and report that total as verified coverage.
2. **Ghidra export for every retail function**. `ALL` exports the supplied function table, which still has gaps.
3. **CT1 units that do not compile**: 51 of 75 group units fail to compile, on parameter and type clashes (`unitres-ct1.tsv`).
4. **Units in Sega's real file order**: the pool-register choice depends on it (dk-idioms, Open). File boundaries
   now come from `tools/shcmatch/poolgroups.py` (shared literal pools: CT1 424 groups, 1893 of 2312 functions; CT2
   596 groups, 2667 of 3276). Not built yet: merging them with `groups.py`'s bsr groups into units.
