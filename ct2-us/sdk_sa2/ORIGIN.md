# Origin of sdk_sa2/

Credit: these files come from **reshaped** (Kyle Mayer)'s matching decompilation of *Sonic Adventure 2*:
https://github.com/reshaped/sonic-adventure-2, commit `362c7d72ab66d6d55f1aaaccb3a95a735e68fd48`.
All credit for this C goes to reshaped and the SA2 decomp's contributors.

Permission: the owner of this project says they have permission to use these files as long as they are credited. SA2's README
puts only its tools, engine and make/link scripts under MIT and grants no license for the rest, so ask reshaped before you reuse
them somewhere else.

The files are copied unchanged, with the same paths they have in SA2 (`sdk_sa2/<path>` = SA2's `<path>`). They are
SA2's C for the Katana SDK libraries (Shinobi, Kamui, backup, Sofdec/ADX, middleware, network, C runtime) and the SA2
headers they include. Nothing in them is changed, except in `sdk/include/mw_sdsb.h` and `sdk/include/cri_adxt.h` (see below).

How they are used: each `src/sa2sdk/<lib>/<name>.c` is an `@unit` of ct2-us that `#include`s one source here and builds
it with SA2's own route for it (SHC 5.1 R13, flags from SA2's `config/compilers.mk`; see the unit's header).
`bash build.sh` printing MATCH proves the code bytes of every unit equal Crazy Taxi 2 US's. Found and measured in
`docs/findings/sa2-sdk-vs-ct2.md` of the project repo; the units were laid out with `tools/sa2sdk/mkunits.py` and
`tools/sa2sdk/integrate.py` there.

Two CT2 units directly adapt the Kamui source from the same SA2 commit. They link against the driver's notice and
blank sprite from the original US image. The byte checks cover each entire code and literal pool range.

| CT2 US range | SA2 source | CT2 unit under `src/sa2sdk/ninja/` |
|---|---|---|
| `0C1536C0–0C153B48` | `sdk/ninja/internal_kamui_lib.c` | `internal_kamui_lib.c` |
| `0C159900–0C159B14` | `sdk/ninja/kmvtxlst_kamui_lib.c` | `kmvtxlst_kamui_lib.c` |

## Units (CT2 US address range, SA2 source)

- `0C076F84-0C078318` `sdk/backup/vmsapi.c`
- `0C078318-0C0789E8` `sdk/backup/vmsutil.c`
- `0C07EA50-0C08010C` `sdk/network/ntinf.c`
- `0C08010C-0C0801B4` `sdk/network/sg_dpldr.c`
- `0C0806BC-0C0806F0` `sdk/runtime/memcmp.c`
- `0C0806F0-0C0807AE` `sdk/runtime/memcpy.c`
- `0C0807EC-0C08082A` `sdk/runtime/strncmp.c`
- `0C08A154-0C08A674` `sdk/backup/vms_rw.c`
- `0C08A674-0C08B088` `sdk/backup/vmscmd.c`
- `0C08B088-0C091704` `sdk/backup/vmsphys.c`
- `0C091754-0C091782` `sdk/runtime/strncpy.c`
- `0C092DA8-0C092E60` `sdk/backup/vmsfib.c`
- `0C092E60-0C093CA0` `sdk/backup/vmsio.c`
- `0C094740-0C094776` `sdk/runtime/strncat.c`
- `0C094778-0C094D7C` `sdk/backup/rfiber.c`
- `0C095688-0C0956A6` `sdk/runtime/strcat.c`
- `0C0956A8-0C0956C8` `sdk/runtime/_a_coss.c`
- `0C0956C8-0C0956EC` `sdk/runtime/_a_sins.c`
- `0C095D34-0C095D52` `sdk/runtime/_allzero.c`
- `0C096144-0C096190` `sdk/runtime/_lsfts.c`
- `0C0961B4-0C09620A` `sdk/runtime/_rsfts.c`
- `0C09620C-0C096284` `sdk/runtime/_sub.c`
- `0C0965C0-0C096604` `sdk/runtime/_duchek.c`
- `0C096604-0C09664A` `sdk/runtime/_lsft.c`
- `0C096B5C-0C096BA6` `sdk/runtime/_rsft.c`
- `0C145AE0-0C145C88` `sdk/shinobi/strt2.c`
- `0C145CA0-0C1463CC` `sdk/ninja/kmglobal_kamui_lib.c`
- `0C1463E0-0C147CC4` `sdk/ninja/kmvtxbuf_kamui_lib.c`
- `0C14801C-0C149388` `sdk/shinobi/gdfs.c`
- `0C149388-0C149628` `sdk/shinobi/gdfsif.c`
- `0C14A674-0C14AB18` `sdk/shinobi/syMalloc.c`
- `0C14AB18-0C14B128` `sdk/shinobi/sg_syRtc.c`
- `0C14B128-0C14B260` `sdk/shinobi/syhw.c`
- `0C14B260-0C14B3C0` `sdk/shinobi/lcdvms.c`
- `0C14B3C0-0C14B44C` `sdk/shinobi/sg_syBrd.c`
- `0C14B44C-0C14B694` `sdk/shinobi/sg_sycf.c`
- `0C14B694-0C14B700` `sdk/shinobi/sg_sybt.c`
- `0C14B700-0C14BB7C` `sdk/shinobi/pdvib.c`
- `0C14C23C-0C14C4A8` `sdk/sofdec/adx_tlk2.c`
- `0C14D328-0C14D3F8` `sdk/sofdec/adx_fini.c`
- `0C14E7A0-0C1506AC` `sdk/ninja/bgplane_kamui_lib.c`
- `0C1506C0-0C150C44` `sdk/ninja/dma_kamui_lib.c`
- `0C150C60-0C15329C` `sdk/ninja/fballoc_kamui_lib.c`
- `0C1532A0-0C153658` `sdk/ninja/hwinit_kamui_lib.c`
- `0C153660-0C1536AC` `sdk/ninja/inifile_kamui_lib.c`
- `0C153C00-0C1541F4` `sdk/ninja/kmcalbac_kamui_lib.c`
- `0C154200-0C154A40` `sdk/ninja/kmdevice_kamui_lib.c`
- `0C154A40-0C154DCC` `sdk/ninja/kmframe_kamui_lib.c`
- `0C154DE0-0C155058` `sdk/ninja/kmimem_kamui_lib.c`
- `0C155060-0C1554B0` `sdk/ninja/kmsrvice_kamui_lib.c`
- `0C1554C0-0C156E68` `sdk/ninja/kmsurfac_kamui_lib.c`
- `0C156E80-0C158302` `sdk/ninja/kmtex_kamui_lib.c`
- `0C158320-0C1598E4` `sdk/ninja/kmvertex_kamui_lib.c`
- `0C159B20-0C15A744` `sdk/ninja/tactrl_kamui_lib.c`
- `0C15A760-0C15A936` `sdk/shinobi/gdDec.c`
- `0C15A938-0C15ACA0` `sdk/shinobi/gdctl.c`
- `0C15ACA0-0C15B1F0` `sdk/shinobi/gdfsdir.c`
- `0C15B1F0-0C15BAD2` `sdk/shinobi/gdfshn.c`
- `0C15BAD4-0C15BF98` `sdk/shinobi/syChain.c`
- `0C15BF98-0C15C18E` `sdk/shinobi/syIntCtrl.c`
- `0C15C190-0C15C2FC` `sdk/shinobi/sySq.c`
- `0C15C2FC-0C15C340` `sdk/shinobi/sy_g2_dma_close.c`
- `0C15C340-0C15C3CC` `sdk/shinobi/sy_g2_dma_end_interrupt_handler.c`
- `0C15C3CC-0C15C41C` `sdk/shinobi/sy_g2_dma_is_busy.c`
- `0C15C41C-0C15C534` `sdk/shinobi/sy_g2_dma_open.c`
- `0C15C534-0C15C5CC` `sdk/shinobi/sy_g2_dma_set_prm.c`
- `0C15C62C-0C15C708` `sdk/shinobi/sy_g2_dma_trigger.c`
- `0C15C708-0C15C874` `sdk/shinobi/sy_g2_read.c`
- `0C15C874-0C15CA7C` `sdk/shinobi/sy_g2_sys_init.c`
- `0C15CA7C-0C15CC90` `sdk/shinobi/sy_g2_write.c`
- `0C15CC90-0C15D03C` `sdk/shinobi/sh4tmr.c`
- `0C15D03C-0C15E520` `sdk/shinobi/kdapi.c`
- `0C15E520-0C15E590` `sdk/shinobi/lcd.c`
- `0C15E640-0C15E664` `sdk/shinobi/sg_syCbl.c`
- `0C15E7A4-0C15EF04` `sdk/shinobi/fm.c`
- `0C15EF04-0C15F000` `sdk/shinobi/sybtcfg.c`
- `0C15F000-0C15F33C` `sdk/sofdec/adx_amp.c`
- `0C15F33C-0C15F39C` `sdk/sofdec/adx_crs.c`
- `0C15F39C-0C15F770` `sdk/sofdec/adx_dcd.c`
- `0C15F770-0C15F918` `sdk/sofdec/adx_errs.c`
- `0C15F918-0C15FA3C` `sdk/sofdec/adx_rnas.c`
- `0C15FA3C-0C1601BC` `sdk/sofdec/adx_sjd.c`
- `0C162C04-0C162F18` `sdk/middleware/sj_mem.c`
- `0C162F18-0C163384` `sdk/middleware/sj_rbf.c`
- `0C163384-0C163854` `sdk/middleware/sj_uni.c`
- `0C163854-0C163894` `sdk/middleware/sj_utl.c`
- `0C163894-0C163F00` `sdk/sofdec/lsc.c`
- `0C163F00-0C164EF0` `sdk/ninja/interupt_kamui_lib.c`
- `0C164F00-0C1660E8` `sdk/ninja/video_kamui_lib.c`
- `0C1665BC-0C1666CC` `sdk/shinobi/syMmu.c`
- `0C1666CC-0C166708` `sdk/shinobi/sy_g2_aica_fifo_wait_empty.c`
- `0C166708-0C166800` `sdk/shinobi/sy_g2_dma_reset.c`
- `0C166800-0C166844` `sdk/shinobi/sy_g2_dma_resume_all.c`
- `0C166844-0C1668A8` `sdk/shinobi/sy_g2_dma_set_protect.c`
- `0C1668A8-0C1668EC` `sdk/shinobi/sy_g2_dma_suspend_all.c`
- `0C166928-0C1672D0` `sdk/shinobi/mpapi.c`
- `0C1672D0-0C168564` `sdk/shinobi/mpdrv.c`
- `0C1685EC-0C168628` `sdk/shinobi/fmcrc.c`
- `0C168628-0C168E2C` `sdk/sofdec/adx_bsc.c`
- `0C168E64-0C168ED8` `sdk/middleware/mw_rnaer.c`
- `0C169B78-0C169BE0` `sdk/sofdec/lsc_err.c`
- `0C169BE0-0C169CB8` `sdk/sofdec/lsc_ini.c`
- `0C169CB8-0C169F08` `sdk/sofdec/lsc_svr.c`
- `0C169F08-0C16A498` `sdk/middleware/gdci.c`
- `0C16A498-0C16B59C` `sdk/middleware/sg_cvfs.c`
- `0C16B59C-0C16B860` `sdk/shinobi/syIntChkDump.c`
- `0C16B860-0C16B874` `sdk/shinobi/sy_g2_aica_fifo_is_empty.c`
- `0C16B874-0C16B894` `sdk/shinobi/sy_g2_dma_resume.c`
- `0C16B894-0C16B8DC` `sdk/shinobi/sy_g2_dma_suspend.c`
- `0C16B8DC-0C16B8F0` `sdk/shinobi/sy_g2_fifo_is_empty.c`
- `0C16B8F0-0C16BBAC` `sdk/shinobi/kdapi2.c`
- `0C16BBC0-0C16C2AA` `sdk/sofdec/adx_baif.c`
- `0C16CA10-0C16CCD8` `sdk/sofdec/adx_bsps.c`
- `0C16CCD8-0C16D318` `sdk/sofdec/adx_bwav.c`
- `0C16D318-0C16D534` `sdk/sofdec/adx_xpnd.c`
- `0C16D7B4-0C16D920` `sdk/shinobi/mpdrv2.c`
- `0C16D920-0C16DC34` `sdk/sofdec/adx_dcd3.c`

## Copied files (187)

- `sdk/backup/rfiber.c`
- `sdk/backup/vms.h`
- `sdk/backup/vms_rw.c`
- `sdk/backup/vmsapi.c`
- `sdk/backup/vmscmd.c`
- `sdk/backup/vmsfib.c`
- `sdk/backup/vmsio.c`
- `sdk/backup/vmsphys.c`
- `sdk/backup/vmsutil.c`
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
- `sdk/middleware/gdci.c`
- `sdk/middleware/mw_rnaer.c`
- `sdk/middleware/sg_cvfs.c`
- `sdk/middleware/sj_mem.c`
- `sdk/middleware/sj_rbf.c`
- `sdk/middleware/sj_uni.c`
- `sdk/middleware/sj_utl.c`
- `sdk/network/ntinf.c`
- `sdk/network/sg_dpldr.c`
- `sdk/ninja/bgplane_kamui_lib.c`
- `sdk/ninja/dma_kamui_lib.c`
- `sdk/ninja/fballoc_kamui_lib.c`
- `sdk/ninja/hwinit_kamui_lib.c`
- `sdk/ninja/inifile_kamui_lib.c`
- `sdk/ninja/interupt_kamui_lib.c`
- `sdk/ninja/kmcalbac_kamui_lib.c`
- `sdk/ninja/kmdevice_kamui_lib.c`
- `sdk/ninja/kmframe_kamui_lib.c`
- `sdk/ninja/kmglobal_kamui_lib.c`
- `sdk/ninja/kmimem_kamui_lib.c`
- `sdk/ninja/kmsrvice_kamui_lib.c`
- `sdk/ninja/kmsurfac_kamui_lib.c`
- `sdk/ninja/kmtex_kamui_lib.c`
- `sdk/ninja/kmvertex_kamui_lib.c`
- `sdk/ninja/kmvtxbuf_kamui_lib.c`
- `sdk/ninja/tactrl_kamui_lib.c`
- `sdk/ninja/video_kamui_lib.c`
- `sdk/runtime/_a_coss.c`
- `sdk/runtime/_a_sins.c`
- `sdk/runtime/_allzero.c`
- `sdk/runtime/_duchek.c`
- `sdk/runtime/_lsft.c`
- `sdk/runtime/_lsfts.c`
- `sdk/runtime/_rsft.c`
- `sdk/runtime/_rsfts.c`
- `sdk/runtime/_sub.c`
- `sdk/runtime/memcmp.c`
- `sdk/runtime/memcpy.c`
- `sdk/runtime/strcat.c`
- `sdk/runtime/strncat.c`
- `sdk/runtime/strncmp.c`
- `sdk/runtime/strncpy.c`
- `sdk/shinobi/fm.c`
- `sdk/shinobi/fmcrc.c`
- `sdk/shinobi/gdDec.c`
- `sdk/shinobi/gdctl.c`
- `sdk/shinobi/gdfs.c`
- `sdk/shinobi/gdfsdir.c`
- `sdk/shinobi/gdfshn.c`
- `sdk/shinobi/gdfsif.c`
- `sdk/shinobi/kdapi.c`
- `sdk/shinobi/kdapi2.c`
- `sdk/shinobi/lcd.c`
- `sdk/shinobi/lcdvms.c`
- `sdk/shinobi/mpapi.c`
- `sdk/shinobi/mpdrv.c`
- `sdk/shinobi/mpdrv2.c`
- `sdk/shinobi/pdvib.c`
- `sdk/shinobi/sg_syBrd.c`
- `sdk/shinobi/sg_syCbl.c`
- `sdk/shinobi/sg_syRtc.c`
- `sdk/shinobi/sg_sybt.c`
- `sdk/shinobi/sg_sycf.c`
- `sdk/shinobi/sh4tmr.c`
- `sdk/shinobi/strt2.c`
- `sdk/shinobi/syChain.c`
- `sdk/shinobi/syIntChkDump.c`
- `sdk/shinobi/syIntCtrl.c`
- `sdk/shinobi/syMalloc.c`
- `sdk/shinobi/syMmu.c`
- `sdk/shinobi/sySq.c`
- `sdk/shinobi/sy_g2_aica_fifo_is_empty.c`
- `sdk/shinobi/sy_g2_aica_fifo_wait_empty.c`
- `sdk/shinobi/sy_g2_dma_close.c`
- `sdk/shinobi/sy_g2_dma_end_interrupt_handler.c`
- `sdk/shinobi/sy_g2_dma_is_busy.c`
- `sdk/shinobi/sy_g2_dma_open.c`
- `sdk/shinobi/sy_g2_dma_reset.c`
- `sdk/shinobi/sy_g2_dma_resume.c`
- `sdk/shinobi/sy_g2_dma_resume_all.c`
- `sdk/shinobi/sy_g2_dma_set_prm.c`
- `sdk/shinobi/sy_g2_dma_set_protect.c`
- `sdk/shinobi/sy_g2_dma_suspend.c`
- `sdk/shinobi/sy_g2_dma_suspend_all.c`
- `sdk/shinobi/sy_g2_dma_trigger.c`
- `sdk/shinobi/sy_g2_fifo_is_empty.c`
- `sdk/shinobi/sy_g2_read.c`
- `sdk/shinobi/sy_g2_sys_init.c`
- `sdk/shinobi/sy_g2_write.c`
- `sdk/shinobi/sybtcfg.c`
- `sdk/shinobi/syhw.c`
- `sdk/sofdec/adx_amp.c`
- `sdk/sofdec/adx_baif.c`
- `sdk/sofdec/adx_bendian.h`
- `sdk/sofdec/adx_bpcm_impl.h`
- `sdk/sofdec/adx_bpcm_setup.h`
- `sdk/sofdec/adx_bsc.c`
- `sdk/sofdec/adx_bsps.c`
- `sdk/sofdec/adx_bwav.c`
- `sdk/sofdec/adx_crs.c`
- `sdk/sofdec/adx_dcd.c`
- `sdk/sofdec/adx_dcd3.c`
- `sdk/sofdec/adx_errs.c`
- `sdk/sofdec/adx_fini.c`
- `sdk/sofdec/adx_rnas.c`
- `sdk/sofdec/adx_sjd.c`
- `sdk/sofdec/adx_tlk2.c`
- `sdk/sofdec/adx_xpnd.c`
- `sdk/sofdec/lsc.c`
- `sdk/sofdec/lsc_err.c`
- `sdk/sofdec/lsc_ini.c`
- `sdk/sofdec/lsc_svr.c`

## Additional US matches

These also come from reshaped and the SA2 contributors at the revision above.
The wrappers under `src/sa2sdk/` build `runtime/abs.c` and `runtime/_umemcmp.c`.
The Kamui copy unit uses only the C function `kmiMemCopy4` from
`sdk/ninja/kmcopy_kamui_lib.c` with its original `copy_elements.h`.
The two empty middleware functions come from `sdk/middleware/mw_rnacs.c`.

The Shinobi wrapper builds `sy_g2_fifo_wait_empty.c`.

The middleware unit `src/sa2sdk/middleware/mw_rna.c` starts from `sdk/middleware/mw_rna.c` and is changed to this game's version, mwRna 1.33: `mwRnaDiscardData` does nothing, `mwRnaSetOutPan`
does not test the channel, `mwlRnaStartTrans` does not read the timer.
The version string is not copied. `mwlRnaAlloc` and five `mwRnaGet` functions have stub bodies (`+asmfunc`): they are locked, or twins of locked functions.
It needs three more headers from `sdk/include`: `mw_sdbuf.h` and `sg_sd.h`, unchanged, and `mw_sdsb.h`, without the `stop_trns` entry that this game's sound
port does not have.

`src/sa2sdk/sofdec/adx_tlk.c` (`0C14C4A8-0C14D328`) starts from `sdk/sofdec/adx_tlk.c` and is changed to this game's version: no AHX decoder and no
work area for it, `adxt_start_sj` starts the decoder itself, and `ADXT_ExecServer` stores 0 instead of reading the timer. In `sdk/include/cri_adxt.h`
the player record ends after `svcnt` (`0xA4` bytes, no `ahx` and `ahxsjo`), and the lines for SA2's own later builds are left out. `sdk/include/adx_inis.h` is
added unchanged. `ADXT_IsEndcode` (twin of a locked function) has a stub body and `ADXT_InsertSilence` differs in two instructions; both keep the original
instructions (`+asmfunc`) and are not counted.

`src/sa2sdk/sofdec/adx_tsvr_trap.c` (`0C1608AC-0C160A18`) is `adxt_trap_entry` and `adxt_eos_entry` from `sdk/sofdec/adx_tsvr.c`, with no change in the code.

Added 2026-12-23: Sega's assembly files, in `src/sa2_asm/`. They are copies of the `.src` files of the same name in `sdk/runtime` and `sdk/ninja`, with an `; @unit` and
an `; ASM:` line on top. Changes: section `PSG` is named `P` as in the rest of this build, and imported names that have no place here yet are
addresses (`.EQU`). Where our function table has another name for a routine, that name is a second label. `syIntCtrl.c`, which has inline assembly, has an `ASM:` line.

The units at `0C14D3F8` (`sdk/sofdec/adx_fs.c`) and `0C1601BC` (`sdk/sofdec/adx_stmc.c`) are in `src/sa2_cut/`, see the ORIGIN.md there.
Two headers they need, `sdk/include/adx_fcch.h` and `sdk/include/zam.h`, come from the later commit
[`b57ac30`](https://github.com/reshaped/sonic-adventure-2/tree/b57ac30).
