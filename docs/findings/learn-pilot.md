# Learning matcher pilot: results (2026-12-22)

> **Correction, 2026-12-22:** these scores came from a scorer that stops at the first literal pool, which flatters rewrites that shorten
> long functions. See [learn-step2.md](learn-step2.md).

Step 1 of byte match v2. Code: `tools/shcmatch/learn/`.

**Verdict: passes as written, but thinly. No exact bytes were added.** Rules carry over between functions. Finishing
functions still needs right addresses, real callees and better starting C.

## Pass test

| Test | Result |
|---|---|
| (a) a rule improves 2+ functions it was not learned from | Met: 435, 284, 199 and 46 functions |
| (b) more spots fixed than `permute.py`, same number of compiles | Met on open code: +34 against -44 on 266 functions. Not met on the locked solved set: -6 against -4 |
| One new win turned into a rule and swept | Met: `load-in-test`, learned from FUN_0c020b54, helped 46 other functions |

"Spots fixed" is net. The final sweep fixed 598 spots and added 470. An independent check of the sweep before the
return-value fix found that without the stub rule the net was 0, so the spot lead came from stubs. Score points
(instructions no longer different) are steadier: 1,418 against 347. The 266 functions are ones where a rule fires, which
favours the rules.

## Final sweep (tag `pilot3`)

1,875 open functions, 3,453 tries, 36 s with a warm cache, no AI tokens in the runner. The first cold sweep took 307 s.

| | Functions | Bytes |
|---|---|---|
| Better | 730 | |
| Now at masked score 0 | 40 | 1,302 |
| ...right addresses, no stub | 6 (3 already saved, **3 new, 84 bytes**) | |
| ...right addresses, but a stub stands in for Sega's callee | 18 | |
| ...wrong addresses (non-US literals) | 15 | |
| ...cannot tell (FUN_0c14e110) | 1 | |

New, right and stub-free: FUN_0c061e50, FUN_0c059074, FUN_0c03dbf6. They are not exact bytes until an `@unit` build says
`MATCH`. The checker made the address table on tag `pilot2`; the same 40 functions are at 0 in `pilot3`.

Practice benchmark (tag `pilot-end-fixed`). The final exam was not run.

| Set | Side | Compiles | Better | At 0 | Net spots | Points |
|---|---|---|---|---|---|---|
| solved_test (113 tested) | rules | 198 | 45 | 6 | -6 | 364 |
| | permute | 193 | 14 | 0 | -4 | 149 |
| open_test (84 tested) | rules | 122 | 29 | 1 | 0 | 202 |
| | permute | 119 | 10 | 0 | -9 | 62 |

## What the independent check changed

- **Real bug, fixed:** `returned-temp` dropped return values Sega keeps (39 or more functions, such as ADXF_OpenAfs). The
  score fell but the C got worse. `rules.sets_result` now blocks it. Better functions went from 750 to 730.
- **Small leak, partly fixed:** the log named locked neighbours; they now read `locked`. The baseline still compiles whole
  files, so exam functions that share a file have scores in the cache, and a locked neighbour getting worse still rejects a
  try. No exam scores were printed or read.
- Of ten improved functions read by hand: 4 clear progress, 3 plausible, 3 little or none.
- Not checked again after the fix: the address table, and `pilot3` itself by a second agent.

## What hurt most

1. **Starting C is too far off.** 906 of 1,875 functions are still more than 60 instructions away.
2. **Too few rules.** No rule fires on 813 functions (154,916 bytes).
3. **Addresses and callees.** 34 of the 40 finished functions cannot count yet: 15 wrong addresses, 18 stubs, 1 unknown.
4. **Registers.** In functions 1 to 20 off, the most common leftover is a pool load into the wrong register (82 functions).

## Cost

Three sweeps, 10,394 tries including cached repeats, 3,154 s of compile time, plus the permute and benchmark compiles (not
metered). AI tokens: checker 170,269; main session unknown.
