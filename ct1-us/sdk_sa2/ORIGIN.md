# Origin of sdk_sa2/

Credit: these files come from **reshaped** (Kyle Mayer)'s matching decompilation of *Sonic Adventure 2*:
https://github.com/reshaped/sonic-adventure-2, commit `362c7d72ab66d6d55f1aaaccb3a95a735e68fd48`.
All credit for this C goes to reshaped and the SA2 decomp's contributors.

Permission: the owner of this project says they have permission to use these files as long as they are credited. SA2's README
puts only its tools, engine and make/link scripts under MIT and grants no license for the rest, so ask reshaped before you reuse
them somewhere else.

The files under `sdk_sa2/` are copied with the same paths they have in SA2 (`sdk_sa2/<path>` = SA2's `<path>`). They are unchanged, except
`sdk/include/mw_sdsb.h`, `sdk/include/cri_adxt.h` and `sdk/ninja/internal_kamui_lib.c` (see below). No unit uses that last file any more: `sdk_jsr/` has the whole file.
This is only the part copied for Crazy Taxi 1.

How they are used: each unit below `#include`s one source and builds it with SHC 5.1 R13 and the options on its first line.
`bash build.sh` printing MATCH proves the code bytes of every unit equal Crazy Taxi 1 US's.

## Units (CT1 US address range, unit, SA2 source)

- `0C080BA4-0C080BD8` `src/ct1_0c080ba4.c` from `sdk/runtime/memcmp.c`
- `0C080C58-0C080C96` `src/ct1_0c080c58.c` from `sdk/runtime/strncmp.c`
- `0C087608-0C087636` `src/ct1_0c087608.c` from `sdk/runtime/strncpy.c`
- `0C088A48-0C088A9E` `src/ct1_0c088a48.c` from `sdk/runtime/_rsfts.c`
- `0C14DFEC-0C14E010` `src/ct1_0c14dfec.c` from `sdk/shinobi/sg_syCbl.c`
- `0C15C5C0-0C15D1E4` `src/ct1_0c15c5c0.c` from `sdk/ninja/tactrl_kamui_lib.c`
- `0C16BF64-0C16C074` `src/ct1_0c16bf64.c` from `sdk/shinobi/syMmu.c`

## Copied files (74)

- `sdk/include/adx_amp.h`
- `sdk/include/adx_bfmt.h`
- `sdk/include/adx_bsc.h`
- `sdk/include/adx_crs.h`
- `sdk/include/adx_dcd.h`
- `sdk/include/adx_dcd3.h`
- `sdk/include/adx_errs.h`
- `sdk/include/adx_fini.h`
- `sdk/include/adx_qtbl.h`
- `sdk/include/adx_rnas.h`
- `sdk/include/adx_sjd.h`
- `sdk/include/adx_stmc.h`
- `sdk/include/adx_tlk.h`
- `sdk/include/adx_xpnd.h`
- `sdk/include/app_root.h`
- `sdk/include/boot_flash.h`
- `sdk/include/cri_adxf.h`
- `sdk/include/cri_adxt.h`
- `sdk/include/cri_lsc.h`
- `sdk/include/float_bits.h`
- `sdk/include/float_constants.h`
- `sdk/include/gdci.h`
- `sdk/include/gdctl.h`
- `sdk/include/gdfs_lif.h`
- `sdk/include/gdfsdir.h`
- `sdk/include/kaede.h`
- `sdk/include/kamui.h`
- `sdk/include/kamui_buffer.h`
- `sdk/include/kamui_internal.h`
- `sdk/include/kamui_texture.h`
- `sdk/include/kamui_vertex.h`
- `sdk/include/lsc_crs.h`
- `sdk/include/lsc_err.h`
- `sdk/include/lsc_ini.h`
- `sdk/include/lsc_svr.h`
- `sdk/include/machine.h`
- `sdk/include/maple_driver.h`
- `sdk/include/math.h`
- `sdk/include/mathf.h`
- `sdk/include/multiprec.h`
- `sdk/include/mw_rna.h`
- `sdk/include/nj_km.h`
- `sdk/include/nt_utl.h`
- `sdk/include/setjmp.h`
- `sdk/include/sg_bup.h`
- `sdk/include/sg_chain.h`
- `sdk/include/sg_cvfs.h`
- `sdk/include/sg_fm.h`
- `sdk/include/sg_lcd.h`
- `sdk/include/sg_ov.h`
- `sdk/include/sg_pdvib.h`
- `sdk/include/sg_syg2.h`
- `sdk/include/sg_syhw.h`
- `sdk/include/sg_syrtc.h`
- `sdk/include/sg_sysrt.h`
- `sdk/include/sg_xpt.h`
- `sdk/include/shinobi.h`
- `sdk/include/sj.h`
- `sdk/include/stdarg.h`
- `sdk/include/stdio.h`
- `sdk/include/stdlib.h`
- `sdk/include/string.h`
- `sdk/include/subcode_position.h`
- `sdk/include/sy_g2_work.h`
- `sdk/include/sy_int.h`
- `sdk/include/sy_int_chk.h`
- `sdk/ninja/tactrl_kamui_lib.c`
- `sdk/runtime/_rsfts.c`
- `sdk/runtime/memcmp.c`
- `sdk/runtime/strncmp.c`
- `sdk/runtime/strncpy.c`
- `sdk/shinobi/sg_syCbl.c`
- `sdk/shinobi/syMmu.c`
- `sdk/sofdec/adx_bendian.h`

## Changed copies for Crazy Taxi 1

Crazy Taxi 1 links an older SDK. These `src/` files start from reshaped's source and change it to match CT1's bytes. The
unchanged originals are not copied here. Each file's second line names the source and the change. Credit for the rest stays with reshaped and the SA2 decomp's contributors.

| CT1 US unit | SA2 source |
|---|---|
| `src/ct1_0c148960.c` | `sdk/shinobi/strt2.c` |
| `src/ct1_0c14f2f4.c` | `sdk/shinobi/pdvib.c` |
| `src/ct1_0c165f40.c` | `sdk/sofdec/adx_sjd.c` |
| `src/ct1_0c16ed50.c` | `sdk/sofdec/adx_bsc.c` |

## Additional US matches

These also come from reshaped and the SA2 contributors at the revision above.
The wrappers under `src/sa2sdk/` build `runtime/abs.c` and `runtime/_umemcmp.c`.
The Kamui copy unit uses only the C function `kmiMemCopy4` from
`sdk/ninja/kmcopy_kamui_lib.c` with its original `copy_elements.h`.
The two empty middleware functions come from `sdk/middleware/mw_rnacs.c`.

The runtime and Shinobi wrappers also build `memmove.c` and `lcd.c`.
One of the changed copies named above is `sdk/ninja/internal_kamui_lib.c`,
which contains only two functions. No unit uses it any more (`sdk_jsr/sdk/ninja/internal_kamui_lib.c` took its place). The units at `0C1566A0` and
`0C156C30` adapt `sdk/ninja/kmcalbac_kamui_lib.c` around the locked callback.
The middleware units `sj_mem.c` and `sj_uni.c` build the files of the same name in `sdk/middleware`. The bodies of the locked
functions and of their twins are left out: the build keeps the original instructions there (`+asmfunc`), and `ct2exact.py` does not count them.
This game has CRI's older version: `SJMEM_PutChunk` and `SJMEM_UngetChunk` have no test for an empty chunk.

The middleware unit `src/sa2sdk/middleware/mw_rna.c` starts from `sdk/middleware/mw_rna.c` and is changed to this game's version, mwRna 1.26: no init count, `mwRnaFinish` always runs,
no lock in `mwlRnaAddRdPos` and `mwlRnaAddWrPos`, `ovrflw` is cleared when the write position moves, `mwlRnaWaitTransEnd` reports a time-out, `mwRnaSetNumChan` sets
two pans without a loop, `mwRnaIsOvrflw` and `mwRnaClearOvrflwFlg` do not exist, and the three changes of Crazy Taxi 2: `mwRnaDiscardData` does nothing,
`mwRnaSetOutPan` does not test the channel, `mwlRnaStartTrans` does not read the timer.
The version string is not copied. `mwlRnaAlloc` and five `mwRnaGet` functions have stub bodies (`+asmfunc`): they are locked, or twins of locked functions.
`mwlRnaSetInitMember` starts `fxch` at -1 and `fxlev` at 0 and does not set `drctlvl`. The donor has no time-out message (E1209). Its text here is ours, as long as the game's, so the strings after it keep their places.
It needs three more headers from `sdk/include`: `mw_sdbuf.h` and `sg_sd.h`, unchanged, and `mw_sdsb.h`, without the `stop_trns` entry that this game's sound
port does not have.

`src/sa2sdk/sofdec/adx_tlk.c` (`0C14FA44-0C15046C`) starts from `sdk/sofdec/adx_tlk.c` and is changed to this game's older version:

- no AHX decoder, no LSC, no time modes, no linked plays. The functions for them are not there, and neither are `ADXT_DestroyAll`,
  `ADXT_CloseAllHandles`, `ADXT_GetHdrLen`, `ADXT_GetFmtBps`, `ADXT_SetReloadTime`, `ADXT_GetIbufRemainTime`, `ADXT_SetDrctLvl`, `ADXT_GetDrctLvl` and
  `ADXT_EntryFltFunc`.
- `ADXT_Stop` is SA2's `ADXT_StopWithoutLsc`, and resets the input joint without a test. `ADXT_GetTime` is SA2's `ADXT_GetTimeSfreq`.
- `ADXT_Create` keeps the input joint in `sji` too. `ADXT_Destroy` always stops first. `ADXT_Pause` only switches the play.
- `ADXT_GetNumSctIbuf` gives no value when there is no input joint. `ADXT_InsertSilence` does not test for one.
- `ADXT_ExecServer` stores 0 instead of reading the timer. The error call takes a format and values.
- In `sdk/include/cri_adxt.h` the player record ends after `time_ofst` (`0x8C` bytes), and the lines for SA2's own later builds are left out.
  Its comments still describe SA2's version, so some speak of parts this game does not have (LSC, linked plays, AHX).
  `sdk/include/adx_inis.h` is added unchanged.
- `ADXT_IsEndcode` is locked and has a stub body. `ADXT_InsertSilence` differs in its registers. Both keep the original instructions (`+asmfunc`) and are not counted.

Added 2026-12-23: Sega's assembly files, in `src/sa2_asm/`. They are copies of the `.src` files of the same name in `sdk/runtime` and `sdk/ninja`, with an `; @unit` and
an `; ASM:` line on top. Changes: section `PSG` is named `P` as in the rest of this build, and imported names that have no place here yet are
addresses (`.EQU`). Where our function table has another name for a routine, that name is a second label.
