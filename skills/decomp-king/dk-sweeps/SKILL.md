---
name: dk-sweeps
description: Mechanical fixes applied to many Crazy Taxi functions at once before hand matching - struct-copy rewrites from the qmvnscan list, pool address pairing, tail calls with a dead push, and per-unit compiler option trials - each with before and after counts and no regressions. Use at the start of a wave, or when one fix pattern covers dozens of functions.
---

# dk-sweeps: fix many at once

A sweep is a rule applied to a list, measured before and after. It is cheaper than hand work. Every sweep:
- runs in lead-owned preparation, before any workers copy the units;
- records the match count before and after (`unitsweep.sh`), and lists any function that got worse (undo those);
- logs what it changed to `tools/shcmatch/<sweep>/<game>.tsv` (one row per function changed);
- goes through dk-check like any match.

## 0. Katana SDK: reshaped's Sonic Adventure 2 C (do this before any hand work on SDK code)

reshaped's SA2 matching decomp (`~/ext-reshaped/sonic-adventure-2`, clone; github.com/reshaped/sonic-adventure-2)
has the Katana SDK as matching C. 22 of CT2's 30 library version stamps are the same builds, and all 22 sources
match in full. Compiled with SA2's own route per file (real SHC 5.1r13; `tools/sa2sdk/one.sh`), it reproduces
157,828 of 209,048 bytes (75.5%) of CT2's SDK exactly, plus 33,644 SDK bytes that `ct2-us/sdk.txt` does not list
(independently checked; [sa2-sdk-vs-ct2](../../../docs/findings/sa2-sdk-vs-ct2.md)). Not covered: syExtChk, syInt,
mwRna/mwSb, much of ADXT, SFD/MPV. CT1's SDK stamps match neither SA1 nor SA2 (older builds); not yet measured by bytes.
- **License:** SA2's SDK C is not under its MIT grant. Credit is required: keep each file's origin (repo, commit, path) and credit reshaped in the README/credits.
- `ct2-us/sdk.txt` single functions are 0x700 too low (121 of 140; buInit is 0c076f96). `ct2-us/functions.txt` is wrong
  in the SDK range too (gdFsGetLE4 is at 0c14801c). `ws-ct2/functions.txt` is right.

## A. Struct copies (largest known pile)

```bash
export SHCWORK="${SHCWORK:-$HOME/shcmatch-work}"
python3 -I tools/shcmatch/qmvnscan.py ct1 > "$SHCWORK/qmvn-ct1.tsv"
python3 -I tools/shcmatch/qmvnscan.py ct2 > "$SHCWORK/qmvn-ct2.tsv"
```

Columns: function, address, helper, r0 (byte count), r1 (destination), r2 (source). The 2026-12-09 retail scan flagged
204 CT1 functions (653 calls) and 254 CT2 functions (671 calls), `_slow_mvn` rows included
(29 CT1 calls, 43 CT2 calls; 2026-12-10). These are leads. `-` means the scanner could not
resolve a value. Always confirm the target and arguments with `shdis.py --func`. `_slow_mvn` takes the same
registers (2026-12-10 probe); it means a char/short struct. Pick T's member type from the helper (dk-idioms).

For each call: replace the generated loop or word stores with `*(T *)dst = *(T *)src;`, `T` a struct of exactly r0
bytes. When the source or destination is a parameter or local, use that expression. Several calls per function are
common (struct arguments, local copies). Example matches: `GetLightVector`, `CopyBackupBuffer` (dk-idioms).
Hand these to workers in batches by unit; this is judgment work, not a regex.

## B. Pool addresses

dk-pools: `unitscore.sh`, then `poolscan.py`, then `poolfix.py`. Run before workers copy `units-<game>`.
The masked score can stay zero after an address changes. Check each edited use against the retail pool before
saving a candidate and compare linked bytes to prove exactness.

## C. Tail calls with a dead push

Sega's code ends `mov.l r4,@-r15` ... `jmp @rN` with `add #4,r15` in the slot. Rule: drop `return` before that call
(4 of the 5 functions tried matched in waves 5 and 6; FUN_0c1626d0 in wave 7). Find them in `fcmp -v` output of differing functions whose last lines
show this shape. Try the rule; keep it only where the score drops.

## D. Compiler options per unit

For a unit where several functions differ in the same way, try options in the `@unit` header one at a time
(dk-idioms, Compiler options) and keep the best whole-unit score. Neighbouring matched units' options first.
Log each trial. Do not run a blind full grid: on FUN_0c059908 three option sets all gave r3 and score 4.

## E. Re-measure

After any sweep: `bash tools/shcmatch/unitsweep.sh <game>`, `bash tools/shcmatch/unitscore.sh <game>`, then dk-triage
again. Report the before and after counts in the wave report.
