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
