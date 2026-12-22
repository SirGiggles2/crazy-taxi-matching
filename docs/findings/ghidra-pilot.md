# Ghidra pilot: does Ghidra's C help matching? (2026-12-09)

Short answer: yes. Ghidra-guided C matched 4 of 5 CT1 functions our generated C missed.

## Setup

- Ghidra 12.2 (`ghidra_12.2_PUBLIC_20261016.zip`, SHA-256 `2c2cd776...a7be67`, same as the release notes).
  Unpacked in `tools-ext/` (git-ignored). Runs on the installed Java 25.
- `tools/ghidra/decomp.py` imports `1ST_READ.BIN` raw as `SuperH4:LE:32:default` at `0C010000`, runs auto
  analysis, names every function from a `functions.txt`, and writes Ghidra's C per function.
  `tools/ghidra/DecompList.java` is the post script. Separate names with `+` (Windows batch splits commas).
- Ghidra's settings and cache go to `build/ghidra-home/` through `XDG_CONFIG_HOME` and `XDG_CACHE_HOME`.
  In AppData, Ghidra's OSGi start failed: "The data file must be inside the data dir". The Claude desktop
  app virtualizes AppData. A `VMARGS` path with spaces broke the launcher's class path, so the env route is used.

```
python -I tools/ghidra/decomp.py crazy-taxi-decomp/us_1ST_READ.BIN <functions.txt> <out dir> "A+B+C"
```

Import plus analysis of CT1 US took under 10 minutes. 2,309 of 2,312 functions were named.

## Test

Five CT1 US functions that differ with SHC 5.1r03 (score 10 to 16 in `score-ct1-shc-v5.1r03.tsv`).
For each: read Ghidra's C and the original asm (`fcmp -v`), write C in Ghidra's shape, compile with SHC 5.1r03,
compare with `fcmp` (addresses masked). Pool words read from the US binary.

| Function | Our C | Ghidra-guided C | What Ghidra showed |
|---|---|---|---|
| `GetLightVector` | differs | **MATCH** | a call to `_quick_odd_mvn`: a 12-byte struct copy |
| `CopyBackupBuffer` | differs | **MATCH** | a call to `_quick_mvn`: a 0x25B0-byte struct copy |
| `pfAddChar` | differs | **MATCH** | pointer stored back before the byte store, then re-read |
| `End_Time_Count` | differs | **MATCH** | `if (m == 0) { x = x & 0xFFFFFFFE; }` (our `if (!m) x &= ~1u` did not) |
| `CourseTableGet` | differs | differs | `n * 12 + *g`; the original has a `nop` at +2 and loads the global later |

The matching C:

```c
typedef struct { int x, y, z; } VEC3;
typedef struct { int b[0x25B0 / 4]; } BACKUP;  /* corrected 2026-12-10, see below */

void GetLightVector(VEC3 *v) { *v = *(VEC3 *)0x0C26BEE0; }
void pfAddChar(char c) { *(*(char **)0x0C26C018)++ = c; **(char **)0x0C26C018 = 0; }
void CopyBackupBuffer(void) { *(BACKUP *)0x0C28D5A8 = *(BACKUP *)0x0C2881F0; }
void End_Time_Count(int m) { if (m == 0) { *(unsigned int *)0x0C2A5210 = *(unsigned int *)0x0C2A5210 & 0xFFFFFFFE; } }
```

**Correction (2026-12-10).** The first version used `char b[0x25B0]`. SHC compiles a char struct copy to `_slow_mvn`,
but Sega's `CopyBackupBuffer` calls `_quick_mvn`. fcmp masks the helper's pool address, so it still printed MATCH.
`int b[0x25B0 / 4]` calls `_quick_mvn`. `matched.py` now checks runtime helpers by name, and the smoke test rejects the
char version.

## What it means

- Our generated C misses SHC struct copies. It unrolls them into word stores or byte loops. Ghidra keeps
  the `_quick_mvn` / `_quick_odd_mvn` call, which is the tell. A scan for calls to these helpers finds every
  function with this issue.
- Ghidra's statement shape (store order, re-reads, `== 0`) is closer to what SHC was fed than our C.
- Ghidra lost the arguments of the helper calls (`void GetLightVector(void)`), because the helpers take
  r0, r1 and r2. Read the asm for those.
- Ghidra is a first draft. A function counts as matched only when `fcmp` says MATCH. The pool and
  full-byte checks still apply.

## Limits

- 5 functions, hand-picked small ones. Not a rate for the whole game.
- Matched with addresses masked. The full byte check of each unit is not done.
- The rewrites are not yet in the unit files.
- No independent check yet.

## Next

1. Scan every CT1 and CT2 function for calls to `_quick_mvn`, `_quick_odd_mvn` and `_quick_evn_mvn`.
   Rewrite those as struct copies.
2. Run `decomp.py ... ALL` once per game and keep the output next to each unit for workers.
3. Put the four matches into their units and run the full byte check.
