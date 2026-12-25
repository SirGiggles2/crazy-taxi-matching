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
| Marvel vs. Capcom 2 (gibletto) | the map of `libnlobj`, Sega's model drawing code: 7 files in CT1 and most of the library in CT2, and the sine helpers of `nlmatha` |

The `libnlobj` code is not copied from that repo. It comes from our own listing (`tools/shcmatch/asmunit.py`). The repo gave the file
borders and part of the names; the `nl_objasm_*` names come from
https://github.com/consolesplayingconsoles/crazy-taxi-decomp.

## What is left

* `nlobjasm`, `nlobjasmst`, `nlobjvtxspd` and `nlobjvtxspdofst` in CT1 (0C080E20-0C0848F0) are four `.src` pieces now, 9,312 bytes.
  The 5,744 bytes between them stay out: locked benchmark functions, and eight routines that are not on the list but share most of their code
  with a locked one (`displayStrip_nc_spd_ofst`, `nl_objasm_send_saved_vtx_sidx`, `_satu` and `_spd_ofst`, `nl_objasm_send_vtx_spd_ofst`,
  `nl_objasm_clip_send_vtx_spd_ofst`, `_sidx` and `_satu`). `functions.txt` has the addresses now, so the claim check sees them.
  Every routine was compared with the locked functions of both games: 0.75 at most (`displayStrip_nc_sidx` and its `_satu` twin), the limit is 0.90.
  The sizes in the old matches table stop at a table jump, so compare with the whole body, not with that size.
* CT2's `libnlobj` is 20 `.src` pieces now (0C080E80-0C092C20). Every routine in them was compared with the locked functions of both games.
  Three came out at 0.90 or more and stay out: `US_0c089d70`, `US_0c089f62` and `displayTriangle_nc_bump`. `FUN_0c0895b0` stays out because it runs
  into the first of them.
* `nlAtan256` (CT1 0C089460, CT2 0C072760) uses a 132 byte arctangent table. The rules allow no tables from the game, so
  `ct1_0c089460.src` and `ct2_0c072760.src` hold the code only and the tables stay original byte ranges.
* `nlobjbmp` (CT1 0C086100-0C086B70, CT2 0C0917D0-0C0921E0) has a 16 byte lookup table in it three times. In CT1 the code is cut
  around the tables into `ct1_0c086100.src`, `ct1_0c0864a0.src`, `ct1_0c086600.src`, `ct1_0c0868a0.src` and `ct1_0c086b20.src`: a piece ends at a
  label where the table starts, and the table stays original. `displayTriangle_nc_bump` (320 bytes) stays original too: it is 0.92 like the
  locked `displayTriangle_nc_spd`. CT2 has the same cut in
  `ct2_0c0917d0.src`, `ct2_0c091b60.src`, `ct2_0c091cb0.src`, `ct2_0c091f30.src` and `ct2_0c092190.src`.
* `vmsasm`: other workers have part of it.
* `strt1` needs more than a copy: a data section.

## Facts about the tools

* The linker groups sections by alignment, so a file with `ALIGN=4` or `32` went to the end of the program. `align_section` in the link
  command file keeps the input order.
* Gaps from `.ALIGN` and `.RES` hold `EE` in CT1 and `00` in CT2. `asmsh` itself fills `.ALIGN` in code with `NOP`. Write
  `.DATAB.B n,H'EE`.
* `asmsh` refuses long comment lines. Keep them under 100 columns.
