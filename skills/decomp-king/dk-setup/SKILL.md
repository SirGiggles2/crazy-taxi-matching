---
name: dk-setup
description: Set up and verify the Crazy Taxi matching toolchain on this machine (WSL, Hitachi SHC releases through wibo, the shcmatch workspaces, Ghidra headless) and run the smoke test. Use once per machine, or whenever a matching tool fails in a way that looks like setup.
---

# dk-setup: toolchain and smoke test

All matching commands run in **WSL** from the repo root (`/path/to/crazy-taxi-matching`). Python tools run with `python3 -I`.
Ghidra runs on Windows.

## 1. SHC compilers and wibo

```bash
bash tools/shcmatch/fetch.sh          # downloads SHC releases and wibo into $SHCWORK, checks tools/shcmatch/SHA256SUMS
```

Expect `$SHCWORK/hyb/shc-v5.1r03` and `$SHCWORK/wibo`. SHC 5.1r03 is the default release for both games
(`docs/findings/matching-decomp-plan.md`, step 2). `$SHCWORK` defaults to `~/shcmatch-work`.

## 2. Workspaces

```bash
export SHCWORK=~/shcmatch-work           # not set by default; the tools fall back to this path, the skills use the variable
bash tools/shcmatch/workspace.sh ct1     # $SHCWORK/ws-ct1: our C, US exe, US function table
bash tools/shcmatch/sweep.sh ct1          # per-file results (res-ct1/*.fn.tsv); mkunit needs them
bash tools/shcmatch/score.sh ct1          # score-ct1-shc-v5.1r03.tsv
python3 -I tools/shcmatch/groups.py ct1   # source-file groups from bsr links
python3 -I tools/shcmatch/mkunit.py ct1   # $SHCWORK/units-ct1/grp_N.c
bash tools/shcmatch/unitsweep.sh ct1      # unitres-ct1.tsv
bash tools/shcmatch/unitscore.sh ct1      # unitscore-ct1.tsv
python3 -I tools/shcmatch/poolscan.py "$SHCWORK" ct1   # poolscan-ct1.tsv
mkdir -p "$SHCWORK/claims"                 # dk-triage claims
```

Repeat the game lines for ct2.

Rebuilding a workspace or running `mkunit.py` replaces generated sources. Save unit patches and compiler options
first. A lead runs these commands before dispatching workers, or uses a separate `SHCWORK` during another wave.

## 3. Ghidra (Windows)

Ghidra 12.2 is unpacked in `tools-ext/ghidra_12.2_PUBLIC` (git-ignored). If missing: download
`ghidra_12.2_PUBLIC_20261016.zip` from the NationalSecurityAgency/ghidra GitHub release, check SHA-256
`2c2cd776db3c1f6a097ba418922378ac3649cadd5e844a6f5f088ae628a7be67`, unzip into `tools-ext/`. Java 21 or newer.
`tools/ghidra/decomp.py` keeps Ghidra's settings in `build/ghidra-home/` (AppData breaks it here; see
`docs/findings/ghidra-pilot.md`).

## 4. Smoke test (must pass)

```bash
bash skills/decomp-king/dk-setup/smoke.sh
```

It compiles `smoke_ct1.c` (four functions from the Ghidra pilot) in a scratch copy of `ws-ct1` and expects
`GetLightVector`, `pfAddChar`, `CopyBackupBuffer`, `End_Time_Count` to print `MATCH`, and `CourseTableGet` to differ.
It checks the four candidates' pool addresses against retail, checks that a deliberately wrong address is rejected,
and rebuilds the palette unit at its retail addresses for an unmasked byte comparison.
It prints `SMOKE PASS` or `SMOKE FAIL`, and deletes its scratch copy.

If it fails: check `$SHCWORK/hyb/shc-v5.1r03` exists, `ws-ct1` was rebuilt, and the CT1 exe hash in `ct1us/build_us.py`
(`ORIG_SHA256`) matches `crazy-taxi-decomp/us_1ST_READ.BIN`.
