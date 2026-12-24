# Jet Set Radio SDK sources

Credit goes to reshaped and the contributors to [Jet Set Radio](https://github.com/reshaped/jet-set-radio/tree/fed6789237bde7be45fdf471760ac552bcdef5f0).
Files under sdk/ retain their original paths. LICENSE-gcc covers sdk/gcc/
as stated in the upstream README. Its MIT grant does not cover the other
SDK files here.

The nine wrappers use SHC 5.1 R13. The SDK section names are the project's
P/C/D/B for the existing linker. The four runtime units use the flags in
tools/1-2-baseline/shc_flags.jsr.txt. Other options and symbol placements
are in the wrappers. The code ranges and pool evidence are recorded in the
parent project at docs/findings/jsr-bytes.tsv and docs/findings/jsr-scan.md.
The new D row at 0C096BC6 ends the 30-byte _mvsto2b code at 0C096BA8.
The full adx_fcch.c replaces the shorter match at src/ct2_0c161368.c
(previous version in 26c03cc).

Three inline assembly sources express the original immediate loads as
explicit literal pools so the assembler can use ALIGN=2. The R32 asmsh
listing of the upstream source places these pools after BRA and its NOP.
In shinobi/syCache.c and shinobi/syCache_jgr.c the high walks need one
zero alignment word (offsets 28E, 312, 4DE, 562, 72E, 7B2 hex in the linked
section). In sofdec/adx_fcch.c only the first walk needs one at 1BA hex.
The constants come from the original inline operands. No output patch
is required. All other SDK files are unchanged.

Added 2026-12-22: src/jsr/shinobi/pdmain.c, 0C149628-0C149CEC, builds the unchanged
shinobi/pdmain.c with include/kaede.h.

Added 2026-12-23: Sega's assembly files, in `src/jsr_asm/`. They are copies of the `.src` files of the same name in `sdk/runtime` and `sdk/shinobi`, with an `; @unit` and
an `; ASM:` line on top. Changes: section `PSG` is named `P` as in the rest of this build, and imported names that have no place here yet are
addresses (`.EQU`). Where our function table has another name for a routine, that name is a second label. The three files with inline assembly have an `ASM:` line.
