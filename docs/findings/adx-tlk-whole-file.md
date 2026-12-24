# CRI's `adx_tlk.c`, whole, in both games

December 24, 2026. Source: reshaped's Sonic Adventure 2 `sdk/sofdec/adx_tlk.c`, with reshaped's Jet Set Radio copy as a second witness. SHC 5.1 R13, `+sa2sdkflags`.

| Game | Range | Exact bytes added |
|---|---|---|
| CT1 | `0C14FA44-0C15046C` | 2,228 |
| CT2 | `0C14C4A8-0C14D328` | 3,384 |

## How it went

The games lie between the donors in age: CT1, then CT2, then Sonic Adventure 2. Take the newest donor and remove what came later. After the AHX parts were
gone, every CT2 function had the right size at the first try.

- **The record's size shows the version.** `adxt_obj` steps by `0xA4` in CT2 and `0x8C` in CT1. Cut the struct at that size.
- **A multiplier shows a constant.** CT2's `ADXT_Create` multiplies by `0x4040`, so the work area has no AHX part.
- **`syTmrGetCount` and `syTmrDiffCount` were switched off** in both games. Write 0. This is also true in `mw_rna.c`.

## Still open: `ADXT_InsertSilence`

Both games load 0 again for `memset` and the first `UngetChunk`. Our C takes the 0 from the register of `total`. It is off by 2 halfwords in CT2, and in CT1 the
registers of `total` and `nbyte` are swapped too. Tried without success: every place for `total = 0` and `total += len` (307 variants), all orders of the five
integer locals, other types for `total` and `len`, casts of the 0, labels, empty loops, a real loop, and SHC 5.0 R26 to 5.1 R13. A second compile option may be the answer.

## Tool

`fill.py`: the padding in front of a pool that `+asmfunc` moves may be the unit's own fill (`0xEEEE`, `0xFFFF` or 0).
