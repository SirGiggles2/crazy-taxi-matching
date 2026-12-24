/* @unit 0C160808-0C16082E +r32 */
/* From FrescoFlacko/power-stone-2 dea4d1c, src/sdk/adx/sofdec_adx_stream_reader.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* CRI ADX stream reads using the Katana GDFS backend. */
typedef signed char Sint8;
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

#define SJ_LIN_FREE 0
#define SJ_LIN_DATA 1

#define SJ_ERR_PRM (-3)

typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;

typedef struct {
    char *data;
    int len;
} SJCK;

typedef struct {
    struct _sj_vtbl *vtbl;
} SJ_OBJ;

typedef struct _sj_vtbl {
    void (*QueryInterface)();
    void (*AddRef)();
    void (*Release)();

    void (*Destroy)(SJ_OBJ * sj);

    UUID *(*GetUuid)(SJ_OBJ * sj);

    void (*Reset)(SJ_OBJ * sj);

    void (*GetChunk)(SJ_OBJ * sj, int id, int nbyte, SJCK *ck);

    void (*UngetChunk)(SJ_OBJ * sj, int id, SJCK *ck);

    void (*PutChunk)(SJ_OBJ * sj, int id, SJCK *ck);

    int (*GetNumData)(SJ_OBJ * sj, int id);

    int (*IsGetChunk)(SJ_OBJ * sj, int id, int nbyte, int *rbyte);

    void (*EntryErrFunc)(SJ_OBJ * sj, void (*func)(void *obj, int ecode),
                         void *obj);
} SJ_IF;

#define SJ_Destroy(sj) (*(sj)->vtbl->Destroy)(sj)
#define SJ_Reset(sj) (*(sj)->vtbl->Reset)(sj)
#define SJ_GetChunk(sj, id, nbyte, ck)                                         \
    (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJ_UngetChunk(sj, id, ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define SJ_PutChunk(sj, id, ck) (*(sj)->vtbl->PutChunk)(sj, id, ck)
#define SJ_GetNumData(sj, id) (*(sj)->vtbl->GetNumData)(sj, id)

void SJ_SplitChunk(SJCK *ck, int nbyte, SJCK *ck1, SJCK *ck2);

#define ADXSTM_OBJ_MAX 32
#define ADXSTM_FNAME_MAX 32
#define DEF_REQ_RD_SCT 32
#define ADXSTM_STAT_STOP 1
#define ADXSTM_STAT_READING 2
#define ADXSTM_STAT_READEND 3
#define ADXSTM_STAT_ERROR 4
#define ADXSTM_SCT_SIZE 2048
#define ADXSTM_SCT_COUNT(bytes) (((bytes) + 2047) / 2048)
typedef struct gdfs_file GdfsFile;
typedef struct _adxstm_obj {
    Sint8 used;
    Sint8 stat;
    Sint8 reading;
    Sint8 reserved;
    SJ_OBJ * sj;
    GdfsFile *file;
    int stsct;
    int ofst;
    int fsize;
    int rdsize;

    int bufsize;
    int rdsct;
    SJCK ck;
    int maxsct;
    int eossct;
    int rdbyte;

    void (*eosfunc)(void *obj);
    void *eosobj;
    char fname[ADXSTM_FNAME_MAX + 4];
} ADXSTM_OBJ;
extern ADXSTM_OBJ adxstmf_obj[ADXSTM_OBJ_MAX];
extern int adxstm_sj_internal_error_cnt;
extern unsigned int adxstm_stop_ticks;
extern char adxstm_open_name_error[];
extern char adxstm_size_error[];
extern char adxstm_open_range_error[];
extern char adxstm_range_name[];
extern char adxstm_open_file_range_error[];
extern char adxstm_read_error[];
extern GdfsFile *gdFsOpen(char *, void *);
extern GdfsFile *gdFsOpenRange(int, int);
extern int gdFsGetFileSize(GdfsFile *, int *);
extern void gdFsClose(GdfsFile *);
extern int gdFsTell(GdfsFile *);
extern int gdFsSeek(GdfsFile *, int, int);
extern void gdFsStopRd(GdfsFile *);
extern int gdFsGetStat(GdfsFile *);
extern int gdFsReqRd32(GdfsFile *, int, void *);
extern int gdFsGetDirInfo(void *, int *);
extern unsigned int syTmrGetCount(void);
extern unsigned int syTmrDiffCount(unsigned int, unsigned int);
extern void *memset(void *, int, unsigned int);
extern char *strncpy(char *, const char *, unsigned int);
extern void ADXERR_CallErrFunc(const char *, ...);
int ADXSTM_Seek(ADXSTM_OBJ *, int);
int ADXSTM_Tell(ADXSTM_OBJ *);
void ADXSTM_Stop(ADXSTM_OBJ *);
int adxstm_init_pool(void);
void adxstm_reset(void);
void adxstm_finish(void);
ADXSTM_OBJ * adxstm_create_gdfs_reader(GdfsFile *file, int ofst, int fsize, SJ_OBJ * sj);
void adxstm_clear_reader(ADXSTM_OBJ * stm);
ADXSTM_OBJ * ADXSTM_OpenFname(char *fname, SJ_OBJ * sj);
ADXSTM_OBJ * ADXSTM_OpenRange(int fad, int nsct, SJ_OBJ * sj);
ADXSTM_OBJ * ADXSTM_OpenFileRange(char *fname, int ofst, int nsct, SJ_OBJ * sj);
void ADXSTM_Close(ADXSTM_OBJ * stm);
int ADXSTM_Start(ADXSTM_OBJ * stm);
void ADXSTM_Stop(ADXSTM_OBJ * stm);
int ADXSTM_Tell(ADXSTM_OBJ * stm);
int ADXSTM_Seek(ADXSTM_OBJ * stm, int sct);
void ADXSTM_EntryEosFunc(ADXSTM_OBJ * stm, void (*func)(void *obj), void *obj);
void ADXSTM_SetEos(ADXSTM_OBJ * stm, int eossct);
void adxstm_sj_internal_error(void);
void adxstmf_stat_exec(ADXSTM_OBJ * stm);
void ADXSTMF_ExecHndl(ADXSTM_OBJ * stm);
void ADXSTM_ExecServer(void);
int ADXSTM_GetStat(ADXSTM_OBJ * stm);
int ADXSTM_GetCurOfst(ADXSTM_OBJ * stm, int *ofst);

int ADXSTM_GetBufSize(ADXSTM_OBJ * stm, int *bufsize, int *rdsize)
{
    *bufsize = stm->bufsize;
    *rdsize = stm->rdsize;
    return 1;
}

SJ_OBJ * ADXSTM_GetSj(ADXSTM_OBJ * stm)
{
    return stm->sj;
}

int ADXSTM_SetBufSize(ADXSTM_OBJ * stm, int bufsize, int rdsize)
{
    stm->bufsize = bufsize;
    stm->rdsize = rdsize;
    return 1;
}

int ADXSTM_SetReqRdSize(ADXSTM_OBJ * stm, int nsct)
{
    stm->maxsct = nsct;
    return 1;
}

void ADXSTM_EntryErrFunc(void)
{
}

int FUN_0c16274a(ADXSTM_OBJ * stm)
{
    return stm->fsize;
}
void ADXSTM_GetGdfsStat(ADXSTM_OBJ * stream, int *status);
int ADXSTM_GetFad(void *handle, int *fad);
int ADXSTM_GetFsizeSct(void *handle, int *sectors);
int ADXSTM_GetFsizeByte(void *handle, int *bytes);
