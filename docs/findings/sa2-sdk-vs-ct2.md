# SA2's SDK C against CT2 US's library code

Date: 2026-12-10. Question: how much of Crazy Taxi 2 US's Katana SDK code do the SDK C sources in
reshaped's Sonic Adventure 2 decomp (`~/ext-reshaped/sonic-adventure-2`, commit 362c7d7) rebuild byte for byte?

Nothing from SA2's `sdk/` was copied into this repo. It was only compiled in a scratch copy and measured.

## Answer

- SA2's SDK C rebuilds **157,828 of the 210,108 bytes** that `ct2-us/sdk.txt` marks as SDK: **75.1%**, exactly.
  With masked matches (same instructions, displacements differ) it is 165,584 bytes, 78.8%.
- In all, 1,540 SA2 functions (191,620 bytes) occur exactly in CT2. They cover 191,472 distinct CT2 bytes.
  The two figures differ because `memcmp.c` and `_umemcmp.c` match the same 52 bytes.
- 33,644 of those exact bytes lie **outside** sdk.txt. So sdk.txt undercounts CT2's SDK code.
- All 22 SA2 sources that share a CT2 version stamp match. 21 match in full (every function exact).
  `lcd.c` matches 1 of 3 functions, and only masked.

## Compilers

SA2's Makefile (lines 8-17) maps R08, R11, R13, R26 and R32 to `shc-v5.1r08`, `shc-v5.1r11`,
`shc-v5.1r13`, `shc-v5.0r26` and `shc-v5.0r32`. The tarballs in `~/shcmatch-work/dl/` have the sha256 that
SA2 pins in `tools/SHA256SUMS` (lines 68-72). I unpacked those five tarballs fresh, and ran each `shc.exe`
to check its banner.

**Warning: `~/shcmatch-work/hyb/shc-v5.1r13` is not R13.** Its `shc.exe` (sha256 `ea01cdd6...`) is the same
file as `hyb/shc-v5.0r32`, and its banner says `Ver. 5.0(Release32)`. The real 5.1 R13 is
`~/shcmatch-work/sdk/shc-v5.1r13` (`shc.exe` sha256 `6b8db1f9...`, the same as in the pinned tarball).
Banner: `Ver. 5.1(Release13)`. Any earlier work that used `hyb/shc-v5.1r13` as R13 used R32.

R08's tarball ships upper-case names (`SHC.EXE`). SA2's make needs `shc.exe`, so I renamed them in the scratch copy.

Routes used (from SA2's `config/compilers.mk`, read per source from the `.cmd` file make writes):

| Route | Release | Flags after `-cpu=sh4 -endian=little -fpu=single -round=nearest -define=DREAMCAST` | Matched here |
|---|---|---|---|
| sdk | R13 | `-size -macsave=0 -section=p=PSG,c=CSG,d=DSG,b=BSG` | shinobi, sofdec ADX/LSC, middleware |
| kamui | R13 | `-speed -noloop -macsave=0 -extra=a=800 -section=...` | all `*_kamui_lib.c` |
| ninja | R11 | same as sdk | `njGetMatrix.c` only |
| backup | R13 | `-optimize=0 -size -macsave=0` | all of backup |
| network | R13 | `-size -macsave=0` | `ntinf.c`, `sg_dpldr.c` |
| runtime | R13 | none (TARGET only) | 17 runtime files |
| runtime64 | R13 | `-cpu=sh4 -endian=little -define=DREAMCAST` | `_duchek.c` |

No other compiler or flag was needed. Every exact match used SA2's own route for that file.

## Method

1. Copy the SA2 clone to `/tmp/sa2v/sa2` (rsync, no `.git`).
2. `make build/obj/sdk/...obj` works for single objects with our compilers. It writes each source's
   `.cmd` file (release, flags, includes). A make of all 890 SDK objects stops with `no disc in orig/`
   after 149 objects. One SHC under wibo also hung (`sd_midi_get_stat.c`); SA2's Makefile warns wibo can deadlock.
3. So `tools/sa2sdk/one.sh` compiles each source with the same release, flags and includes, but to
   assembly (`-code=asmcode`), then assembles it with R32 asmsh to a listing. 870 of 890 compile on the
   first pass. 18 need data bodies from the SA2 disc. `make stub-includes` writes disc-free stub bodies to
   `build/stub/`; with those on the include path all 18 compile. `_i_acoss.c` and `sy_extint.c` failed once
   with an empty log (wibo) and compiled on a rerun. 890 listings in all.
4. Check on step 3: for the 149 objects SA2's own make built (`-code=machinecode`), I linked make's object
   and mine with R32 `lnk` at 0C100000 and compared the S-records byte by byte by address.
   **148 are identical.** The other, `sd_buffer.c`, stores no bytes in either link.
5. `tools/sa2sdk/measure.py` reads each listing. Per code section, per function (SHC's `; function:` labels):
   - It finds every CT2 address where the first 4 instructions match with PC-relative displacements and
     branch targets masked, and keeps those where all the function's instructions match masked.
   - Those hits vote for the object's base address. A function counts as found at base + its offset,
     or at its single hit elsewhere.
   - A hit counts only if 2 or more functions of the object match at that base, or ws-ct2's functions.txt
     gives the address the same name, or the function has 16 or more instructions. Other hits are "weak" and
     are not counted (60 functions).
   - **Exact** means: every instruction word equal, every constant pool word (`.DATA.L`/`.DATA.W` constants
     and switch tables) equal, and every relocated pool word a 0c/8c/ac address that is the same for the same
     symbol across the section. `.RES` and `.ALIGN` padding is not compared.
   - **Masked** means instructions match with displacements masked, but something is not exact.
6. CT2 is `~/shcmatch-work/ws-ct2/1ST_READ.BIN` (sha256 `8057a8e3...`, the same file as
   `ct2-us/1ST_READ.BIN`), base 0C010000.

## sdk.txt and the function lists disagree with the bytes

- 121 of sdk.txt's 140 single functions are 0x700 too low. Example: sdk.txt has `buInit` at 0c076896.
  SA2's `vmsapi.c` matches exactly at 0c076f96, where `ws-ct2/functions.txt` puts `buInit`.
  `vmsfs_setretry`: sdk.txt 0c089a54, bytes 0c08a154.
- `ct2-us/functions.txt` is wrong there and in the big range. It names `gdFsGetLE4` at 0c149f3c and gives
  `kmSetUserClipLevelAdjust` 450 bytes from 0c147fec. SA2's `gdfs.c` matches all 36 functions exactly
  from 0c14801c, where `ws-ct2/functions.txt` names `gdFsGetLE4`.
- So I measured with ws-ct2's names. `tools/sa2sdk/sdkfix.py` moves each sdk.txt single to the address
  ws-ct2 gives its name (121 moved, all by +0x700; 19 names not in ws-ct2 kept). The SDK total stays
  210,108 bytes: range 0c147a30-0c174794 (183,652 bytes) plus singles (26,456 bytes).
- Fixing `ct2-us/sdk.txt` and `ct2-us/functions.txt` was out of scope (no edits in ct2-us).

## Coverage of CT2's SDK

| Part | Bytes | Exact | Share |
|---|---|---|---|
| range 0c147a30-0c174794 | 183,652 | 134,170 | 73.1% |
| singles (fixed addresses) | 26,456 | 23,658 | 89.4% |
| all of sdk.txt | 210,108 | 157,828 | 75.1% |
| exact + masked, all of sdk.txt | 210,108 | 165,584 | 78.8% |

Exact SDK code outside sdk.txt (33,644 bytes), largest first: `vmsphys.c` 13,640 (from 0c08b088),
`kmvtxbuf_kamui_lib.c` 5,712 (from 0c1463e0), `ntinf.c` 5,330 (0c07ea50), `vmsapi.c` 3,750 (0c076f84),
`kmglobal_kamui_lib.c` 1,836 (0c145ca0), `vmscmd.c` 1,506 (0c08a674), `strt2.c` 424 (0c145ae0), and
under 210 bytes each from `rfiber.c`, `vmsio.c`, `memcpy.c`, `sg_dpldr.c`, `vmsfib.c`, `vmsutil.c`,
`vms_rw.c`, `njGetMatrix.c` (0c072b08) and runtime helpers (0c0806bc-0c096b5c).

Uncovered parts of the range, by ws-ct2 name: unnamed `FUN_` 8,754 bytes; `mwRna*`/`mwlRna*` 3,970;
`mwlSb*`/`mwSb*` 1,550; `ADXT_*`/`adxt_*` 2,330; `syExtChk*` 756; `syIntAdrChk*` 442;
`pdExecPeripheralServerUser` 212; `pdVmsLcdBltAsm*` 166. syExtChk and syInt are among the stamps SA2 lacks.
Uncovered singles: `kmDbgCloseLog`, `mpvvlc_InitMbai`, `ETD_EntryRecvFunc`, `buUnmount`, `quick_strcpy1`,
`longjmp`, `setjmp`, and the runtime helpers `_bfslu`, `_divls`, `_divlu`, `_modls`, `_modlu`,
`_slow_mvn`, `_log10`, `_divws`, `_mvito4b`, `_mvsto2b`, `_lsft`, `_lsfts`, `_rsft`, `_sub`.
`_sub`, `_lsft`, `_lsfts`, `_rsft`, `_mvito4b` and `_mvsto2b` do match exactly, but at other addresses
(for example `_sub` at 0c09620c). Their sdk.txt addresses are among the 19 kept unmoved.

## Per library

Columns: SA2 C files, files with an exact function, exact functions / all, exact bytes, masked
functions / bytes, functions found by name or slot with different code, weak, absent.

| Library | Files | Hit | Exact fns | Exact B | Masked | Differs | Weak | Absent |
|---|---|---|---|---|---|---|---|---|
| backup | 8 | 8 | 226/226 | 42,256 | 0/0 | 0 | 0 | 0 |
| ninja | 290 | 22 | 289/1092 | 65,584 | 0/0 | 4 | 9 | 790 |
| shinobi | 63 | 52 | 513/581 | 44,286 | 8/700 | 6 | 2 | 52 |
| sofdec | 86 | 25 | 291/1291 | 21,864 | 52/4904 | 26 | 20 | 902 |
| middleware | 29 | 8 | 143/597 | 10,548 | 35/2748 | 37 | 6 | 376 |
| network | 64 | 2 | 61/792 | 5,988 | 0/0 | 8 | 7 | 716 |
| runtime | 78 | 17 | 17/85 | 1,094 | 3/206 | 10 | 7 | 48 |
| modem | 44 | 0 | 0/824 | 0 | 0/0 | 8 | 5 | 811 |
| access | 21 | 0 | 0/286 | 0 | 0/0 | 2 | 3 | 281 |
| sound | 146 | 0 | 0/151 | 0 | 0/0 | 0 | 1 | 150 |
| nexgen | 6 | 0 | 0/43 | 0 | 0/0 | 0 | 0 | 43 |
| **all** | 835 with code | 134 | 1540/5968 | 191,620 | 98/8558 | 101 | 60 | 4169 |

In ninja, all 21 Kamui files match in full; of SA2's R11 Ninja C only `njGetMatrix.c` is found.
Most other sofdec and middleware hits are ADX, LSC, SJ, gdci and cvFs. Sofdec's SFD/MPV files are not found.

## The 22 stamped sources

| Source | Exact fns | Exact bytes |
|---|---|---|
| shinobi/gdfs.c | 36/36 | 4972/4972 |
| shinobi/kdapi.c | 64/64 | 5348/5348 |
| shinobi/syMalloc.c | 16/16 | 1188/1188 |
| shinobi/syhw.c | 6/6 | 312/312 |
| shinobi/sg_syRtc.c | 20/20 | 1552/1552 |
| shinobi/pdvib.c | 9/9 | 1148/1148 |
| shinobi/sg_sybt.c | 2/2 | 108/108 |
| shinobi/sybtcfg.c | 1/1 | 252/252 |
| shinobi/syCache.c | 15/15 | 2440/2440 |
| shinobi/sg_syCbl.c | 2/2 | 36/36 |
| shinobi/sg_sycf.c | 12/12 | 584/584 |
| shinobi/syChain.c | 7/7 | 1220/1220 |
| shinobi/syMmu.c | 4/4 | 272/272 |
| shinobi/sySq.c | 4/4 | 364/364 |
| shinobi/sh4tmr.c | 20/20 | 940/940 |
| shinobi/fm.c | 21/21 | 1888/1888 |
| shinobi/lcd.c | 0/3 (1 masked, 90 B) | 0/112 |
| backup/vmsapi.c | 59/59 | 5012/5012 |
| network/ntinf.c | 59/59 | 5820/5820 |
| network/sg_dpldr.c | 2/2 | 168/168 |
| sofdec/lsc_ini.c | 4/4 | 216/216 |
| ninja/internal_kamui_lib.c | 7/7 | 1160/1160 (stub bodies) |

## Every SA2 file with a confirmed hit

Exact functions / all, exact bytes / all, masked functions, differing functions.

| Source | Exact fns | Exact bytes | Masked | Differs |
|---|---|---|---|---|
| backup/rfiber.c | 13/13 | 1540/1540 | 0 | 0 |
| backup/vms_rw.c | 7/7 | 1312/1312 | 0 | 0 |
| backup/vmscmd.c | 23/23 | 2580/2580 | 0 | 0 |
| backup/vmsfib.c | 6/6 | 184/184 | 0 | 0 |
| backup/vmsio.c | 12/12 | 3648/3648 | 0 | 0 |
| backup/vmsphys.c | 102/102 | 26236/26236 | 0 | 0 |
| backup/vmsutil.c | 4/4 | 1744/1744 | 0 | 0 |
| middleware/gdci.c | 24/24 | 1424/1424 | 0 | 0 |
| middleware/mw_rna.c | 16/58 | 1436/6016 | 29 | 13 |
| middleware/mw_rnaer.c | 2/2 | 116/116 | 0 | 0 |
| middleware/sg_cvfs.c | 48/48 | 4356/4356 | 0 | 0 |
| middleware/sj_mem.c | 17/17 | 788/788 | 0 | 0 |
| middleware/sj_rbf.c | 18/18 | 1132/1132 | 0 | 0 |
| middleware/sj_uni.c | 17/17 | 1232/1232 | 0 | 0 |
| middleware/sj_utl.c | 1/1 | 64/64 | 0 | 0 |
| ninja/bgplane_kamui_lib.c | 24/24 | 7948/7948 | 0 | 0 |
| ninja/dma_kamui_lib.c | 7/7 | 1412/1412 | 0 | 0 |
| ninja/fballoc_kamui_lib.c | 45/45 | 9788/9788 | 0 | 0 |
| ninja/hwinit_kamui_lib.c | 5/5 | 952/952 | 0 | 0 |
| ninja/inifile_kamui_lib.c | 1/1 | 76/76 | 0 | 0 |
| ninja/interupt_kamui_lib.c | 12/12 | 4080/4080 | 0 | 0 |
| ninja/kmcalbac_kamui_lib.c | 25/25 | 1524/1524 | 0 | 0 |
| ninja/kmcopy_kamui_lib.c | 1/1 | 22/22 | 0 | 0 |
| ninja/kmdevice_kamui_lib.c | 8/8 | 2112/2112 | 0 | 0 |
| ninja/kmframe_kamui_lib.c | 2/2 | 908/908 | 0 | 0 |
| ninja/kmglobal_kamui_lib.c | 23/23 | 1836/1836 | 0 | 0 |
| ninja/kmimem_kamui_lib.c | 11/11 | 632/632 | 0 | 0 |
| ninja/kmsrvice_kamui_lib.c | 6/6 | 1104/1104 | 0 | 0 |
| ninja/kmsurfac_kamui_lib.c | 13/13 | 6568/6568 | 0 | 0 |
| ninja/kmtex_kamui_lib.c | 30/30 | 5250/5250 | 0 | 0 |
| ninja/kmvertex_kamui_lib.c | 23/23 | 5572/5572 | 0 | 0 |
| ninja/kmvtxbuf_kamui_lib.c | 22/22 | 6372/6372 | 0 | 0 |
| ninja/kmvtxlst_kamui_lib.c | 3/3 | 532/532 | 0 | 0 |
| ninja/njGetMatrix.c | 1/1 | 44/44 | 0 | 0 |
| ninja/tactrl_kamui_lib.c | 11/11 | 3108/3108 | 0 | 0 |
| ninja/video_kamui_lib.c | 9/9 | 4584/4584 | 0 | 0 |
| runtime/_a_coss.c, _a_sins.c, _allzero.c, _duchek.c, _lsft.c, _lsfts.c, _rsft.c, _rsfts.c, _sub.c, _umemcmp.c, memcmp.c, memcpy.c, strcat.c, strncat.c, strncmp.c, strncpy.c | 1/1 each | 1078 in all | 0 | 0 |
| runtime/_fmtout.c | 1/5 | 16/2508 | 1 | 1 |
| shinobi/gdDec.c | 5/5 | 470/470 | 0 | 0 |
| shinobi/gdctl.c | 21/21 | 872/872 | 0 | 0 |
| shinobi/gdfsdir.c | 12/12 | 1360/1360 | 0 | 0 |
| shinobi/gdfshn.c | 26/26 | 2274/2274 | 0 | 0 |
| shinobi/gdfsif.c | 28/28 | 672/672 | 0 | 0 |
| shinobi/kdapi2.c | 8/8 | 700/700 | 0 | 0 |
| shinobi/lcdvms.c | 4/4 | 352/352 | 0 | 0 |
| shinobi/mpapi.c | 37/37 | 2472/2472 | 0 | 0 |
| shinobi/mpdrv.c | 49/49 | 4756/4756 | 0 | 0 |
| shinobi/mpdrv2.c | 8/8 | 364/364 | 0 | 0 |
| shinobi/fmcrc.c | 1/1 | 60/60 | 0 | 0 |
| shinobi/ov_main.c | 17/17 | 828/828 | 0 | 0 |
| shinobi/pdmain.c | 26/27 | 1520/1732 | 0 | 1 |
| shinobi/sg_syBrd.c | 2/2 | 140/140 | 0 | 0 |
| shinobi/strt2.c | 6/6 | 424/424 | 0 | 0 |
| shinobi/syIntChkDump.c | 2/2 | 708/708 | 0 | 0 |
| shinobi/syIntChkScif.c | 2/6 | 144/620 | 2 | 2 |
| shinobi/syIntCtrl.c | 2/2 | 502/502 | 0 | 0 |
| shinobi/sy_g2_*.c (19 files) | 18/19 | 3044/3104 | 1 | 0 |
| sofdec/adx_amp.c | 17/17 | 828/828 | 0 | 0 |
| sofdec/adx_baif.c | 7/7 | 1770/1770 | 0 | 0 |
| sofdec/adx_bau.c | 8/8 | 1892/1892 | 0 | 0 |
| sofdec/adx_bsc.c | 43/43 | 2052/2052 | 0 | 0 |
| sofdec/adx_bsps.c | 4/4 | 712/712 | 0 | 0 |
| sofdec/adx_bwav.c | 7/7 | 1600/1600 | 0 | 0 |
| sofdec/adx_crs.c | 3/3 | 96/96 | 0 | 0 |
| sofdec/adx_dcd.c | 6/6 | 980/980 | 0 | 0 |
| sofdec/adx_dcd3.c | 2/2 | 788/788 | 0 | 0 |
| sofdec/adx_errs.c | 7/7 | 424/424 | 0 | 0 |
| sofdec/adx_fcch.c | 3/3 | 780/780 | 0 | 0 |
| sofdec/adx_fini.c | 2/2 | 208/208 | 0 | 0 |
| sofdec/adx_fs.c | 27/40 | 2274/5056 | 11 | 0 |
| sofdec/adx_rnas.c | 29/29 | 292/292 | 0 | 0 |
| sofdec/adx_sjd.c | 47/47 | 1920/1920 | 0 | 0 |
| sofdec/adx_stmc.c | 17/37 | 610/1868 | 7 | 2 |
| sofdec/adx_tlk.c | 5/58 | 198/4236 | 11 | 3 |
| sofdec/adx_tlk2.c | 5/5 | 620/620 | 0 | 0 |
| sofdec/adx_tsvr.c | 4/21 | 628/4282 | 5 | 2 |
| sofdec/adx_xpnd.c | 15/15 | 540/540 | 0 | 0 |
| sofdec/lsc.c | 20/20 | 1644/1644 | 0 | 0 |
| sofdec/lsc_err.c | 2/2 | 104/104 | 0 | 0 |
| sofdec/lsc_svr.c | 4/4 | 592/592 | 0 | 0 |
| sofdec/mpeg_crs.c | 3/3 | 96/96 | 0 | 0 |

The stamped files are in the table above. Files with only masked hits (sg_exchk.c 4, adx_inis.c 2,
ahxbsr.c 2, lsc_crs.c 2, mpeg_timer.c 2, mwmng.c 2, gsc_fsg.c 2, mw_rnacs.c 2, and 1-3 tiny `Get*`
functions in sfd_*.c, adx_sje.c, _log10.c, _xtostr.c) are left out. Most are under 30 bytes.

Masked-only functions: 241 of their differences are instruction words (another register or order:
the code is close, not the same version). Pool differences are rare (12 word, 2 long, 12 relocated).

## Reproduce

All in WSL. Pipe from Git Bash with `MSYS_NO_PATHCONV=1 wsl bash`. Scripts are in `tools/sa2sdk/`.

    W=/tmp/sa2v; TC=$W/tc; mkdir -p $TC
    for r in shc-v5.1r08 shc-v5.1r11 shc-v5.1r13 shc-v5.0r26 shc-v5.0r32; do
      mkdir -p $TC/$r; tar xzf ~/shcmatch-work/dl/$r.tar.gz -C $TC/$r; done
    (cd $TC/shc-v5.1r08/bin && for f in *; do l=$(echo $f | tr A-Z a-z); [ "$f" != "$l" ] && mv "$f" "$l"; done)
    rsync -a --exclude .git ~/ext-reshaped/sonic-adventure-2/ $W/sa2/ && cd $W/sa2
    M="WIBO=$HOME/shcmatch-work/wibo R08=$TC/shc-v5.1r08/bin R11=$TC/shc-v5.1r11/bin R13=$TC/shc-v5.1r13/bin R26=$TC/shc-v5.0r26/bin R32=$TC/shc-v5.0r32/bin"
    # writes every build/obj/sdk/**/*.cmd, then stops at 'no disc in orig/' (a wibo may hang: kill it)
    make -k -j12 $(find sdk -name '*.c' | sed 's#^#build/obj/#; s#\.c$#.obj#') $M
    make -j8 stub-includes $M      # stops on tests/stages/car_first.c after writing build/stub/sdk
    T='/path/to/CRAZY/tools/sa2sdk'
    find sdk -name '*.c' | sort | xargs -P 10 -n 1 bash "$T/one.sh" > ../drv.log
    grep ^SHCFAIL ../drv.log | awk '{print $2}' | xargs -P 10 -I{} bash "$T/one.sh" {} stub
    # rerun any source that still has no build/m/<src>.lis (wibo can fail with an empty log)
    cd $W
    python3 -I "$T/sdkfix.py" '/path/to/CRAZY/ct2-us/sdk.txt' ~/shcmatch-work/ws-ct2/functions.txt \
        '/path/to/CRAZY/ct2-us/functions.txt' > sdk_fixed.txt
    python3 -I "$T/measure.py" sa2/build/m ~/shcmatch-work/ws-ct2/1ST_READ.BIN 0C010000 \
        ~/shcmatch-work/ws-ct2/functions.txt sdk_fixed.txt all     # all.tsv, all.files.tsv
    # make vs asmcode check, for each object make built:
    cd sa2 && bash "$T/linkcmp.sh" sdk/shinobi/gdfs      # SAME (srecmp.py compares by address)

`measure.py` prints the summary lines quoted above. `all.tsv` has one row per function with its CT2 address
and the first differences.

## Blockers and limits

- SA2's make cannot build all SDK objects without SA2's disc. Building to assembly with the same flags
  works, and step 4 shows it gives the same bytes as make's objects.
- 18 sources compile only with stub bodies. That is enough for code. Only `internal_kamui_lib.c` and
  `kmvtxlst_kamui_lib.c` of those match, both in full.
- Exact does not check relocated pool words against real symbol addresses. It checks that each is a RAM
  address and the same for the same symbol within the section.
- Not found in CT2: SA2's non-Kamui Ninja C (790 of its functions absent), Sofdec SFD/MPV, SA2's
  `sdk/sound`, modem, access and nexgen. Not covered in CT2's range: syExtChk, syInt, mwRna/mwSb, much of ADXT.
- `hyb/shc-v5.1r13` is really R32 (see Compilers). Use `sdk/shc-v5.1r13` or the tarball for R13.
- `ct2-us/sdk.txt` singles and `ct2-us/functions.txt` do not agree with the binary in the places shown.
  `ws-ct2/functions.txt` does.

## Independent check

Date: 2026-12-10. Checker: a separate agent (dk-check). It did not use `measure.py`'s matching code.
Verdict: **CONFIRMED**, with three small corrections below. None changes the headline by more than half a point.

**Compilers and flags.** SA2's `config/compilers.mk` gives the routes in the table above (sdk, kamui, backup,
network, runtime, runtime64, ninja R11). `~/shcmatch-work/dl/shc-v5.1r13.tar.gz` and `shc-v5.1r11.tar.gz` have the
sha256 in SA2's `tools/SHA256SUMS` lines 71-72. The unpacked R13 `shc.exe` is sha256 `6b8db1f9...`.

**1. Four files, compiled fresh, every byte compared.** Each file was compiled with R13 and its route's flags
to assembly, then assembled with R32 asmsh to a listing. A new script read each listing and compared every
instruction word and every constant pool word with `1ST_READ.BIN` (sha256 `8057a8e3...`). The base came from
one name in `ws-ct2/functions.txt`. Relocated pool words (including `H'nn+_sym` forms) had to be 0c/8c/ac
addresses, give one value per symbol, equal the code address for labels in the same section, and equal the
`functions.txt` address for named functions.

| File | Base | Functions with a mismatch | Bytes compared | Picked functions (all 0 bad) |
|---|---|---|---|---|
| shinobi/gdfs.c | 0c14801c | 0 of 36 | 4,956 | gdfs_mount 0c14839a, gdFsInitG 0c1486d2, gdFsDaPlayG 0c148e28 |
| backup/vmsapi.c | 0c076f84 | 0 of 59 | 4,948 | buInit 0c076f96, buMount 0c0773ae, buSaveFile 0c077d60 |
| ninja/kmsurfac_kamui_lib.c | 0c1554c0 | 0 of 13 | 5,878 | kmFlipFrameBuffer 0c155800, kmRender 0c155d40, kmRenderTexture 0c156360 |
| network/ntinf.c | 0c07ea50 | 0 of 59 | 5,782 | inf_read_flash 0c07ea6e, ntInfInit 0c07edea, ntInfSplitTelNumber 0c08008c |

The rest of each section is `.RES`/`.ALIGN` padding, which neither tool compares. In CT2 it holds 0x0000 (.RES)
or NOP 0x0009 (kmsurfac's 678 bytes of `.ALIGN 32`). In ntinf the base equals `_ntInfWaitDone` (0c07ea50), a
second name check.

**2. buInit.** `ct2-us/sdk.txt` line 7 and `ct2-us/functions.txt` put buInit at 0c076896. The bytes there start
`e6f6 04e0 e8f4...`, the middle of other code. At 0c076f96 they are `224f e87f 451f 541f 631f 721f 0200 0940`,
which is the listing's buInit (`STS.L PR,@-R15; ADD #-24,R15; ...`). `ws-ct2/functions.txt` names 0c076f96 buInit.
Joining sdk.txt to ws-ct2 by name: 121 singles move by exactly +0x700, 19 names are not in ws-ct2. Confirmed.

**3. Totals.**
- The per-library exact-bytes column sums to 191,620 and the functions to 1,540, as stated. 157,828 is not
  that sum: it is 191,472 distinct bytes minus 33,644 outside sdk.txt, and range 134,170 + singles 23,658.
- A rough re-derivation with a different method (369 sources rebuilt; one base per object voted from exact
  16-byte instruction prefixes; every function then compared exactly at that base) gives **148,888 bytes inside
  sdk.txt** and 33,636 outside (claim 33,644). It is lower because it skips by design: the 3 sources that need
  stub bodies (adx_bau, internal_kamui_lib, kmvtxlst_kamui_lib: 3,584 bytes), functions found away from their
  object's base, and objects whose functions are all under 8 instructions (9 sy_g2_* files). Per library it
  agrees: backup 42,256 = 42,256, network 5,988 = 5,988, Kamui 63,826 + 1,692 stub bytes vs 65,584.
- Double counting: the overlap is 148 bytes, not only memcmp/_umemcmp's 52. adx_crs.c and mpeg_crs.c both
  match the same 96 bytes at 0c15f33c. The distinct figure (191,472) already removes it, so 157,828 is unaffected.
- No lone tiny hits: no object's only exact function is under 8 instructions in the rough scan.

**Corrections.**
1. The denominator double counts. sdk.txt's singles, sized from ws-ct2, overlap (for example buExecServer
   0c077142+486 runs over buDeleteFile 0c077294; vmsfs_c_dispatch 0c08a20a+1118 runs over vmsfs_read_retry).
   `measure.py` line 65 sums the extents (210,108); line 291 counts distinct bytes. Distinct SDK bytes are
   **209,048**, so the share is 157,828 / 209,048 = **75.5%**, not 75.1%.
2. The 148-byte difference in "Answer" is memcmp/_umemcmp (52) plus adx_crs/mpeg_crs (96).
3. `shinobi/lcd.c` matches **3 of 3 exactly** at 0c15e520 (pdLcdInit, pdLcdGetDirection, pdLcdExit; 98 code
   bytes, pool L464 = 0c16f584, `_kdGetDeviceInfo` = its ws-ct2 address). The claim says 0 of 3. This is an
   undercount of 112 bytes, so "21 of 22 stamped sources in full" is really 22 of 22.
