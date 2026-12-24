# How SHC hands out registers and stack slots, and how to ask it

Found 2026-12-22 while finishing `FUN_0c049f58` (CT2 `0C048FE0-0C04B4F0`, `yam_course.c`). About 1,500 blind C rewrites had left the
same 5 halfwords: two locals in each other's stack slots. The compiler's own table named the fix at once. Everything here was read from
`shcmdl.exe` of SHC 5.1r03; other releases have other addresses and were not checked.

## Like you're 10

Every variable stands in line for a seat (a register). The compiler gives each one a number of points, and the most points sits first.
We could not see the points, so we guessed. The compiler has a hidden switch that prints them.

## The rule

`shcmdl.exe` decides, not `shcgen.exe`. It works on **webs**: one life of one variable, one temp, or one shared constant.

    profit = priori - floor(sum of the clashing webs' priori / number of clashing webs)

This gave the printed profit for every web of the function (171 with a clash list, 0 wrong). Highest profit is coloured first. Webs that get no
register get a stack colour, and the slots follow from the colours.
Whole-function constants clash with everything, so an edit at the top of a function can move a register at the bottom.

## Ask it

    python3 -I tools/shcdbg/webs.py t.c                 # one function in t.c: every web with profit, priori, clashes, life
    python3 -I tools/shcdbg/webs.py t.c --flip i o      # what puts the last web `i` ahead of the last web `o`
    python3 -I tools/shcdbg/webs.py t.c --raw           # all of the compiler's printout (trees, blocks, loops)

It takes half a second. On the stuck function:

    now: i profit -9, o profit -8
      o      priori   6 -1   changes the profit of 2 webs
      i      priori   5 +1   changes the profit of 2 webs

The switch is bit 2 of the byte at `0x449c67`. The tool sets it in the running process only; the compiler files stay as they are.

## What changes a priority without changing the instructions

| C | effect seen |
|---|---|
| **`i = i + 1` instead of `i++` in a `for`** | `i` went from 5 to 7. This was the fix: 5 -> 0. `++i`, `i += 1` and `i -= -1` stay at 5 |
| neighbouring globals as one struct (`cam.pos`, `cam.ang`) instead of separate externs | one more whole-function constant, lower averages everywhere. It flipped the pair too, but moved float registers (115 to 248 halfwords off) |
| two tables next to each other as one array | the same kind of shift |
| other spellings of `o` (`&o->pos`, `(*o).pos`, `o[0]`, a `float *`, a block-scoped `o`) | none: always 6 |
| type of `i` (`unsigned`, `long`), its scope, another local, `while` | none |

The `i = i + 1` rule is `long-increment` in `tools/shcmatch/learn/rules.py`. First sweep over the open CT2 functions: it applied to 7, and 3 it
was not learned from got better (`FUN_0c0620ac` 143 -> 139, `FUN_0c0698ac` 97 -> 93, `FUN_0c04e03c` 108 -> 100).

## Use it like this

1. The instructions are right and only registers or stack slots are swapped: cut the function into its own file with its declarations.
2. Name the two variables that are swapped, and run `--flip A B`. Rows at the top disturb the least.
3. Look for a C spelling that gives that web one point more or less. Read the new priority with the tool; do not wait for the score.
4. If nothing local works, count which shared constants Sega's code could have that yours lacks (or the reverse).
5. Check the whole file at the end: fcmp's score does not show wrong addresses.

## Second case: 23 of 24 functions done, and the last one "stuck on ties" (2026-12-22)

`FUN_0c062bda` (CT2 `0C06291C-0C064F8C`, 9,840 bytes) had every instruction right and only registers and stack slots wrong, for thousands of
tries. The plain C was already exact. **The test file was wrong.** What to take from it, most useful first.

### 1. Cut the function out with its neighbours' definitions, not prototypes

The one-function test file declared `int FUN_0c062bc6(NODE *, NODE *);`. The real file *defines* it just above, and our function passes its
address. A prototype makes that address one more shared constant: 113 webs instead of 112, every average moves, and ties fall the other way.
The natural C scored 43 lines off in the bad cut and 0 in the whole file. Before tuning any tie, check that the cut gives the same web list as
the whole file.

### 2. Replay the allocator instead of guessing

`tools/shcdbg/allocsim.py` repeats the allocation outside the compiler and solves for the change you need:

    python3 -I tools/shcdbg/allocsim.py t.c --func -1                            # numbered webs, in the order they were coloured
    python3 -I tools/shcdbg/allocsim.py t.c --func -1 --want 3=r5 --want 6=r4    # which priori change gives these registers

Checked on 145 functions of ten matched files: profit and sort order right on all 145, registers right on 112 (it says so and refuses to
solve when its replay is not exact). The rules it uses:

- Webs are sorted by profit with a quicksort that is **not stable** (`0x417850`), starting from the order they were made in: close to the
  order of first use, constants last. So one point on any web can reorder ties far away from it.
- Highest first, each web takes the first free register: r4 to r7 if its life crosses no call, else r14, r13, r12, r11, r10, r9, r8.
- Nothing free: a variable gets a stack colour, a constant is loaded again at each use.

### 3. What moves a priori by how much

| C | effect (depth 1 loop) |
|---|---|
| using the pointer `p` or its copy `q` for one reference | 2 points from one to the other |
| `if ((p = f()) != 0)` instead of `p = f(); if (p)` | `p` -2, but the test then reads r0 |
| `i = i + 1` for `i++`; `i = i - 1` for `i--` | +2, +3 in a nested loop |
| `p->x = p->x * k` for `p->x *= k` | `p` +2 |
| names, declaration order, `*(a + i)` for `a[i]`, `++i`, `i += 1` | nothing |

**Which locals does Sega's code declare `register`? Ask instead of trying:**

    python3 -I tools/shcdbg/allocsim.py t.c --func -1 --want i=r14 --want 14=r12 --register

It tries every group of up to five locals without compiling. On the unsolved CT2 SetSpark (score 166) it names three groups in half a second, and the first,
`i, room`, is the one that matched. The replay also learned to tell float locals from the declarations: on 121 functions of 23 matched CT2 files it is now exact
for 106 (79 before). The tools read the release from line 1 of the file: with `+r01` they run SHC 5.1r01, whose register sort is the same code at another address
(compared instruction by instruction, 2026-12-23). On 93 functions of 24 matched CT1 files the r01 replay is exact for 91. Answers for CT1 noted
before that date came from the r03 model and can be wrong: ask again. `--func` takes a name.

**Is it only a tie?** `allocsim.py ... --want ... --order` tells which web, created earlier or later, or which one extra web gives the wanted registers.
Webs are created block by block in order of first use, so `q = sq = x;` instead of `sq = x; q = sq;` moves sq behind the next loop (CT1 pfPutc; seen in one
function only).

**"Create local X at place 0 to 2" (`--order`): turn X into a temp the compiler makes itself.** ShallWeHaveSomeRelaxation: `int no = 0;` and `D[no].x` at each
use instead of `CAR *car = D;` went 264 -> 44, because the address is then created before the locals. Stack slots with equal use counts come out in reverse colour order.

SHC lists constants by value modulo 128 and addresses by their symbol number in the function, and ties go by that order. So one local more or less can swap the
registers of two constants (CT1 goiToolCourseMap: 5.0 and 2.0 as float locals set before the loop, 5.0 first, 10 -> 0).

**Reading a constant's name.** `value=85 &D_0c0d1ec8` is line 85 of the compiler's own name table. An extern scalar is listed as NUMBER, like a real number, so it
reads `value=76 or &D_0c1ebf30`. `0.0f` is listed as `value=0`. Until 2026-12-23 allocsim.py could take such a `0.0f` for an integer and the extern next to it for the
float; "no single change does it" from before that date is worth asking again when the function uses `0.0f`. psgEnterState4 (CT1 0C06BAD8) was given up at 62 with that
answer. Asked again, `n` one lower was enough: `p->rideon == 0 || p->rideon == 1 ...` without the local `n`, 62 -> 12.

**Three ways to move a tie without a new local** (CT1 passenger file, 2026-12-23; both functions had been given up after 12 tries):

- The compiler's own temps are created before named locals. psgSeatMatrix: no `seat` pointer, `&D_0c0d4424[0] + car` written out in the last arm, put r12 and r13 right.
- An address's life is counted per condition expression. psgPutMarker: `if ((cam == 0 || ...) && !(... && IsBoyFriend(...) == 0))` instead of an `if` with the
  call inside it. The address of `cam` then crosses the call and moves from r4 to r13, 10 -> 0.
- `f(&x.mat[0])` instead of `f(x.mat)` turns r0 to r3 round by one: psgSeatMatrix 30 -> 0. The first change alone had made its score worse (16 -> 30),
  so keep a change that puts r8 to r14 right even when the total rises.

**A callee in the same source file gets no register.** SHC keeps the address of an unknown function in a register when it is called more than once. A function that is defined in the
same file is loaded again, or reached by `bsr`, at each call. So score with the neighbours *defined* (stand-in bodies will do), not only declared: the passenger states psgFrameState1,
2 and 4 score 101, 65 and 244 alone and 0 with psgSetState and psgEnterState1 to 5 defined in front. Read the other way round, it tells which functions share a source file.

**The statement border decides where a shared constant is loaded.** SHC loads a constant or address that is used more than once in front of the *statement* that needs it first. Join two
statements with a comma and the load moves in front of both; the pool order does not change. So when the code is exact but for two loads that change places, or a constant loads a few
instructions late, try the comma first:

- drvJolt: `d1 = &v, d1->x = nlInnerProduct(&D[0], &axis);` in place of two statements. The only hit in about 2,500 wordings that compiled; it links 10 KB (0C061088-0C06381C).
- ConvertSwitch: `if (t = to, (float)(t - d) > 0.0f)`: 0.9f loads before `t` is set, and 16 and 32 get the right registers. 16 -> 0.

**A test that SHC folds late and that jumps back keeps a pointer alive without adding a use** (InitSys, `x = 1; if (x == 0) goto top;`). A dead read adds a use. The form used there is a stand-in,
not Sega's known source.

### 4. Stack slots go by use count

Webs with no register share stack colours. The compiler adds up the uses in each colour (one use counts 1, 2 in a loop, 3 in a nested loop)
and gives the busiest colour the lowest offset. `--raw` prints the parts as `setdata:1 pregno:-N lregno:L frequency:F`.

### 5. Loops the compiler does not see

A loop counts only if it is in the compiler's loop table (`--raw`). A loop drops out when a dead block hangs in it: after inlining a function
that returns a value, or when the step is written before a `continue` and again at the end:

    while (p) {
        NODE *q = p;
        if (skip) { p = next(p); continue; }
        ...
        p = next(p);
    }

Uses in such a loop count 1, and constants used after the dead block are loaded at the top of the function. If Sega loads a constant once at
the top and yours is loaded per block, look for a loop of this shape. `for` with `continue` does not do it.

### 6. Small ones that fixed code here

- `(s + (int *)motion)[6]` and `(&row[0][j])[6]` add the constant offset last; `motion[3][s]` and `row[3][j]` fold it first.
- `for (f(i), j = 0; ...)` puts the call before the `j = 0`.
- An assignment inside its first use, `(row = pts)[0][j]`, keeps the address in a temp like Sega's.

## The size limit: 256 basic blocks (SHC 5.1r01, 2026-12-23)

- Above 256 blocks SHC drops shared subexpressions, constant propagation, loop hoisting and registers for plain locals, all at once; only `register` locals keep one.
  Synthetic functions: 256 on, 258 off. CT1 trafficSectionControl has 99; 78 extra `if`s (255) leave it on, 79 (257) switch it off. The `if` test gives the same limit in four other releases.
- Ask for your C: `webs.py t.c --raw` prints the basic block table; above the limit it prints none.
- Cost in blocks: `if` 2, `if`/`else` 3, `for`, `while` and `do {} while (0)` 4, `switch` its cases + 1, a `{ }` with its own local or an inlined void call 1.
  `&&`, `||` and `?:` cost nothing. `if (0)` costs 2 although no code is left. n early returns of the same value, or gotos to one label, cost n(n-1)/2 more: 21 of them are enough.
- A second limit does the same: about 512 reads of locals (`e(a);` 492 times on, 493 off). Very long functions without locals switch off too, near 1,000 calls.
- Reading Sega's code: `tools/shcmatch/blocks.py` counts what the branches show, but that alone does not decide. psgEnterState4 shows 259 and SHC counts 103. Plain locals and
  parameters loaded from the stack at every use mean above; a loop constant kept in a register or slot means below. No matched CT1 function is above (largest: pcarDrive, 123).
- So `1 << bit` worked out again in a small function is not the limit. In a loop that steps and resets `bit`, SHC shares it only when another real loop is inside;
  that loop written as `if (a) n -= s; else if (f()) n -= s;` in place of `continue` stopped the sharing (trafficSectionControl). `a = b = 0`, a copy and an inline parameter are not propagated as constants.
