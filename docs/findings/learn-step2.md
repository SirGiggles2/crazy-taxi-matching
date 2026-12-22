# Learning matcher, step 2: honest scoring and eight more rules (2026-12-22)

Code: `tools/shcmatch/learn/`. Pilot: [learn-pilot.md](learn-pilot.md).

**Verdict: the rules carry over to files they never saw, about 3 times better than `permute.py` by score points. They do not win on
net spots, and a sweep alone still adds no exact bytes.**

## The scorer was cutting functions short

`fcmp.py --score` reads Sega's code only up to the first literal pool, but reads all of ours. For a function with a pool in the
middle, any rewrite that made our code shorter looked like progress (FUN_0c063a2a: 2,303 of our instructions against 47 of Sega's).

- 383 of 1,783 open functions were cut (241,856 bytes). 60,607 of Sega's instructions were never compared.
- `core.flow` now follows branches and leaves pools out, on both sides. `core.judge` scores whole functions. 3 functions jump
  through a table and keep the old limit.
- Check: files the build proves with `MATCH` hold 150 functions. `fcmp.py` gives 35 of them a score above 0. The new score gives 0
  to every one that has a size in `functions.txt`. This is now a test.
- `fcmp.py` itself is unchanged. No score decides whether bytes count: only a `MATCH` build does.
- **The pilot's numbers in learn-pilot.md, and rows tagged `step2a` in `learn-bench.jsonl`, used the old score.**

## Rewrites that lost code

`returned-temp` deleted indirect calls: `t0 = ((fn)p)(x); return t0;` became nothing. Fixed. The runner now also refuses any rewrite
that ends with fewer calls or stores than before when Sega has more (result `lost`, 43 tries in the sweep).

## Sweep `step2b`

1,781 open functions, 15,089 tries, 279 s with a partly warm cache, no AI tokens in the runner.

| Rule | Better, unseen functions | At 0 (tries) |
|---|---|---|
| drop-register (new) | 578 | 25 |
| returned-temp | 415 | 19 |
| split-globals (new) | 341 | 25 |
| same-file-callee | 254 | 19 |
| assign-in-test | 223 | 16 |
| base-shift (new) | 132 | 18 |
| inline-temp (new) | 114 | 4 |
| merge-assign (new) | 113 | 0 |
| load-in-test | 44 | 6 |
| macsave (new) | 41 | 0 |
| tail-void (new) | 38 | 22 |
| rmw-global (new) | 1 | 1 |

1,171 functions better, 94 at 0 (2,972 bytes; 28 of them lean on a stand-in callee). 23,139 score points. Net spots -1,461: as a far-off
function gets closer, one big difference breaks into several small ones.

`macsave`: Sega saves MACL in 123 open functions and our C did in none. `-macsave=1` helps, but 90 tries were refused because a neighbour in
our mixed files got worse. The real files need it one by one (0C02D750 and 0C034EC8 both matched with it).

## Practice benchmark (tag `step2b`)

| Set | Side | Compiles | Better | At 0 | Net spots | Points |
|---|---|---|---|---|---|---|
| solved_test (105 tested) | rules | 680 | 52 | 6 | -25 | 985 |
| | permute | 611 | 29 | 0 | -25 | 305 |
| open_test (82 tested) | rules | 494 | 50 | 1 | -91 | 818 |
| | permute | 462 | 30 | 0 | -73 | 288 |

The final exam was not run. The benchmark was run twice this round, once per scorer; no rule changed between the two except the lost-call fix.

## Limits

- Scores mask addresses. A score of 0 still needs US addresses, real callees and a `MATCH` build.
- Not checked by a second agent yet.
- The full try log (`learn-ct2.jsonl`, 67 MB) stays out of git.

## Round 2 rules (2026-12-22)

Four rewrites that worker w7 used by hand on the nl math library, tried on 1,743 open functions (588 tries, 37 s, no AI, tag `round2new`,
one pass, one rule at a time from today's C):

| Rule | Tries | Better, unseen functions | Decision |
|---|---|---|---|
| swap-returns | 221 | 35 | kept |
| else-return | 366 | 18, one at score 0 (28 bytes) | kept |
| split-or | 1 | 0 | removed, in dk-idioms |
| split-sum | 0 | 0 | removed, in dk-idioms |

Together 52 functions better, 283 score points, but 22 more difference spots (net). The removed two fit C written by hand; the generated C
almost never has their shape. 
Practice benchmark at the end of round 2 (tag `round2`), beside `step2b` without the two new rules:

| Set | step2b: better / at 0 / points / net spots | round2 |
|---|---|---|
| solved_test (105 tested) | 52 / 6 / 985 / -25 | 54 / 6 / 991 / -27 |
| open_test (82 tested) | 50 / 1 / 818 / -91 | 50 / 1 / 821 / -95 |

So the two new rules add almost nothing on unseen functions: 6 and 3 points, no new function at 0. The gain of round 2 came from fresh C.

Round 2 workers: 16,540 exact bytes for 1,138,302 tokens, about 69,000 per 1,000 bytes (round 1: about 337,000). Main session tokens: unknown.
