# CT1 Decomp King SDK wave

December 9, 2026. Rebuilt eight existing CT1 SDK and runtime C routines with Hitachi SHC 5.1r03 and
compared each complete routine at its original US v1.004 address. A second checker rebuilt all eight
and confirmed the ranges and literal dependencies. The C checkout was `86f40067e462bbee6824d4975eb1dcc4b6574a5c`.

| Function | Retail range, end exclusive | Exact bytes |
| --- | --- | ---: |
| `memset` | `0C080C1C–0C080C34` | 24 |
| `strlen` | `0C080C48–0C080C58` | 16 |
| `_allzero` | `0C0885C8–0C0885E6` | 30 |
| `ADXT_IsCompleted` | `0C1500CE–0C1500D8` | 10 |
| `kmiInitTimer` | `0C156160–0C156164` | 4 |
| `_kmyiDefaultPALEXTCallbackFunc` | `0C156C72–0C156C78` | 6 |
| `SJUNI_Error` | `0C1693DA–0C1693DE` | 4 |
| `vmsfs_setword_little` | `0C16DF6E–0C16DF74` | 6 |

This adds **100 exact bytes**. The verified total is **1,696 of 1,468,208 executable bytes (0.115515%)**,
across 11 disjoint ranges and 16 function entries. The recipes record the source, range and linker entries.
The verifier prints the SHA-256 of each matching range. [Rebuild commands](../../tools/shcmatch/README.md#exact-ct1-us-ranges)

## What the wave found

- In the historical score-zero game-code queue, 25 of 30 one-function files referred to pools beyond the next
  mapped entry or before the candidate range. The two manual follow-ups, `breathResetOne` and `psgPutShadow`,
  still differed at their first PC-relative load (`0C0716DE` and `0C0700DE`).
- The SDK batch ranked existing source using the US map. Of 244 checked candidates, 128 hit the pool boundary
  check, 40 hit another preflight check, and 76 reached a strict rebuild. Three of those 76 passed.
  The separate small-function pass supplied the other five exact ranges.
- Next collision and game-code waves should queue the functions that share a pool as a group. The current
  `bsr` groups can miss that relationship. Collision trial
