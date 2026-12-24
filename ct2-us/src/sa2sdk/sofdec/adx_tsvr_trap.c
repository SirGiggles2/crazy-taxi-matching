/* @unit 0C1608AC-0C160A18 +r13 +sa2sdkflags +res00 +csym=0C16F6D4 +abs=_ADXERR_CallErrFunc1=0C15F7AE,_ADXSJD_GetLpEndOfst=0C160152,_ADXSJD_GetLpEndPos=0C160146,_ADXSJD_GetLpStartOfst=0C16013A,_ADXSJD_GetLpStartPos=0C16012E,_ADXSJD_SetDecPos=0C16007A,_ADXSJD_SetTrapCnt=0C16009E,_ADXSJD_SetTrapDtLen=0C1600AA,_ADXSJD_SetTrapNumSmpl=0C160096,_ADXSTM_Seek=0C16051A,_ADXSTM_SetEos=0C160602 +inc=sdk_sa2/sdk/include +inc=sdk_sa2/sdk */
/* The start of reshaped's Sonic Adventure 2 sdk/sofdec/adx_tsvr.c, unchanged code (see sdk_sa2/ORIGIN.md). */
#include <adx_errs.h>
#include <adx_sjd.h>
#include <adx_stmc.h>
#include <adx_tlk.h>
#include <cri_adxt.h>
#include <sg_xpt.h>
#include <shinobi.h>
#include <sj.h>

#define SECTOR_BYTES 2048
#define NO_LIMIT 0x7fffffff
#define NO_TRAP (-1)

/* the decoder's trap at the loop's end. it drops the input's lp_skiplen bytes
 * past that end, and sends the decoder back to the loop's start. with no
 * reader and looping off, it lets decoding run on instead */
void adxt_trap_entry(void *obj)
{
    ADXT adxt = obj;
    ADXSJD sjd = adxt->sjd;
    SJ input = adxt->sji;
    Sint32 start_sample;
    Sint32 start_offset;
    Sint32 end_sample;
    SJCK chunk;

    start_sample = ADXSJD_GetLpStartPos(sjd);
    start_offset = ADXSJD_GetLpStartOfst(sjd);
    end_sample = ADXSJD_GetLpEndPos(sjd);
    ADXSJD_GetLpEndOfst(sjd);
    if (!adxt->stm && !adxt->lpflg) {
        ADXSJD_SetTrapNumSmpl(adxt->sjd, NO_TRAP);
        return;
    }
    SJ_GetChunk(input, SJ_LIN_DATA, adxt->lp_skiplen, &chunk);
    if (chunk.len < adxt->lp_skiplen) {
        ADXERR_CallErrFunc1("E8101201 adxt_trap_entry: not enough data");
    }
    SJ_PutChunk(input, SJ_LIN_FREE, &chunk);
    ADXSJD_SetTrapCnt(sjd, 0);
    ADXSJD_SetTrapNumSmpl(sjd, adxt->trpnsmpl = end_sample - start_sample);
    ADXSJD_SetTrapDtLen(sjd, start_offset);
    ADXSJD_SetDecPos(sjd, start_sample);
    if (adxt->pmode == ADXT_PMODE_MEM) {
        SJ_Reset(input);
        SJ_GetChunk(input, SJ_LIN_DATA, start_offset, &chunk);
        SJ_PutChunk(input, SJ_LIN_FREE, &chunk);
    }
    adxt->lpcnt++;
}

/* the reader's end callback, at the end of the sector the loop ends in. it
 * seeks the reader back to the sector the loop starts in. with looping off,
 * it lets the stream read and decode on to the data's end instead */
void adxt_eos_entry(void *obj)
{
    ADXT adxt = obj;
    ADXSTM reader = adxt->stm;
    ADXSJD sjd = adxt->sjd;
    Sint32 start_offset;

    start_offset = ADXSJD_GetLpStartOfst(sjd);
    if (!adxt->lpflg) {
        ADXSJD_SetTrapNumSmpl(adxt->sjd, NO_TRAP);
        ADXSTM_SetEos(adxt->stm, NO_LIMIT);
        return;
    }
    ADXSTM_Seek(reader, start_offset / SECTOR_BYTES);
}
