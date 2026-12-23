/* @unit 0C151074-0C151234 +r13 +jsrsizeflags +csym=0C173804 +abs=_ADXERR_CallErrFunc=0C165DC6,_adxf_ptinfo=0C2B73D8,_adxf_ocbi_fg=0C2B77D8 +inc=sdk_jsr/sdk/sofdec +inc=sdk_jsr/sdk/shinobi +inc=sdk_jsr/sdk +inc=sdk_jsr/sdk/include */
/* Suffix of reshaped's Jet Set Radio sdk/sofdec/adx_fs.c. See sdk_jsr/ORIGIN.md.
 * The US pools at 0C151178 and 0C15122C identify the imports and data. */
/* CT1 loads the message in R4 before each error call. */
#define ADXERR_LEGACY_CALL
#include "adx_fs.h"
#define ADXF_ERR_OK 0
#define ADXF_ERR_PRM (-3)
typedef struct adxf_entry {
    Uint16 fno;
    Uint16 fsize; /* in sectors */
    Sint32 ofst; /* in sectors from the archive's first */
} ADXF_ENTRY;

Sint32 ADXF_GetFsizeSct(ADXF adxf)
{
    if (adxf == NULL) {
        ADXERR_CallErrFunc("E9040828:'adxf' is NULL.(ADXF_GetFsizeSct)\n");
        return ADXF_ERR_PRM;
    }
    return adxf->fsize_sct;
}

Sint32 ADXF_GetFsizeByte(ADXF adxf)
{
    if (adxf == NULL) {
        ADXERR_CallErrFunc("E9040829:'adxf' is NULL.(ADXF_GetFsizeByte)\n");
        return ADXF_ERR_PRM;
    }
    return adxf->fsize_byte;
}

/* start_fad must not be null, even when adxf is: *start_fad then gets 0 */
Sint32 ADXF_GetNumReqSct(ADXF adxf, Sint32 *start_fad)
{
    if (adxf == NULL) {
        ADXERR_CallErrFunc("E9040830:'adxf' is NULL.(ADXF_GetNumReqSct)\n");
        *start_fad = 0;
        return ADXF_ERR_PRM;
    }
    *start_fad = adxf->rdstpos;
    return adxf->rqnsct;
}

Sint32 ADXF_GetNumReadSct(ADXF adxf)
{
    if (adxf == NULL) {
        ADXERR_CallErrFunc("E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)\n");
        return ADXF_ERR_PRM;
    }
    return adxf->rdnsct;
}

Sint32 ADXF_GetStat(ADXF adxf)
{
    if (adxf == NULL) {
        ADXERR_CallErrFunc("E9040832:'adxf' is NULL.(ADXF_GetStat)\n");
        return ADXF_ERR_PRM;
    }
    return adxf->stat;
}

/* @bug both messages reuse E9040828, ADXF_GetFsizeSct's code */
Sint32 adxf_ChkPrmGfr(Sint32 ptid, Sint32 flid)
{
    ADXF_PTINFO *pt;

    if (ptid < 0 || ptid >= ADXF_PART_MAX) {
        ADXERR_CallErrFunc(
            "E9040828:'ptid' is range outside.(ADXF_GetFileRange)\n");
        return ADXF_ERR_PRM;
    }
    pt = adxf_ptinfo[ptid];
    if (flid < 0 || flid >= pt->nfile) {
        ADXERR_CallErrFunc(
            "E9040828:'flid' is range outside.(ADXF_GetFileRange)\n");
        return ADXF_ERR_PRM;
    }
    return ADXF_ERR_OK;
}

Sint32 ADXF_GetFileRange(Sint32 ptid, Sint32 flid, Sint32 *fad, Sint32 *fnsct)
{
    Sint32 ret;
    ADXF_PTINFO *pt;
    ADXF_ENTRY *base;
    ADXF_ENTRY *entry;
    Uint16 *tbl;
    Uint16 *fsize;
    Sint32 top;
    Sint32 i;

    ret = adxf_ChkPrmGfr(ptid, flid);
    if (ret < 0) {
        *fad = -1;
        *fnsct = -1;
        goto end;
    }
    for (pt = adxf_ptinfo[ptid]; pt->next != NULL; pt = pt->next) {
        base = (ADXF_ENTRY *)((char *)pt + sizeof *pt);
        for (i = 0; i < pt->nentry; i++) {
            entry = &base[i];
            if (entry->fno == flid) {
                *fad = pt->top + entry->ofst;
                *fnsct = entry->fsize;
                goto end;
            }
        }
    }
    tbl = (Uint16 *)((char *)pt + sizeof *pt);
    top = *tbl;
    fsize = tbl + 1;
    for (i = 0; i < flid; i++) {
        top += fsize[i];
    }
    *fad = top + pt->top;
    *fnsct = fsize[flid];
end:
    return ret;
}

void ADXF_SetOcbiSw(Sint32 sw)
{
    adxf_ocbi_fg = sw;
}
