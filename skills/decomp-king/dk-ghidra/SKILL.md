---
name: dk-ghidra
description: Get Ghidra's decompiled C for Crazy Taxi functions (Dreamcast SH-4, 1ST_READ.BIN) and read it correctly as a first draft for matching C. Covers running the headless driver, what Ghidra's names mean, what it gets wrong on SHC code, and what to trust. Use before rewriting a function for a byte match.
---

# dk-ghidra: Ghidra C as a first draft

Use Ghidra's C as a starting point and compare the rebuilt function with retail. In the pilot, C in Ghidra's shape
scored zero on 4 of 5 functions that the generated C missed (`docs/findings/ghidra-pilot.md`).

## Run it (Windows, repo root)

```powershell
python -I tools/ghidra/decomp.py crazy-taxi-decomp/us_1ST_READ.BIN "build/ghidra-pilot/functions.txt" "build/ghidra-pilot/ct1" "NameA+NameB"
```

- `<functions.txt>`: the workspace table (`F <addr> <size> <name>`). Copy it into the repo's `build/` from WSL:
  create `build/ghidra-pilot` and run `cp "${SHCWORK:-$HOME/shcmatch-work}/ws-ct1/functions.txt" build/ghidra-pilot/functions.txt`.
- Names are joined with `+` (Windows batch splits commas). `ALL` exports every mapped function in the supplied table.
- CT2: the binary is `ct2-us/1ST_READ.BIN`, functions from `ws-ct2/functions.txt`.
- Let the lead export drafts before dispatch. The cache uses the binary's basename and base address. Serialize runs
  sharing that cache, and re-import with `--fresh` when switching to a different binary with the same cache key.
- Output: `<out dir>/<name>.c`.

## Reading Ghidra's names

| Ghidra writes | It means | Do |
|---|---|---|
| `DAT_0c04c320` | the **pool word** at that address; `*DAT_...` is the global it points to | read the real address with `shdis.py --func <name>` in the workspace (dk-match `$SD`) |
| `PTR_name_0c030040` | pool word holding a function's address | it is a call to `name` |
| `(*(code *)PTR__quick_mvn_...)()` | SHC **struct copy** runtime | write a struct assignment; size is the value put in r0 (see below) |
| `undefined1` / `undefined2` / `undefined4` | 1, 2, 4 byte value of unknown type | `char` / `short` / `int` (signedness from the asm: `extu` vs `exts`) |
| `param_1..4` | r4..r7 | check the count against the asm; Ghidra drops arguments callers pass |
| `in_r0`, `in_r1` | value arrives in a register that is not an argument | usually a runtime helper or Sega asm; read the asm |

## What Ghidra gets wrong on SHC code

- **Struct-copy helpers lose their arguments.** `_quick_mvn`, `_quick_odd_mvn`, `_quick_evn_mvn` take r0 = byte count,
  r1 = destination, r2 = source (seen in `GetLightVector` and `CopyBackupBuffer`). Ghidra shows `void f(void)`.
  Read r0, r1, r2 from the asm, then write `*(T *)dst = *(T *)src;` with `T` a struct of exactly r0 bytes.
  Which helper is called decides T's member type (dk-idioms, Struct copies). `_slow_mvn` is a struct copy too.
- Parameter counts and types are often wrong. The asm's use of r4 to r7 and fr4 to fr11 decides.
- Floats: Ghidra may show integer bit patterns. Write float literals.
- Ghidra's variable names, casts and `return;` lines are noise. Do not copy `return;` at the end of a void function.

## What to trust (it moved bytes in the pilot)

- **Statement order** and **re-reads** (`pfAddChar`: the pointer is stored back, then read again).
- **Comparison form**: `if (m == 0) { x = x & 0xFFFFFFFE; }` matched where `if (!m) x &= ~1u;` did not.
- **Expression shape**: `n * 12 + g` versus shifts.
- **Loop shape** and which values are kept in locals.

Then apply dk-idioms. When Ghidra and the asm disagree, the asm wins.
