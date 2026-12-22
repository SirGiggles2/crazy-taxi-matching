# Jet Set Radio SDK scan

## Integration results

Both US builds passed a clean build and a separate clean rebuild. The full executables matched the originals with zero differing bytes.

| Game | Local commit | Sections | Previously proved | New bytes | Total proved | Coverage |
|---|---|---:|---:|---:|---:|---:|
| CT2 | us-gcc 76dced8 | 9 | 183,788 | 6,498 | 190,286 / 1,452,148 | 13.1038% |
| CT1 | us-match 51178b8 | 74 | 2,654 | 125,994 | 128,648 / 1,468,208 | 8.7622% |

CT2's 780-byte adx_fcch unit replaces 180 previously matched bytes at 0C161368. CT1 links all 125,994 new bytes. Its earlier 22 standalone recipes still pass separately across 25 nonoverlapping ranges (2,402 code and 252 data bytes). Both totals include inline assembly, pools and padding. Unconverted parts of each executable still use the baseline assembly.

The first 83 matches below supplied the integration list. The build now compiles each wrapper from source. The two sdk_jsr/ORIGIN.md files document the SHC R13 flags and explicit inline literal pools. The verification tool also writes ct1.json and ct2.json beside results.tsv for the wrapper inputs. Check the linked ranges against whole_section_bytes in jsr-bytes.tsv, once per game and base. The US binaries have these SHA-256 digests.

- CT2 `8057a8e37636ad78b1fc70ee590bd314686546b13ffe100623d86b572aec53c1`
- CT1 `67daaabc743ad6da0515cc25363eaf5e6624fba9353cda4dabfe2ee5c610c044`

From the project root after clean builds, replay the recipes before using the combined CT1 count.

    python3 -I -B tools/shcmatch/ct2exact.py ct2-us
    for f in tools/shcmatch/exact/ct1/*.json; do python3 -I -B tools/shcmatch/verify_ct1_unit.py "$f" || exit 1; done
    python3 -I -B tools/shcmatch/ct2exact.py --game ct1 --include-recipes build/ct1-us-match

The learning pilot created its benchmark after the original scan. Comparing only range and name metadata found 139 locked CT1 entries and one locked CT2 entry in these imports. Keep the imported solutions out of learning and benchmark scores. Use the pre-import trees for the original benchmark.

## Linked byte check

The [byte report](jsr-bytes.tsv) checks all 1,387 candidate spans below. A span runs from a function entry for the length in the first scan. A function can use a pool outside that span. Prefer complete code sections for integration.

| Game | Equal spans without external addresses | Equal with inferred addresses | Different | Entire code sections equal | Section bytes |
|---|---:|---:|---:|---:|---:|
| CT2 | 65 | 15 | 62 | 9 | 6,678 |
| CT1 | 746 | 365 | 134 | 74 | 125,994 |

These are overlapping measures of the same work. Count a whole section once per game and base. The section totals describe linked output and may include existing matches. They do not increase either game's official count.

Each complete section passed two comparisons. First link the SYSROF code with tools/rof.py. Then run Hitachi R32 LNK and CNVS and compare the full section again. Fill only reserved holes with 00 for CT2 or EE for CT1. The candidate report records addresses inferred from pool words, so byte equality alone does not prove the symbol names. Four CT2 and 70 CT1 complete sections use inferred addresses. Other sections and imports that code never references get scratch placements for LNK. No game data is copied into code.

The independent rebuild of CT2 syCache_jgr.c matched all 2,440 bytes at 0C149CEC. Its last two pointers at offsets 97C and 980 establish BSG at 0C2CF500 with addends 4 and 0. The source includes inline assembly. The section SHA-256 is 0e9a9c22eaef693de9d56f4108fb88e2fcd27d8d9372e2c38fae582bd01eff0c.

Both strong njGetMatrix hits fail at offset 26 hex. The original has an instruction in the alignment gap. Both output_error hits have 7FFC4F22 where a memcpy pointer should be. CT2 functions.txt puts memcpy at 0C0806F0. Five CT1 objects agree on 0C080BD8. CT1 ADXB_ExecServer passes after resolving ADXPD_Reset to 0C17222E from adx_xpnd.c and the EXACT_ASM twin table.

To repeat in WSL, set TAXI to the project root, then run from the pinned Jet Set Radio checkout with the local shcprobe and shcmatch-work toolchains. Use an empty build/verify folder. The results go to build/verify/results.tsv.

    python3 -I -B "$TAXI/tools/shcmatch/jsr_verify.py" "$TAXI"

## Original candidate scan

[reshaped/jet-set-radio](https://github.com/reshaped/jet-set-radio/tree/fed6789237bde7be45fdf471760ac552bcdef5f0) supplied the source. The candidate list contains measurements only. No new bytes count toward either decomp.

| US game | Strong starts | Masked only |
|---|---:|---:|
| CT2 | 81 | 61 |
| CT1 | 1,111 | 134 |

Try CT2 `sdk/shinobi/syCache_jgr.c` first. All 15 functions line up from 0C149CEC to 0C14A674 exclusive (2,440 bytes). An independent check of syCacheOCBI at 0C149E0A found 570 equal bytes out of 604. Reservations and unresolved pointers account for the rest. Check the linked file before accepting it.

For CT1, 614 strong starts have a twin in a matched CT2 unit. Filter covered_ct2_twin to 0 for the other 497. Start with kmProcessVertexRenderState at 0C15B0C0. The twin flag uses EXACT_ASM or RELOC_ASM in build/work/ct1_vs_ct2/ct1_vs_ct2_matches.tsv.

## Method

Take unique sdk/*.c paths recursively from config/**/*.units across regions. Compile each with tools/native.py compiler() and flags(), SHC assembly output, and include paths sdk/include,sdk,sdk/shinobi,sdk/sofdec. Use R32 asmsh with -cpu=sh4 -endian=little -sjis -private and a listing. No output patches. Of 766 listings, 742 yielded 2,604 functions in tools/sa2sdk/measure.py.

Scan both US executables at 0C010000 using ct2-us 26c03cc functions.txt and CT1 us-match 13d5aad functions.txt. Use only range rows of sdk.txt for coverage statistics because some func addresses are missing from the tables. The search covers the entire binary. Exclude starts inside CT2 @units or CT1 recipe code/data. Keep one row per address, preferring exact then more instructions. An independent recount agreed on both strong totals.

Strong means the scanner's exact test passed for instructions and numeric constants. Symbol addresses are checked for plausibility and consistency within a section. Padding is skipped. Masked means instruction patterns agree after ignoring displacements, but the stricter test failed. Span includes pools and may overlap other entries. A matching name alone proves nothing.

This covers SDK C. Standalone assembly and CodeWarrior gameplay code were outside the byte scan. A separate function-name search in src/*.c recursively found only game_init in both Taxi tables.
