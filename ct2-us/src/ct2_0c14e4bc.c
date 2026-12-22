/* @unit 0C14E4BC-0C14E78C +r13 +sa2sdkflags +res00 +csym=0C16EC50 +abs=_adxf_ptinfo=0C2D0454,_adxf_ocbi_fg=0C2D0854,_ADXERR_CallErrFunc1=0C15F7AE,_strncpy=0C091754 +inc=sdk_sa2/sdk/include +inc=sdk_sa2/sdk */
/* Adapted from reshaped's Sonic Adventure 2 sdk/sofdec/adx_fs.c, 362c7d7.
 * CT2 US pools 0C14E5A0 and 0C14E778 identify the error strings,
 * partition table and ocbi switch. The US label FUN_0c150680 is ADXF_SetOcbiSw. */
#include <adx_errs.h>
#include <cri_adxf.h>
#include <string.h>

extern ADXF_PTINFO *adxf_ptinfo[ADXF_PART_MAX];
extern Sint32 adxf_ocbi_fg;

Sint32 ADXF_GetFsizeSct(ADXF adxf)
{
    if (adxf == NULL) {
        ADXERR_CallErrFunc1("E9040828:'adxf' is NULL.(ADXF_GetFsizeSct)");
        return ADXF_ERR_PRM;
    }
    return adxf->fnsct;
}

Sint32 ADXF_GetFsizeByte(ADXF adxf)
{
    if (adxf == NULL) {
        ADXERR_CallErrFunc1("E9040829:'adxf' is NULL.(ADXF_GetFsizeByte)");
        return ADXF_ERR_PRM;
    }
    return adxf->fsize;
}

Sint32 ADXF_GetNumReqSct(ADXF adxf, Sint32 *seekpos)
{
    if (adxf == NULL) {
        ADXERR_CallErrFunc1("E9040830:'adxf' is NULL.(ADXF_GetNumReqSct)");
        *seekpos = 0;
        return ADXF_ERR_PRM;
    }
    *seekpos = adxf->rdstpos;
    return adxf->rqsct;
}

Sint32 ADXF_GetNumReadSct(ADXF adxf)
{
    if (adxf == NULL) {
        ADXERR_CallErrFunc1("E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)");
        return ADXF_ERR_PRM;
    }
    return adxf->rdsct;
}

Sint32 ADXF_GetStat(ADXF adxf)
{
    if (adxf == NULL) {
        ADXERR_CallErrFunc1("E9040832:'adxf' is NULL.(ADXF_GetStat)");
        return ADXF_ERR_PRM;
    }
    return adxf->stat;
}

/* check ptid and flid for ADXF_GetFnameRange and ADXF_GetFnameRangeEx */
Sint32 adxf_ChkPrmGfr(Sint32 ptid, Sint32 flid)
{
    ADXF_PTINFO *pt;

    /* @hack spelling: ptid's range and adxf_ptinfo[ptid] tested apart, each
     * followed by the same report, where one test with || would do */
    if (ptid < 0 || ptid >= ADXF_PART_MAX) {
        ADXERR_CallErrFunc1("E9040828:'ptid' is range outside.");
        return ADXF_ERR_PRM;
    }
    pt = adxf_ptinfo[ptid];
    if (pt == NULL) {
        /* @bug logic: the report says ptid is out of range, where the test
         * found adxf_ptinfo[ptid] null (TST R4,R4 at 0x8c1321da falls into
         * the range's report at 0x8c1321de) */
        ADXERR_CallErrFunc1("E9040828:'ptid' is range outside.");
        return ADXF_ERR_PRM;
    }
    if (flid < 0 || flid >= pt->nfile) {
        ADXERR_CallErrFunc1("E9040828:'flid' is range outside.");
        return ADXF_ERR_PRM;
    }
    return ADXF_ERR_OK;
}

Sint32 ADXF_GetFnameRange(Sint32 ptid, Sint32 flid, char *fname, Sint32 *ofst,
                          Sint32 *fnsct)
{
    ADXF_PTINFO *pt;
    ADXF_ADD_INFO *add;
    /* @hack spelling: entry, a local for the entry the loop tests, where
     * add[i] in place would do */
    ADXF_ADD_INFO *entry;
    Uint16 *first;
    Uint16 *sizes;
    Sint32 start;
    Sint32 ret;
    Sint32 i;

    ret = adxf_ChkPrmGfr(ptid, flid);
    if (ret < 0) {
        *ofst = -1;
        *fnsct = -1;
        return ret;
    }
    for (pt = adxf_ptinfo[ptid]; pt->next != NULL; pt = pt->next) {
        add = (ADXF_ADD_INFO *)&pt->top;
        for (i = 0; i < pt->nentry; i++) {
            entry = &add[i];
            if (entry->flid == flid) {
                strncpy(fname, pt->fname, ADXF_FNAME_MAX);
                *ofst = entry->ofst;
                *fnsct = entry->fnsct;
                /* @hack spelling: ret, which holds ADXF_ERR_OK here and at
                 * the end, where return ADXF_ERR_OK at both would do */
                return ret;
            }
        }
    }
    first = (Uint16 *)&pt->top;
    start = *first;
    sizes = first + 1;
    for (i = 0; i < flid; i++) {
        start += sizes[i];
    }
    strncpy(fname, pt->fname, ADXF_FNAME_MAX);
    *ofst = start;
    *fnsct = sizes[flid];
    return ret;
}

Sint32 ADXF_GetFnameRangeEx(Sint32 ptid, Sint32 flid, char *fname, void **dir,
                            Sint32 *ofst, Sint32 *fnsct)
{
    ADXF_PTINFO *pt;
    ADXF_ADD_INFO *add;
    /* @hack spelling: entry, a local for the entry the loop tests, where
     * add[i] in place would do */
    ADXF_ADD_INFO *entry;
    Uint16 *first;
    Uint16 *sizes;
    Sint32 start;
    Sint32 ret;
    Sint32 i;

    ret = adxf_ChkPrmGfr(ptid, flid);
    if (ret < 0) {
        *dir = NULL;
        *ofst = -1;
        *fnsct = -1;
        return ret;
    }
    for (pt = adxf_ptinfo[ptid]; pt->next != NULL; pt = pt->next) {
        add = (ADXF_ADD_INFO *)&pt->top;
        for (i = 0; i < pt->nentry; i++) {
            entry = &add[i];
            if (entry->flid == flid) {
                strncpy(fname, pt->fname, ADXF_FNAME_MAX);
                /* @bug uninitialized: reads an added partition's curdir,
                 * which ADXF_AddPartition never sets (MOV.L @(56,R14),R3 at
                 * 0x8c13235a). the file then opens in whatever directory
                 * record curdir held before ADXF_AddPartition. nothing in the
                 * game calls ADXF_AddPartition */
                *dir = pt->curdir;
                *ofst = entry->ofst;
                *fnsct = entry->fnsct;
                /* @hack spelling: ret, which holds ADXF_ERR_OK here and at
                 * the end, where return ADXF_ERR_OK at both would do */
                return ret;
            }
        }
    }
    first = (Uint16 *)&pt->top;
    start = *first;
    sizes = first + 1;
    for (i = 0; i < flid; i++) {
        start += sizes[i];
    }
    strncpy(fname, pt->fname, ADXF_FNAME_MAX);
    *dir = pt->curdir;
    *ofst = start;
    *fnsct = sizes[flid];
    return ret;
}

void ADXF_SetOcbiSw(Sint32 sw)
{
    adxf_ocbi_fg = sw;
}

void ADXF_SetReqRdSct(ADXF adxf, Sint32 nsct)
{
    if (adxf->stat == ADXF_STAT_READING) {
        ADXERR_CallErrFunc1("E0041201:state is reading(ADXF_SetReqRdSct)");
        return;
    }
    adxf->rqrdsct = nsct;
}
