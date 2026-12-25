# Exact functions that sat in unfinished files

December 24, 2026. Ten CT1 game files were drafts that had most functions exact and one to four that were not. None of it counted, because
the functions of a file share constant pools and call each other with `bsr`. Each file is now a build unit; the functions that do not
match keep their original instructions with `+asmfunc`, and `ct2exact.py` does not count those.

| File | Kept original |
|---|---|
| `ct1_0c031ee4.c` collision between objects | ExecColliObj, colliBoxSphere, and colliSphereSphere for its pool |
| `ct2_0c0502ec.c` screen display (CT2) | FUN_0c04fbf0 and FUN_0c050958 (READY and GO), and FUN_0c04fcf4 and FUN_0c050d20 for their pools |
| `ct2_0c0524d4.c` clock and warnings (CT2) | FUN_0c051e22 (Put_Pass_Time) |
| `ct1_0c033374.c` walls | CheckColliWallBox, and CheckColliWallSegment for its pool |
| `ct1_0c048b80.c` Goi tool, course line | GoiTool, DispVector |
| `ct1_0c04c7a4.c` course drawing | putCourseCity |
| `ct1_0c05e1d0.c` rumble pack, controllers | ndPuru2Start |
| `ct1_0c03a490.c` menus and windows, 0C03A490-0C03FA58 | the ones named in its first line: 12 of the locked test set, 9 whose C still differs, and windowCardMissing, windowNameExists and menuOptionHandler for their pools |
| `ct1_0c0721b8.c` the big fish | BigOneSwimMove, BigOneRotate |
| `ct1_0c030cc4.c` course collision | GetCollision |
| `ct1_0c04fdcc.c` driver select | CarSel_ChangeCar, and CarSel_GotoMotion for its pool |
| `ct1_0c065008.c` character animation | FcvPlay, FcvPlayBuffer, SklIpPlay, and sklRotate for its pool |
| `ct1_0c05c3ec.c` Crazy Box mini games | Put_Remain_Icon, CheckNumRideon, Exec_Check_Point |
| `ct1_0c060490.c` what the driver says | Chat_TellDestination |
| `ct2_0c018e14.c` camera of the demo (CT2) | FUN_0c019898, and FUN_0c019916 for its pool |
| `ct2_0c027f10.c` result screen, light, fog (CT2) | FUN_0c028280, FUN_0c02842e, FUN_0c0284f6 |
| `ct2_0c02a47c.c` collision between objects (CT2) | FUN_0c02a798 |
| `ct2_0c02fe2c.c` street objects (CT2) | FUN_0c02ff06 |
| `ct2_0c033798.c` traffic (CT2) | FUN_0c033b12 |
| `ct2_0c04146c.c` (CT2) | FUN_0c041664 |
| `ct2_0c046268.c` text (CT2) | FUN_0c046658, FUN_0c046772 |
| `ct2_0c07ad30.c` sprites of the NAOMI library (CT2) | FUN_0c07ada0 (nlSpritePut), and FUN_0c07b200 (nlSetPalette) for its pool |
| `ct2_0c0762a0.c` cheap shadows (CT2) | FUN_0c075c90 |
| `ct2_0c02bbc8.c` walls (CT2) | FUN_0c02c068 (CheckColliWallBox), FUN_0c02cc30 (PutColliPole), and CheckColliWallSegment for its pool |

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

10. `port.py` can say "the C load at ... is not the original's instruction" for a file with a kept function that the real build links without a
    word. Run `build.sh` before you give up on the file (`ct2_0c0524d4.c`).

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

## Clues from the driver's talk and the mini games (0C060490-0C060CE8, 0C05C3EC-0C05DA94)

- The order of the declarations picks the registers that live through calls: `VOICE *v = ...;` in front of `int dice = ...;` is exact, the other way round is not (Chat_Direction).
- Write an index out where it is used. `driver[(TaxiDriver - 1) * 9 + 6 + (x >> 2) % 3]` is exact. With the `+ 6` at the end, or with a local for the index, it is not.
- A flat table with `k->place * 5 + k->kind` and a table `[][5]` give different code.
- Float constants kept in locals (`one`, `zero`) are loaded once, as in Exec_DCmini_Game12.
- The game's functions have small ones between them that `functions.txt` does not list: 0C05C43E, 0C05C594 and 0C05CC3C. A gap between two functions is worth a look. Put_Window_SpriteXandY began four bytes earlier than the list said.
- `a *= 0.9f; v = a; if (v < 0.1f) ...` is exact in Wobble_Record_Window; `v = a *= 0.9f` in one statement is not.
- The turn of the scratch registers runs on from one function into the next. After an empty stand-in the next function can start one register behind. `if (0) call();` in the stand-in moves it on.

## Clues from the boot code (0C010100-0C011B7C)

The start of the program is C from release 5.1r01 (`+r01`) with `-pic=1 -macsave=1`: every call adds the distance to the function to its own
place (`mova`) and then sets the bits of the uncached area.

- A literal pool that ends long before its loads force it is the end of a source file. The pool at 0C011976 holds three words; joined with the
  serial port code the compiler put it 96 bytes further on. As a file of its own (0C011980) `bootSerialReady` is exact, and `bootSerialSend`,
  `bootSerialRecv` and the rest link. Before, it was two halfwords off in every form tried.
- The way a fixed address is written picks the order of the instructions: a symbol (`extern volatile int D_ac00f71c`), a constant pointer
  (`*(volatile int *)0xff000024`), or a symbol plus the segment (`*(int *)((int)D_0c00e078 + 0x80000000)`). Try them one address at a time and
  keep the best. The game has all three in one file.
- Device registers are a struct of `volatile char` fields, one every four bytes. A read whose value is not used, `R(20);`, still loads.
- `to[i] = call();`, not `*to++ = call();`. `return (i == 9999) ? 1 : 0;` gives `movt`; `!= 0` is one instruction shorter.
- The padding in these pools is 0xFFFD: `+resfffd`.
- The byte proof finds what a score cannot: `bootPollLink` was exact in the scoring tool, but its C called the wrong function. The literal
  with the distance was the only wrong halfword of the program.
- `build.sh` now writes a `0` in front of an address that begins with a letter (`0AC00F728`). Without it the linker says CANNOT DEFINED.
- `fill.py` can check a word that is a distance between two places (`_f-L12`), also in a kept function's bytes.

## Clues from the screen display and the demo camera (0C051350-0C055528, 0C028960-0C029120)

- `if (!a && !b) ; else {...}` instead of `if (a || b) {...}` fixed the order of the scratch registers in hudDraw. `if (x != 2) {...}` instead of
  an early `return` puts a store in front of the next load (hudShowPickUpNag).
- Write an expression that does not change inside the loop, not in front of it: SHC moves it out itself, in Sega's order. An unused
  `tens = last / 10;` early in the loop fixed the order of the stack slots (rankingInsert).
- `default: break;` in a switch, or a dead `if (mode) {}`, moves the scratch registers on by one.
- `x = y = 0.0f` is not `x = 0.0f; y = 0.0f;`: with the chain the last function of the camera went from 46 instructions off to 39.
- An array with `->` (`extern CAR D_0c176e4c[4]; D_0c176e4c->pos`) loads the address again at every use. `D_0c176e4c[0].pos` and a `CAR *`
  local keep it in a register.
- A vector that is written field by field through three addresses is three floats (`D_0c177704, D_0c177708, D_0c17770c`), not a struct. With the
  struct one register held its start and every other variable moved by one register.
- The score does not see a doubled constant. ExecAdvCameraRandom was exact in the scoring tool with a height that had two names, but the build
  was 8 bytes too long: one name is one constant. All names of a place must give the same number.
  The published form reaches the height by fixed numbers through structs that are not real; this is a workaround for the compiler, not
  Sega's likely source.
- `functions.txt` can join two functions: ExecAdvCamera ended after 44 bytes with four `bra`, and the code behind it is a function of its own.

## Clues from the results screen, the record window and the taxi's sound (0C0580B8-0C059D14, 0C05C3EC-0C05DA94, 0C020A10-0C020DE8)

- **Write a repeated expression out every time.** A named temporary for it (`w8 = w * 8.0f;`) stopped the match; with
  `(float)x - w * 8.0f` in every call that needs it the compiler shares it itself, in Sega's order (Put_Window_SpriteXandY: 57 instructions off to 0).
- `if (a >= b) return 1; return 0;` is not `return a >= b;` (Put_Window_SpriteXtoY: 7 off to 0).
- Write a call in both arms (`if (x) f(71, ...); else f(39, ...);`) instead of choosing the argument first. It keeps the function's address
  in a register, and the arms can still be merged (Put_Record_Window).
- A `mov.w` load of an `int` with `muls.w` behind it is `(short)n * SIZE` inside the program: `table[(short)n]` or `table[n]` with a table of
  rows of a fixed size (`char t[4][1928]`). With `*(short *)&n`
  two instructions stay different, and `table + (short)n * 1928` written out is 13 off.
- The order of the arguments in the prototype picks the order in which they are loaded, also between integer and float arguments. The
  registers stay the same, so a wrong order shows only as swapped loads. Try it when a call is off by a few loads.
- `if (i & 1) x = n; else x = -n;` is not `k = n; if (!(i & 1)) k = -k; x = k;` (putLevelCTFontAssist, the last 2 instructions), and
  `i & 1 ? n : -n` is again another code.
- `(table + i)[0] & x` and `table[i] & x` load in a different order (ndPeriCheck2: 4 off to 0).
- An assignment inside an argument, `f((p = &b->rot->near, &a->vel), &tmp)`, computes p in an argument register (colliBoxBox, the last 4). It
  is a form that gives the bytes, not a claim about Sega's text.
- The scoring tool does not see the order of a pool. The pool's order is the order of first use in the text.
- Score a function with its whole file: functions before it share its pools.
- **Look at the functions named in `+asmfunc` again after each new clue.** Four of them fell in one evening, 3,000 bytes.
