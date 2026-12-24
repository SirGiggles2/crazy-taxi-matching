# CRI's `mw_rna.c`, whole, in both games

December 24, 2026. Source: reshaped's Sonic Adventure 2 `sdk/middleware/mw_rna.c` (mwRna 2.01). SHC 5.1 R13, `+sa2sdkflags`.

| Game | Range | Version in the game | Exact bytes added |
|---|---|---|---|
| CT1 | `0C167798-0C168CB4` | 1.26 | 5,186 |
| CT2 | `0C161674-0C162C04` | 1.33 | 5,082 |

## Why it failed before

Only three small pieces of CT2 were in. The functions share literal pools, and locked functions sit between them (six in CT1, five in CT2, plus one twin). Compile the whole file and compare every function at
its place. With three small edits, CT2 went from 17 of 58 functions equal at their place to all of them.

## What to reuse

- **Fix the first function that differs in size, then compile again.** Most later differences are only pool distances and go away.
- **One struct entry moves many offsets.** CT2 differed in two numbers (84 for 80, 88 for 84). The port table has no `stop_trns` entry.
- **Statement order.** `played = wrpos - previous; remaining = 0; ovrflw = TRUE;` matches in `mwlRnaAddRdPos` (CT1). The other five orders do not. The test of `ovrflw`
  must stand after the `if (remaining < 0)` block, not in it.
- **A stub for a locked function (`+asmfunc`) needs the same shape.** SHC places a pool by the estimated size of the code. A stub made only of `_builtin_sleep()` moved
  the pool by one function. Use the error call that all neighbours have, load the same constants, and keep one branch.
- **`fill.py`** now also accepts CT1's `0xEE` filler in front of a pool that `+asmfunc` moves.
