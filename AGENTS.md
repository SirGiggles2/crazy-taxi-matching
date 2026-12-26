# Instructions for any agent

Goal: the original source code of both games, C where Sega wrote C and assembly where Sega wrote assembly, that Sega's own tools (Hitachi SHC and `asmsh`) build into the exact same bytes. **Current priority: focus on Crazy Taxi 1 (`ct1-us`) first.** First run `bash start.sh <CT1 1ST_READ.BIN> <CT2 1ST_READ.BIN>` (one
game alone works too); each must print `MATCH`. Work in Linux or WSL from the repo root. `ct1-us/` and `ct2-us/` have the same layout and
tools. `skills/` and `docs/findings/` are the project's working notes. Where they mention tools, paths or workers that are not here, skip
that part; this file wins.

## Rules

- **Never guess.** Every address, size and type comes from the listing, the binary or a compile.
- **No game data in git.** No bytes, tables or disassembly copied from the game, no `.incbin`, no inline asm in place of C.
  Exception (owner, 2026-12-23): a part that was assembly in the original stays assembly. Try C first, with the compiler's builtins too (`_builtin_ftrv`, `_builtin_fipr`, `_builtin_ld_ext`, `_builtin_fsrra`, `_builtin_fsca`).
  Copied assembly is allowed with a reference: the `/* ASM: ... */` line at the top of the file names its source, another decomp or our own listing.
  Write mnemonics, never raw words (only `FSRRA` and `FSCA`, which the old assembler does not know, may be `.DATA.W`).
  A file that was assembly as a whole is `src/<name>.src`: line 1 `; @unit <START>-<END>`, line 2 `; ASM: ...`. The build gives it straight to `asmsh`.
  `python3 tools/shcmatch/asmunit.py ct1-us START END --why "TEXT"` writes one from your own listing. See [assembly files](docs/findings/assembly-files.md).
- **Only `MATCH` counts.** Never change a tool, hash or test to accept a mismatch.
- A lower score with a lost return value, store or call is not progress.
- Never add `sdk_sa2/` or `sdk_jsr/` code without its credit line; it is reshaped's work.
- Code from gibletto's decomps is under the GNU AGPL-3.0. Keep it in `src/gibletto/`, with its notice and a row in that folder's
  `ORIGIN.md`. Do not paste it into other files.
- Leave alone every function named in `tools/shcmatch/learn/benchmark.json`. They are a locked test set.

## Take a file

Follow [the shared claim protocol](docs/coordination.md) first. The lead or worker claims
the entire US range and verifies priority before editing. Use a distinct worker name.
If `team.py board` says `Queue on`, use [the coordinator](docs/coordinator.md) and renew every 15 minutes.
`team.py run` does the claiming and renewing for you. If you were started by it, `TEAM_INPUT` names your task: skip every claim command.
Search `python3 tools/shcmatch/team.py learn FUNCTION --live` for prior attempts.
Log wins and failures in a worker-owned ledger file. Link the claim in the PR.

**Prioritize Crazy Taxi 1 (`ct1-us`) first.** `docs/findings/ct1-queue.tsv` (and `ct2-queue.tsv`) list files you may take: US start and end, size, function names, and the names of
their byte-equal twins in the other game. Solved and locked files are already removed (check `ct1-us/src/` `@unit` headers too, since the queue can lag recent merges). Lanes: `game` is the game's own code, start here;
`held` means a function has no old C or score, which is fine for fresh C; `sdk` is library code nobody has matched yet; `bank` looks
nearly done. Skip files claimed in the issues or marked taken in `README.md`.

**Start in Crazy Taxi 1, then port twins to Crazy Taxi 2.** They share code, and Crazy Taxi 1 has the real function names:

```bash
python3 tools/shcmatch/shared.py                 # solved in one game, open in the other: port these first
python3 tools/shcmatch/shared.py open            # open in both: solve one, get two
python3 tools/shcmatch/shared.py Voice_Execute   # the twin of one function, by name or US address
```

`same` means equal bytes, `moved` equal except addresses, `close` and `changed` only similar. After a match, look up each function's twin
and try the same C there. The two games may need different options, so check the bytes.

In Crazy Taxi 2, `FUN_0c065b34` is a European label: the number is **not** its US address. The listing shows the real one.

```bash
export W=${SHCWORK:-$HOME/shcmatch-work} PATH=${SHCWORK:-$HOME/shcmatch-work}:$PATH
cd ct2-us                                            # or ct1-us
python3 tools/shdis.py --func FUN_0c0622f4           # Sega's code with US addresses and pool values: the truth
```

## Write it

`shdis` does not print float constants loaded with `mova` and `fmov.s @r0`. Read those from your `1ST_READ.BIN` at the `mova` address
(file offset = address - 0x0C010000) and write them as float literals.

1. Read `skills/decomp-king/dk-idioms/SKILL.md`: which C shapes make which instructions.
2. Read the whole file's listing. Work out structs and globals first. The other files in `src/` (and `ct1-us/sdk/`) hold old
   machine-made C for most functions: a hint only, badly shaped, with European addresses. So does `ct1-us/symbols-eu.txt`: real names
   of globals, European addresses.
3. Write ONE file, `ct2-us/src/ct2_<start>.c` or `ct1-us/src/ct1_<start>.c`, all functions in Sega's order. The first line is
   `/* @unit <START>-<END> */`. Name fixed-address globals `D_0cxxxxxx` with the US address. Example: `src/ct2_0c066234.c`.
4. Get the whole file compiling first, then fix it top to bottom. SHC picks registers by what the function before left behind, so
   order matters, and a file whose first function is stubborn may really start earlier.
5. Score a function, one idea per try:
   `FCMP_DIR=build/fc timeout 60 python3 tools/fcmp.py src/ct2_<start>.c <function> -v` (or `--score`)

`fcmp` hides addresses and miscounts functions with a pool in the middle. A score of 0 is not proof, and an exact function can score above 0.

## Prove it

For Crazy Taxi 1, use `ct1-us` and `ct1_`, and `ct2exact.py --game ct1`.

```bash
python3 tools/shcmatch/addunit.py ct2-us/src/ct2_<start>.c     # adds symbols and boundaries (repo root)
( cd ct2-us && bash build.sh )                                  # MATCH, or DIFFERS
python3 tools/shcmatch/whatdiffers.py ct2-us                    # which words are wrong
python3 tools/shcmatch/ct2exact.py ct2-us                       # the new count
```

If the build asks for a `@data` range, the file has constant tables: find them from the listing's pool addresses.

## Tricks that finished `0C066234`

- Sega saves MACL (`sts.l macl,@-r15`): add `-macsave=1` to line 1.
- Only `EEEE` gaps left: add `+res00` to line 1. Crazy Taxi 2 game code needs this; Crazy Taxi 1 game code really has `EEEE` there.
- `ct1-us/src/ct1_0c06a3d4.c` needed `-macsave=1 -extra=a=400`.
- 1-bit bit fields for flags; `#pragma inline(f)` helpers for repeated snippets; `extern struct T D_0c...[]` for base plus offset.
- `if (x) return 1; return 0;` and `else` after an early return change the registers.
- `functions.txt` misses some functions: check the gaps between entries.

## Hand in

Branch, commit your new `src/ct1_*.c` or `src/ct2_*.c`, `functions.txt` and `symbols.txt`, open a pull request. Say `MATCH` or what still differs, and which
compile tricks worked. If you learned a new one, add it to `dk-idioms` with the function that showed it.
