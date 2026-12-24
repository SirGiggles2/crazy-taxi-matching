# Assembly files of the original

Some of Sega's library files were assembly, not C. Here they are `src/**/*.src`, built by `asmsh` as they are.

## How we know a file was assembly

On 2026-12-23 every `.src` file of these decomps was assembled and searched for in both games, with the relocated words left out:
Sonic Adventure, Sonic Adventure 2, Jet Set Radio, Power Stone 1 and 2, Soulcalibur, San Francisco Rush 2049, Marvel vs. Capcom 2 (three
repos), Capcom vs. SNK 1 and 2, The Typing of the Dead, Despiria, Seaman, Resident Evil Code: Veronica and an Atomiswave BIOS. About a
dozen of the files did not assemble on their own and were not searched.

| Source | What it gave |
| --- | --- |
| reshaped's Jet Set Radio and Sonic Adventure 2 | 12 whole files in CT1 and 14 in CT2: runtime helpers, the GD-ROM calls, the interrupt stubs, the VMU screen copies |
| Marvel vs. Capcom 2 (gibletto) | the map of `libnlobj`, Sega's model drawing code: 3 files in CT1 and 2 in CT2, and the sine helpers of `nlmatha` |

The `libnlobj` code is not copied from that repo. It comes from our own listing (`tools/shcmatch/asmunit.py`). The repo gave the file
borders and the names.

## What is left

* `nlobjasm`, `nlobjasmst`, `nlobjvtxspd` and `nlobjvtxspdofst` in CT1 (0C080E20-0C0848F0) are six `.src` pieces now, 9,632 bytes.
  The 5,472 bytes between them stay out: locked benchmark functions, and five routines that are not on the list but hold a locked body
  almost whole (`displayStrip_nc_spd_ofst`, `nl_objasm_send_saved_vtx_sidx`, `_satu` and `_spd_ofst`, `nl_objasm_send_vtx_spd_ofst`,
  `nl_objasm_clip_send_vtx_spd_ofst`). `functions.txt` has the addresses now, so the claim check sees them.
  Every piece was compared with all located locked functions of both games: 0.64 at most, the limit is 0.90.
* Most `libnlobj` files in CT2 hold locked functions too. Cut them the same way: list the addresses, compare, then take the rest.
* `nlAtan256` (CT1 0C089460, CT2 0C072760) uses a 132 byte arctangent table. The rules allow no tables from the game, so it is not here.
* `nlobjbmp` (CT1 0C086100-0C086B70, CT2 0C0917D0-0C0921E0) fits too, but has a 16 byte lookup table in it three times. Same rule.
* `vmsasm`: other workers have part of it.
* `longjmp`, `strt1` and CT1's `setjmp` need more than a copy: a data section, or preprocessor names.

## Facts about the tools

* The linker groups sections by alignment, so a file with `ALIGN=4` or `32` went to the end of the program. `align_section` in the link
  command file keeps the input order.
* Gaps from `.ALIGN` and `.RES` hold `EE` in CT1 and `00` in CT2. `asmsh` itself fills `.ALIGN` in code with `NOP`. Write
  `.DATAB.B n,H'EE`.
* `asmsh` refuses long comment lines. Keep them under 100 columns.
