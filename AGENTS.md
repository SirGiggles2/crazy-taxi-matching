# Instructions for any agent

Goal: C that Hitachi SHC compiles to Sega's exact bytes. First run `bash start.sh <1ST_READ.BIN>`; it must print `MATCH`.
Work in Linux or WSL from the repo root. `skills/` and `docs/findings/` are the project's working notes. Where they mention tools,
paths, workers or Crazy Taxi 1 files that are not here, skip that part; this file wins.

## Rules

- **Never guess.** Every address, size and type comes from the listing, the binary or a compile.
- **No game data in git.** No bytes, tables or disassembly copied from the game, no `.incbin`, no inline asm in place of C.
- **Only `MATCH` counts.** Never change a tool, hash or test to accept a mismatch.
- A lower score with a lost return value, store or call is not progress.
- Leave alone every function named in `tools/shcmatch/learn/benchmark.json`. They are a locked test set.

## Take a file

`docs/findings/ct2-queue.tsv` lists the files you may take: US start and end, size, and function names. Solved, locked and SDK files are
already removed. Lanes: `game` is ready to go; `held` means a function has no old C or score, which is fine for fresh C. Skip files claimed
in the issues or marked taken in `README.md`. Function names are European labels, so the number in `FUN_0c065b34` is
**not** its US address. The listing shows the real one.

```bash
export W=${SHCWORK:-$HOME/shcmatch-work} PATH=${SHCWORK:-$HOME/shcmatch-work}:$PATH
cd ct2-us
python3 tools/shdis.py --func FUN_0c0622f4           # Sega's code with US addresses and pool values: the truth
```

## Write it

`shdis` does not print float constants loaded with `mova` and `fmov.s @r0`. Read those from your `1ST_READ.BIN` at the `mova` address
(file offset = address - 0x0C010000) and write them as float literals.

1. Read `skills/decomp-king/dk-idioms/SKILL.md`: which C shapes make which instructions.
2. Read the whole file's listing. Work out structs and globals first. `ct2-us/src/gen_*.c` has old machine-made C for most functions:
   a hint only, badly shaped, with European addresses.
3. Write ONE file, `ct2-us/src/ct2_<start>.c`, all functions in Sega's order. The first line is
   `/* @unit <START>-<END> */`. Name fixed-address globals `D_0cxxxxxx` with the US address. Example: `src/ct2_0c066234.c`.
4. Get the whole file compiling first, then fix it top to bottom. SHC picks registers by what the function before left behind, so
   order matters, and a file whose first function is stubborn may really start earlier.
5. Score a function, one idea per try:
   `FCMP_DIR=build/fc timeout 60 python3 tools/fcmp.py src/ct2_<start>.c <function> -v` (or `--score`)

`fcmp` hides addresses and miscounts functions with a pool in the middle. A score of 0 is not proof, and an exact function can score above 0.

## Prove it

```bash
python3 tools/shcmatch/addunit.py ct2-us/src/ct2_<start>.c     # adds symbols and boundaries (repo root)
( cd ct2-us && bash build.sh )                                  # MATCH, or DIFFERS
python3 tools/shcmatch/whatdiffers.py                           # which words are wrong
python3 tools/shcmatch/ct2exact.py ct2-us                       # the new count
```

If the build asks for a `@data` range, the file has constant tables: find them from the listing's pool addresses.

## Tricks that finished `0C066234`

- Sega saves MACL (`sts.l macl,@-r15`): add `-macsave=1` to line 1.
- Only `EEEE` gaps left: add `+res00` to line 1.
- 1-bit bit fields for flags; `#pragma inline(f)` helpers for repeated snippets; `extern struct T D_0c...[]` for base plus offset.
- `if (x) return 1; return 0;` and `else` after an early return change the registers.
- `functions.txt` misses some functions: check the gaps between entries.

## Hand in

Branch, commit your `src/ct2_*.c`, `functions.txt` and `symbols.txt`, open a pull request. Say `MATCH` or what still differs, and which
compile tricks worked. If you learned a new one, add it to `dk-idioms` with the function that showed it.
