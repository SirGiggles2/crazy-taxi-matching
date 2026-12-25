---
name: dk-idioms
description: Catalogue of C idioms that change Hitachi SHC 5.1 output on the Crazy Taxi decomps (struct copies, tail calls, field access, store and load order, comparisons, floats, loops, registers, compiler options), each with the evidence that it moved bytes, plus the open problems that no C change has fixed. Use while matching a function, to pick the next try.
---

# dk-idioms: what moves SHC's bytes

Each idiom cites where it was seen. Tags in brackets are the ledger `idiom` values. dk-harvest adds new ones; keep the
format. Sources: `docs/findings/matching-pilot-1.md`, `matching-batch-1.md` (waves 1 to 6), `ghidra-pilot.md`,
`ct2-us/AGENTS.md` (Matching notes). Up to date with wave 7.

## Match the first difference

Read `fcmp -v`. Find the first marked line. Pick the section below that fits it.

## Struct copies [struct-copy]

- A call to `_quick_mvn`, `_quick_odd_mvn`, `_quick_evn_mvn` or `_slow_mvn` with r0 = byte count, r1 = destination,
  r2 = source is a **C struct assignment**: `*(T *)dst = *(T *)src;`, `T` a struct of exactly r0 bytes.
  The helper tells you T's alignment (SHC 5.1r03 probe, 2026-12-10, sizes 4 to 0x25B0):
  - `_slow_mvn`: T has only char/short members (alignment below 4), any size. `typedef struct { char b[N]; } T;`
  - 4-aligned T (`int b[N/4];`): 4 bytes are copied inline; up to 64 bytes `_quick_evn_mvn` when N/4 is even,
    `_quick_odd_mvn` when odd; over 64 bytes `_quick_mvn`.
  fcmp masks the helper address, so a wrong alignment still prints MATCH. `matched.py check` catches it.
  Matched `CopyBackupBuffer` (`int b[0x25B0/4]`, `_quick_mvn`) and `GetLightVector` (three ints, `_quick_odd_mvn`).
- Correction to pilot 1: worker w3's `FUN_0c010092` ("arguments in r0 to r2, probably Sega assembly") is a struct
  copy. Probe 2026-12-09: it calls the CT2 struct-copy code at `0c080544` with r0 = 0x490 (`qmvnscan.py`).
- Sega loads r1 before r2 (was Open, wave 4 `FUN_0c05b3ea`): `copy = *(T *)&local;` loaded r1 first like Sega;
  `copy = local.member` loaded r2 first (BupSave, wave 8). Not yet retried on FUN_0c05b3ea.
- A copy from a fixed `.data` address into a local, then indexing, is an **initialized local array**: the data words
  are the initializer (function names for function tables). Only this form recomputes the destination `mov r15,r1`
  like Sega (Drv_CallActionStart, Psg_GetCharaKind, KyaCamera; camGetOnScript/OffScript have the shape; wave 8, seen 3).
- Chained `a = c = *src;` reuses r2 (the source) for the second helper call; two statements reload it (InitHomingAngle,
  InitHomingVector, wave 8).
- SHC 5.1 rejects a struct local initialised from a non-constant (error 2130): declare, then assign (wave 8).

## Calls and tail calls [tail-call] [arg-count] [call-cast]

- For a retail `bsrf` with a PC-relative function offset, try `-pic=1`. `vsprintf` links with that flag and the
  normal optimizer. In the `strcmp` wrapper, `int result = _slow_strcmp1(left, right); return result;` keeps
  Sega's `bsrf` and return. Returning the call expression emitted a `braf` tail jump (wave 3).
- When Sega saves a call result on the stack across a second call, a volatile local can make SHC save and
  reload it in the same places (`nlPushUnitMatrix` twin, wave 3).
- Tail call (`jmp`/`bra` at the end): put the call in the `return` expression, `return ((int (*)(void))p->fn)();` (pilot 1).
- Tail call with a dead push (`mov.l r4,@-r15` ... `jmp @r3` with `add #4,r15` in the slot): call **without** `return`.
  Matched FUN_0c065604, FUN_0c06b67a, FUN_0c06bcee, FUN_0c0656ac (waves 5, 6), FUN_0c1626d0 (wave 7).
- A tail call written as one nested expression gives the dead push: `nlMultiMatrix8(FUN_0c05b55e(a4));` (FUN_0c05b586,
  wave 7).
- Call with the argument count Sega used: a 4th argument of 0 gives `bra` with `mov #0,r7` in the slot; no argument
  gives a bare `bsr` (wave 4).
- Call through a cast function type when Sega passes an argument the prototype dropped (batch 1).
- A function-pointer cast turns `bsr` into `jsr` (wave 4). `bsr` only reaches functions in the same source file: if Sega
  has `bsr` and you have `jsr`, the callee belongs in your unit (`tools/shcmatch/groups.py`).

- **Small structs by value** (2026-12-22, all first try): a function returning three shorts is `SVEC f(short, short, short)` with a
  local and `return v;` (`_slow_mvn` through the hidden pointer on the stack); two vectors passed by value,
  `f(VEC a, VEC b)`, give `mov r15,rN; add #N` (FUN_0c048f04, FUN_0c048f5e).
- Two zero stores `x = 0.0f; z = 0.0f;` give an extra `fldi0`; `x = z = 0.0f;` does not (Current_to_Target_angleY).

## Return value and temps [no-temp]

- **An expression written out at each use is not the same as a local**, and either can be Sega's: `ang >> 1` written out moved nlPerspective_L
  124 -> 94, `(int)fov` in both calls nlPerspective 316 -> 306. Try both ways (not finished, 2026-12-22).
- A big argument expression that reads a parameter: put it in a local first, `v = EXPR(p); g(v);`. It removes a dead stack save of the
  parameter (Cosh, 13 -> 0, 2026-12-22).

- A generated function that returns the value it just stored can be `void`: the int version left an extra
  `mov r0,r5` before `rts` (pedStand, wave 8).

- Sega leaves r0 untouched at the end: drop the `register` temp and the final `return` (wave 4).
- Remove a leftover `register int t`; test the call result inside the `if` or `while`. SHC then emits no `mov r0,r4`
  (batch 1).
- Do not end a void function with `return;` copied from Ghidra.

## Field and global access [field] [global-ptr]

- A global struct as an array: `extern MSTACK D[]; D[0].cur` instead of `extern MSTACK D; D.cur` (four nlMake* functions in two files, 8/10/8/8 -> 0, 2026-12-22).
- The same for copying a whole struct: `extern GRID D[]; x = D[0];` (CT1 InitCollision, 2 -> 0, 2026-12-23).
- **Read a global struct by name, not through a pointer local**: `glob.x`, not `p = &glob; p->x` (Init_Ranking 38 -> 0, Put_Ranking_Header 4 -> 0, 2026-12-22).
- A struct array as a plain table, `int tbl[n][3]` with `tbl[i][k]` (FUN_0c053c98, 28 -> 0, 2026-12-22).
- `(i - 2) * 128 + C` instead of `i * 128 - 256 + C`; two adjacent tables as one, `tbl[i + 6]` (execAdvSprite, 138 -> 95 -> exact, 2026-12-22).
- `q = p->parent; q->flags &= ~1;` instead of `p->parent->flags &= ~1;` (pcarEnd 10 -> 0, 2026-12-22).
- An int table read at `i` and `i + 2` as `struct { int v; } T[]`, `(T + i)->v`, `(T + i + 2)->v` gives `mov.l @(8,r4)` (technicalCheck, 2026-12-22).
- A chained store writes the rightmost target first: `a = b = c = 0.0f` stores c, b, a. 2026-12-22.
- **Small float arrays are structs**: `float v[4]` as `struct { float x, y, z, w; }` (nlFastScreenPoint 22 -> 0, nlScreenPoint 59 -> 10, nlProjectScreen 75 -> 25),
  `out[0]`, `out[1]` as `out->x`, `out->y` (nlProjectScreen 25 -> 0). 2026-12-22.
- `if (x >= G.width) x = G.width;` with the global read twice, not through a `max` local (clip function 0C07528A, 214 -> same code, both games, 2026-12-22).

- **CT1 workspace C holds JP/EU addresses**, not US (wave 8: game_p, gen_rb, gen_vb, gen_cm, gen_ot, gen_aht, gen_alr,
  gen_f; JP minus US was 0x2280, 0x22F8, 0x8A0). fcmp masks them. Take every address from `shdis.py --func`'s pool.
- **CT2 workspace C holds European addresses too** (2026-12-11, first CT2 units: 0C289D0C→0C287E0C,
  0C147500→0C1455E0, 0C2BB4A8→0C2B9708). The side proof maps them (usmap.py), the build does not. Same fix.
- **Separate extern globals vs numeric addresses** (seen 3, wave 8: InitArrow, camSave, MultiRot4Vec). Nearby fixed
  numeric addresses get folded into one pool word plus `add #n`; separate `extern` symbols give Sega's separate pool
  loads. Reuse with `add` between addresses comes from one extern struct accessed by members; Sega's in-place
  `add` steps (MultiRot4Vec) need an `int` local (see below).
  Names of new externs are labels; ct1us.sym names win when the address is there.
- **One address register stepped with `add #n` (`add #16`, then `add #-32`), kept in r4 and not saved**: an `int`
  local holding the address, stepped with `+=`/`-=` and cast at each use. A pointer-typed local (`struct x *p; p++`)
  gives the same adds but SHC puts it in a saved register (r13: push, pop, extra `mov`). MultiRot4Vec, 6 -> 0
  (2026-12-10, `docs/findings/shc-debugger.md`).
- Constant base plus large offset: numeric pointers, locals, volatile and extern struct members all fold into one pool
  word; only an extern **array** of structs (`Car_Data[0].grid`) gives `mov #100,r0; mov.l _Car_Data,r5;
  mov.l @(r0,r5),r5` (InitArrow, wave 8).
- An extern struct used across a call stays in r14 (`mov.w 464,r0; mov.l rX,@(r0,r14)`) (Drv_StartBikePedal, wave 8).
- `*(t + a)` / `*(t + a + 10)` keeps `t + a` in one register for disp loads; `t[a+10]` does not (Drv_CallActionStart).
- An int store whose registers rotated (r1/r3) matched with `extern int x[]; x[0] = v;` (camSave, wave 8).
- Counter `int *cnt = G; *cnt = *cnt + 1;` after a call gave Sega's r4/r3; `G++` gave r3/r2 (camGetOffScript; the
  pointer local and the `+ 1` form changed together, not separated).

- `((int *)p)[5]` or a struct pointer `p->n` gives `mov.l @(20,r3)`; `*(int *)(p + 20)` gives `add #20` (batch 1).
- Offset past `mov.l @(disp,Rn)` range (for example 0x5C, 0x64, or 0x10 on a byte): a struct member,
  `((struct { char p[100]; int v; } *)a4)->v`, gives Sega's `mov #N,r0` + `mov.l @(r0,rN)` (wave 6).
- A local struct type of the exact size gave base-register addressing; a wrong size gave `mul.l` (pilot 1, 48 vs 56 bytes).
- Globals read at constant offsets: write them as struct members, not array indexing (ct2-us AGENTS).
- Take globals through named pointer locals when Sega loads the addresses first, in order (pilot 1).
- A whole-word bit field (`unsigned int f : 32`) when Sega stores through a computed address
  (`mov.w off,r2; add rP,r2; mov.l rX,@r2`) (ct2-us AGENTS).

- **Header words written through a stepped pointer**: `int *q = (int *)area; *q++ = 12; *q = v; q += 40; *q = 0;`. The
  post-increment gives Sega's r3/r2; a separate `q++;` swaps them; struct members give no stepped address (MakeKyakuTakeArea,
  12 -> 0, 2026-12-22).
- `p->voice++` on a pointer to a 12-byte struct gives `add #12` (Voice_ExecuteChannel, first try, 2026-12-22).

- **Table row walked as `row + i*4` with `add`, not `@(r0,rN)`** (CT1, 2026-12-22): point at a struct that holds the array,
  `PATTERN *t; t->id[i]`, not `int *t; t[i]`. signalInit 12 to 0.
- `mov.l pool,r0; mov.l @(4,r0),r0` for a fixed address: declare an array of structs and use `D[0].push`; a plain struct
  folds to address + 4 (Start_chk 4 to 0).
- Array offsets narrow to `exts.b`, `extu.b` or `exts.w` by the **declared array size**. Declare the real size.
- Neighbouring floats: separate externs, not an array (ExecKyakuArea 39 to 0).
- `table + kind * 4 + (flag & 1)` as a pointer sum gives `extu.b` on both parts (Chat_DamnIt 1 to 0).
## Store and load order [store-order] [reload]

- Store the pointer back before the byte store, then read it again: `*(*(char **)G)++ = c; **(char **)G = 0;`
  matched `pfAddChar` (ghidra-pilot).
- Re-read from memory versus reuse the stored value: `if ((e->prev = p->prev) == 0)` (ct2-us AGENTS).
- `volatile` on a store keeps Sega's store-then-load order (syRtcFinish, wave 5).
- **Sega loads a global again that your code keeps in a register:** in CT1 ExecNameEntrySelect SHC kept it unless the later test could also be reached
  by a second path with a store on it. So look for a `case` that falls through, or two tests in a row instead of `else`. The match uses two
  never-taken jumps right after the store, `while (0) goto a; if (0) goto b;` (45 -> 7 -> 0). With `if (0)` for both, one test stayed in the code.
  They are probably not Sega's wording: try the natural forms first. `volatile` made it worse (65 -> 118). 2026-12-23.
- **Stores to a global record: only r1/r2/r3 differ, and Sega loads the store's address before the value? Try `volatile` on the record.** The other sign is
  a chain `a = b = -1` that loads a's address first. CT1 GetCollision 18 -> 4 after ten other spellings of the same address, 2026-12-23 (not linked yet).
- `a += b` instead of `a = a + b` can change load order. A zero stored through a local `z = 0` can move `mov #0,rN`
  earlier (pilot 1).

## Conditions [cond-form]

- `if (m == 0) { x = x & 0xFFFFFFFE; }` matched where `if (!m) x &= ~1u;` did not (`End_Time_Count`, ghidra-pilot).
- `if ((x = f()) != 0)` versus `x = f(); if (x)` changes registers; `a == b` versus `b == a` changes `cmp/eq` operand order
  (ct2-us AGENTS).
- Early `return` versus an `if` block changes layout; if/else order decides block layout and stack slots (ct2-us AGENTS).
- `x ? 1 : 0` for a bit field set from a call, not `!= 0` (ct2-us AGENTS).
- One-bit fields instead of `& mask` tests on a flags byte (no `extu.b`) (ct2-us AGENTS).
- **Switch case that sets a state only when it changes**: `if (y != n) { y = n; z = 0.0f; } break;` gave Sega's r1/r2
  temps and a reload of `y` in each case; `if (y == n) break;` or a shared `goto` gave r3 (FUN_0c059858, CT2 grp_61,
  2026-12-11). The globals were block-scope externs; at file scope SHC folded 0c2b6860 into `y + 4`.
- **A dead `tst Rn,Rn` before a final store** = the same statement written in both arms of `if (Rn)`: SHC merges the
  arms and keeps the test (FUN_0c030f66, 166 -> 85, 2026-12-11).

- **An explicit `default: break;` as the last label of a switch** changes the registers of the loads after the switch: with
  it Sega's r3, r2, r2, without it r2, r3, r3 (Voice_Request, CT2 0C059520, 2026-12-22).
- **`if (a) X; else { if (b) X; else Y; }` instead of `if (a || b) X; else Y;`**: the float constant moved from fr3 to
  Sega's fr5, and SHC still merges the two X arms (MakeKyakuTakeArea, 22 -> 12, 2026-12-22).

- `if (t == 19 || t == 17)` instead of a `switch` with two cases (pcarEnd 34 -> 10); the first operand is tested first. 2026-12-22.
- `return a < K;` as `if (a < K) return 1; return 0;` puts `movt r0` before `rts` (dropOutCheck 3 -> 0). A last `if (m == 2) { f(); }` as
  `if (m != 2) return; f();` moves the callee register from r2 to r3 (technicalCheck, 2 -> 0). 2026-12-22.
- `y < ground` and `ground > y` are the same compare, but the right side is loaded first. 2026-12-22.
- `v = c ? a & X : a & Y; w = v + k;` with the whole sum written in both arms: SHC merges the tails (ParkingCarInit, exact, 2026-12-22).
- `if (a && b)` <-> nested ifs: try both. Nested won in FUN_0c053158 (63 -> 51), `&&` in Put_Ranking (314 -> 234). 2026-12-22.
- **One wrong scratch register inside an `if (a && b) { ... }`: try `if (a) { if (b) { ... } }`.** The branches are the same, but the registers picked
  inside the body change (AdvStateLogo, callee r2 to r1, 4 to 0 after 18 other spellings, 2026-12-23).
- **A bad `fcmp` score can be an exact function.** AdvStateTitle scored 172 and cableCarExec 176 only because their literal pools sit in the middle.
  Run `codediff.py` on every parked draft before you change C, then link (2026-12-23).
- **A separate `if (...) return` restarts SHC's r3/r2 (fr3/fr2) choice; `||` and `else` go on with it.** This explained most register-only
  differences in the nl math library (CT2 0C070E30, 38 functions, 2026-12-22). So try, both ways:
  - `if (a || b) return K;` <-> two ifs with the same return (nlCosec 4 -> 0, nlLog 2 -> 0);
  - `if (c) return A; return B;` <-> `if (c) return A; else return B;` (nlRoundUp 6 -> 0 with else, CT1 nlArcSec 4 -> 0 without);
  - `if (c) { body } return x;` <-> `if (!c) return x; body` (nlFloor 32 -> 0, nlSin 7 -> 0).
- **An empty branch emits no code but moves r1-r3 for what follows**: `if (x == 0) {} else return;` instead of `if (x != 0) return;`, or a
  `default: break;`. In CT1 Put_Pass_Time it took eight zero tests in a row from 12 wrong words to one register. 2026-12-22.
- **Setting a variable inside the condition** fixes registers and pool order: `if (mode = CourseMode, mode == 0)` or `if ((mode = X) == 0)` instead of
  `mode = X; if (mode == 0)` (InitEffect, exact, both games, 2026-12-22).
- `if (++D > 100)` as `D = D + 1; if (D > 100)` (0C046466, 21 -> 0); separate ifs as an `else if` chain with returns (0C046724, 6 -> 0). 2026-12-22.

- **Same test or body in both arms** (CT1, 2026-12-22): write it twice; SHC merges the copies. DispCredit:
  `if (kind == 1) { if (t < on) F(); } else { if (t < on) F(); }` 26 to 4 (`||` form 26, `?:` 19). Chk_DispCredit: the whole
  body once per arm, 23 to 4; `if (x >= 5) f(); else return 0;` instead of an early `return 1` in it, 4 to 0.
- Bit flags as bit fields (`unsigned b6 : 1`) give `tst #imm,r0`: Chat_DontPass 39 to 4. Not for a 2-bit field that is
  cleared or set to 2 (TggleObjShadow got worse, 20 to 42).
- Two tests with separate `if (...) break;` and the bit test in its own local first: getGoiToolSelect 42 to 0.
- Separate `case 1: x = 4; break; case 2: x = 4; break;` hoists `mov #4,r6` across `_bfxlu`; fallthrough `case 1: case 2:` does not (CT1 `camGetOffSelect`, 2026-12-22).
- `return (a && b) || ...;` allocates `r3,r2` per range and emits `rts; mov #0,r0` before `mov #1,r0` (CT1 `pedIsSpecialModel` 32 -> 0, 2026-12-22).
- `if (x == 0) goto ok; if (x != 1) return; ok:` flips the next call target from `r3` to `r2` (CT1 `pedInit` 12 -> 0, 2026-12-22).
- Nested `if (a) { if (b) { ... return; } }` keeps `mov.l r1,@(r0,r14); bra; nop` out of the delay slot (CT1 `carBalanceRoll`, 2026-12-22).
## Arithmetic and constants [arith] [float-lit]

- A CT1 constant a few units below the decimal value can be a product cut off by `-round=zero`: 3D968729 is `0.735f * 0.1f`, not `0.0735f` (2026-12-22).
- `x = x - f*A + f*B;` as `x -= f*A; x += f*B;` gives Sega's `fmac` (nlSinfReduce, 8 -> 0, 2026-12-22).
- `t / (y + 1) + C` as `y += 1; t /= y;` in their own statements (nlArcTan, 45 -> 0, 2026-12-22).
- `*p = (*p & A) | B;` as `*p &= A; *p |= B;` with the other operand in a local (nlLdexpf, 58 -> 36, 2026-12-22).
- `x <= 0.0f` is one compare, or two when Sega wrote `x < 0` and `x == 0` apart (nlLog, 2026-12-22).
- The place of a float parameter in the prototype counts: before the pointers (nlScreenPoint, 10 -> 0), or third (Put_Motion2D, 2 -> 0). Try every place. 2026-12-22.
- `unsigned short` angle variables passed to an `int` parameter (four functions of CT2 0C0534D8, 7 -> 0, 2026-12-22).
- `w = width(s);` alone in a float local before the arithmetic (Init_Adv_Global_Parm 91 -> 0, FUN_0c053456 11 -> 0, 2026-12-22).
- Absolute value is `_builtin_fabsf(x)`, not `fabsf(x)` (US_0c074790, 27 -> 0, 2026-12-22).

- Plain signed `/ 2` matched the `shar/addc` sequence; an unsigned shift trick did not (pilot 1).
- Write floats as float literals so SHC puts them in the function's own pool (pilot 1).
- `unsigned` can change which constant register is shared (ct2-us AGENTS).
- Multiply form: `n * 12 + g` (Ghidra's shape) matches `CourseTableGet` once the unit has `-extra=a=400`.
- **Extern declaration order sets load order** in `a - b - c` of globals: declaring `nlLocF8` before `nlLocF0` gave
  Sega's load and `fsub` order (nlLocate, CT2 grp_97, 2026-12-11).
- **Chained `A = B = x`** to two fixed addresses gave Sega's one shared shift temp and store order; two separate
  statements did not (`QACR0 = QACR1 = p >> 24`, FUN_0c030f66 43 -> 29, 2026-12-11).
- `x *= c;` instead of `x = x * c;`, and `sy = sx = v;` in Sega's store order, both move float registers. 2026-12-22.
- `d + num` as `to - from + num` when `d` is only a shorthand (convergeRot 0 at once, 0C04707E 4 -> 0). 2026-12-22.
- `/ 32768.0f` as `* 3.0517578125e-05f` (0C046498, 2 -> 0). Count shifts before reading a factor: three `shll2` and one `shll` are x128. 2026-12-22.

- `tbl[x << 1]` and `tbl[x * 2]` order the shifts differently (Chat_DontPass 4 to 0).
- A constant loaded **before a call** and compared after it is a local set before the call: `on = 50; t = n % 60;`
  (DispCredit 4 to 0).
- **Ternary multiply operand order**: `(cond ? 1.0f : -1.0f) * arr[i].x` evaluates `arr[i]` after the branch and emits `fmul fr2,fr3` instead of `fmul fr3,fr2` (CT1 `camGetOffShot1`, 2026-12-22).
- **`dot *= -1.0f;`** emits `fldi1; fneg; fmul` whereas `dot = -dot;` emits `fneg` (CT1 `camGetOnMid`, 2026-12-22).
- `nlGetAverageVector(a, b, wa, wb, dst)` (float weights before `dst`) matches delay-slot scheduling across callers (CT1 `0C06381C`, 2026-12-22).
- **Unprototyped callee `int CheckClipping();`** reproduces retail's mixed `float` (`fr4`) and `unsigned short` (`r5` `extu.w`) call sites in the same file (CT1 `crowdSpawn`, 2026-12-22).
- One `float d1 = 300.0f;` local plus literal `300.0f` reproduces `fmov.s @r0,fr6; fmov fr6,fr7` (CT1 `pedDraw` 41 -> 20, 2026-12-22).
- `float *p = D[i];` (2D `float[][4]` row pointer) hoists `p+1..p+3` into `r9/r12/r13` instead of indexed `@(r0,rN)` (CT1 `carBoxVertexInit`, 2026-12-22).
- A constant a few units off a round decimal can be a product: `0.1366666f * 2.1f`, not `0.287f` (CT2 0C02F1C8; 2.1 is a CT2 speed factor).
  codediff says 0 either way, only the link shows it.
- `void *lightL[8]` indexed as `lightL[lod * 4 + l]` emits one `shll2` for `lod` instead of two (CT1 `putCarModel`, 2026-12-22).
- `0.0001f * 0.0001f` gives `0x322BCC76` under `-round=zero` (CT1 `carBalanceRoll`, 2026-12-22).
## Loops [loop]

- **Two arrays cleared in one loop**: index both, `for (i = 0; i < 4; i++) a[i] = b[i] = 0;`. A pointer local for one of them loaded the two addresses in the
  wrong order (InitEffect, exact with a plain `for` in both games, 2026-12-22).
- `x[++side & 1]` instead of `side++; x[side & 1]` (0C046D8C 153 -> 56, 0C046FDE 2 -> 0). Give each loop its own counter and pointer. 2026-12-22.

- A plain `for (i = 0; i < 8; i++)` with no temp and no final `return` (FUN_0c05f834, FUN_0c058e82, wave 6).
- A loop over a byte pointer with a plain `for` (FUN_0c07d298, wave 7).
- Our generated byte-copy loops are often struct copies (see Struct copies).

- `if (x == K) continue;` instead of `if (x != K) { ... }` around the rest of a loop body (Put_Ranking, 234 -> 146 changed instructions, 2026-12-22).
- Set a stepped pointer right before the `for` (FUN_0c052fcc, 44 -> 0, 2026-12-22).
- Try a plain `for` first: nlTan went 23 -> 0 with it (together with its return shape, 2026-12-22). The next one is for when it fails.
- **Sega enters the loop with a `bra` to a test at the bottom, and `i * K` stays a `mul.l`**: `i = 0; goto test; do { ...
  test: ; } while (i < 12);`. Plain `for`, `while` and an all-goto loop did not give it (MakeKyakuTakeArea, 67 -> 26, 2026-12-22).
- Loop steps come out in reverse: `i++; p++;` gives the `add` of `p` first (MakeKyakuTakeArea, 2026-12-22).
- Use the literal bound in the store and in the test, not a variable `n` (MakeKyakuTakeArea, 24 -> 22, 2026-12-22).
- `for (i = 0; i <= 255; i++) tab[i] = len;` gives a stepped pointer with `cmp/hi` (FUN_0c048ff8, first try, 2026-12-22).
- **`i = i + 1` instead of `i++` in the `for`**: same instructions, but the counter ranks higher (5 -> 7) and wins the better register or
  stack slot (FUN_0c049f58, 5 -> 0; better on 3 other functions, 2026-12-22). `++i` and `i += 1` do nothing.
- **`p = p + 1`** raises loop-pointer `priori` above globals (`entryCarPut`, `carListShiftBack`); `i = 0; for (p = ...; i < N; i++, p = p + 1)` matches both preheader scheduling and pool order (CT1 `carListShiftBack`, 2026-12-22).
  **Choose per loop**: changing every loop of a function can fix one tie and break another. CT1 cableControlExec needed `j = j + 1` in the first of its
  two `j` loops only (6 -> 0); all of them together gave 18. The same goes for a pointer step, `p = p + 1` (carListShiftBack 22 -> 8).
- **Where the loop variables are first set counts**: all in the `for` header with the global read twice, `for (n = count, i = head, s = &tbl[head]; ...)`
  (ExecSpark 209 -> 0 together with `goto next`), all before it (entryCarPut 8 -> 0), or split (carListShiftBack 8 -> 0). Try the three. 2026-12-22.
- `goto next` to a label at the end of a `for` body stops SHC moving loop constants out of the loop (SetObjFly 81 -> 67, 2026-12-22).

## Locals and registers [scope]

- **A call result set inside the test**, `if ((len = nlLength(a, b)) < limit)`, lives shorter than one set in its own statement and breaks a tie
  (ExecSetObject 18 -> 0; as its own statement 3). 2026-12-22.
- **`limit = n > limit ? n : limit;` instead of `if (n > limit) limit = n;`** (pcarTurnSelect 24 -> 0; with `max` in a local, carBalanceRoll 8 -> 0). 2026-12-22.
- `if (a) { if (b) { ... } }` instead of `if (a && b)` lets the scratch registers carry on (carBalanceRoll 25 -> 8). 2026-12-22.
- A row pointer set before the other pointer, `float *box = D[i];` then `box[1]` (carBoxVertexInit 89 -> 0; 10 when set after). 2026-12-22.
- How zero stores are chained decides the order of r12 to r14: try one statement plus a chain, and two chains (ExecNameEntryScroll 30 -> 0,
  gameState14 46 -> 0). 2026-12-22.

- **Right instructions, swapped registers or stack slots: ask the compiler first.** `python3 -I tools/shcdbg/webs.py one.c --flip i o` prints
  every variable's priority and the smallest change that swaps the two (`docs/findings/shc-webs.md`, SHC 5.1r03). It replaced about 1,500
  blind tries on FUN_0c049f58 (2026-12-22).
- **Cut a function out with its neighbours' definitions, not prototypes.** If it passes the address of a function from the same file, a
  prototype adds a shared constant and flips ties all over. Thousands of tries went into `FUN_0c062bda` this way; the plain C was already exact
  (2026-12-22, `docs/findings/shc-webs.md`).
- `python3 -I tools/shcdbg/allocsim.py one.c --func -1 --want 3=r5 --want 6=r4` replays the allocator and lists which one or two priori changes
  give Sega's registers. Random rewrites reach only a handful of really different webs (8 in that case), so ask before you sweep.
- Constants loaded once at the top of the function, or a loop whose uses count as if it were none: look for
  `while (p) { NODE *q = p; if (skip) { p = next(p); continue; } ... p = next(p); }`, with the step written twice.
- Neighbouring globals written as one struct or one array add a shared constant and shift every rank in the function (same doc).

- A block-scoped temporary can stay in a register where a function-scoped one spills (ct2-us AGENTS).
- **Block-scoped struct locals inside `switch` cases** (`case N: { NLpoint3 eye, tgt; ... } break;`): SHC reuses the exact same stack offsets across disjoint cases, but distinct per-block symbols stop `shcmdl` from tail-merging calls across cases before regalloc — preserving full callee `priori` (CT1 `camGetOffShot1` r8/r9 swap and `camGetOffShot3` regalloc + 16B merge, 2026-12-22).
- `extern struct { CAR *p; } D;` with `D.p->grid == 56 || D.p->grid == 65` gives Sega's `mov.l @r3,r4; mov.l r4,@(4,r15)` dead spill (CT1 `putTrainModel`, 2026-12-22).
- `int t0 = (int)(x); unsigned int t = t0;` adds 1 zero-cost web to break a `profit=-6` quicksort tie (CT1 `carBalanceRoll`, 2026-12-22).
- Local declaration order does not change stack slots; if/else order does (ct2-us AGENTS). **Not so for float locals**: their order changed the
  score and which value stays in a register (nlPerspective_L 52 -> 66, nlPerspectiveX 243 -> 254, 2026-12-22).
- **Two struct locals: the last one declared gets the lowest stack address** (three exec functions of CT2 0C043278, 2026-12-22).
- Order of initialised locals counts: `int i = 1` before `float s = 0.0f` (nlLog, 6 -> 2, 2026-12-22).
- **A float local can cost a register**: `f += off` made SHC keep a third address in a register; writing the
  `(float)(w * a4)` conversion inside each branch kept Sega's two (nlLocate, 2026-12-11).

- **Start every rewrite of generated C by dropping `register` from the locals**: it brought 578 functions closer, more than
  any other rule (learn-step2.md, 2026-12-22).
- **Exception: `register` on a group.** It adds 65,535 to a local's priority. Marking the loop counter *and* `room`, a local used only before the
  loop, took SetSpark 177 -> 104; the counter alone gave 174. Look for it when loop parameters are on the stack while constants used once
  have registers. CT1 0C036A40 and its CT2 twin, 2026-12-23.
- **An assignment inside a condition can keep a local in memory** (`webs.py --raw` prints "MEMORY ALLOCATED": it never competes for a register).
  Nested ifs with `n = (n + 1) >> 1;` as its own statement: SetSpark 104 -> 0 (both parts changed together).
- **Give one local a second name for a group of its uses.** `first = area;` at the top, used only after the loop: Check2DAreaDX 6 -> 0. Splitting
  a local in FUN_0c02e7a6: 6 -> 0, after thousands of other wordings. `nudge.py` tries all of these (dk-match section 6).
- **Two assignments in one comma list are not the same as two statements.** `for (z0 = p->z - pos->z, i = 4; i != 0; i--)`: Check2DArea 4 -> 0. The two
  values overlap for the allocator. Setting `t`, `i` and `found` in the `for` header, with `D[i]` in place of a stepping pointer: FindCollisionHit 6 -> 0.
- **Two float products with swapped operands:** GetCollision2DHeight went 62 -> 28 with `register` on `x1, z1`, -> 8 with `z1 = p->z; z1 -= pos->z;`, -> 0 with
  `x0, z0` declared before `x1, z1`. One function only, 2026-12-23.
- **The order in which float locals are declared picks the operand of a product that gets copied:** the local declared first comes first. Seen in two
  functions (GetCollision2DHeight 8 -> 0, CheckColliPoleEdge 29 -> 20 with only `s` declared before `ex` and `ez`). `webs.py --raw` on both
  versions, then a diff, shows it directly.
- **`if (x) { ...; return 2; } else { return 0; }` is not the same as an early `return 0;`.** With both arms written out it took CheckColliPoleEdge from
  9 to 0, together with the normal scaled in two steps, `nx = dz; nz = dx; nz *= inv; nx *= inv;` (one search, not tested apart). 2026-12-23.
- **Constants loaded at the top of a function, ours later?** Write the statement that uses them in both branches in front (nd_Exec_Puru2: `pdVibStart(...)` in both
  mode branches, 36 -> 30). SHC merges the copies, but the leftover block pulls the loads up. `webs.py --raw` shows them as `NO_DOM`.
- **A callee's address stays in a saved register though it is called only twice? One call is inside a loop.** `for (;;) { if (buStat(d) != -1) { nlFree(b); return 0; } }`
  in place of `while (buStat(d) == -1); nlFree(b); return 0;`: SaveVMSicon 11 -> 0, SaveBackupData 89 -> 44 (then `break` before the last call and `int`
  parameters in a prototype: 0). CT1 0C039994, linked, 2026-12-23.
- `f(size = n * 512)` puts the local on the stack (SaveVMSicon 55 -> 11). `err = n; if (n != 23)` with the result in its own local first: LoadBackupData 4 -> 0,
  where `if ((err = f()) != 23)` stayed at 4. `if (op == 1)` in place of a one-case `switch`: BupProgressCallback 4 -> 0.
- Two zero bytes after a string where one is enough: the source has an explicit `\0`, as in `"OK\0"`.
- Many tiny "functions" in a row that each load one address can be the arms of one `switch` (the error texts of the save file: 45 rows of `functions.txt`, two real functions).
- **Several exits with the same clean-up: write the clean-up and `return;` in every arm,** no shared goto. SHC merges the copies and the address loads at the
  top come in Sega's order. CT1 pedDraw 12 -> 0; without the `return` in each arm 96 shapes stayed at 56 or more.
- `else { dist = 1200.0f; if (z > dist) ... }`: a float local used again for a constant gives the constant that local's register. crowdTask 8 -> 6. Counters
  set to zero where they are used, `spawned = 0; car = ...; for (i = empty = 0; ...)`: 6 -> 0.
- `if (half) d = a * h * 0.5f; else d = a * h;` written out: pfSize 15 -> 0, pfPutSEGALogo 28 -> 0. `if (!(z > 0.0f)) return;`: pfSetZ 10 -> 0.
  `*((p = header) + 2) &= x; *(p + 2) |= y;`: pfSetFont 24 -> 0. A hardware header as `int[8]`, not a struct: pfSetFilterMode 8 -> 0.
- **The CT2 twin may have other constants:** the far distance is 1000000.0f in CT1 and FLT_MAX in CT2. codediff sees no difference, `port.py` does.
- **`for` with `continue` puts the loop's constants in the wrong block? Write `while` with `i++;` at the end and `i++; continue;` in the early path.**
  putCourseCity 63 -> 10, putCourseSpline 315 -> 12 (there together with nested `if` for `&&`).
- `do { nlPopMatrix(1); return; } while (0);` in ONE of two equal arms keeps SHC from joining the arms before it picks registers: PutCourse_Sky 6 -> 0.
- Ranges that all return: no `else` between them. PutCourse_CheckPiece 270 -> 14. Float parameters before the ints there: 376 -> 270.
- `if ((sec = f(...)) == -1) return;` swaps two stack slots (putCourseSpline 12 -> 4); `int i = 0;` as an initialiser at the right place among the
  locals: 4 -> 0.
- Linked list insert as one chained store, `tail[kind] = tail[kind]->next = p;`: ChangeColliObj 20 -> 0. `if ((p = alloc()) == 0) { return 0; } else { ...; return 1; }`:
  SetColliObj 50 -> 0. A shape table as `float [n][4]` walked by a `float *`, not a struct: colliBoxShapeInit 36 -> 0.
- **Float parameter first:** `HomingAngle1(float rate, int goal, int *ang)` 44 -> 28; `t` as second parameter, SklSfPlay 3 -> 0.
- A callee outside your unit that Sega loads again at every call: take its address from an `extern int` object. SklPlay alone 545 -> 62. A plain extern keeps it in a register.
  In the real file the callee sits more than 4 KB away in the same source, so leave the stand-in out of a unit.
- Model addresses as scalar externs used with `&`, one per model, not an array: SklPlay 907 -> 288. One-case `switch` for `kind == 35`: 142 -> 62.
- Matrix cells through an int cast, `*(float *)((int)&D + n)`: sklRotate 10 -> 0. Locals in the order sx, sy, sz, cx, cy, cz: 50 -> 10.
- **Put neighbouring drafts into one file before you tune them.** getNearLineIndex 12 -> 0, getNearCoursePoint 8 -> 0, getRootDistance 8 -> 0 with no other change.
- **Drop pointer locals to global arrays:** `D[0].on` written at each use took goiToolLight 35 -> 0, `D[1].push & a ... D[1].push & b` took goiToolCourseMap 22 -> 10.
- `if ((l = p->next[side]) == 0)` in one expression: getNearLinkedLine 4 -> 0. No `break` after the last case: getNearCoursePoint 12 -> 8. CT1 0C049612 and
  0C048E4A, 2026-12-23.
- `fill.py` says "cannot reach" and the unit starts 2 bytes past a longword: try `+align-long-pools` on line 1.
- **Try the types of shared globals on every function of the file.** `int` in place of `unsigned int` for one global opened nd_Exec_Puru2, and all earlier tries on
  ndPuru2Start had been made with the wrong type (13 -> 6 after the change).
- **No value on the way out?** If Sega sets r0 on one path only, the source may have no final `return` (ndPuru2Stop 5 -> 0, TrainCarInit). Check the callers and
  say so in a comment. Never drop a value that Sega does return.
- **Changing a parameter instead of using a new local** decides float registers: `v = *x; target -= v; v += target * rate;
  *x = v;` gives `fmac` with the difference in fr0; `v += (target - v) * rate` puts the rate there (FUN_0c048fd6, 4 -> 0).
  `v = *y; tx = ty; tx -= v;` in that order (HomingPosXY, 8 -> 0). 2026-12-22.
- **Splitting `x = (float)n * size` into `x = (float)n; x *= size;`** moved two floats to Sega's registers (PutGridPoly, 170 -> 133,
  not finished, 2026-12-22).
- `(*D).f` and `D[0].f` give a pointer different register priority. Try both. 2026-12-22.
- Swap the order of two struct locals early: `VEC w, v;` for `VEC v, w;` took 0C04739A from 62 to 14 (codediff), while `fcmp` called it worse. 2026-12-22.
- **Calls to a function in the same file, too far for `bsr`, load the address again each time.** An extern called three or more times is kept in a saved
  register. So repeated loads of one callee mean it is in the same Sega file (road network, 2026-12-22).

## Compiler options [flags]

- **Check `-extra=a=400` before rewording a CT1 function.** extRand had been given up on after 22 wordings; the option alone fixed it (2026-12-22).

- **CT1 game code needs `-extra=a=400`** (undocumented SHC option): it puts a `nop` after every `mov Rm,r0`.
  Header: `/* @unit <start>-<end> -extra=a=400 */` (crazy-taxi-decomp/docs/engine.md "The compiler"; its exact psg.c
  also has `-macsave=1`). Range: US 0C020000 to the `nl*` library (about 0C0739C0). Retail scan: 663 of 664
  `mov Rm,r0` there are followed by `nop`; runtime, SDK and `nl*` code: 0 of 547, so those units must not use it.
  CT2 game code: no hits (not needed). It fixed CourseTableGet, AngleR_Set, Psg_GetCharaKind and KyaCamera; all
  17 earlier saved CT1 matches still pass with it. game_p as a whole: 25 functions better, 14 worse (callSaveData
  3 to 95, not studied). [Findings](../../../docs/findings/nop-after-mov-r0.md) (2026-12-10).

- Options go in the unit's `@unit` header (ct2-us AGENTS, Matching notes). SHC 5.1r03 lists `-optimize=0|1`,
  `-speed|-size`, `-loop`, `-inline`, `-rtnext`, `-case`, `-abs16`, `-align16` (pilot 1).
- Library-style code padded with `nop`s to 16 or 32 bytes was built with `-align16` (ct2-us AGENTS).
- On FUN_0c059908, default, `-speed` and `-optimize=1 -speed` all gave r3 and score 4; `-optimize=0` was worse
  (score 9) (batch 1, register probe).
- **CT2 game code: 5.1, `-size`, `-macsave=0`, no `-extra`** (full sweep, 2026-12-10,
  [ct2-hidden-options](../../../docs/findings/ct2-hidden-options.md)). 5.1r03, r04, r08 and r11 give identical scores on
  every function; real r13 moves 9 of 2,434 by 1-5 points. 5.1r01 slightly worse; 5.0r31/r32 lose 7 score-0
  functions, 5.0r26/r28 lose 52. Every `-extra` value that changes game code makes it worse; `a=1000` is not Sega's
  (retail loads 16-bit constants from pools 1,631 times). The old "r04-r13 lost 58" came from failed compiles
  (r04-r13 at `-size` write nothing for `gen_a.c`) and from `hyb/shc-v5.1r13` being 5.0r32 (fetch.sh bug, fixed).
- **`-macsave=1` shows only in functions that use MACL**: `sts.l macl,@-r15` anywhere in a file means the whole file was built with it.
  123 open CT2 functions have it and none of our old C did. Needed by 0C066234, 0C02D750 and CT1 0C034EC8 (2026-12-22).
  CT2 game files usually want `+res00` as well.
- **CT2 `nl*` library (0C07A000-0C080000): `-extra=a=400` per unit, only where retail shows it.** 42 of 92
  `mov Rm,r0` there have the `nop`; game code 1 of 535; 0C080000 up 0 of 501. Decide per unit from the retail scan.
- **Hidden `-extra` keys** (reshaped's SA docs, collected in ct2-hidden-options.md): reg, temp, asm, pep, gen, back,
  mdl, frt, cnt; `a=` is asm. `a=800` aligns pools to 32 bytes (CT2's Kamui pair kmiCopyToPVRMemory/FromPVRMemory
  needs it); `a=400` = `nop` after `mov Rm,r0`, except a copy in a delay slot and a `mov r15,Rn; add #d,Rn` stack
  address (shckit patches.md; explains CT1 replayChangeControl). CT2 game pools are not 32-aligned (chance level);
  fill before a 32-byte boundary is `09 00` (a real `nop`), which asmsh or SHC 5.1r04+ writes.
- **Katana SDK code: use reshaped's SA2 routes, not ours.** SA2 builds SDK C with real 5.1r13: `-size` (most),
  Kamui `-speed -noloop -extra=a=800`, backup `-optimize=0`. See dk-sweeps and
  [sa2-sdk-vs-ct2](../../../docs/findings/sa2-sdk-vs-ct2.md).

- **CT1 game code: try `+r01` (SHC 5.1r01) and `-round=zero` first.** Over 1,176 open CT1 functions 5.1r01 beats 5.1r03 on 55, loses on 9, and loses no
  score-0 function (-837 points; 5.0r32: 83 better, 190 worse, 5 zeros lost). The sign in Sega's code: an array offset is narrowed,
  `shll2 rN` ... `exts.b rN,rN` or `extu.b`; in a probe 5.1r03 to r13 never did that. It narrows by the declared array size, so give tables their real size
  (`tbl[2]`, not `tbl[]`). Needed by CT1 0C0568A4 and 0C057E24; four files beside them match with either. The guide for CT2 (5.1r03) does not
  change. `build.sh` needs `SDK_R01_PATH` in `ct1-us/.env` (start.sh writes it). `fcmp.py` follows `+r01` and `+r32` too. 2026-12-22.
- **CT1's nl math library is SHC 5.0r31 or r32, not 5.1r03, with `-round=zero`**: `+r32 -align16 -macsave=1 -round=zero` (CT1 0C074860, same output
  from both, 2026-12-22). With 5.1r03 17 of 38 functions matched, with 5.0r32 26, before any CT1 edits. Signs: 2.0 and -1.0 come from the pool instead of
  `fldi1` + `fadd` or `fneg`, and pool constants are cut off, not rounded (pi*2 = 40C90FDA). Exact constants then need all their digits
  (`1.57080078125f`). Run
  `python3 tools/shcmatch/whichshc.py ct1 <start> <end>` before the first try: it finds these signs in Sega's code. In CT1 every game function with a sign
  looks like 5.1, and 21 of 24 in 0C074000-0C07C000 look like 5.0 (nlLUDecomp, nlMirrorDouble and nlRotateV look like 5.1). In CT2 only 0C079000-0C07B000 (the nlMv file)
  looks like 5.0: 4 functions, not compiled yet.

- CT1 game code: SHC **5.1r01** (`+r01`) with `-macsave=1 -extra=a=400 -round=zero`. extRand, Chat_DamnIt and Sound_Execute match
  only on r01, not r03 (CT1, 2026-12-22).
## Pool placement [pool-place]

From reshaped's Sonic Adventure decomp (TOOLCHAIN.md:213-224, njModel.c:245-260; Kyle Mayer's write-up, 2026-10-29).
Use these when the instructions match but the literal pool sits in the wrong place. Tag each one in the C with a
comment saying why it is there (`/* @hack pool: ... */`), and log it in the ledger.
- **A `#pragma asm` block holding only a comment flushes the pending pool** behind a branch at that point. Checked on
  our SHC 5.1r03 (2026-12-10): `; flush` inside one arm of an if/else moved the first pool after that arm with a
  `BRA` over it. An empty block does nothing.
- **`#pragma inline_asm(f(size=n))`**: SHC uses the declared size of an inline body when placing nearby pools.
  On 5.1r03 a comment-only marker with `size=148` reproduced the `nlLocate` pool and kept direct calls. A regular
  `#pragma asm` barrier added an indirect call and changed the pool. [Proof](../../../docs/findings/nllocate-pool-order.md).
- **Case label order**: listing one case label first moved a pool to Sega's place in Sonic's player code (the last of
  68 functions to match).
- **`long` vs `int`**: same width, different code. SHC compares `long` with `unsigned int` as signed, and `int` with
  `unsigned int` as unsigned (TOOLCHAIN.md:213).
- Candidates to try: the Open "mixed group units move the shared pool" case, and pools off by one in otherwise
  matching CT2 Kamui code.

## Open (do not burn tries; log `open` and move on)

- **Two float constants swapped between fr12 and fr13** (CT2 Put_Pass_Time 0C051E22: 252/255 and 143/255; its twin in ExecEffect 0C02E7A6 is solved by second names
  for one local, see `ct2_0c02dfa8.c`). The two constants have equal profit in `webs.py`; which goes first changed with functions defined earlier in the file
  (measured on 0C02E7A6, 2026-12-23), so an edit that adds or removes a web can flip it. Everything else in the function agrees. Tried without any effect: at least 1,800 and 2,200 automatic wordings (literal spellings, float locals and their order,
  operand order, arm order, `switch`) and 16 option sets on 5.1r01, 5.1r03 and 5.0r32. The Crazy Taxi 1 versions match. Not tried: the functions earlier in the file.

- **The nlPerspective family** (CT2 0C0745B0 and 0C074EB0; w5 and w6, about 175 tries, 2026-12-22): the wrong callee-saved register holds the nlTan, cosine and
  ArcTan pointers. Best so far 22, with a `#pragma inline` helper for `nlArcTan(1.0f / x)` in the else arm only. Not tried: a permuter that only adds,
  removes and reorders float locals.

- **A parameter saved on the stack and copied to r6 before the call**: Sega does `mov r4,r6` first, SHC stores r4 and reloads it
  (HomingPos1, CT2 0C048DB0, 4 words, both games; 41 variants, 2026-12-22). Closest: `p = pos; q = p;` gives the early copy but
  keeps `pos` in r14. The rest of 0C048D0C is exact.

- **Mixed group units move the shared pool**: matching Drv_CallActionStart (small_c) moved the unit's pool into
  carSpeedGripScale (36 to 79). small_c mixes functions of different Sega files. Use units from
  `poolgroups.py`/`groups.py` in real order; the match is held in the ledger (wave 8).
  2026-12-10, rule found with the SHC debugger (`docs/findings/shc-debugger.md`): at each RTS/BRA/JMP SHC puts the
  pending pool after the previous branch when pending code + literals + this block > 972 bytes (462 while a MOV.W
  literal is pending). Run `tools/shcdbg/scripts/pooldump.py` on the unit in Sega's order: it prints every branch's
  margin. In Sega's real group pg_185 the new Drv_CallActionStart keeps Sega's pools (margin +2) and the old C adds
  one (-2), so the held match is right on pool grounds.

- **Register choice depends on file position.** Pool register of a store or load to a fixed address: ours r2 or r3,
  Sega r1, r2 or r3 (FUN_0c0293d4 r2/r3, FUN_0c059908 r3/r1, FUN_0c071920 r3/r2, ExecRenderTexture1st r2/r1). Probe:
  the register alternates with the number of earlier functions in the file, so it depends on Sega's real file order.
  Not fixable inside one function (batch 1, register probe). Plain temps too: gdCiGetStat `mov #1,r2` vs `r3` (wave 7).
  2026-12-10: SHC rotates the address-temp register r2/r3 by what **earlier functions in the file** used; empty
  functions change nothing. `tools/shcmatch/regpos.py` shows it: FUN_0c071920 (ours r3, Sega r2) scores 0 after an
  odd number of storing functions. Score 0 there = the C is right; log `"idiom": "position"` and stop.
  2026-12-10, cause found with the SHC debugger (`tools/shcdbg/`, `docs/findings/shc-debugger.md`): SHC takes the
  highest of r3, r2, r1, r0 that the **previous function with register picks** did not leave in its AVOID mask (same in
  5.0r10, 5.1r03 and 5.1r13). Sega's r1 = the previous function ended with r2 and r3 (not r1) in it, e.g.
  `*(int*)A = 0;`. Our neighbours' C is not Sega's, so it sets another mask: FUN_0c059908, ExecRenderTexture1st,
  FUN_0c0293d4 and FUN_0c071920 all wait on an unmatched predecessor (table in the findings). Run
  `tools/shcdbg/scripts/regpick.py` on the real-order file; fix the predecessor, not this function.
- Alignment `nop`s before a shared exit: nlIntrClearEvent has 4 (8 bytes); everything before them matches (wave 7).
- Dead push with a callee whose prototype has fewer parameters: cvFsError, FUN_0c14e0be, FUN_0c0656b6 (ours pushes,
  Sega does not). Widening the prototype is not the fix: `int f();` plus a 5-argument call gave a full `jsr` frame, not
  Sega's `bra` (wave 7).
- Second pool address: SHC computes it with `add #8,r4`, Sega loads it from the pool (FUN_0c07a2c0, best score 2, wave 7).
- Argument push order: Sega `mov.l r4,@-r15` after the pool loads, ours `add #-4,r15` first (3 functions, 17 tries; no SHC
  release changes it) (batch 1).
- Dead push before a tail jump to a function with an ANSI prototype: FUN_0c071a60 (wave 6).
- A `nop` before the final `lds` (FUN_0c07d904, 10 variants). Untested with `-extra=a=400` (see Compiler options).
- `mov r4,r14` placed later than Sega's (nlMvSendFan3, wave 4).

## CT1 lessons, 2026-12-22 [ct1-batch]
Each line was scored on the function named; the number is instructions that differ, before and after.
- **A callee address loaded again at every call (`mov.l pool,rN; jsr`), never kept in r8-r14, means the callee is defined in the same
  source file but too far for `bsr`.** Any other callee used this often is kept in a register. windowCardDriveError 62 to 16 with a stand-in
  `PutVM_Message` body 5 KB earlier in the file. The stand-in is a probe only: match the whole file (it starts at or before 0C03B540).
- `mov r2,r3; jsr @r3; mov.l r2,@r15` = `f = Func; f();` with a local function pointer (AdvStateReplayInit 22 to 0).
- `switch (global)` that stores the matched value back (`D = D_sw;` in `case n`) reuses the switch register (AdvNextCourseMode 11 to 0).
- Separate calls in `if`/`else` beat `?:` in the argument (AdvStateReplay, init_Title2); the test must keep Sega's sense.
- A float call result in its own local, sums inside the next call: `len = pfLength(s); pfLocate((float)x - len * 0.5f, (float)y);` (20 to 0).
- `fneg` + `fmac`: `-(p->z - r * K) > _builtin_fabsf(p->x) * D` (CheckClipping 26 to 0).
- `movt r0; rts; nop`: `if (cond) return 1; return 0;` (3 to 0).
- A big expression written out in both calls (macro `ANGLE(deg)`) gives the dead stack save and shared stack temp (25 to 0).
- A global array of unknown size, `D[0].push` written twice, gives a dead `mov.l r5,@r15` (padStepIndex 6 to 0).
- Float parameter position matters: try it first, last and between the pointers (Bezier, HomingPos1, nlGetAverageVector, PutVM_Message).
  `floatpos.py ct1 <file.c>` tries every place for every callee. A wrong place can show as one swapped instruction in the caller:
  `getCourseDistPoint(int dir, float dist, VEC *from, ...)`, trainExec 4 -> 0.
- `s = sqrt(x); s = 1.0f / s;` with one variable (carSteering 38 to 0).
- `&p->field` is computed again at each use, `&p[1]` is kept: use a struct of two members for a pair (LetsPlayTennis 32 to 0).
- Separate locals, not an array, when each use rebuilds `mov r15,rN; add #k` (drvPredictPath 119 to 37). `&D[i], &D[i] - 1` shares one
  scaled index (37 to 20).
- `x = 0.0f; z = 0.0f;` as two statements gives a zero register and two copies (19 to 0).
- `mov.b @r3,r0; or #64,r0; mov.b` through a pointer = bit field set (`p->drawn = 1`, 16 to 0).
- `(D + 1)[i * 2]` gives a second pool address; `n <<= 1` gives `shll`, `n *= 2` gives `add`.
- **fcmp cannot score a literal pool in the middle of a function** (it counts every pool word). If only `d000/0dea` lines differ, the code
  is equal: link it. A link that differs only in pool words is a wrong address in `functions.txt` (replayChangeControl was listed 2 bytes
  early, on the last function's delay slot).
- **A function that restores `pr` and then runs straight into another prologue (or a leaf body) is two functions.** The first ends in a tail
  call to the next one in the file, and SHC drops the jump. Split the row in `functions.txt` (Init_Balloon, Exec_Crazy_Balloons and
  Exec_Balloon_Event, all to 0).
- `if (x) f(p); else f(p);` leaves only the test: `mov.l @(r0,r14),r2; tst r2,r2; bsr f` (Exec_Balloon to 0).
- An initialized local array or struct can hold function names too. It needs `@data START-END` right after the unit range, and a `D` row in
  `functions.txt` at each end of the table (Drv_CallActionStart 25 to 0, initCamera, Move_Balloon).
- Declaration order counts: `CAR *car = &D[no];` before `VEC front = {...};` computes the index before the copy (initCamera 28 to 0).
- One struct for neighbouring vectors (`HOMING { pos, speed, old }`), not a `VEC[3]`, frees a register (initCamera 41 to 28).
- `&D[i]` index width: known array size up to 127 bytes gives `exts.b`, up to 255 `extu.b`, larger `exts.w`; unknown size gives none.
- `D[0].field = x` with an array of unknown size gives `mov #off,r0; mov.l rN,@(r0,rM)` (GS_StartWait 14 to 0, Exec_Crazy_Balloons 7 to 0).
- An address literal `((char *)0x0C30C000)` used twice as an argument stays in a saved register; an `extern` does not (req_load 80 to 24).
- `switch (x) { case 2: A(); break; default: B(); }` instead of nested `if` moves the r2/r3 rotation (req_load 16 to 0).
- **Only r2/r3 swapped in a sum or load from a table? Try the extern as a plain scalar.** `extern int mot;` with `x += (float)mot` takes r3 before r2,
  `extern int mot[];` with `(float)*mot` takes r2 before r3 (psgEnterState4 12 to 0, linked MATCH). Tables of addresses then hold `&mot`.
- **Last branch the wrong way round (ours `bf` + `bra`, Sega `bt` + `bra`)?** `if (a || b) break; else x = 0;` with the `else` kept. Two ifs give the other
  branch, and without the `else` the second load takes r1 instead of r3 (carRumble 2 to 0, linked MATCH, after 1,000 forms without that `else`).
- One local fewer can fix three registers at once: float steps such as `model = model + 1` as their own statement, `char` read into an int in its own statement
  before a call (`int v = (char)(...)`, init_CarSound 24 to 0).
- **Only r0 to r3 differ? Run `tools/shcmatch/externs.py <game> <file.c> <function>` before trying wordings.** It tries the function's externs as scalar, array and
  struct member, in runs of neighbours. Put_Pass_Time needed seven externs as arrays at once, in one `&&` chain; 7,700 other wordings had failed.
- `default:` written first in a `switch` moves the same rotation, but also in the comparisons in front of it (12 to 4, not the answer there).
- A pointer local for a global (`TRI *t = &D;`) keeps the address in r14 through many calls (PutGridPoly 313 to 195).
- Constants: with `-round=zero` write the plain decimal (`0.8f`, `0.995f`). For two pi write `6.28318531f`; `6.283185f` is one bit low.
- The order of a constant product counts too: km/h is `x * 0.01666667f * 0.2777778f`, the other way round is one bit off. codediff does not see it, only the
  link does (pcarDrive, 2026-12-22).
- A pool that lands in the middle of a function is often a size error of 2 bytes in the function BEFORE it (Set_Balloon 56 to 0).
- **`continue` in a `for` body keeps the loop's first test** (`bra test; mov #0,rN` at the entry) even when both sides are constants; an `if`
  around the body lets SHC drop it (ExecEndRoll 156 to pool words only, linked MATCH).
- Down to register names or order? Stop hand-trying: put the choices in the file as `{{a|||b}}` and run `tools/shcmatch/alts.py`.

## CT1 lessons, 2026-12-23 [ct1-night]
Each line was scored on the function named (instructions that differ, before and after). The files link to `MATCH`.
- **Only r1/r2/r3 rotated at the start of a function? Join it to the unit in front of it.** `init_Title2` sat at 8 as its own unit and
  went to 0, unchanged, inside `ct1_0c02b48c.c`. The register pick carries over from the function before (see "position" above).
- **Read the global again instead of keeping a local.** `if (D == 1 && n_frames > 51) ... else if (D == 3 && ...)` with the globals written
  out each time: nd_StartWait_PutKyaku 105 to 0. With `step = D; n = frames;` SHC keeps different registers.
- `case 0: x = 0; break; case 1: x = 1; break; case 2: x = 0; ...` with every case written out. SHC merges equal bodies and keeps the last
  copy, so the body order in the listing looks odd, and the extra writes change which global gets which register
  (nd_StartWait_PutCar 46 to 0).
- `if (++D > 180)` and `D++; if (D > 180)` differ: the second has the extra `mov r3,r1` before the compare (hudDrawJudgement 13 to 0).
- An `if`/`else` that stores to the same field beats `D.x = c ? a : b;` when a float constant stands in the branch slot
  (nd_StartWait_PutMessage 10 to 0).
- A value kept in r14 across a call with no later use: something reads it and throws the result away. A dead statement `p->kind;` gives it
  (setObjPieceExec 15 to 0). `if (p) { }` leaves a `tst`.
- **`mov rA,r1; add #20,r1; mov.l rB,@r1` where `mov.l rB,@(20,rA)` would do: a float field written through an int cast**,
  `*(int *)&v->u = 0;`. A plain int field gives the short form (FUN_0c03007c 10 to 0; its unit is not matched yet).
- `mov.l @(x,r4),..; add #24,r4` on the parameter's own register: walk with one new variable, `c = (char *)obj; c += 24;`, not
  `m = obj->mesh` (same function, 25 to 12).
- Loop test through a reused pointer: `top = (MESH *)m->flag; } while (top != 0);` (FUN_0c0300e8 4 to 0). The unit is not matched yet.
- Lookup `table[(who - 1) * 5 + n % 2 + 3]`: write the constant before the last term, `(who - 1) * 5 + 3 + n % 2`. With `+ 3` last SHC folds
  it into the address (Chat_Getoff 60 to 0).
- `a.x = 0; a.z = a.y = 0;` picks other registers than three statements. codediff does not show it here, the link does (Chat_Getoff).
- A chain of `mov.l pool,r1; cmp/eq r1,r0; bt` is a `switch` on an int with address cases (Chat_Getoff).
- `nlInitHeapMemory(p, ...)` with the pointer just stored, not the array name, moves the next call to r1 (Initialize_Replay).
- `register int`, declaration order and a turned compare (`15 == no`) finished Initialize_Replay_Part.
- Float argument first or int argument first changes only the order of two loads: swap them in the prototype (Init_nd_StartWait 4 to 0).
- `volatile` on one field and `long` on another gave the exact load order in CalcHomingAngle (6 to 0). Sega's own types are not known.
- **`-round=zero` cuts decimals off, it does not round.** `1.3333334f` is one bit high, `1.3333333f` is right. For a speed in km/h use a decimal
  at or just above the float you want. codediff does not compare constants, only the link does.
- Order of `extern` lines and prototypes has no effect on registers (tried on exec_loop_Replay).
- wibo can hang for ever at start, about once in a few hundred runs. Run it with a 10 second limit and try again; kill the whole process group.
- **`extern int D[];` with `D[0]` instead of `extern int D;`** swaps the r1/r2 scratch pick (Sound_Request 6 to 0). `extern char D[]` for a block
  whose address is passed on puts the address in r0 (Drv_CallActionStart 4 to 0). Try it one global at a time.
- `else return 0;` when the listing has the `return 0` block after the body (Sound_Request 31 to 6). The other way round, a plain
  `return;` in the `if` and the rest after it, without `else` (gameState2 12 to 0).
- `D[21][k].no`, a row of one-member structs, gives `shll2; add; mov.l @r2,r1`. Do not keep a local for a constant address
  (setObjHitSplitSleep 11 to 0).
- Put a local array with its initialiser inside the block after the test, not at the function top (setObjHitBreakCount 31 to 0). Initialised
  arrays (`int m[12] = {...};`, a function table) also beat a struct copy from a data symbol (Drv_Init, Drv_CallActionStart).
- The local declared last sits lowest on the stack (gameState5 24 to 0).
- `at = eye = D;` on structs gives two `_quick_odd_mvn` calls with r2 kept.
- `low[i - 20 + 1]` instead of `low[i - 19]` keeps the shared offset folded (Result_Insert_Rank 219 to 0).
- `if (a && b) f(); else if (!a) f();` instead of one `||`: SHC merges the two calls and lifts the constants to the function top
  (gameState0 55 to 30). The same call written twice with other constants, `if (c) f(1, 2); else f(1, 3);`, beats `f(1, c ? 2 : 3)` (30 to 0).
- `((LVEC *)line)[n + 1].c = 0;`, the whole struct seen as rows of 3 ints, gives base + (n + 1) * 12 with the store at offset 8.
- Bitfields: SHC fills a word from the top bit down. Flag bits first, the 24-bit field last.
- Float arguments and their place in the prototype: `f(int, float, float, float, char *)` loads the floats before the pointer
  (windowPause 2 to 0, not linked yet).
- **A unit with pc-relative loads cannot start 2 bytes past a longword.** Join it to the functions in front of it.
- SHC can write the broken line `H'000001DF_D_...` for `&struct + offset` in a pool next to an initialised function table. Name the address
  with its own symbol.
- **A search can drift away from what the code does.** At a low score that stops falling, write the function again from the listing, with
  only the spellings that helped (setObjHitBreakOff 20 to 0, Sound_Init 10 to 0).
- Do not leave a search's temporary files in `ct1-us/src/`: ct2exact refuses the count. After merging a new functions.txt run
  `split_asm.py` again, or units.py reports a data range that is not on a file boundary.
- Follow the solved functions next to yours in the same file: camGetOffShot4 matched on the first try.
- **Give an extern array its real size: `extern BUFFER D[9];`, not `D[]`.** From the size SHC knows how large the index can get, and then it
  multiplies with `muls.w`/`mulu.w` plus `exts.w`/`extu.b` or `exts.b`, and does not turn the loop into pointer steps. Those instructions in the
  listing mean: a sized array. Read the size from the loop bound or from the distance to the next symbol (Act_Init went from 96 to 0 in codediff.py with nothing else changed).
- Neighbour symbols whose distances equal count * size (`D+4`, `D+4+9*4`, ...) can be one struct, but separate sized arrays matched here: Sega
  loads each address from the pool. One struct loads one address and adds.
- `do { n--; *--p = 0; } while (n > 0);` or the `while` form, with `n` declared before `p`, gives the `cmp/pl` loop (ResetPinFlag 2 to 0). A pointer one past
  the end has its own pool word, although a global has the same address.
- `x == 3 ? 1 : 0` ends in `movt r0; rts; nop`, `return x == 3;` puts movt in the delay slot (IsSeaFog 3 to 0).
- `if (m != 1 && m != 2) return 0;` with `m = port % 6` in a local, not a `switch` (Start_LoadSave 23 to 0).
- A function that saves pr, calls one function, restores pr and then goes straight on with a new prologue is two functions: the last call of the
  first one falls through into the second (Exec_Fog).
- **A function in the listing's next file is called with `jsr`, one in the same file with `bsr`.** Take the unit's end from that (Chat_Init is not in the
  Act_Init file).

## CT1 lessons, 2026-12-23, sixth batch [ct1-round13]
The number is instructions that differ in codediff.py, before and after. All are in linked, byte-equal files.
- **Split `if (a && b && c)` into nested ifs, one test at a time.** SHC keeps registers across `&&` but starts fresh at a nested `if`. The last test, or
  the test that guards the body, was its own `if` in four functions: hudDrawRankDrum 22 to 0, hudUpdateRankDrum 22 to 0, Put_TotalDrum_Update 22 to 0,
  Put_TotalDrum 4 to 0 (three nested ifs, each with its own else). Put_TotalDrum_SetDigits went the other way: one `&&` chain, 29 to 0.
- **One split alone can look worse.** hudUpdateRankDrum went 22, then 43 with one split, then 0 with a second split in another place. Try pairs:
  `tools/shcmatch/nestsweep.py FILE FUNCTION "python3 tools/shcmatch/codediff.py ct1" --pairs`.
- **`h = v = expr` is not `v = expr; h = v;`.** The second form gives `fmov fr2,fr3` before the second store (seen in the rank drum).
- **Clamp floats with `if/else`, not `?:`.** In Put_TotalDrum_Money, putting `?:` back in seven ways gave 2 to 105 differences; `if/else` gives 0.
  One local for both clamps or one each makes no difference.
- **Drop the local when the target computes in place.** `(int)((float)((i - 2) * 128 + 334) + D)` instead of a float local `x`: selectDrawDriverTiles 27 to 0.
- **Check the last constant pool word when a unit is 4 bytes too long.** A `mova` near the end can reach one word past the end that `functions.txt` shows. The
  unit then ends 4 bytes later (0C055528, not 0C055524).
- **Read `bf`/`bt` twice.** Two of the last misses here were `== 9` written as `!= 9` and `== 2` as `!= 2`. codediff shows them as one flipped branch.

## CT1 lessons, 2026-12-23, fifth batch [ct1-round12]
The number is instructions that differ in codediff.py, before and after. All are in linked, byte-equal files.
- **Try "this global is an array" before any other search.** Write `extern CAR D_0c176e4c[];` and `D_0c176e4c[0].pos` in place of the plain struct, and
  `extern int D[];` with `D[0]++` in place of a plain counter. SHC keeps the address of an array as an address constant, but the address of a scalar as a
  number, and hands out registers differently. It costs one compile per global. Exec_Remain_Arrow 26 to 0, Exec_Bowling_Pins 122 to 0, Check_DCmini_End
  47 to 0, Result_Money_Put 24 to 0, Result_Crazy_Put 81 to 8 to 0, Result_Awesome_Put 85 to 12 to 0, Result_Earned_Text_Put to 0. Thousands of blind
  rewrites had failed on some of these.
- **The player car `0C176E4C` is such an array in the Crazy Box code.** Init_DCmini_CarPos also needs a local pointer (`CAR *car`). With the pointer, array and
  scalar both match. Without it, both have the wrong pool order.
- **A table of pairs can be `int t[10][2]` instead of a struct of x and y.** `t[i][0], t[i][1]` makes SHC compute the row address once and keep it in a temp.
  Put_Bowling_Pins 48 to 21, with no pointer in the source at all. A pointer that Sega's code moves in the middle of a loop (`add #8; store; add #-8`)
  can be the compiler's own loop pointer put on the stack. Do not write `*p++` for it.
- **Then let the allocator say what is missing.** `allocsim.py` showed that one constant and one temp were tied for r8, and that one more local would break
  the tie. A local for the third argument (`{ b = 0.0f; f(1.0f, 1.0f, b); }`) in both branches took Put_Bowling_Pins 21 to 0.
- **A low score can be nonsense.** `f((q = t[i])[0], q[1])` scored 3, but SHC works out the last argument first, so it read `q` from the round before.
  codediff.py forgives registers and offsets. Check that the C still means the same before you climb from it.
- Give arrays their real size. `t[7][10]` indexes with `exts.w` and `VEC g[7]` with `exts.b`, as Sega's code does.
- `{ int zz; zz = no - 1; i = zz; }`, a temp for the first value of a loop counter, took Init_Window_Sprite 14 to 0.
- Look at the function table when a score is far off. Init_Window_Sprite started 2 bytes later than the table said, and Exec_Bowling_Pins was listed with
  1,934 bytes instead of 342.
- Swap the parameters in a prototype (`ExecArrow(float len, int a)`) to swap which argument is loaded in the `jsr` slot (Exec_Bowling_Arrow 4 to 0).
- Write the plain C first. Result_Customer_Count_Put (664 bytes), Result_Money_Digit_Put (562 bytes) and Check_Bowling_Pins (564 bytes) matched at the
  first try.

## CT1 lessons, 2026-12-23, fourth batch [ct1-round11]
The number is instructions that differ in codediff.py, before and after. All are in linked, byte-equal files.
- **A repeated float constant gets a name before the loop.** `d = 1.0f / 6.0f;` in front of the loop, used four times, sets the load order and the float
  registers of all the hoisted constants (Put_GameOver2 8 to 0).
- **A parameter of the other signedness keeps the argument in its own saved register.** `unsigned int color` passed to a prototype that takes `int`
  (or the other way round) gave Sega's `mov r10,r4` in the `jsr` slot (ExecFogChange 8 to 0). Same signedness builds the value straight in r4.
- **Read a pair of floats through `float *box` and `box[2]`, `box[3]`.** SHC then shares one address register (`mov r5,r7; add #8,r7`). A struct with fields
  gives `mov #8,r0; fmov @(r0,r5)` instead (52 to 0).
- `x.a /= x.b;` keeps r0 for the offset and puts the other address in r1; `x.a = x.a / x.b;` does not.
- `a[i] = b[i] = 0;` as one chain fixes the order of two zero stores and the compare after them.
- An extern array with its real size (`BODY x[21]`) makes the index 16 bits wide (`muls.w` and `exts.w`); with no size you get `mul.l`.
- An `if`/`else if` ladder on the global itself, no local and no `switch`, gives `mov r0,r4` in the delay slot (hudScaleRankPanel 27 to 0).
- `D = (D + 1) % 120; if (D < 60)` as two statements gives Sega's `mov r0,r3`. An assignment inside the `if`, or a temp, does not.
- **A score of 0 can still be 4 words wrong: the pool order.** Floats declared before a pointer in a prototype (`f(x, y, size, model, ang)`) change only the
  order of the literal pool. The linked build sees it, codediff.py does not. Look here first when only pool words differ.
- **Check the function table when one function scores oddly.** ExecFogChange was hidden: `Exec_Fog` falls through into it (`lds.l @r15+,pr`, then new pushes),
  so functions.txt had them as one. Split the row, then score.
- Write the whole file that `bsr` ties together. Most of the twelve functions of 0C0561F8 matched at the first try that way.

## CT1 lessons, 2026-12-23, third batch [ct1-round10]
The number is instructions that differ in codediff.py, before and after. All but navi_GetRouteTbl are in linked, byte-equal files.
- **Scratch register choice carries over from the function before it in the same source file.** The same code compiled first in a file and compiled second
  can use r1 or r2 for the same job. If only r0-r3 names differ, add the function in front of it to the file (Result_Class_Line_Put 22 to 0, by
  joining it to the file with Result_Class_Text_Put). No source change will fix it alone.
- **Arguments passed in registers are loaded last one first.** If a constant such as `mov #0,r4` comes early, that int is LAST in the prototype:
  `menuPutHelpBar(float x, float y, int no)` (menuTopHandler 4 to 0), and the int first in `PutStringFixPfont` moved after the floats
  (menuRecordsHandler 32 to 8, then 0 by trying each place).
- **One store order fault with one division: a chain.** `s.h = s.w = n / 10.0f;` (Put_TimeUp 18 to 4 to 0; the chain order decides which is stored first).
- **The same call in four branches, not a `?:` argument**, when Sega repeats the argument loads and jumps to one shared `jsr` (Put_Stop_and_Brake 43 to 0).
- `i * 17 + 64` inside the loop, not a second counter, gives Sega's extra register (Result_Score_Line_Put 24 to 0).
- A repeated test is really there: `if (n != 0 || (n == 0 && mode == 14))` (Start_Party_Remain_Voice 6 to 0). Look for a second `tst` or `cmp/eq` on the same value.
- A byte flag read as `D[0]`, element of an array, loads its address in r0 (HesLate 4 to 0). A plain `char D` uses the next scratch register.
- Two globals 4 bytes apart that have two pool entries are two separate globals. Write them as an array only when one is read as `@(4,rN)`
  (menuTopHandler 17 to 4).
- `D &= 0xfffb` for a short flag, not `D &= ~4`: the constant loads later (Reset_JumpDistance 6 to 0).
- A local table copied to the stack is an initialiser plus `@data`, not a struct copy (Psg_GetCharaKind 2 to 0).
- `int *t = D;` for a table read in several `case`s keeps one scratch register (Result_Check_Digit_Disp 4 to 0).
- **A unit's end is the end of its last pool, floats too.** `fill.py: unit code is N bytes, 4 over its end` means `functions.txt` has a `D` row that is
  really the last float of the pool. Move the end and delete that row (0C0596A4, 0C058310).
- **Look how a solved file declares the same global first.** `D_0c2a4350` is a `LANE *`; as a made-up struct with an offset navi_GetRouteTbl was 124
  off, as `D[area + 319]` 0.
- A sized array with a small index range adds `exts.b`; an array of unknown size, or a pointer, does not.
- Hardware register: `volatile int *reg`, then `v = *reg; v &= ...; v |= ...; *reg = v;`. In one line it is 7 words off.
- **Choose work with `tools/shcmatch/closedgroups.py`.** It lists the open groups that hold all their `bsr` targets and shared pools, so they can link today.
- **A file can be locked by one function.** 0C02AF70-0C02B2D0 shares one pool with the benchmark functions TOANG and TOANG2, so it cannot
  be a unit while they are locked. `closedgroups.py` leaves such groups out; do not add them by hand.

## CT1 lessons, 2026-12-23, second batch [ct1-round9]
The number is instructions that differ in codediff.py, before and after. "Same file" lessons were proven with stand-in bodies only.
- **Two locals for one value.** `k = X; pad = k;`, first use reads `k`, later uses read `pad`: the long-lived copy moves to a callee-saved
  register (Exec_FogColor 31 to 0, windowTryAgain 12 to 0).
- `A = 0; B = A;`, copying the global just stored, gives the odd `mov` and the right order (Init_Fog 17 to 0).
- **The order of float and int parameters in the prototype decides the order the arguments are loaded.** Try every order:
  `PutVM_Message(int, float, float, int, PLAYER *)` (windowNameErase 6 to 0), `putString(int, float, float, float, char *)`
  (windowBoxAdvice 10 to 0).
- **Write the address-of expression again instead of a pointer local**: `(&D[1])->pos[(&D[1])->depth]`, or `D[0] = x; f(&D[0]);`. Sega's address temp
  comes from this (Chat_Geton 36 to 0). In windowTryAgain the pointer local was right, so try both.
- `register` on ONE float local chooses fr4 or fr5: `c = D.x; d = T.x; d -= c; c += d * T.rate; D.x = c;` (Exec_FogDensity 25 to 0).
- **Callee address loaded again for each call, never kept: the callee is in the same source file.** Put stand-in bodies for all such callees, plus over 4 KB
  of code, in front of your function. windowRecordEntry 68 to 36, windowBoxAdvice 14 to 10. The stand-ins never go into a build unit.
- `a = b = c = 0;` as one chain fixes which register holds 0. The order in the chain matters.
- No local for a repeated value: write `no % 5`, `no / 5` or the global itself each time.
- `D[no] = f(); if (D[no] != 0)` becomes `if ((D[no] = f()) != 0)`.
- Two neighbouring option bytes as members of one struct fix the order of a float expression (gdc_VolStreamSong 10 to 0).
- Heap code: `(char *)&p->prev + size` keeps `add #4` apart (nlMalloc 8 to 0); `(BLOCK *)((char *)&b->next + size)` for the neighbour (nlFree 47 to 0).
- Retry loops with `retry:` and `goto retry;`, and `else { return 0; }` (gdc_FileLoad 75 to 0). An `if` with an empty body and the work in `else`
  (gdc_CourseBlockReadNext 12 to 0).
- `1U << n` gives `shld`, `1 << n` gives `shad`.
- **One pointer local for each stretch of code.** Sega loads the same address again after some calls: use a new local there (`r = &D[0];`), and set
  the first one after the first call (`f(); q = &D[0];`), not in its declaration (windowNameSelect 111 to 0).
- `if (a) { if (b) { ... } }` and `if (a && b)` give different registers inside. Try both (windowRecordEntry 16 to 4).
- A loop bound that Sega keeps in a register: its own local, `n = 6;` and `i < n`, with `for (i = 0, row = 0; ...)` (windowRecordEntry 36 to 16). Where
  `n = 6;` stands decides the last lines: between the first call and the next statement gave 4 to 0.
- A loop counter used in the body stops SHC from making a `dt` loop.
- `float zero = 0.0f;` passed in a loop gives `fldi0 fr15`.
- `first = no; last = no + 1;`, in that order (LoadGroupTexture 2 to 0).
- Constant tables on the stack: a local array with an initialiser plus `@data`, not a struct copy (Chat_Geton).
- **A struct of chars is copied by `_slow_mvn`, a struct of ints by `_quick_mvn`.** codediff.py does not show this; the link does.

### Longword pool in a separately compiled suffix

CT1 `SJUNI_IsGetChunk` starts at `0C1697BE`. SHC aligns the pool relative to the unit,
leaving its longword at `0C169862`. The US load refers to `0C169864`.
Use `+align-long-pools` only when the listing shows this difference and the US gap
contains two EE fill bytes. It aligns a label immediately before a longword in code.
Rebuild and check the entire image.

### When a matching getter has the wrong name

Check the pool address and callers before copying names. CT1 `nlsndDriverMidiReqNum`
and CT2 `buGetVersion` have identical short bodies. The CT1 read targets a sound
register. Build it with `nlsndSeqRequest` so SHC places the constants together.
In `ct1_0c07ea8c.c` the two comment-only markers affect SHC's pool placement
without emitting instructions. See [the port notes](../../../docs/findings/sonic-shared-ports.md).

## CT1 lessons, 2026-12-23, seventh batch [ct1-round14]
The number is instructions that differ in codediff.py, before and after. All are in linked, byte-equal files of the nl library
(`+r32 -align16 -macsave=1 -round=zero`).
- **Dead saves of arguments mean mixed signs.** `mov.l r4,@r15; mov.l r5,@(4,r15); mov.l @r15,r4` before a call is
  `void f(unsigned int a, unsigned int b) { g(a, b); }` where g takes `int`. nlSysSetTimeOutCount 6 to 0, nlCreateVertexBuffer_clx16 17 to 0.
- **A `volatile int` local keeps its store and is not read back in the test.** `while ((v = DMAOR) != 0x8201)` in sys_init, 5 to 0.
- **The nl timer code reads hardware registers through plain pointers.** nlSysMetricsInit and nlSysMetricsInitSetClock went 26 to 0
  when `volatile` was taken off.
- **`exts.w` or `extu.b` on an index shows how big the table was declared.** SHC knows the largest offset. nlSetVertexMode: a table of structs 61,
  `[][5]` 3, `[8][5]` 2 (extu.b), `[16][5]` 0 (exts.w).
- **`while (1) ;` at the end lets SHC drop the r14 and pr saves.** `while (1) { if (0) break; }` keeps them. nlFatalErrorTrap needed
  that, plus a `volatile int e; e = no;` copy that nobody reads, 8 to 0.
- **A register is used again too early or too late? The code was split over an inlined helper and a pointer.** nlCreateVertexBuffer_clx22 sat at 34 through
  thousands of small edits. `tools/shcdbg/webs.py` prints the compiler's own register table, and it showed the address of a
  global living through the whole function in our build, but only up to the call in Sega's. What fixed it, one step at a time: a local pointer
  `p = &global` passed to a `#pragma inline` helper that fills in the fields (28), then the last ratio written out where it is stored,
  `p->f60 = e * 100.0f / n;`, with no local for it (0).
- **One local or none is a real choice.** Four ratios have a `float` local and the fifth has none. Try each one written out in place.
- **`p = adr | 0xa0000000;` with `unsigned int p` loads the constant first**, then does `or r4,r14`. `int p`, or `adr |= ...`, gives 13.
- **Score 0 is not a match.** Two holes hid real differences until the full link. Functions with no row in functions.txt are not scored: add rows in your
  scratch copy. Functions with names of 31 letters or more were skipped without a word by `fcmp.py`, because SHC puts the comment on the next line
  (fixed here).
- **The function in front can change this one.** SHC does not start each function with a fresh choice of scratch register. Dummy functions put in front
  moved Result_Face_Put from 6 to 4, TggleObjShadow from 5 to 9 and Start_JumpDistance from 4 to 12 or more. Fix a file from the top down, and score a
  function with the ones before it.
- **A difference that prints the same on both sides is not a C problem.** getNearCoursePoint showed 8, all pairs alike: Sega's constant pool, filled by the
  functions before it, sits in the middle. The C was right. It needs the whole file, not more tries.
- **Constants can live in variables, and `register` can sit on only some locals.** nlFreePalette went from 35 to 0 with `register` on the two pointers and on `one`,
  `one = 1` and `lim = 0x10000` as locals, and `bit = one; map++;` in that order. Signs in the target: a pool constant loaded long before its first use, and a constant
  register reused for unrelated jobs. The same idea took nlSetPaletteMap from 21 to 10. It is not a cure-all: 12 other near misses did not move.
- **Registers swapped in one function can be the file's fault.** windowGotBike had fr4 and fr5 swapped through 385 declaration orders, about 2,350 wordings and 265
  forms of its externs. Compiled in Sega's whole file, with the functions in front of it, the same C is exact (2026-12-24). So join the file first, then try wordings.
- **Look for finished code inside unfinished drafts.** `python3 tools/shcmatch/finishedruns.py ct1` lists runs of functions at 0 in a draft that share no pool
  with the rest and call nothing outside by `bsr` (being called from outside is fine). Two such runs were 2,900 bytes with no matching work (GetCollision2D to PutGrid, fcvSolveIK). A run whose pool holds constants of the function in
  front does not link (fcvCalcPosition and fcvHermite were tried).
- **`if (p->ref)` and `if (p->ref != 0)` are not the same to SHC 5.0r32.** The first moved r0 to r3 round by one and took nlReloadPalette from 8 to 0. Try it for a flag test
  in front of a scratch register that is one off. In `switch` it changes the meaning, so never there.
- **A float table that is one step low in the link:** SHC rounds some decimals down. Write the next few digits up (`6.2899434f` for 40C94737) and check the table bytes.
- **Scores from before 2026-12-23 can be too low.** `codediff.py` blanked real instructions that, with the pools left out, sat where a pool had been. Some "0" were not 0
  (CT2 FUN_0c044ba0 is 4, CT1 ndPeriCheck2 is 8) and some totals were too high (Drv_StartGetOff 11 is 3). Score a saved draft again before you trust its number.
- **Look for solved units on other branches first.** `git grep -E "^/\* @unit" <branch> -- ct1-us/src ct2-us/src` over all remote branches found 5 linked units, 5,112 bytes, that
  the current stack lacked. One had been listed as open here.

### [ct1-round16] (2026-12-23)

- **A yes/no function is often one `return a || b || c;`.** `if (a || b) return 1; return 0;` gives other code: SHC then keeps global addresses in registers.
  With the single `return`, it loads every address again and computes in r0. That one change took IsBoyFriend 39 to 0, kyakuInDestArea 111 to 0 and kyakuInDestArea2 77 to 0.
- **`!(m == 2 && (a || b))` is not `!(m == 2 && a) && !(m == 2 && b)`.** The second tests `m` again for each part (kyakuStopAllowed and kyakuStopAreaVisible, 8 to 0).
- **Check the argument order when a call mixes pointers and floats.** Whole-number arguments go in r4-r7 and floats in fr4-fr11, counted separately, so `f(&a, x, y)` and
  `f(x, y, &a)` use the same registers. The only sign is one `mov r15,r4` in the wrong place (carBodyTilt 12 to 0: it is `TOANG2(x, y, &ang)`). `f(x, &a, y)` gave 0 too, so take the order from another caller.
  `python3 tools/shcmatch/argorder.py ct1 draft.c` tries the other orders. It found nothing in 35 other open drafts and candidates (the biggest ones were only partly tried).
- **A pointer stored on the stack and never read back** can mean there is no local at all: write `car->box[1].z - car->box[3].z` instead of `box = car->box;` (carBodyTilt 141 to 41).
- **`x = x + y` instead of `x += y`** on a struct member moved r0 and r3 after a call (carBodyTilt 41 to 12).
- **Declare a global struct as an array** (`extern CAR D[]; D[0].speed`) when Sega loads the start and adds the offset; `D.speed` folds the offset into the address
  (kyakuMiniGameAreaOk 15 to 0).
- **Take the tricks out before you add more.** RailroadAreaCheck was stuck at 24 with a dummy constant local, a `volatile` and an odd `if`. Written plainly, with
  `n = p->block >> 5; bit = p->block & 31;` as two locals, it was 0. A trick that fixes one tie often hides the real shape of another line.
- **codediff.py 0 can still fail the link on pool order.** RailroadAreaCheck had 0 with two addresses swapped in the pool, in a version with `for (i = 0, A = 0, B = 0; ...)`, a `volatile` B and a local for 100.0f. Compare the pool too.
- **A loop that is entered from the side can be a plain `goto` loop.** With `while` or `do`, constants move into other registers (a guess: names used in the loop weigh more).
  menuCursorBox went from about 170 to 57 when the `while` became `move: ... test: if ((1 << *cur) & mask) goto move;`.
- **`mov rN,r0; nop; cmp/eq #0,r0` on a value that is always 0 is a `switch`.** `port = 0; if (port == 0)` is folded away; `port = 0; switch (port) { case 0: ... }` is not (menuReadPad).
- **Two shorts on the stack: try `short now[2]` as well as a struct.** menuReadPad went from 86 to 0, with the copy written per element.
- **`flag &= ~15; flag |= 2;` is not `flag = (flag & ~15) | 2;`** The two-line form goes through `mov r2,r0; nop` (SetWindow 16 to 6, and the 6 is only padding in the jump table).
- **A button test `(((b) & 16) != 0) << 3`** gives `movt; add #-1; neg` and shifts. `(b) & 16 ? 8 : 0` gives branches (menuReadPad, 436 or more against 121).
- **`muls.w` and `exts.b` on an array index mean SHC knows the array is small.** Declare the real size, `extern WINDOW D[2];`, not `D[]`.
- **With `-round=zero`, write the plain number.** `0.2f` gives Sega's 3E4CCCCC. A long decimal that was read back from the bytes gives 3E4CCCCB.
- **Look for the twin in the other game** once a function is 0. CT1 carBodyTilt is CT2 FUN_0c013a30 with a struct 4 bytes bigger: 0 on the first try.
- **Look for unoptimised code first: it is the cheapest code in the game.** Signs: every argument is stored on the stack at the start, `bra` over nothing (`a000 0009`), and a second
  exit that nothing reaches. The CT1 sound driver (0C07DB1C-0C07FDF8, 58 functions, 8.9 KB) went from 156 linked bytes to all exact in one sitting. Options: `+r32 -optimize=0 -extra=a=400`.
- **What decides the bytes in unoptimised code**, all seen in that driver:
  - `register` locals get r14, r13, r12, r11 in the order they are declared. Other locals go on the stack, the first one highest. An unused local still takes its 4 bytes.
  - `if ((err = f()) != 0) return err;` gives `tst r0,r0`. With a `register` variable set on its own line it is `tst r13,r13`. For a stack variable both ways give the same code.
  - `if (a) return 0; else { ... }` keeps a pointer in its register over the test. Without the `else` it is loaded again (nlsndStreamGetParam).
  - `((int *)p)[3]` keeps `p` in a register for the next line; `p->len` does not. A byte offset that is added to the address first (`add #84`) is `*(int *)((int)p + 84)`.
  - Keep an address that is only passed around as an `int` and cast it where it is used (nlsndStreamInit, 12 off without it).
  - A last `return;` in a void function leaves a second exit behind the real one. `codediff.py` now prints `EXITS` when that count differs.
- **The order of the compares of a `switch` depends on the compiler release.** `+r32` and `+r01` sort them by value; the default release and `+sa2backupflags` keep the source order.
  codediff.py was 0 for nlsndSystemControl with the wrong release too; only the link showed it.
- **A group that is "not closed" may only need its solved neighbour.** `closedgroups.py` skipped every group that touches a solved unit; joined with it, 26 more groups close in CT1 today. It now lists them, for both games.
- **`for (i = 0; i < sizeof(T) / 4; i++)` with a signed `i`**: the limit is unsigned, and that stops SHC from turning the index into a pointer walk (texture strip setters, both games).
- **The same nl library source needs other options per game.** CT1 calls `_divls` for `/ 4` (`+r32`), CT2 has it inline (`+res00`).
- **Only scratch registers wrong (r1/r2/r3 rotated), same instructions: change the control flow, not the arithmetic.** SHC picks the next scratch register from the ones used before, and
  `else` carries that history on. Seen in the CT2 sound driver (0C07BDC0-0C07E0C8):
  - `if (mode == 0x100) return -1; else { ... }` instead of the same without `else`: 10 to 0 (FUN_0c07c44e).
  - One `return 1;` after an if/else chain instead of one in each branch, and `else` after a `return`: the last step to 0 in US_0c07c9f0.
  - The order of the `case` blocks and `else` after a `return` together: 4 to 0 (FUN_0c07c738). The CT1 source had the right case order.
- **`n * sizeof(HEADER)` is not `n * 64`.** `sizeof` is unsigned, and only that matters: `n * 64u` or an `(unsigned int)` cast gives the same code. In FUN_0c07cbbc it moved a constant load and one scratch register to Sega's place (14 to 2).
- **Two zeros in different registers have different types.** SHC shares one zero between all signed uses. Sega had a second `mov #0,r2` for one store and one argument: an `unsigned int` zero.
  Giving it that type also freed the shared zero's rank, so three saved registers fell into place (59 to 31, FUN_0c07cbbc).
- **A short that is widened again at every use** (`exts.w` each time, not kept in a saved register): put the assignment inside the test, `if ((n = a * 2 + b) > 8)` (FUN_0c07cbbc).
- **Give a polled address its own variable and mark only the values as `register`** (FUN_0c07d050): poll `p`, then `a = read(p); a |= base;`. With one variable for both the saved registers never fit.
- **codediff 0 does not check the order of the pool.** FUN_0c07d598 was 0 with three pool words swapped; only the link showed it. The global that is used first comes first: in `a = b = x;` that is `b`.
- **Several cases end in the same few instructions:** try one shared copy with `goto` (US_0c07c9f0).
- **`char *` fields for addresses that are stepped** (`p->src += n * 4`) and an `unsigned` count: 42 to 26 in US_0c07c9f0; with `int` fields SHC used one more stack slot.
- **Two saved registers swapped:** `register` on one local fixed it (FUN_0c07c8be, 20 to 0), also in optimised code.
- **`if (n < 0 || n >= 16) return -128;` and two separate lines are not the same code** (FUN_0c07c9a4, 4 to 0 with `||`; FUN_0c07b864 needed the two lines). Try both.
- **A wrong size in `functions.txt` (0) makes codediff compare with nothing.** Set the size first.
- **At a small score, let a script mix spellings.** One compile takes a fraction of a second; 100 to 1,900 mixes of 2 to 10 choices per place solved the last three functions of that driver.
- **Outside help for SHC:** [kodachi](https://github.com/reshaped/kodachi) (the SHC compilers as readable C, with the register allocator),
  [shc-decomp-guide](https://github.com/FrescoFlacko/shc-decomp-guide) (look up a symptom in `SHC_DISCOVERIES.md`). We have not tested their claims on Crazy Taxi yet.

## Library code from other decomps (24,000 bytes in one round)

- **Compile first, read later.** Compile every library file of the other decomps with its own options and search for the bytes in both games. 150 files take under a minute. Look at C only where the bytes almost fit.
- **Cut a file where a constant pool ends.** Functions that share a pool, or reach each other with `bsr`, must stay together. A file is one piece when its functions call each other.
- **"Only a few words differ, all of them `bsr` or pool loads" means one function has another length.** Take each function on its own, let it slide, and the odd one shows up. CT2 `adx_fs.c`: one function that this version does not have. Without it 39 functions (5,012 bytes) fit at once.
- **All pool loads are off by the same 4 bytes and the start address is 2 mod 4:** the function belongs to the file before it. CT1 `mwlSbTrnsDat` (0C170042) went to 0 when joined with the file that ends there.
- **Library versions differ in small ways:** a check on the length of a name, an error text, a constant (`0x40000` or `0x40001`), a function that is empty. Read the texts in the game image first.
- **A file that uses the library's headers:** give it our names with `#define their_name our_name` above the includes. Replacing the names in the text alone leaves the headers with the old ones ("Type mismatch").
- **Names in `symbols.txt` can be wrong.** CT2 0C160598 was called `gdGdcGetCmdStat`; the code there is `ADXSTM_Start`. Nine more names right after it were wrong too, one of them on a constant pool.
- **`bsrf` where your code has `jsr`, and nothing else is different: `-pic=1`.** Sega's C runtime (`printf`, float to text, multi-precision math) is built that way in both games. One option gave 17,700 bytes. Calls through a saved register stay `jsr` with this option too.
- **Look at the kind of a difference before you change C.** Compare each library function alone with every open function, count pool loads and calls as equal, and list what is left. Then try every compiler release and option set on the small rests. Only what still differs after that needs other C.
- **Search our own notes first.** The C of `nlLocate` was already in `tools/shcmatch/matched/ct2/units/grp_97.c`. 60 new tries did not find what that solution already had: no local variable for the shared sum, the formula written out in both branches.
- **The same library file, one constant apart:** the text printer writes -1 as the first word of a packet in CT1 and 0xF0000000 in CT2. Everything else is the same C.
- **An address written as a number** (`*(int *)0x0c8d3b84`) never fits in another game. Look for functions whose only different words are RAM addresses in the pool, then put in ours (CT1 `syG2SysInit`, 472 bytes).
- **A value that the game keeps on the stack, and yours in a register:** SHC gives registers by number of uses. More uses of the other variables (also in a dead `if (0U)` branch) push the value out to the stack. Order of declarations made no difference in 2,500 tries.
- **Inline assembly has a signature.** SHC ends such a block with `.ALIGN 4`, then writes `rts` with an empty `nop` slot. So `rts` sits at a multiple of 4, often with one stray `nop` before it.
  In our C files the slot is filled in about 80% of the functions with one `rts`, and an empty one is aligned only half the time; in the files with assembly 87 of 91 empty slots are aligned.
  `python3 tools/shcmatch/asmhint.py ct1|ct2` lists the open functions that end like this.
- **All code right, only the pool sits in the wrong place: look at what stands right before the first function.** In CT1 0C079250 it was an assembly function in the same file. With that function in the source (112 bytes, no size hint) nine functions fit at once, in both games.
- **Two pool words in swapped order can be two swapped names.** SHC gives a pool slot to each name at its first use, so a wrong name in the function that uses it first moves the slots of all functions that share the pool. A wrong name in a later function only swaps its loads.
- **Registers saved in a function that never returns:** `for (;;) ;`, then a second loop with `if (0) break;` and a `return`. The two dead lines make SHC keep the saves of `r14` and `pr` at the start (CT2 0C070A90).
- **A long option list stops SHC 5.0.** The build now puts the options in a file (`-subcommand`).
- **A pool word that no function in your unit loads means the unit starts too late.** Search backwards for a `mov.l` that reads it. In CT1 the word at 0C079104 belongs to a tiny function at 0C078EC0 that returns the build date of the library file.
- **Match the whole library file before you choose compiler options.** Eleven functions of `nlObjPut` fit with `-speed -noloop`, and that was wrong: `nlObjPutSetFadeColor` in the same file fits only without `-speed` (the game calls the block copy helper), and then all 16 fit.
- **A dead line can fix a register swap.** In `nlObjPutInit` (CT1 0C078ED0) 7 words were off until `if (0U) y = 0.0f;` was added. It makes no code, but SHC counts the use when it gives out registers.
- **Inline assembly without a size hint is "very big" for SHC: it writes the waiting pool words before it.** A hint (`#pragma inline_asm(f(size=40))`) keeps the pool for later. In `nlGetMatrix` (CT1 0C076390) the first block needs a hint and the second (`store_3x3`) must not have one; then the pool word falls into the gap inside `nlGetMatrix33`, as in the game.
- **A pointer that loads into r5 where the game reuses r4:** write to it once more in a dead line after its last use (`if (0U) stack = 0;`). Both differences in `nlGetMatrix` went away.
- **Right code, wrong registers: count the uses.** Among the values that live across calls, SHC mostly gives r14, r13 and so on down to r8 in order of use count; the rest go to the stack. Addresses and constants count too. Counts that are 1 apart can swap (8 of 554 pairs in a test). A dead block counts too.
  Write down the order the game has, put the constants (`-1`, `1`, a mask) in variables of their own, and add dead uses until the order is right:
  `if (0U) { missing++; missing++; none++; none++; mask++; one++; textures++; }`. In `nlObjPutSetGarbagedTexture_Sub` (CT1 0C079A90) this took 84 wrong words to 12.
- **Then the order of the lines before the loop** sets the order of the loads (12 to 5), **and the place of the dead block** sets which of r1, r2 and r3 is used next (5 to 0).
- **Two address loads in swapped order before a loop:** keep one address in a variable (`slots = &g_slots;`, then `(*slots)[i]`) and move that line (CT1 `nlObjPutFreeTextureOnce_Sub`).
- **Do not mask pool loads when you compare a whole file.** Two swapped pool words look like 0 differences then. Compare the distance in `mov.l @(x,pc)` too, once the functions sit at their real place.
- **The build always passes `-size`** (`shc_flags.txt`; a unit with its own flag set uses that set instead). `-speed` on line 1 comes later and wins. Test with the same list of options as the build.
- **A lone `rts; nop` right after a data table or after code that already returned** is the end that SHC adds to a function with an `inline_asm` body. It is a strong hint for inline assembly if nothing calls it or points to it (`nlobjput_sub`, CT1 0C079600: `mova`, a table that the game fills in, then `rts; nop`). An empty C function looks the same. The compiler gives you that end for free: do not write it.
- **Optimized C mostly puts the last store in the `rts` slot, and uses FR2 and FR3 for expressions and FR4 and up for locals.** Code that starts at FR0 and leaves the slot empty is a hint for inline assembly (`nlAddVector`, CT1 0C077A60).
- **Pass the first member (`&x->first`), not the struct.** `kmCreateTextureSurface(&slots[slot].surface, ...)`, with a 40-byte `SURFACE` struct as the first member, has the same address as `&slots[slot]`, but SHC works it out at another moment. In `nlRenderTextureSet_Sub` (CT1 0C075C10) that took 7 wrong instructions to 0 (measured without `-size`) where thousands of other wordings had failed. The member access does it, not the type in the prototype. In `nlRenderTextureEnd` it made a dead line unnecessary.
- **Sweep with the exact options of the build, `-size` too.** The render texture file fitted without `-size` only with five tricks (four dead lines and a turned-round `if`). With `-size` plain C fits. If a file needs many tricks, check the options first.
- **`p = table; p = p + no;` in two steps** is not the same as `p = &table[no];`: it decides whether the table or the index is loaded first (same function, 2 wrong instructions to 0).
- **A function too long by one block: count the steps of each ladder.** The width goes 32 to 1024, the height only 32 to 512. The extra step also swapped the registers of 256 and 512, probably because it changed their use counts.
- **Try the options of the solved neighbours first; they can differ from file to file.** CT2 has the fog and render texture code of the nl library built with the default compiler (`-align16`), CT1 has the render texture code with `+r32`.
- **Solved in one game? Try that C as it is in the other game, with every compiler release, before you tune anything.** The CT1 palette file (`+r32`) fits CT2 0C06F5F0-0C06F83C unchanged with the default compiler: all 8 functions at 0. A long search register by register, with the wrong options, had not got there.
- **All code right, only the constant pool in the wrong place?** The file starts earlier than you think. More code in front makes the compiler write the pool sooner. A pool word that no function of yours reads is the proof (CT2 `0C168ED8`, the sound port).
- **Extra `nop` before a loop?** Try without `-extra=a=400` (CT2 heap code, `0C0199D8`; the CT1 copy needs it).
- **Code right, one pool word one bit off**: look at how the constant is written. In CT2 `carBalanceRoll` `0.0001f * 0.0001f` folds to a value one bit away from `0.00000001f`.
- **Two locals sit in swapped stack slots**: write `if (a && t[a])` as `if (a) if (t[a])`. That gave Sega's slots in CT2 `putCarModel` (`0C041B64`).
- **An address is stored on the stack and never read**: declare a pointer that is set and not used, `int *skip = table;` (CT2 `0C048E00`).
- **`extu.w` in the delay slot before a call that takes an angle**: the parameter is `int`, not `unsigned short` (CT2 `convergeRot`).
- **`muls.w` and `exts.w` where Sega has `mul.l`?** The array was declared with its size. Write `extern T a[];` (CT2 `carSteering`).
- **A loop that clears an array with `mov.l r5,@-r4` and compares with the second element:** `int *p = &a[n]; do *--p = 0; while (p >= a + 1);` (CT2 `ResetSBoardFlag`).
- **Unoptimised files.** `bra` over nothing, arguments stored to the stack at entry and `rts`/`nop` exits mean `-optimize=0`. The rules
  for that code (empty `else {}`, `if (a) {} else`, element address before value) are in `docs/findings/nlsprite-unoptimised.md`.
- **CT1's `nl*` library** was not built with one compiler. The `nlMv` files need SHC 5.0 release 28 with `-align16`
  (`docs/findings/nlmv-compiler.md`), `nlsprite.c` needs 5.1r03 or later, `nl_texture_manager` uses 5.1r01. Test each file.
- **A file with one wrong function can still count.** Build the whole file and name the wrong one in `+asmfunc` (`docs/findings/whole-file-units.md`).
- **The same extern called often, but its address is loaded again for each call?** Then that function sits in the same source file. An imported
  function called often keeps its address in a saved register. Join the files and it fits (CT2 music and files, `0C01E4E8-0C020D58`).
- **`a[i].p + j` or `&s[i].a`, and only the cast `(VEC *)&a[i] + j` fits?** The array is two-dimensional: `extern VEC a[][6];`, then `a[i] + j`. With
  the true type all helper locals went away (wall setup, CT2 `0C02BBC8` and CT1 `0C033374`).
- **A struct copied from a global: `g = table;` and the two address loads are swapped?** The table is an array: `extern GRID table[]; g = table[0];`
  (CT2 `InitCollision`).
- **A stored end pointer and moving pointers in Sega's loop** often come from a plain `for (i = 0; i < 10; i++)` over `a[i]` and `b[i]`. Write that first; do not
  write the pointers yourself (CT2 `FindCollisionHit`). Moving pointers in C also make the compiler rewrite the loop around them.
- **Equal `case` bodies:** write each one in full, `case 1:` and `case 2:` too. The compiler joins them, but it leaves one more jump than for `case 1: case 2:`.
- **An empty `default: break;`** changes which scratch register comes next. So does the order `if (n <= no)` against `if (no >= n)`.
- **`sts.l macl` saved at the start of a function** means `-macsave=1`.
- **`% 4` calls `__modls`?** Then the compiler was 5.1r01 or 5.0r32. The later ones write it inline. A quick release test.
- **Sweep on a small file.** Keep only the function, the ones it calls with `bsr` and the declarations. A compile then takes 0.1 seconds, so 1,000 variants
  take a minute. Set a time limit for each compile: a few forms make the compiler hang.
- **Two loads at the head of a loop swapped, `num = 0; for (i = 0, p = ..., c = ...; ...)`?** Take `i = 0;` out of the `for` and put it in front. One word pair fixed, 4,716
  bytes linked (CT2 `0C044748`).
- **Look at your own old drafts first.** "Partial" files that were one function short had 7,884 exact bytes in them that never counted.
- **Scratch registers r2 and r3 swapped in a whole row of functions?** The choice runs on from one function into the next. Fix the earliest wrong function first; the
  ones behind it often fix themselves (CT2 `FUN_0c04fffa` fixed `FUN_0c05004e`).
- **`if (a == 0 && b == 0) { } else { ... }`** with nested `if`s inside is a real form (CT2 `FUN_0c050104`). `!a` against `a == 0` can keep a value in a register.
- **Stores of one value in reverse order** are a chain: `a = b = c = x` stores `c` first.
- **One scaled value per `case`:** keep `w = pfLength(...)` and write `w * 0.5f` where it is used, in every `case`, even where Sega's code scales it only once (CT2 `FUN_0c0518b8`).
- **`n * 0.1f` used twice is worked out twice in Sega's code, but once in yours?** Write the count out in one of the two places: `t = (time - 110) * 0.1f;` and later `n * 0.1f`
  (CT2 `FUN_0c050958`, still open for its register order).
- **Two clamped values in a row:** give each its own local. One local for both moved the saved registers of the whole function.
- **Port the CT1 twin before you sweep.** CT2's clock, marks and combo counter (4,100 bytes) came out exact from the CT1 C with new numbers.
- **Sega's library is unoptimised in one game and optimised in the other?** The unoptimised one shows every statement, so solve that one first. CT1 `nlsprite.c` became
  CT2 `0C07AD30` with five small edits.
- **Compiler release and options first.** One run over the releases (`+r01`, `+r13`, `+r32`) and `-align16`, `-macsave=1` before any change to the C. CT2's NAOMI library is `+r13 -align16`.
- **All code right, but Sega wrote a pool earlier than yours?** End the unit there and begin the next one behind it. When the first half calls into the second with `bsr`,
  keep a long stand-in behind it with `+tail` (`_builtin_sleep();` a few hundred times). CT2 `0C073300` and `0C073570`.
- **Odd r1, r2, r3 or a pool word nobody reads:** a function is missing in front. The compiler's choice of scratch register goes on from the function before.
- **A zero kept in a register over a `switch` and copied in two `case`s** is a local set to 0 in front of the `switch`, not two `= 0` (CT2 `nlSpritePut`, still open: it moves two stack slots).
- **A load that sits in the delay slot of the first test** was a statement in front of the `if`: `tex = m->tex; if (m->flag >= 0 && tex != 0)` (CT2 `FUN_0c075c90`).
- **`mov.l @r4,r4; cmp/pz r4`** is `n = *m; if (n >= 0)`, with the argument saved on the stack. `if (*m >= 0)` uses another register (CT2 `FUN_0c076830`).
- **Three globals next to each other, each loaded with its own address,** are three names and not one array.
- **`fmul` pairs that wait for two loads:** `sx = a; sy = b; sx *= c; sy *= d;` loads all four first.
- **A load pulled out of both arms of an `if`:** a local pointer to the table stops that (`mask = nl_or;`).
- **A value read twice from memory where one local would do:** Sega wrote the member again as the call's argument (`old = c->palette; nlFreePalette(c->palette);`).
- **`e->time = n = e->time - 1; if (e->time > 0)`** and `x += 1` against `x++` give different code. Try both.
- **`if (a == 0) { } else { ... }`** with an empty first branch moves the choice of scratch registers one step. `if (a != 0) { ... }` does not (CT2 `FUN_0c01c900`).
- **An address kept in a saved register, but used only once?** Look for a removed debug print. A loop that never runs, `for (; 0; ) { nlLocate(5, 30); }`, keeps the address
  loaded in front. `if (0)` does not: the compiler drops it too early (CT2 `FUN_0c01d044`). Say in the file that it is a workaround.
- **`x0 * z1 - z0 * x1 < 0.0f` in one line** gave Sega's float registers. Two steps with `z0 = z0 * x1;` gave others (CT2 `FUN_0c04c138`, `isPosInArea`).
- **`jsr` through a pool word to a function that `bsr` could reach?** That function is in another source file. Cut the unit there (CT2 `0C01C2C0` and `0C01CD6C`).
- **A condition used as an argument, `f(a == 0 ? 1 : 2)`:** write `if (a == 0) n = 1; else n = 2; f(n);` when saved registers are swapped (CT2 `FUN_0c01bca2`).
- **`if (a == 0 && b == 121)`** against `if (a == 0) { if (b == 121) ... }`: the second reads `a` in another register. Try both.
- **A list copied in a loop:** `out[i] = *list; list++; i++;` as three statements, not `out[i++] = *list++` (CT2 `FUN_0c04bf5e`).
- **Only the filler word inside a pool differs, between its 16-bit and 32-bit entries (`0000` against `EEEE`)?** Add `+pool00` to the unit line. The link does not match without it.
