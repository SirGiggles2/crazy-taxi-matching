# CT2 US byte matching, wave 3

Four more C units landed in `ct2-us` `33680ed`. The clean SHC build matches the full US executable, SHA-256
`8057a8e37636ad78b1fc70ee590bd314686546b13ffe100623d86b572aec53c1`. The independent check confirmed every
entry and full range, including pools and padding. The wave adds 164 bytes in six functions. CT2 now has
**183,788 exact source bytes (12.6563%)**.

| Group | US range | Bytes | Unit |
|---|---|---:|---|
| 0 | `0C010080–0C0100C4` | 68 | Startup copies and empty stub |
| 226 | `0C073A60–0C073A84` | 36 | Matrix push and reset wrapper |
| 335 | `0C091784–0C0917AC` | 40 | `vsprintf` |
| 350 | `0C09472C–0C094740` | 20 | String comparison wrapper |

The startup copies use the retail addresses and the measured lengths, 28 and 1,168 bytes. The original return
at `0C0100A6` and its `nop` slot make up the new stub. The matrix and `vsprintf` pools stop at the new `D` rows.

`-pic=1` makes SHC emit the relative call with `bsrf`. The retail `vsprintf` call at `0C09179A` uses `0x256A`
to reach `0C093D08`. The string wrapper's call at `0C094730` uses `0x648` to reach `0C094D7C`. Saving the result
in a local kept the call and return. Returning the call expression emitted a tail `braf` instead.

The [queue](ct2-queue.tsv) removes these four completed ranges and reuses the open-unit scores. Group 247 still
differs in register choice and the conditional tail calls. Group 349 (`cos`) still differs in stack and register
allocation with the correct `bsrf`. Group 74 needs its US entries checked. `0C03010E` and `0C03017E` are inside
preceding routines. The next starts to check are `0C03011A` and `0C03018A`.

## CT1 twins

Four standalone SHC 5.1r03 recipes add **196 bytes in eight functions** to CT1. The startup file includes both
counter functions that share its pool. Its second copy uses 1,768 bytes, read from the word at `0C0200C2`.

| Recipe under `tools/shcmatch/exact/ct1/` | US range | Bytes |
|---|---|---:|
| `startup-copy.json` | `0C020080–0C0200E4` | 100 |
| `nl-push-unit-matrix.json` | `0C0772F0–0C077314` | 36 |
| `runtime-vsprintf.json` | `0C08555C–0C085584` | 40 |
| `runtime-strcmp.json` | `0C0875F4–0C087608` | 20 |

All 22 CT1 recipes replayed. CT1 now has **2,654 exact bytes in 25 ranges and 37 functions**. The standalone
proofs give the source count while the draft US build table still has gaps to audit.
