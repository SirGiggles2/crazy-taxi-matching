/* @unit 0C14BF54-0C14C080 +res00 */
/* CRI ADX library, one Sega file: error callback, server step, init, reset, finish.
   US data addresses from the retail pool: init count 0C171E44, server count 0C171E48,
   object table 0C171924 (0x520 bytes). */
void ADXERR_CallErrFunc1(char *msg);
void ADXT_ExecServer(void);
void ADXCRS_Init(void);
void SJUNI_Init(void);
void SJRBF_Init(void);
void SJMEM_Init(void);
void ADXERR_Init(void);
void FUN_0c1620f0(void);
void ADXSJD_Init(void);
void ADXF_Init(void);
void ADXRNA_Init(void);
void mwRnaEntryErrFunc(void (*fn)(void *, char *), void *obj);
void *memset(void *p, int c, unsigned int n);
void ADXRNA_Finish(void);
void ADXF_Finish(void);
void ADXSJD_Finish(void);
void thunk_cvFsFinish(void);
void ADXERR_Finish(void);
void SJMEM_Finish(void);
void SJRBF_Finish(void);
void SJUNI_Finish(void);

void FUN_0c14bf54(void *obj, char *msg)
{
    ADXERR_CallErrFunc1(msg);
}

void FUN_0c14bf5e(void)
{
    *(int *)0x0C171E48 = *(int *)0x0C171E48 + 1;
    ADXT_ExecServer();
}

void FUN_0c14de8a(void)
{
    if (*(int *)0x0C171E44 == 0) {
        ADXCRS_Init();
        SJUNI_Init();
        SJRBF_Init();
        SJMEM_Init();
        ADXERR_Init();
        FUN_0c1620f0();
        ADXSJD_Init();
        ADXF_Init();
        ADXRNA_Init();
        mwRnaEntryErrFunc(FUN_0c14bf54, 0);
        memset((void *)0x0C171924, 0, 0x520);
    }
    *(int *)0x0C171E44 = *(int *)0x0C171E44 + 1;
}

void FUN_0c14bfca(void)
{
    *(int *)0x0C171E44 = 0;
    FUN_0c14de8a();
}

void FUN_0c14def2(void)
{
    (*(int *)0x0C171E44)--;
    if (*(int *)0x0C171E44 == 0) {
        ADXRNA_Finish();
        ADXF_Finish();
        ADXSJD_Finish();
        thunk_cvFsFinish();
        ADXERR_Finish();
        SJMEM_Finish();
        SJRBF_Finish();
        SJUNI_Finish();
    }
}
