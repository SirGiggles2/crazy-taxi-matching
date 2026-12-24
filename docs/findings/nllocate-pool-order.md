# CT2 US `nlLocate` pool order

**Update 2026-12-23:** the whole group now matches in both games: `ct1-us/src/power_stone/nl_text_printer_0c0754a0.c` and `ct2-us/src/power_stone/nl_text_printer_0c071a80.c`. No pool marker is needed. The text below is history.

The shared pool now matches retail byte for byte in a standalone SHC 5.1r03 build. The proof includes the two functions that load from it and the padding between them.

| US range, end excluded | Contents | Byte differences |
|---|---|---:|
| `0C071F90–0C072030` | `nlLocate` (136 bytes), `FUN_0c071920` (6 bytes), and alignment | 0 of 160 |
| `0C07206C–0C0720AC` | Shared pool (16 words) | 0 of 64 |

`nlPrintf` sits between those ranges. It has 27 differing bytes in this build. The other routines in the proof source provide the compiler context for the pool. The source belongs to this proof and should only enter the game build after the whole group matches.

## What moved the pool

`fcmp --pairs` and the retail load displacements show that `FUN_0c071730` and `nlLocate` both use the words at `0C07206C–0C07207C`. The preceding function establishes their order: X origin, row height, character width, X, Y. Its last three words follow, then the five additional `nlLocate` constants. `nlPrintf` determines the final pool's position because SHC emits the words after its return.

Using the same typed symbols in both functions lets SHC share the slots. The revised predecessor keeps the three loop-only addresses at their first use, and the variadic `nlPrintf` uses the caller's stack and leaves the correct distance from `nlLocate` to the pool. The comment-only `#pragma inline_asm(pool_marker(size=148))` makes SHC split the pending pool before the text loop. The size is a placement hint. The marker emits zero instruction bytes and preserves the compiler's direct calls. A normal `#pragma asm` barrier adds an indirect call and an extra word to this pool.

## Rebuild

Run in WSL from the project root. The verifier uses SHC and the pinned US executable from `SHCWORK` (default `~/shcmatch-work`). It compiles in a temporary directory, links the assembled object at `0C071C60` to place `nlLocate` at `0C071F90`, and checks both ranges against retail without masking or rewriting assembly.

```bash
python3 -I -B tools/shcmatch/exact/ct2/verify_nllocate.py
```

Source: nllocate.c. The start is pinned for the two measured ranges. Earlier function addresses and bytes can differ.

## Isolated matching tries

Baseline from the `grp_97` snapshot: `nlLocate` and the setter scored 0 with the fixed comparator. `FUN_0c071730` scored 191 and `nlPrintf` scored 47. Although all 14 `nlLocate` loads used the right values, their displacements differed from retail.

| Try | Change | Result |
|---|---|---|
| `named` | Share the predecessor's five tail references with `nlLocate` | The first pool got the right references, but SHC dumped it before `nlLocate` used it. |
| `stack` | Use the original stack arguments directly in `nlPrintf` | Wrapper score 36. Pool still split too late. |
| `compact`, `compact_stack`, `compact_var` | Reconstruct the predecessor from retail loads, stores and branches. Test the existing, stack, and variadic wrappers | Fixed two pointer-type compile errors. Predecessor score 153. Best wrapper score 25. The cutoff still put the predecessor's literals in the first pool. |
| `named_barrier` | Add a comment-only `#pragma asm` before the loop | Shared the values but introduced an extra call target in the pool. |
| `compact_barrier`, `volatile_tail`, `label_tail` | Try the same split with equivalent loop forms | The last two forms got the used words in retail order. Both still included the extra call address. |
| `real_group`, `whole_group` | Add the missing earlier routines in retail order, including the adjacent initialisation group in the latter | SHC split in the wrong place in both. |
| `printf_expr`, `printf_base`, `printf_reg` | Try a conditional expression, pointer increment, and register local for `nlPrintf`'s argument pointer | The conditional expression reduced the score to 17 and gave the required 60-byte span before the final pool. |
| `natural_named`, `natural_compact`, `natural_tail`, `whole_tail` | Give the drawing routine its retail global references. Try alternate predecessor forms in retail order | SHC still flushed too late to keep the five shared words together for `nlLocate`. |
| `marker_0`, `marker_148`, `marker_324` | Use SHC's inline-assembly size hint for the comment-only marker | SHC rejected 0. A declared size of 324 split the pool again. Size 148 preserved direct calls and produced the retail code and pool ranges above. |
