# Exact functions that sat in unfinished files

December 24, 2026. Ten CT1 game files were drafts that had most functions exact and one to four that were not. None of it counted, because
the functions of a file share constant pools and call each other with `bsr`. Each file is now a build unit; the functions that do not
match keep their original instructions with `+asmfunc`, and `ct2exact.py` does not count those.

| File | Kept original |
|---|---|
| `ct1_0c031ee4.c` collision between objects | ExecColliObj, colliObjPairHit, colliBoxBox, colliBoxSphere, and colliSphereSphere for its pool |
| `ct1_0c033578.c` walls | CheckColliWallBox, and CheckColliWallSegment for its pool |
| `ct1_0c048b80.c` Goi tool, course line | GoiTool, DispVector |
| `ct1_0c04c7a4.c` course drawing | putCourseCity |
| `ct1_0c05e1d0.c` rumble pack, controllers | ndPuru2Start, ndPeriCheck2, and ndCurrentPeriCheck for its pool |
| `ct1_0c03a490.c` menus and windows, 0C03A490-0C03FA58 | the ones named in its first line: 12 of the locked test set, 12 whose C still differs, and windowCardMissing, windowNameExists and menuOptionHandler for their pools |
| `ct1_0c0721b8.c` the big fish | BigOneSwimMove, BigOneRotate |
| `ct1_0c030cc4.c` course collision | GetCollision |
| `ct1_0c04fdcc.c` driver select | CarSel_ChangeCar, and CarSel_GotoMotion for its pool |
| `ct1_0c065008.c` character animation | FcvPlay, FcvPlayBuffer, SklIpPlay, and sklRotate for its pool |

Course collision and driver select were two files of ours each and animation four, where Sega had one. Joined, functions that looked wrong became exact without a change:
nd_CarSelExec and CarSel_Select (a `bsr` where we had a `jsr`), nd_CarSelInit, and GetAverageAngle's callers.

The menu file was six files of ours up to 0C03FA58. Joined, windowGotBike became exact without a change (alone it stayed 6 halfwords off through
thousands of tries), and windowBoxAdvice links.

## How to do the next one

1. Take the whole file of Sega's. Cutting it at a function that is already linked changes `bsr` into `jsr` and moves the pools.
2. Score it with the flags of the build: `tools/1-2-baseline/shc_flags.txt` and then the options of the unit. Without `-size`, seven exact
   functions looked wrong.
3. Name the functions that do not match in `+asmfunc`. The build says "the literal pool lies behind X" when an exact function has to
   join them, because its pool also holds constants of a kept function.
4. "The C load at ... is not the original's instruction", far behind a kept function: `fill.py` left that function's own pool in place.
   Give the kept function its end, the address of the next function: `+asmfunc=putCourseCity:0C04D01C`.
5. "This unit has constant data": find the constants in the program and give their address, `+csym=0C0D5020`.
6. Undefined `D_0c...` names go into `symbols.txt`, address first.

7. A switch behind the pool of its `braf` jumps 16 bytes too short: name the function in `+brafpool=`.

8. A unit that ends before Sega's file does: write empty stand-ins for the rest behind a function `f` and add `+tail=f`. The compiler
   then sees calls into the rest of the file as calls inside one file: it picks `bsr` or `jsr` by the real distance, and it never keeps
   such a function's address in a register over several calls. An address of an imported function it does keep. So a game that
   reloads the same function address for each call shows that the function is in the same source file (`GetNowLanguage`, 0C040248).
   Give a stand-in its size with `_builtin_sleep();`, one instruction each.
9. When only the scratch registers of a condition are turned round, write `!a && b` as `if (a) ; else if (b)`, or `a || b` as two `if`s
   (`putDriverName`, `menuOpenStep`). A call without the argument the prototype names also shows: no `mov #0,r4`.

`fill.py` learned two things for this. It follows a switch table, so a kept function with a switch needs no hand-written end. And it
keeps a pool in the middle of a C function when only kept functions load it (`fcvCalcAngle` holds four words of `FcvPlayBuffer`);
`ct2exact.py` does not count those words.

## Library files that were assembly

Nine small ranges of CT1 are `.src` files now: the runtime's struct copies and bit field read, `setjmp`, the interrupt entry, Kamui's
copy, the memory card's word access, the palette copy, the matrix stack and `memcpy8`. Six name an outside source; the matrix stack, `memcpy8` and the bit field read
have none, and say so. The flash service calls
(`0C16E5A0`) stay out, because `syBtFlGetInfo` is a locked function. A `.src` file that starts at an address that is not a multiple of 4 needs
`ALIGN=2` (`0C080DCA`).

## Clues from the menu handlers (0C03E270-0C03FA58)

- `if (a && b && c && p->cur[p->page] < 4) { ... }` was 15 off; the last test as an `if` of its own inside the others is exact (menuRuleHandler).
- Two flags of one word, `(trg & 2) || (trg & 4)`, become one `tst #6` when `trg` was put in a local first. Read from the pad in both tests, `(pad.trg & 2) || (pad.trg & 4)`, they stay two tests, as in the game (windowNameExists).
- A `float` used in several calls is written out in each call, not kept in a local: `x + 504.0f` four times is exact, with a local it is 57 off (menuSaveLoadHandler).
- `? 1 : 0` picks `mov #1` and a branch, `if`/`else` with one call in each half gives two calls. `(b == 6 || b == 8)` with a call in each half is menuOptionHandler.
- Give a table its real size, `[2][32]` and `[10][5][32]`: only then does SHC multiply with `muls.w` and cut the offset with `exts.w`.
- A kept function in front of its neighbour's pool needs an end with a plus, `+asmfunc=menuOptionHandler:+C03F52C`: its bytes then run to that address, both pools included.

## Clues from the game state files (0C02BBD4-0C02D330)

- `+asmfunc`: when the C loads a word that lies in a kept function's bytes, `fill.py` now compares that word with the value the C means, and stops when they differ (`tools/shcmatch/test_keptword.py`).
- `0C02BBD4-0C02C4F4`, `0C02C4F4-0C02C810`, `0C02C810-0C02D330` and `0C02D330-0C02D438` are separate source files: joined, the calls between them become `bsr`, the game loads the address.
- `if (0) call();` in front of a function swaps the first scratch registers (r2, r3) through the whole function, as if a debug line was left out of the release.
- A switch over a value that is also passed on: `switch (mode = CourseMode)` and then `mode` in the cases. `case 0:` before `default:` gives one more branch than the other way round.
- An unused struct local still takes its stack space (`GS_GuestIn`).
