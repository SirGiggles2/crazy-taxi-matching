/* @unit 0C14F73C-0C14F838 +r32 +abs=_adx_error_init_callback_state=0C165DA2,_adx_player_table=0C175860,_adx_rna_error_message=0C173204 */
/* From FrescoFlacko/power-stone-2 dea4d1c, src/sdk/adx/adx_subsystem_lifecycle.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
void ADXERR_Init(void);
int ADXF_Init(void);
int ADXCRS_Init(void);
void ADXSJD_Init(void);
int ADXSTM_Init(void);
void SJMEM_Init(void);
void SJRBF_Init(void);
void SJUNI_Init(void);
extern void *memset(void *, int, unsigned int);
extern const char adx_rna_error_message[];
extern unsigned char adx_player_table[1120];
extern void thunk_mwRnaErrEntryFunc(void (*)(int, int), int);
int ADXRNA_Init(void);
extern void ADXERR_CallErrFunc(const char *, ...);
int ADXF_Finish(void);
void adx_error_init_callback_state(void);
void ADXSJD_Finish(void);
void ADXSTM_Finish(void);
void SJMEM_Finish(void);
void SJRBF_Finish(void);
void SJUNI_Finish(void);
int ADXRNA_Finish(void);

void adxini_rnaerr_cbfn(int unused, int error)
{
    ADXERR_CallErrFunc(adx_rna_error_message, error);
}

void ADXT_Init(void)
{
    ADXF_Init();
    SJUNI_Init();
    SJRBF_Init();
    SJMEM_Init();
    ADXCRS_Init();
    ADXRNA_Init();
    ADXSTM_Init();
    ADXSJD_Init();
    ADXERR_Init();
    thunk_mwRnaErrEntryFunc(adxini_rnaerr_cbfn, 0);
    memset(adx_player_table, 0, sizeof(adx_player_table));
}

void adx_subsystem_init_alias(void)
{
    ADXT_Init();
}

void ADXT_Finish(void)
{
    adx_error_init_callback_state();
    ADXSJD_Finish();
    ADXSTM_Finish();
    ADXRNA_Finish();
    SJMEM_Finish();
    SJRBF_Finish();
    SJUNI_Finish();
    ADXF_Finish();
}
