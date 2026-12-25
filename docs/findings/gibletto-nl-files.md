# Two NAOMI library files that Crazy Taxi shares with Marvel vs. Capcom 2

December 24, 2026. Every library C file of gibletto's three decomps (MvC2, CvS, CvS2) was compiled with 7 to 11 SHC releases and
searched in both games. Open functions came from three files only: `nlintr.c`, `nlstrip.c` and CRI's `sj_mem.c` / `sj_uni.c`.
For the CRI files we use reshaped's version, which was already here.

| File | Game | Range | State |
|---|---|---|---|
| `nlintr.c` | CT1 | `0C07A4A0-0C07A8A0` | exact; the handlers before it are locked |
| `nlintr.c` | CT2 | `0C078B00-0C078F00` | exact |
| `nlstrip.c` | CT1 | `0C07FDF8-0C0802BC` | exact |
| `nlstrip.c` | CT1 | `0C0802BC-0C080684` | open: three functions, same instructions in another order |
| `nlstrip.c` | CT2 | `0C07E0D0-0C07EA50` | exact |
| `sj_mem.c`, `sj_uni.c` | CT1 | `0C168CB4-0C168F88`, `0C1693AC-0C169868` | exact, except the locked functions |

## What to reuse

- **Struct or array changes the registers.** `nl_or_GP` as `Uint32 nl_or_GP[2]` left 9 wrong halfwords in
  `nlstripSetVertexContextTex` (CT2 `0C07E510`). As a struct of two words it matches.
- **`-extra=a=400` belongs to some CT1 `nl*` files**, one file at a time. See `nop-after-mov-r0.md`.
- **A table outside the unit drops `static` functions.** SHC removes a `static` function that only the table names. Remove `static`.
- **Keep zeroed variables defined and give `+bsym`.** `extern` hides from SHC that two arrays are neighbours, and it then loads
  another constant.
- **Locked functions inside a file: `+asmfunc`.** Pieces between them cannot match when they branch straight to a locked function or
  share its literal pool. Build the whole file, give each locked function a stub of its true length (`_builtin_sleep()` is one
  instruction), and name it in `+asmfunc=`. The build keeps the original instructions and `ct2exact.py` does not count them.
- **CT1 has CRI's older `sj_mem.c`.** `SJMEM_PutChunk` and `SJMEM_UngetChunk` have no test for an empty chunk.

## Still open: the three CT1 senders

`nldispstripSub`, `nldispstripTexSub` and `nldispstripTexOfsSub`. A `volatile` view of `nl_vertex_buffer` gives the right size and the
right instructions (`0x88C` bytes for the file), but the first loads come in another order. Tried without a match: releases 5.0r10, r26,
r28, r31, r32, 5.1r01, r03, r08, r13, `-noloop`, `-loop`, `-speed`, `-noinline`, `-aggressive=2`, four orders of the macro's lines, four ways to set the queue
registers, `volatile` on parts of the struct, and the constants in local variables. Later: every one-bit value of `-extra=a=` (no effect), and
the buffer reached by an index variable (`nl_vb[vb]`), which reloads only a part. With `volatile` all loads are there, but the order of the
other instructions fits code without `volatile`.
