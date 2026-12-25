# nlmv.c: which compiler built the CT1 3D library, and what its file still needs (2026-12-24)

`ct1-us/src/nlmv.c` and `ct1-us/src/nlmv_shadow.c` are one file of the NAOMI library in the US game: the shadow volumes, `0C07B5A0-0C07C690`.

## The compiler

SHC **5.0 release 28** with `-align16 -round=zero -extra=a=400`. Release 26 gives the same code for this file. 5.0r32 and every 5.1 release
are worse for `nlmv.c` (`nlmv_shadow.c` compiles the same with many releases, so it proves nothing), and 5.0r10 refuses `-fpu=`. A unit asks for it with `+r28`; the build then needs `SDK_R28_PATH` in `.env`.

`tools/shcdbg/webs.py` and `allocsim.py` now know releases 5.0r28 and 5.0r32 too (`+r28`, `+r32`). The addresses were found by comparing the
code with 5.1r03, and the replay is exact on every function of this file that was asked.

## Source forms that decided a register

| C | effect |
|---|---|
| `while (1) { ...; if (more == 0) { break; } }` instead of `do ... while (more)` | the loads take r2, r2, r3 instead of r3, r3, r2 (`nlMvChgObjPutPolAttr`, 9 to 0) |
| a pointer to words read with a cast, `(Uint32 *)nl_list[1]`, instead of a struct field of the pointed type | the list address and its value stay in two temporary registers (`nlMvSendTriangle`, 13 to 6) |
| passing `(float *)&m` of a struct instead of `m.m` | the stack address is made again at each use, no r14 (`nlMvLoadFlatMatrix`, 8 to 0) |
| `for (;;)` with `return 0` inside instead of `while (x >= 0)` | the test stays at the top of the loop (`nlMvChgIndexPolAttr`, 26 to 0) |

A web that `allocsim.py` puts in r13 or r14 can show up as r1 in the code when it lives only a few instructions. Look for such a hidden web
when the game skips a register: `nlMvPutStrip` never uses r13 and `nlMvPutModel` never uses r14.

## What is still the original's

`+asmfunc` keeps ten functions. Eight have C that does the same work with other registers, order or stack layout: `nlMvObjPutSub`, `nlMvPutModel`, `nlMvCalcEdgeA`,
`nlMvCalcEdgeB`, `nlMvPutPolygon`, `nlMvPutFaceClip`, `nlMvPutStrip`, `nlMvSendTriangle`. `nlMvEndList` and `nlMvClipEdge` have exact code, but
constants of a function in front of them stand behind them, so they are not counted either.

The last six functions are a file of their own for now. Where the compiler puts constants depends on the length of the functions before them.

## The build tool

`fill.py`: with `-align16`, a pool that ended on a 16-byte boundary has no `.ALIGN` behind it. When `+asmfunc` removes that pool, the function
behind it gets its padding back (`gap16`).
