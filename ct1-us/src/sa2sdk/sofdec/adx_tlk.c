/* @unit 0C14FA44-0C15046C +r13 +sa2sdkflags +asmfunc=ADXT_IsEndcode,ADXT_InsertSilence +csym=0C1732EC +dsym=0C175CC4 +abs=_ADXAMP_Destroy=0C16577E,_ADXCRS_Lock=0C1659D0,_ADXCRS_Unlock=0C1659F8,_ADXERR_CallErrFunc=0C165DC6,_ADXERR_EntryErrFunc=0C165DBC,_ADXF_ExecServer=0C150F78,_ADXRNA_Create=0C165E28,_ADXRNA_Destroy=0C165E2E,_ADXRNA_DiscardData=0C165EB2,_ADXRNA_ExecServer=0C165E70,_ADXRNA_GetTime=0C165E58,_ADXRNA_SetOutPan=0C165E8E,_ADXRNA_SetOutVol=0C165E88,_ADXRNA_SetPlaySw=0C165E52,_ADXRNA_SetTransSw=0C165E4C,_ADXSJD_Create=0C165F7C,_ADXSJD_Destroy=0C16607C,_ADXSJD_ExecServer=0C16653C,_ADXSJD_GetNumChan=0C1665C6,_ADXSJD_GetOutBps=0C1665D2,_ADXSJD_GetSfreq=0C1665BA,_ADXSJD_GetTotalNumSmpl=0C1665F6,_ADXSJD_SetInSj=0C1660B4,_ADXSJD_Start=0C1660C8,_ADXSJD_Stop=0C1660DE,_ADXSTM_Close=0C16689A,_ADXSTM_ExecServer=0C166B64,_ADXSTM_SetBufSize=0C166BD4,_ADXSTM_SetEos=0C1669CE,_ADXSTM_Start=0C1668C2,_ADXSTM_Stop=0C1668EC,_ADXT_ExecHndl=0C167440,_ADX_DecodeInfo=0C165AAC,_SJRBF_Create=0C168FE4,_SJ_SplitChunk=0C169868,__divls=0C0806D4,_adxt_obj=0C175860,_memset=0C080C1C,_mwRnaAdjustBuf=0C1684D4,_mwRnaGetFilter=0C168B56,_mwRnaGetFx=0C168A60,_mwRnaGetPitch=0C168AA0,_mwRnaSetFilter=0C168B06,_mwRnaSetFx=0C1688A8,_mwRnaSetPitch=0C168924 +inc=sdk_sa2/sdk/include +inc=sdk_sa2/sdk */
/* reshaped's Sonic Adventure 2 sdk/sofdec/adx_tlk.c (see sdk_sa2/ORIGIN.md), changed to this game's version, which is older than Crazy Taxi 2's:
   no AHX decoder, no LSC and no time modes. ORIGIN.md lists the changes. ADXT_IsEndcode has a stub body here, and the registers of
   ADXT_InsertSilence differ. The build keeps the original instructions for these two (+asmfunc). */
/* CRI ADX's streams (ADXT), and the library's server pass. adx_tlk2.c
 * holds the starts that open their own input */
#include <adx_amp.h>
#include <adx_crs.h>
#include <adx_dcd.h>
#include <adx_errs.h>
#include <adx_inis.h>
#include <adx_rnas.h>
#include <adx_sjd.h>
#include <adx_stmc.h>
#include <adx_tlk.h>
#include <cri_adxf.h>
#include <cri_adxt.h>
#include <mw_rna.h>
#include <sg_xpt.h>
#include <shinobi.h>
#include <sj.h>
#include <string.h>

#include "../sofdec/adx_bendian.h"

/* stm's read limit from a file's start, in sectors. the server sets another
 * once it has read the data's header */
#define PREP_RDSCT 25
/* ADX data's block: BLK_SIZE bytes a channel for BLK_SMPL samples */
#define BLK_SIZE 18
#define BLK_SMPL 32
#define PCM_BPS 16

/* ADXT_GetTimeReal's units in a second */
#define REAL_UNITS 100.0F
/* the empty passes of the loop ADXT_Pause spins after it turns the sound
 * output's play off */
#define PAUSE_WAIT 500000

/* the *tscale ADXT_GetTime gives, with *ncount 0, for a stream in no
 * state of ADXT_STAT_PLAYING, ADXT_STAT_DECEND and ADXT_STAT_PLAYEND */
#define IDLE_TSCALE 1
/* ADXT_SetPauseBuf's result. the call sets no buffer */
#define PAUSE_BUF_RESULT 0x4000

/* the member exports these names, though no header of the SDK declares
 * them */
/* NOLINTBEGIN(misc-use-internal-linkage) */
Sint32 ADXT_SetPauseBuf(void);

/* the times of ADXT_ExecServer's last pass, whole and by part. this version
 * stores 0 in all of them */
Sint32 adxt_svrcnt = 0;
Sint32 adxt_svrcnt_sjd = 0;
Sint32 adxt_svrcnt_rna = 0;
Sint32 adxt_svrcnt_adxf = 0;
Sint32 adxt_svrcnt_adxstm = 0;
Sint32 adxt_svrcnt_hndl = 0;
/* NOLINTEND(misc-use-internal-linkage) */

/* this version takes a format and its values, as printf does */
void ADXERR_CallErrFunc(char *fmt, ...);

ADXT ADXT_Create(Sint32 maxnch, void *work, Sint32 worksize)
{
    ADXT adxt;
    char *buf;
    Sint32 size;
    Sint32 i;

    buf =
        (char *)(((Uint32)work + ADXT_WORK_ALIGN - 1) & ~(ADXT_WORK_ALIGN - 1));
    size = worksize - (buf - (char *)work);
    for (i = 0; i < ADXT_MAX_OBJ; i++) {
        if (adxt_obj[i].used == FALSE) {
            break;
        }
    }
    if (i == ADXT_MAX_OBJ) {
        return NULL;
    }
    adxt = &adxt_obj[i];
    memset(adxt, 0, sizeof(ADX_TALK));
    adxt->maxnch = maxnch;
    adxt->ibuf = buf + (ADXT_OBUF_DIST * maxnch * sizeof(Sint16));
    adxt->ibuflen =
        (size - (ADXT_OBUF_DIST * maxnch * sizeof(Sint16)) - ADXT_IBUF_XLEN) /
        ADXSTM_SCT_SIZE * ADXSTM_SCT_SIZE;
    adxt->ibufxlen = ADXT_IBUF_XLEN;
    adxt->obuf = (Sint16 *)buf;
    adxt->obufsize = ADXT_OBUF_SIZE;
    adxt->obufdist = ADXT_OBUF_DIST;
    adxt->sji = adxt->sjf =
        SJRBF_Create(adxt->ibuf, adxt->ibuflen, adxt->ibufxlen);
    if (adxt->sji == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }
    for (i = 0; i < maxnch; i++) {
        adxt->sjo[i] =
            SJRBF_Create((char *)(adxt->obuf + (adxt->obufdist * i)),
                         adxt->obufsize * sizeof(Sint16),
                         (adxt->obufdist - adxt->obufsize) * sizeof(Sint16));
        if (adxt->sjo[i] == NULL) {
            ADXT_Destroy(adxt);
            return NULL;
        }
    }
    if ((adxt->sjd = ADXSJD_Create(adxt->sji, maxnch, adxt->sjo)) == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }
    if ((adxt->rna = ADXRNA_Create(adxt->sjo, maxnch)) == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }
    adxt->svrfreq = ADXT_DEF_SVRFREQ;
    adxt->maxsct = adxt->ibuflen / ADXSTM_SCT_SIZE;
    adxt->minsct = adxt->maxsct * ADXT_RELOAD_SHARE;
    adxt->outvol = 0;
    for (i = 0; i < maxnch; i++) {
        adxt->outpan[i] = ADXT_PAN_AUTO;
    }
    adxt->lpflg = TRUE;
    adxt->trp = 0;
    adxt->wpos = 0;
    adxt->mofst = 0;
    adxt->ercode = 0;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
    adxt->autorcvr = ADXT_RMODE_STOP;
    adxt->pause_flag = FALSE;
    adxt->time_ofst = 0;
    adxt->used = TRUE;
    return adxt;
}

void ADXT_Destroy(ADXT adxt)
{
    Sint32 i;

    if (adxt == NULL) {
        return;
    }
    ADXT_Stop(adxt);
    if (adxt->rna != NULL) {
        ADXRNA_Destroy(adxt->rna);
    }
    if (adxt->sjd != NULL) {
        ADXSJD_Destroy(adxt->sjd);
    }
    if (adxt->stm != NULL) {
        ADXSTM_Close(adxt->stm);
    }
    ADXCRS_Lock();
    if (adxt->sjf != NULL) {
        SJ_Destroy(adxt->sjf);
    }
    for (i = 0; i < adxt->maxnch; i++) {
        if (adxt->sjo[i] != NULL) {
            SJ_Destroy(adxt->sjo[i]);
        }
        if (adxt->ampsji[i] != NULL) {
            SJ_Destroy(adxt->ampsji[i]);
        }
        if (adxt->ampsjo[i] != NULL) {
            SJ_Destroy(adxt->ampsjo[i]);
        }
    }
    if (adxt->amp != NULL) {
        ADXAMP_Destroy(adxt->amp);
    }
    memset(adxt, 0, sizeof(ADX_TALK));
    adxt->used = FALSE;
    ADXCRS_Unlock();
}

void adxt_start_sj(ADXT adxt, SJ sj)
{
    Sint32 i;

    for (i = 0; i < adxt->maxnch; i++) {
        SJ_Reset(adxt->sjo[i]);
    }
    ADXSJD_SetInSj(adxt->sjd, sj);
    adxt->sji = sj;
    ADXSJD_Start(adxt->sjd);
    adxt->stat = ADXT_STAT_DECINFO;
    adxt->lpcnt = 0;
    adxt->pstready_flag = FALSE;
}

void adxt_start_stm(ADXT adxt)
{
    ADXSTM_SetBufSize(adxt->stm, adxt->minsct * ADXSTM_SCT_SIZE,
                      adxt->maxsct * ADXSTM_SCT_SIZE);
    ADXSTM_SetEos(adxt->stm, PREP_RDSCT);
    ADXSTM_Start(adxt->stm);
    adxt_start_sj(adxt, adxt->sjf);
    adxt->pmode = ADXT_PMODE_FNAME;
}

void ADXT_StartSj(ADXT adxt, SJ sj)
{
    Sint32 i;

    ADXT_Stop(adxt);
    ADXCRS_Lock();
    for (i = 0; i < adxt->maxnch; i++) {
        SJ_Reset(adxt->sjo[i]);
    }
    ADXSJD_SetInSj(adxt->sjd, sj);
    adxt->sji = sj;
    ADXSJD_Start(adxt->sjd);
    adxt->stat = ADXT_STAT_DECINFO;
    adxt->pmode = ADXT_PMODE_SJ;
    adxt->lpcnt = 0;
    ADXCRS_Unlock();
}

void ADXT_Stop(ADXT adxt)
{
    ADXCRS_Lock();
    ADXRNA_SetTransSw(adxt->rna, FALSE);
    ADXRNA_SetPlaySw(adxt->rna, FALSE);
    ADXSJD_Stop(adxt->sjd);
    if (adxt->stm != NULL) {
        ADXSTM_Stop(adxt->stm);
        ADXSTM_Close(adxt->stm);
        SJ_Reset(adxt->sji);
        adxt->stm = NULL;
    }
    if (adxt->pmode == ADXT_PMODE_MEM && adxt->sji != NULL) {
        SJ_Destroy(adxt->sji);
    }
    adxt->sji = NULL;
    adxt->stat = ADXT_STAT_STOP;
    ADXCRS_Unlock();
}

Sint32 ADXT_GetStat(ADXT adxt)
{
    return adxt->stat;
}

void ADXT_GetTime(ADXT adxt, Sint32 *ncount, Sint32 *tscale)
{
    if (adxt->stat == ADXT_STAT_PLAYING || adxt->stat == ADXT_STAT_DECEND) {
        ADXRNA_GetTime(adxt->rna, ncount, tscale);
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        *ncount = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        *tscale = ADXSJD_GetSfreq(adxt->sjd);
        *ncount *= PCM_BPS / ADXSJD_GetOutBps(adxt->sjd);
    } else {
        *ncount = 0;
        *tscale = IDLE_TSCALE;
    }
    *ncount += adxt->time_ofst;
}

Sint32 ADXT_GetTimeReal(ADXT adxt)
{
    Sint32 ncount;
    Sint32 tscale;

    ADXT_GetTime(adxt, &ncount, &tscale);
    return (Float)ncount / (Float)tscale * REAL_UNITS;
}

Sint32 ADXT_GetNumSmpl(ADXT adxt)
{
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetTotalNumSmpl(adxt->sjd);
    }
    return 0;
}

Sint32 ADXT_GetSfreq(ADXT adxt)
{
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetSfreq(adxt->sjd);
    }
    return 0;
}

Sint32 ADXT_GetNumChan(ADXT adxt)
{
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetNumChan(adxt->sjd);
    }
    return 0;
}

void ADXT_SetOutPan(ADXT adxt, Sint32 ch, Sint32 pan)
{
    /* @bug memory: stores pan before it tests ch, so a ch of ADXT_MAX_NCH or
     * more writes past outpan */
    adxt->outpan[ch] = pan;
    if (ch < adxt->maxnch) {
        ADXRNA_SetOutPan(adxt->rna, ch, pan);
    } else {
        ADXERR_CallErrFunc("E8101208 ADXT_SetOutPan: parameter error");
    }
}

Sint32 ADXT_GetOutPan(ADXT adxt, Sint32 ch)
{
    return adxt->outpan[ch];
}

void ADXT_SetOutVol(ADXT adxt, Sint32 vol)
{
    adxt->outvol = vol;
    ADXRNA_SetOutVol(adxt->rna, vol);
}

Sint32 ADXT_GetOutVol(ADXT adxt)
{
    return adxt->outvol;
}

void ADXT_SetSvrFreq(ADXT adxt, Sint32 freq)
{
    adxt->svrfreq = freq;
}

void ADXT_SetReloadSct(ADXT adxt, Sint32 minsct)
{
    adxt->minsct = minsct;
}

Sint32 ADXT_GetNumSctIbuf(ADXT adxt)
{
    if (adxt->sji != NULL) {
        return SJ_GetNumData(adxt->sji, SJ_LIN_DATA) / ADXSTM_SCT_SIZE;
    }
    /* @bug: this version gives no value here */
}

Sint32 ADXT_IsIbufSafety(ADXT adxt)
{
    Sint32 nbyte;

    if (adxt->sji != NULL) {
        nbyte = SJ_GetNumData(adxt->sji, SJ_LIN_DATA);
        if (nbyte >= adxt->minsct * ADXSTM_SCT_SIZE) {
            return TRUE;
        }
    }
    return FALSE;
}

void ADXT_SetAutoRcvr(ADXT adxt, Sint32 rmode)
{
    adxt->autorcvr = rmode;
}

Sint32 ADXT_IsCompleted(ADXT adxt)
{
    return adxt->stat == ADXT_STAT_PLAYEND ? TRUE : FALSE;
}

void ADXT_ExecServer(void)
{
    ADXT adxt;
    Sint32 i;

    ADXSJD_ExecServer();
    adxt_svrcnt_sjd = 0;
    ADXRNA_ExecServer();
    adxt_svrcnt_rna = 0;
    ADXF_ExecServer();
    adxt_svrcnt_adxf = 0;
    ADXSTM_ExecServer();
    adxt_svrcnt_adxstm = 0;
    for (i = 0; i < ADXT_MAX_OBJ; i++) {
        adxt = &adxt_obj[i];
        if (adxt->used == TRUE) {
            ADXT_ExecHndl(adxt);
        }
    }
    adxt_svrcnt_hndl = 0;
    adxt_svrcnt = 0;
}

Sint32 ADXT_GetErrCode(ADXT adxt)
{
    return adxt->ercode;
}

void ADXT_ClearErrCode(ADXT adxt)
{
    adxt->ercode = 0;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
}

Sint32 ADXT_GetLpCnt(ADXT adxt)
{
    return adxt->lpcnt;
}

void ADXT_SetLpFlg(ADXT adxt, Sint32 flg)
{
    adxt->lpflg = flg;
}

SJ ADXT_GetInputSj(ADXT adxt)
{
    return adxt->sji;
}

void ADXT_SetWaitPlayStart(ADXT adxt, Sint32 flg)
{
    adxt->pstwait_flag = flg;
}

Sint32 ADXT_IsReadyPlayStart(ADXT adxt)
{
    return adxt->pstready_flag;
}

void ADXT_Pause(ADXT adxt, Sint32 sw)
{
    Sint32 stat;
    Sint32 i;

    stat = ADXT_GetStat(adxt);
    adxt->pause_flag = sw;
    if (stat == ADXT_STAT_PLAYING || stat == ADXT_STAT_DECEND) {
        if (sw == TRUE) {
            ADXRNA_SetPlaySw(adxt->rna, FALSE);
            for (i = 0; i < PAUSE_WAIT; i++) {
            }
            mwRnaAdjustBuf(adxt->rna);
        } else {
            ADXRNA_SetPlaySw(adxt->rna, TRUE);
        }
    }
}

void ADXT_SetFx(ADXT adxt, Sint32 fxch, Sint32 fxlvl)
{
    mwRnaSetFx(adxt->rna, fxch, fxlvl);
}

void ADXT_GetFx(ADXT adxt, Sint32 *fxch, Sint32 *fxlvl)
{
    mwRnaGetFx(adxt->rna, fxch, fxlvl);
}

void ADXT_SetFilter(ADXT adxt, Sint32 coff, Sint32 q)
{
    mwRnaSetFilter(adxt->rna, coff, q);
}

void ADXT_GetFilter(ADXT adxt, Sint32 *coff, Sint32 *q)
{
    mwRnaGetFilter(adxt->rna, coff, q);
}

void ADXT_SetTranspose(ADXT adxt, Sint32 transps, Sint32 detune)
{
    mwRnaSetPitch(adxt->rna, transps, detune);
}

void ADXT_GetTranspose(ADXT adxt, Sint32 *transps, Sint32 *detune)
{
    mwRnaGetPitch(adxt->rna, transps, detune);
}

void ADXT_EntryErrFunc(void (*func)(void *obj, char *msg), void *obj)
{
    ADXERR_EntryErrFunc(func, obj);
}

Sint32 ADXT_SetPauseBuf(void)
{
    return PAUSE_BUF_RESULT;
}

Sint32 ADXT_DiscardSmpl(ADXT adxt, Sint32 nsmpl)
{
    Sint32 ndiscard;

    if (adxt->pause_flag == FALSE) {
        return 0;
    }
    ndiscard = ADXRNA_DiscardData(adxt->rna, nsmpl);
    ADXT_ExecServer();
    return ndiscard;
}

void ADXT_SetTimeOfst(ADXT adxt, Sint32 ofst)
{
    adxt->time_ofst = ofst;
}

Sint32 ADXT_IsHeader(char *adr, Sint32 siz, Sint32 *hdrsiz)
{
    Sint16 dtofs;
    Sint8 enc;
    Sint8 bps;
    Sint8 blklen;
    Sint8 nch;
    Sint32 sfreq;
    Sint32 total;
    Sint32 blksmpl;
    Uint16 mark;
    Sint32 ret;

    if (siz < ADX_MARK_LEN) {
        return FALSE;
    }
    mark = ADX_SWAP16(*(Uint16 *)adr);
    if (mark != ADX_MARK) {
        return FALSE;
    }
    ret = ADX_DecodeInfo((Sint8 *)adr, siz, &dtofs, &enc, &bps, &blklen, &nch,
                         &sfreq, &total, &blksmpl);
    if (ret < 0) {
        return FALSE;
    }
    *hdrsiz = dtofs;
    return TRUE;
}

/* adr is a char *, as cri_adxt.h declares it, though the call only reads
 * it */
/* NOLINTNEXTLINE(readability-non-const-parameter) */
Sint32 ADXT_IsEndcode(char *adr, Sint32 siz, Sint32 *endsiz)
{
    /* loads the original's constant, so the constant table keeps its size */
    *(volatile Uint32 *)endsiz = ADX_END_MARK;
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
    _builtin_sleep();
}

Sint32 ADXT_InsertSilence(ADXT adxt, Sint32 nch, Sint32 nsmpl)
{
    SJ sj;
    SJCK ck;
    SJCK rest;
    Sint32 nbyte;
    Sint32 len;
    Sint32 total;
    Sint32 nblk;
    Sint32 blksize;

    sj = adxt->sji;
    nblk = nsmpl / BLK_SMPL;
    blksize = nch * BLK_SIZE;
    nbyte = blksize * nblk;
    total = 0;
    SJ_GetChunk(sj, SJ_LIN_FREE, nbyte, &ck);
    len = ck.len / blksize * blksize;
    memset(ck.data, 0, len);
    SJ_SplitChunk(&ck, len, &ck, &rest);
    SJ_PutChunk(sj, SJ_LIN_DATA, &ck);
    SJ_UngetChunk(sj, SJ_LIN_FREE, &rest);
    nbyte = nbyte - len;
    total += len;
    SJ_GetChunk(sj, SJ_LIN_FREE, nbyte, &ck);
    len = ck.len / blksize * blksize;
    memset(ck.data, 0, len);
    SJ_SplitChunk(&ck, len, &ck, &rest);
    SJ_PutChunk(sj, SJ_LIN_DATA, &ck);
    SJ_UngetChunk(sj, SJ_LIN_FREE, &rest);
    total += len;
    return total / blksize * BLK_SMPL;
}
