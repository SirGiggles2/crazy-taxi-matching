/* @unit 0C02D438-0C02FE80 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02D438-0C02FE80: everything read from the disc: a file, sound streams (music and voices), the disc error message;
 * the course pieces (288 blocks of 8 KB, which piece sits where, loading pieces as the car comes near);
 * landmark textures, course tables, objects and textures, sounds of a city, sprite sets and the logo sprite.
 * First draft of the parts up to gdc_CourseStartLoadReq from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int w; } ADXF;
typedef struct {
    unsigned char state;        /* 00: 0 free, 1 wanted, 2 to open, 3 reading, 4 ready */
    int no;                     /* 04: file number of the piece, -1 none */
    int len;                    /* 08: blocks that follow and belong to the piece */
    int age;                    /* 0C */
    int used;                   /* 10 */
    int buf;                    /* 14 */
} BLOCK;
typedef struct {
    float r;                    /* 00 */
    VEC pos;                    /* 04 */
    int blocks;                 /* 10: size in blocks of 8 KB */
} PIECE;
typedef struct { int i0, i4, id, iC; } TEX;     /* id -1 ends the list */
typedef struct {
    int no;                     /* 00 */
    float x, y, z;              /* 04 */
    float sx, sy;               /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int ang;                    /* 28 */
    float f2c;                  /* 2C */
    int i30, flag;              /* 30 */
} SPR;

typedef struct { char c0[56]; int push; } PAD;

extern BLOCK D_0c26a2fc[289];
extern ADXF *D_0c26a2f8;
extern int D_0c26be14;
extern int D_0c26be18;
extern int D_0c0e91cc;
extern int *D_0c26be1c, *D_0c26be20;            /* file number of each piece, large and small */
extern PIECE *D_0c1ec520, *D_0c1ec524;          /* the pieces, large and small */
extern int D_0c26be24, D_0c26be28;              /* number of pieces */
extern TEX *D_0c0e91c8;                         /* texture list of the course */
extern int D_0c1ebf28;
extern int CourseMode;
extern int D_0c1ebf30;
extern int D_0c177208;
extern int D_0c29eec8;
extern int D_0c1ec528;                          /* landmark in memory */
extern int D_0c26be9c;                          /* landmark wanted */
extern int D_0c26be98;                          /* landmark: reading */
extern int D_0c0e91d4;                          /* landmark: errors */
extern ADXF *D_0c26be94;
extern int D_0c26bea0;                          /* loading runs */
extern int D_0c26bea4;                          /* sprite set in memory: 1 title, 2 menu, 3 game, 4 mode 4, 5 box */
extern int D_0c0e4108;
extern SPR D_0c26bea8;
extern int D_0c0e91d8[], D_0c0e9268[], D_0c0e9380[];
extern int D_0c08b9d8[], D_0c08bdd4[], D_0c08c194[], D_0c08c544[], D_0c08c7d4[], D_0c08c9dc[];
extern TEX D_0c144cb0[], D_0c1461c0[], D_0c147610[];
extern PIECE D_0c0e413c[], D_0c0e553c[], D_0c0e6810[], D_0c0e7a94[], D_0c0e8778[], D_0c0e91b4[];
extern int MiniGame_No, D_0c17720c;
extern int D_0c0c71bc[], *D_0c1231f0;
extern PAD D_0c1ebf6c;
extern float D_0c0e91d0;
extern char D_0c08c9e0[], D_0c08c9e8[], D_0c08c9ec[], D_0c08c9f4[];
extern char D_0c26be2c[], D_0c269ee4[];
extern char D_0c08c9fc[], D_0c08ca08[];
extern char D_0c08ca14[], D_0c08ca20[], D_0c08ca2c[];
extern char D_0c08ca38[], D_0c08ca48[], D_0c08ca58[], D_0c08ca68[];
extern char D_0c08ca74[], D_0c08ca80[], D_0c08ca8c[], D_0c08ca98[], D_0c08caa4[], D_0c08cab0[], D_0c08cabc[], D_0c08cac8[];
extern char D_0c08cad4[], D_0c08cae0[], D_0c08caec[], D_0c08caf8[], D_0c08cb04[], D_0c08cb10[];
extern char D_0c08cb1c[], D_0c08cb28[], D_0c08cb34[], D_0c08cb40[], D_0c08cb4c[], D_0c08cb58[];
extern char D_0c08cb64[], D_0c08cb70[], D_0c08cb7c[], D_0c08cb88[], D_0c08cb94[], D_0c08cba0[];
extern char D_0c08cbac[], D_0c08cbb8[], D_0c08cbc4[], D_0c08cbd0[], D_0c08cbdc[];
extern short D_0c08a688[], D_0c08a828[], D_0c08aa28[], D_0c08a808[];
extern char D_0c08abc8[], D_0c08add0[], D_0c08af60[], D_0c08b140[], D_0c08b578[];
extern char D_0c1420e0[], D_0c1428a0[], D_0c1429e0[], D_0c142b20[], D_0c1438c0[], D_0c143940[];
extern char D_0c143990[], D_0c143d00[], D_0c144310[], D_0c144a30[], D_0c144bd0[];

int ADXF_LoadPartition(int no, char *name, void *work, int files);
ADXF *ADXF_OpenAfs(int part, int no);
int ADXF_GetFsizeSct(ADXF *f);
int ADXF_ReadNw32(ADXF *f, int sectors, int to);
int ADXF_GetStat(ADXF *f);
void ADXF_Stop(ADXF *f);
void ADXF_Close(ADXF *f);
void nlSetCommonTextureOffset(int no);
void texLoadIndexed(int no, void *data);
void D_0c079a00(int obj, TEX *tex);
void nlMvSetShadowObjPutPol(void *model);
void nlDispStripLoadTexture(int id, TEX *tex);
void nlDispStripFreeTexture(int id);
unsigned int texFreeMem(void);
void nlSetFontSize(int w, int h);
void nlObjPutFreeTextureOnce(int obj);
void nlObjPutUseViewMatrix(int obj);
float nlLength(VEC *a, VEC *b);
void nlPrintColor(int color);
void nlLocate(int x, int y);
void nlPrintf(char *fmt, ...);
void frameFlip(void);
int nlsndPackLoad(void *data, int bank);
int nlsndPackFree(int bank);
void nlSetPaletteData(int first, void *data, int num);
void nlObjPutSetReplaceTextureDirName(void *tbl, void *dir);
void nlSpriteFreeTexture(void *tbl, void *dir);
void nlSetBackColor(int a, int b, int c);
void D_0c07d018(SPR *spr);
void gdc_CourseBlockReadNext(void);
void gdc_FileLoadStop(void);
void gdc_FileLoadSetup(int city);

#define LOAD_BUF ((void *)0xcb40000)
#define LAND_BUF 0xce98000
#define PIECE_BUF 0xc640000
#define MODEL_POS (*(VEC *)(PIECE_BUF + 8))     /* centre and radius in the head of a piece */
#define MODEL_R (*(float *)(PIECE_BUF + 20))

typedef struct { int w; } ADXT;

extern int D_0c1ebf54, D_0c1ebf58, D_0c29eeb8;
extern signed char D_0c1ec52c;
extern ADXT *D_0c1ec530[4], *D_0c1ec540[1];
extern char D_0c1ec544[], D_0c1fcdc8[], D_0c20d64c[], D_0c21ded0[], D_0c22e754[], D_0c267818[], D_0c267844[];
extern char D_0c08b9b0[], D_0c08b9bc[];
extern int D_0c08b9c8[4];
typedef struct { int i0; unsigned char song, voice; } OPT;
extern OPT D_0c2881f0;
extern int D_0c267dd8, D_0c267ddc, D_0c267de0, D_0c267de4, D_0c267de8, D_0c267dec, D_0c267df0, D_0c267df4, D_0c267df8;
extern int D_0c0e4138;
extern int D_0c267e00[], D_0c2692c8[];
ADXF *ADXF_Open(char *name, void *);
ADXT *ADXT_Create(int channels, void *work, int size);
void ADXT_SetReloadSct(ADXT *t, int sectors);
void ADXT_SetAutoRcvr(ADXT *t, int mode);
void ADXT_StartFname(ADXT *t, char *name);
void ADXT_StartAfs(ADXT *t, int part, int no);
void ADXT_Stop(ADXT *t);
int ADXT_GetStat(ADXT *t);
void ADXT_GetTime(ADXT *t, int *samples, int *rate);
int ADXT_GetNumSmpl(ADXT *t);
void ADXT_SetOutVol(ADXT *t, int db);
void ADXT_SetOutPan(ADXT *t, int ch, int pan);
float nlLog10(float x);
int gdFsInit(int files, void *work, int buffers, void *work2);
void gdc_SetStreamAFS(void);
void gdc_InitStreamSongDisk(void);
void gdc_StopStreamSongAll(void);
void gdc_PlayStreamSongDisk(void);
int gdc_GetStreamSongRemainTime(int ch);

#define FRAMES 0.0013605442f    /* 60 frames / 44100 samples */
#define NO_TIME 0x58764

void gdc_Err(void)
{
    SPR s;

    if (D_0c1ebf54 == 0 && D_0c1ebf58 == 1) return;
    s.z = 0.1f;
    s.u0 = 0.0f;
    s.v0 = 0.0f;
    s.u1 = 1.0f;
    s.v1 = 1.0f;
    s.ang = 0;
    s.flag = 0x80a;
    s.f2c = 1.0f;
    s.i30 = -1;
    s.sx = s.sy = 1.0f;
    if (D_0c29eec8 == 0) {
        s.no = 157;
        s.x = 370.0f;
        s.y = 335.0f;
        D_0c07d018(&s);
        s.no = 158;
        s.x = 400.0f;
        s.y = 360.0f;
        D_0c07d018(&s);
    } else {
        s.no = 192;
        s.x = 355.0f;
        s.y = 335.0f;
        D_0c07d018(&s);
        s.no = 193;
        s.x = 385.0f;
        s.y = 360.0f;
        D_0c07d018(&s);
    }
}

int gdc_FileLoad(void *to, char *name, unsigned int size)
{
    ADXF *f;
    int i, n, sct, stat;

    n = 0;
    i = 0;
retry:
    if (i < 10) {
        do {
            f = ADXF_Open(name, 0);
            n++;
            if (n > 120) {
                i++;
                goto retry;
            }
        } while (f == 0);
        if (size == 0) sct = ADXF_GetFsizeSct(f);
        else sct = size / 2048;
        ADXF_ReadNw32(f, sct, (int)to);
        do {
            stat = ADXF_GetStat(f);
            if (stat == 4) {
                ADXF_Close(f);
                i++;
                goto retry;
            }
        } while (stat != 3);
        ADXF_Close(f);
        return sct;
    } else {
        D_0c1ebf28 += 1;
        return 0;
    }
}

void gdc_StreamInit(void)
{
    D_0c1ec530[0] = ADXT_Create(1, D_0c1ec544, 0x10884);
    D_0c1ec530[1] = ADXT_Create(1, D_0c1fcdc8, 0x10884);
    D_0c1ec530[2] = ADXT_Create(1, D_0c20d64c, 0x10884);
    D_0c1ec530[3] = ADXT_Create(1, D_0c21ded0, 0x10884);
    D_0c1ec540[0] = ADXT_Create(2, D_0c22e754, 0x390c4);
    ADXT_SetReloadSct(D_0c1ec540[0], 25);
    ADXT_SetAutoRcvr(D_0c1ec540[0], 2);
    gdc_SetStreamAFS();
    gdc_InitStreamSongDisk();
}

void gdc_StreamPlayF(int voice, int ch, char *name)
{
    if (voice == 1) ADXT_StartFname(D_0c1ec530[ch], name);
    else ADXT_StartFname(D_0c1ec540[ch], name);
}

int gdc_GetStreamStat(int voice, int ch)
{
    int stat;

    if (voice == 1) stat = ADXT_GetStat(D_0c1ec530[ch]);
    else stat = ADXT_GetStat(D_0c1ec540[ch]);
    return stat;
}

void gdc_SetStreamAFS(void)
{
    int i;

    i = 0;
    while (ADXF_LoadPartition(1, D_0c08b9b0, D_0c267818, 10) != 0) {
        i++;
        if (i > 10) D_0c1ebf28++;
    }
    i = 0;
    while (ADXF_LoadPartition(2, D_0c08b9bc, D_0c267844, 700) != 0) {
        i++;
        if (i > 10) D_0c1ebf28++;
    }
}

void adxStartAfs1(int ch, int no)
{
    ADXT_StartAfs(D_0c1ec540[ch], 1, no);
}

void gdc_StopStreamSong(int ch)
{
    ADXT_Stop(D_0c1ec540[ch]);
}

void gdc_StopStreamSongAll(void)
{
    ADXT_Stop(D_0c1ec540[0]);
}

int gdc_GetStreamSongTotalTime(int ch)
{
    int time;

    if (ADXT_GetStat(D_0c1ec540[ch]) >= 2) time = (float)ADXT_GetNumSmpl(D_0c1ec540[ch]) * FRAMES;
    else time = NO_TIME;
    return time;
}

int gdc_GetStreamSongPlayTime(int ch)
{
    int n, rate;

    ADXT_GetTime(D_0c1ec540[ch], &n, &rate);
    n = (float)n * FRAMES;
    return n;
}

int gdc_GetStreamSongRemainTime(int ch)
{
    int n, rate, time;

    if (ADXT_GetStat(D_0c1ec540[ch]) >= 2) {
        ADXT_GetTime(D_0c1ec540[ch], &n, &rate);
        time = ADXT_GetNumSmpl(D_0c1ec540[ch]);
        time = (float)(time - n) * FRAMES;
    } else {
        time = NO_TIME;
    }
    return time;
}

int volumeToDb(signed char vol)
{
    int db;

    if (vol) db = nlLog10((float)vol * 0.007874016f) * 200.0f;
    else db = -999;
    return db;
}

int gdc_GetVolGainMute(signed char vol)
{
    int db;

    if (D_0c29eeb8 == 1) {
        if (vol > 30) vol = 30;
    }
    if (vol) db = nlLog10((float)vol * 0.007874016f) * 200.0f;
    else db = -999;
    return db;
}

void gdc_VolStreamSong(signed char vol)
{
    D_0c1ec52c = vol * (D_0c2881f0.song / 8.0f);
    ADXT_SetOutVol(D_0c1ec540[0], volumeToDb(D_0c1ec52c));
    D_0c1ec52c = D_0c2881f0.song / 8.0f * 76.0f;
}

void gdc_PlayStreamSong(int no)
{
    D_0c267dd8 = 0;
    D_0c1ec52c = D_0c2881f0.song / 8.0f * 76.0f;
    gdc_StopStreamSongAll();
    ADXT_StartAfs(D_0c1ec540[0], 1, no);
    ADXT_SetOutVol(D_0c1ec540[0], volumeToDb(D_0c1ec52c));
}

void gdc_FadeStopStreamSong(int wait, int frames)
{
    D_0c267dd8 = 1;
    D_0c267ddc = wait;
    D_0c267de0 = frames;
    D_0c267de4 = frames;
}

void gdc_FadeManStreamSong(void)
{
    if (D_0c267dd8) {
        if (D_0c267ddc > 0) {
            D_0c267ddc--;
        } else if (D_0c267de0 > 0) {
            ADXT_SetOutVol(D_0c1ec540[0], volumeToDb((float)D_0c267de0 / (float)D_0c267de4 * D_0c1ec52c));
            D_0c267de0--;
        } else {
            D_0c267dd8 = 0;
            gdc_StopStreamSongAll();
        }
    }
}

void gdc_InitStreamSongDisk(void)
{
    D_0c1ec52c = D_0c2881f0.song / 8.0f * 76.0f;
    D_0c267dec = 0;
    D_0c267df0 = 0;
    D_0c267de8 = 0;
}

void gdc_PlayStreamSongDisk(void)
{
    gdc_StopStreamSongAll();
    D_0c267df4 = 0;
    adxStartAfs1(0, D_0c08b9c8[D_0c267dec]);
    D_0c267df0 = gdc_GetStreamSongRemainTime(D_0c267df4);
    D_0c267de8 = 1;
    ADXT_SetOutVol(D_0c1ec540[0], gdc_GetVolGainMute(D_0c1ec52c));
}

void gdc_StopStreamSongDisk(void)
{
    gdc_StopStreamSongAll();
    D_0c267de8 = 0;
    D_0c267dec = (D_0c267dec + 1) % 4;
}

void gdc_ExecStreamSongDisk(void)
{
    if (D_0c29eeb8 == 1) {
        ADXT_SetOutVol(D_0c1ec540[0], gdc_GetVolGainMute(D_0c1ec52c));
        D_0c0e4138 = 1;
    } else if (D_0c0e4138 == 1) {
        ADXT_SetOutVol(D_0c1ec540[0], gdc_GetVolGainMute(D_0c1ec52c));
        D_0c0e4138 = 0;
    }
    switch (D_0c267de8) {
    case -1:
        break;
    case 0:
        break;
    case 1:
        D_0c267df0 = gdc_GetStreamSongRemainTime(0);
        if (D_0c267df0 <= 120) {
            D_0c267de8 = 2;
            D_0c267df8 = 120;
        }
        break;
    case 2:
        if (D_0c267df8 < 60) {
            D_0c267dec = (D_0c267dec + 1) % 4;
            gdc_PlayStreamSongDisk();
        } else {
            ADXT_SetOutVol(D_0c1ec540[0], gdc_GetVolGainMute((float)D_0c267df8 / 120.0f * D_0c1ec52c));
        }
        D_0c267df8--;
        break;
    }
}

int gdc_GetStreamVoiceStat(int ch)
{
    int stat = ADXT_GetStat(D_0c1ec530[ch]);

    return stat;
}

int gdc_GetStreamVoiceStat2(int ch)
{
    int stat = ADXT_GetStat(D_0c1ec530[ch]);

    if (stat > 1 && stat < 5) return 1;
    return 0;
}

void gdc_StopStreamVoice(int ch)
{
    ADXT_Stop(D_0c1ec530[ch]);
}

void gdc_StopStreamVoiceAll(void)
{
    ADXT_Stop(D_0c1ec530[0]);
    ADXT_Stop(D_0c1ec530[1]);
    ADXT_Stop(D_0c1ec530[2]);
    ADXT_Stop(D_0c1ec530[3]);
}

int gdc_GetStreamVoiceTotalTime(int ch)
{
    int time;

    if (ADXT_GetStat(D_0c1ec530[ch]) >= 2) time = (float)ADXT_GetNumSmpl(D_0c1ec530[ch]) * FRAMES;
    else time = NO_TIME;
    return time;
}

int gdc_GetStreamVoicePlayTime(int ch)
{
    int n, rate;

    ADXT_GetTime(D_0c1ec530[ch], &n, &rate);
    n = (float)n * FRAMES;
    return n;
}

int gdc_GetStreamVoiceRemainTime(int ch)
{
    int n, rate, time;

    if (ADXT_GetStat(D_0c1ec530[ch]) >= 2) {
        ADXT_GetTime(D_0c1ec530[ch], &n, &rate);
        time = ADXT_GetNumSmpl(D_0c1ec530[ch]);
        time = (float)(time - n) * FRAMES;
    } else {
        time = NO_TIME;
    }
    return time;
}

void adxStartAfs2(int ch, int no)
{
    ADXT_StartAfs(D_0c1ec530[ch], 2, no);
}

void gdc_StreamVoiceVol(int ch, signed char vol)
{
    vol = vol * (D_0c2881f0.voice / 8.0f);
    ADXT_SetOutVol(D_0c1ec530[ch], volumeToDb(vol));
}

void gdc_StreamVoicePan(int ch, signed char pan)
{
    ADXT_SetOutPan(D_0c1ec530[ch], 0, pan);
}

int fsInit(void)
{
    int n = 8;
    int r;

    do {
        r = gdFsInit(12, D_0c267e00, 70, D_0c2692c8);
        if (r == -23 || r == -33) return 0;
        if (r == 0) break;
        n--;
    } while (n > 0);
    if (n == 0) return 0;
    return 1;
}

void gdc_CourseBlockInit(void)
{
    BLOCK *p = D_0c26a2fc;
    int i;

    for (i = 0; i < 288; i++) {
        p->len = 0;
        p->no = -1;
        p->age = 1000;
        p->state = 0;
        p->used = 0;
        p->buf = 0xc640000 + 0x2000 * i;
        p++;
    }
    p->state = 4;
    p->len = 0;
    p->age = 0;
    p->no = -1;
    p->used = 0;
    p->buf = 0xc640000;
}

int gdc_CourseBlockFind(int need)
{
    BLOCK *p = D_0c26a2fc;
    int i, start, old, best, len, n, age;

    old = 0;
    start = best = -1;
    i = 0;
    for (; i <= 288; i++) {
        if (p->state == 0 && len <= need) {
            if (start == -1) {
                len = p->len + 1;
                age = p->age;
                start = i;
                n = 1;
            } else {
                len += p->len + 1;
                age += p->age;
                n++;
            }
            i += p->len;
            p += p->len + 1;
        } else {
            if (start != -1) {
                if (len >= need) {
                    age = age / n;
                    if (best == -1) {
                        best = start;
                        old = age;
                    } else if (age > old) {
                        best = start;
                        old = age;
                    }
                }
                start = -1;
                len = 0;
            }
            if (p->state != 0) {
                i += p->len;
                p += p->len + 1;
            } else {
                i--;
            }
        }
    }
    return best;
}

void gdc_CourseBlockReset(void)
{
    D_0c26be14 = -1;
    D_0c26be18 = 0;
    D_0c0e91cc = 0;
    gdc_CourseBlockInit();
}

void gdc_CourseBlockReadNext(void)
{
    BLOCK *p = D_0c26a2fc;
    int i, age = 0, sct;
    ADXF *f;

    for (i = 0; i < 288; i++) {
        if (p->state == 1 && age < p->age) {
            D_0c26be14 = i;
            age = p->age;
        }
        i += p->len;
        p += p->len + 1;
    }
    if (D_0c26be14 != -1) {
        D_0c26be18 = 1;
        D_0c26a2fc[D_0c26be14].state = 2;
        p = &D_0c26a2fc[D_0c26be14];
        D_0c26a2f8 = ADXF_OpenAfs(0, p->no);
        if ((f = D_0c26a2f8) == 0) {
        } else {
            sct = ADXF_GetFsizeSct(D_0c26a2f8);
            ADXF_ReadNw32(D_0c26a2f8, sct, p->buf);
            p->state = 3;
        }
    } else {
        D_0c26be18 = 0;
    }
}

void gdc_CourseLoadExec(void)
{
    BLOCK *p = D_0c26a2fc, *b;
    int i, age = 0, stat, sct;

    for (i = 0; i < 288; i++) {
        if (p->used <= 0) {
            if (p->state == 4) p->state = 0;
            p->age++;
        }
        if (p->state == 1) {
            p->age++;
            if (D_0c26be18 != 1 && age < p->age) {
                D_0c26be14 = i;
                age = p->age;
            }
        }
        p->used = 0;
        i += p->len;
        p += p->len + 1;
    }
    if (D_0c26be18 != 1) {
        if (D_0c26be14 != -1) {
            D_0c26be18 = 1;
            D_0c26a2fc[D_0c26be14].state = 2;
        } else {
            D_0c26be18 = 0;
        }
    }
    if (D_0c26be18 == 1) {
        b = &D_0c26a2fc[D_0c26be14];
        switch (b->state) {
        case 2:
            D_0c26a2f8 = ADXF_OpenAfs(0, b->no);
            if (D_0c26a2f8 == 0) return;
            sct = ADXF_GetFsizeSct(D_0c26a2f8);
            ADXF_ReadNw32(D_0c26a2f8, sct, b->buf);
            b->state = 3;
        case 3:
            stat = ADXF_GetStat(D_0c26a2f8);
            if (stat == 3) {
                D_0c0e91cc = 0;
                b->state = 4;
                b->age = 0;
                D_0c26be18 = 2;
                ADXF_Close(D_0c26a2f8);
                nlSetCommonTextureOffset(2000);
                D_0c079a00(b->buf, D_0c0e91c8);
                nlObjPutFreeTextureOnce(b->buf);
                nlSetCommonTextureOffset(0);
                D_0c26be14 = -1;
                gdc_CourseBlockReadNext();
            } else if (stat == 4) {
                ADXF_Close(D_0c26a2f8);
                b->state = 2;
                D_0c0e91cc++;
                if (D_0c0e91cc > 10) D_0c1ebf28++;
            }
            break;
        }
    }
}

void gdc_CoursePut(int no, int small, float dist)
{
    BLOCK *p;
    int i, id, n;
    float f;

    if (small == 0) {
        id = D_0c26be1c[no];
        n = D_0c1ec520[no].blocks;
    } else {
        id = D_0c26be20[no];
        n = D_0c1ec524[no].blocks;
    }
    p = D_0c26a2fc;
    for (i = 0; i < 288; i++) {
        if (p->no == id) {
            if (p->state == 4) {
                nlObjPutUseViewMatrix(p->buf);
            } else if (p->state == 0) {
                nlObjPutUseViewMatrix(p->buf);
                p->state = 4;
                p->age = 0;
            }
            p->used++;
            return;
        }
        i += p->len;
        p += p->len + 1;
    }
    i = gdc_CourseBlockFind(n);
    if (i == -1) return;
    p = &D_0c26a2fc[i];
    p->state = 1;
    p->no = id;
    f = 120.0f - dist * 0.4f;
    if (f < 0.0f) f = 0.0f;
    p->age = f + 90.0f;
    p->used++;
    p->len = n - 1;
    if (n > 1) {
        p++;
        for (i = 1; i < n; i++) {
            p->state = 0;
            p->age = 1000;
            p->used = 0;
            p->len = 0;
            p->no = -1;
            p++;
        }
    }
}

void gdc_CourseReq(int no, int small, float dist)
{
    BLOCK *p;
    int i, id, n;
    float f;

    if (small == 0) {
        id = D_0c26be1c[no];
        n = D_0c1ec520[no].blocks;
    } else {
        id = D_0c26be20[no];
        n = D_0c1ec524[no].blocks;
    }
    p = D_0c26a2fc;
    for (i = 0; i < 288; i++) {
        if (p->no == id) {
            if (p->state == 0) {
                p->state = 4;
                f = 90.0f - dist * 0.2f;
                if (f < 0.0f) f = 0.0f;
                p->age = f;
            }
            p->used++;
            return;
        }
        i += p->len;
        p += p->len + 1;
    }
    i = gdc_CourseBlockFind(n);
    if (i == -1) return;
    p = &D_0c26a2fc[i];
    p->state = 1;
    p->no = id;
    p->age = 0;
    p->used++;
    p->len = n - 1;
    if (n > 1) {
        p++;
        for (i = 1; i < n; i++) {
            p->state = 0;
            p->age = 1000;
            p->used = 0;
            p->len = 0;
            p->no = -1;
            p++;
        }
    }
}

void gdc_CourseLoadWait(void)
{
    gdc_CourseLoadExec();
    frameFlip();
    while (D_0c26be18 != 0) {
        gdc_CourseLoadExec();
        frameFlip();
    }
}

void gdc_CoursePointLoadReq(VEC pos, float dist)
{
    PIECE *c;
    VEC v;
    int i;
    float len;

    pos.y = 0.0f;
    c = D_0c1ec520;
    for (i = 0; i < D_0c26be24; i++) {
        v = c->pos;
        v.y = 0.0f;
        len = nlLength(&v, &pos);
        if (c->r + dist > len) gdc_CourseReq(i, 0, len);
        c++;
    }
    c = D_0c1ec524;
    for (i = 0; i < D_0c26be28; i++) {
        v = c->pos;
        v.y = 0.0f;
        len = nlLength(&v, &pos);
        if (c->r + dist > len) gdc_CourseReq(i, 1, len);
        c++;
    }
}

void gdc_CoursePointChk(VEC pos)
{
    PIECE *c;
    VEC v;
    int i;
    float len;

    pos.y = 0.0f;
    c = D_0c1ec520;
    if (D_0c1ebf6c.push & 16) D_0c0e91d0 += 10.0f;
    if (D_0c1ebf6c.push & 32) D_0c0e91d0 -= 10.0f;
    nlLocate(1, 40);
    nlPrintColor(0xffff0000);
    nlPrintf(D_0c08c9e0, D_0c0e91d0);
    nlPrintf(D_0c08c9e8);
    for (i = 0; i < D_0c26be24; i++) {
        v = c->pos;
        v.y = 0.0f;
        len = nlLength(&v, &pos);
        if (c->r + D_0c0e91d0 > len) nlPrintf(D_0c08c9ec, i);
        c++;
    }
    nlPrintf(D_0c08c9f4);
    c = D_0c1ec524;
    for (i = 0; i < D_0c26be28; i++) {
        v = c->pos;
        v.y = 0.0f;
        len = nlLength(&v, &pos);
        if (c->r + D_0c0e91d0 > len) nlPrintf(D_0c08c9ec, i);
        c++;
    }
    nlPrintColor(-1);
}

void gdc_CourseStartLoadReq(void)
{
    VEC at;
    int i;
    float zero;

    switch (CourseMode) {
    case 0:
        at.x = 375.0f;
        at.y = 1504.0f;
        at.z = 1696.0f;
        gdc_CoursePointLoadReq(at, 2000.0f);
        break;
    case 1:
        if (D_0c17720c != 1) {
            at.x = 288.46f;
            at.y = 2304.12f;
            at.z = 4535.49f;
        } else {
            at.x = -1087.71f;
            at.y = 102.08f;
            at.z = -6556.46f;
        }
        gdc_CoursePointLoadReq(at, 1700.0f);
        break;
    case 2:
        i = D_0c0c71bc[MiniGame_No];
        zero = 0.0f;
        for (; i < D_0c1231f0[MiniGame_No] + D_0c0c71bc[MiniGame_No]; i++) gdc_CourseReq(i, 0, zero);
        break;
    }
}

void gdc_LandmarkInit(void)
{
    D_0c1ec528 = -1;
    D_0c26be9c = 0;
    D_0c26be98 = 0;
    D_0c0e91d4 = 0;
}

void gdc_FileLoadInitAll(int city)
{
    int i = 0;

    D_0c0e91d4 = 0;
    if (city == 0) {
        while (ADXF_LoadPartition(3, D_0c08c9fc, D_0c26be2c, 41) != 0) {
            i++;
            if (i > 10) D_0c1ebf28++;
        }
    } else {
        while (ADXF_LoadPartition(3, D_0c08ca08, D_0c26be2c, 41) != 0) {
            i++;
            if (i > 10) D_0c1ebf28++;
        }
    }
    do {
        D_0c26be94 = ADXF_OpenAfs(3, 0);
    } while (D_0c26be94 == 0);
    ADXF_ReadNw32(D_0c26be94, 16, LAND_BUF);
    while (ADXF_GetStat(D_0c26be94) != 3) ;
    ADXF_Close(D_0c26be94);
    nlSetCommonTextureOffset(0);
    texLoadIndexed(122, (void *)LAND_BUF);
    D_0c1ec528 = 0;
    D_0c26be9c = 0;
    D_0c26be98 = 0;
}

int gdc_LandmarkReq(int no)
{
    if (D_0c26be98 == 1) ADXF_Close(D_0c26be94);
    D_0c26be94 = ADXF_OpenAfs(3, no);
    if (D_0c26be94 != 0) {
        D_0c26be9c = no;
        ADXF_ReadNw32(D_0c26be94, 16, LAND_BUF);
        D_0c26be98 = 1;
    } else {
        return -1;
    }
}

void gdc_LandmarkLoadExec(void)
{
    int stat;

    if (D_0c26be98 == 1) {
        stat = ADXF_GetStat(D_0c26be94);
        if (stat == 3) {
            D_0c0e91d4 = 0;
            ADXF_Close(D_0c26be94);
            D_0c1ec528 = D_0c26be9c;
            D_0c26be98 = 0;
            nlSetCommonTextureOffset(0);
            texLoadIndexed(122, (void *)LAND_BUF);
        } else if (stat == 4) {
            D_0c0e91d4++;
            gdc_LandmarkReq(D_0c26be9c);
            if (D_0c0e91d4 > 10) D_0c1ebf28++;
        }
    }
}

void gdc_CourseObjTexLoad(int *obj)
{
    nlSetCommonTextureOffset(2000);
    while (*obj) D_0c079a00(*obj++, D_0c0e91c8);
}

void gdc_CourseObjGroupSet(int city)
{
    switch (CourseMode) {
    case 0:
        nlMvSetShadowObjPutPol((void *)0xc5e0000);
        nlMvSetShadowObjPutPol((void *)0xc5e2630);
        nlMvSetShadowObjPutPol((void *)0xc5e4c60);
        nlMvSetShadowObjPutPol((void *)0xc5e7290);
        nlMvSetShadowObjPutPol((void *)0xc5e98c0);
        nlMvSetShadowObjPutPol((void *)0xc5ebef0);
        nlMvSetShadowObjPutPol((void *)0xc5ee520);
        nlMvSetShadowObjPutPol((void *)0xc5f0b50);
        nlMvSetShadowObjPutPol((void *)0xc5f3180);
        nlMvSetShadowObjPutPol((void *)0xc5f57b0);
        nlMvSetShadowObjPutPol((void *)0xc5f7de0);
        nlMvSetShadowObjPutPol((void *)0xc5fa410);
        nlMvSetShadowObjPutPol((void *)0xc5fca40);
        nlMvSetShadowObjPutPol((void *)0xc5ff070);
        nlMvSetShadowObjPutPol((void *)0xc6016a0);
        nlMvSetShadowObjPutPol((void *)0xc603cd0);
        nlMvSetShadowObjPutPol((void *)0xc606300);
        nlMvSetShadowObjPutPol((void *)0xc608930);
        nlMvSetShadowObjPutPol((void *)0xc60af60);
        nlMvSetShadowObjPutPol((void *)0xc60d590);
        nlMvSetShadowObjPutPol((void *)0xc60fbc0);
        nlMvSetShadowObjPutPol((void *)0xc6121f0);
        nlMvSetShadowObjPutPol((void *)0xc614820);
        nlMvSetShadowObjPutPol((void *)0xc616e50);
        nlMvSetShadowObjPutPol((void *)0xc619480);
        nlMvSetShadowObjPutPol((void *)0xc61bab0);
        nlMvSetShadowObjPutPol((void *)0xc61e0e0);
        nlMvSetShadowObjPutPol((void *)0xc620710);
        nlMvSetShadowObjPutPol((void *)0xc622d40);
        nlMvSetShadowObjPutPol((void *)0xc625370);
        nlMvSetShadowObjPutPol((void *)0xc62a1e8);
        nlMvSetShadowObjPutPol((void *)0xc6279a0);
        nlMvSetShadowObjPutPol((void *)0xc627e48);
        break;
    case 1:
        nlMvSetShadowObjPutPol((void *)0xc5e9e28);
        nlMvSetShadowObjPutPol((void *)0xc5e9fa0);
        nlMvSetShadowObjPutPol((void *)0xc5ea118);
        nlMvSetShadowObjPutPol((void *)0xc5ea290);
        nlMvSetShadowObjPutPol((void *)0xc5ea408);
        nlMvSetShadowObjPutPol((void *)0xc5ea580);
        nlMvSetShadowObjPutPol((void *)0xc5ea6f8);
        nlMvSetShadowObjPutPol((void *)0xc5ea870);
        nlMvSetShadowObjPutPol((void *)0xc5ea9e8);
        nlMvSetShadowObjPutPol((void *)0xc5eab60);
        nlMvSetShadowObjPutPol((void *)0xc5eacd8);
        nlMvSetShadowObjPutPol((void *)0xc5eae50);
        nlMvSetShadowObjPutPol((void *)0xc5eafc8);
        nlMvSetShadowObjPutPol((void *)0xc5eb140);
        nlMvSetShadowObjPutPol((void *)0xc5eb2b8);
        nlMvSetShadowObjPutPol((void *)0xc5eb430);
        nlMvSetShadowObjPutPol((void *)0xc5eb5a8);
        nlMvSetShadowObjPutPol((void *)0xc5eb720);
        nlMvSetShadowObjPutPol((void *)0xc5eb898);
        nlMvSetShadowObjPutPol((void *)0xc5eba10);
        nlMvSetShadowObjPutPol((void *)0xc5ebb88);
        nlMvSetShadowObjPutPol((void *)0xc5ebd00);
        nlMvSetShadowObjPutPol((void *)0xc5ebe78);
        nlMvSetShadowObjPutPol((void *)0xc5ebff0);
        nlMvSetShadowObjPutPol((void *)0xc5ec168);
        nlMvSetShadowObjPutPol((void *)0xc5ec2e0);
        nlMvSetShadowObjPutPol((void *)0xc5ec458);
        nlMvSetShadowObjPutPol((void *)0xc5ec5d0);
        nlMvSetShadowObjPutPol((void *)0xc5ec748);
        nlMvSetShadowObjPutPol((void *)0xc5ec8c0);
        nlMvSetShadowObjPutPol((void *)0xc5eca38);
        nlMvSetShadowObjPutPol((void *)0xc5e0000);
        nlMvSetShadowObjPutPol((void *)0xc5e1d98);
        nlMvSetShadowObjPutPol((void *)0xc5e3650);
        nlMvSetShadowObjPutPol((void *)0xc5e5ca0);
        nlMvSetShadowObjPutPol((void *)0xc5e72a8);
        nlMvSetShadowObjPutPol((void *)0xc5e85a8);
        nlMvSetShadowObjPutPol((void *)0xc5e9ca8);
        nlMvSetShadowObjPutPol((void *)0xc5ecbb0);
        nlMvSetShadowObjPutPol((void *)0xc5ed4a0);
        nlMvSetShadowObjPutPol((void *)0xc5edd90);
        nlMvSetShadowObjPutPol((void *)0xc5ee680);
        nlMvSetShadowObjPutPol((void *)0xc5eef70);
        nlMvSetShadowObjPutPol((void *)0xc5ef860);
        nlMvSetShadowObjPutPol((void *)0xc5f0150);
        nlMvSetShadowObjPutPol((void *)0xc5f0a40);
        nlMvSetShadowObjPutPol((void *)0xc5f1330);
        nlMvSetShadowObjPutPol((void *)0xc5f1c20);
        nlMvSetShadowObjPutPol((void *)0xc5f2510);
        nlMvSetShadowObjPutPol((void *)0xc5f2e00);
        nlMvSetShadowObjPutPol((void *)0xc5f36f0);
        nlMvSetShadowObjPutPol((void *)0xc5f3fe0);
        nlMvSetShadowObjPutPol((void *)0xc5f48d0);
        nlMvSetShadowObjPutPol((void *)0xc5f51c0);
        nlMvSetShadowObjPutPol((void *)0xc5f5ab0);
        nlMvSetShadowObjPutPol((void *)0xc5f63a0);
        nlMvSetShadowObjPutPol((void *)0xc5f6c90);
        nlMvSetShadowObjPutPol((void *)0xc5f7580);
        nlMvSetShadowObjPutPol((void *)0xc5f7e70);
        nlMvSetShadowObjPutPol((void *)0xc5f8760);
        nlMvSetShadowObjPutPol((void *)0xc5f9050);
        nlMvSetShadowObjPutPol((void *)0xc5f9940);
        nlMvSetShadowObjPutPol((void *)0xc5fa230);
        nlMvSetShadowObjPutPol((void *)0xc5fab20);
        nlMvSetShadowObjPutPol((void *)0xc5fb410);
        nlMvSetShadowObjPutPol((void *)0xc5fbd00);
        nlMvSetShadowObjPutPol((void *)0xc5fc5f0);
        nlMvSetShadowObjPutPol((void *)0xc5fcee0);
        break;
    case 2:
        nlMvSetShadowObjPutPol((void *)0xc5e0000);
        nlMvSetShadowObjPutPol((void *)0xc5e1998);
        nlMvSetShadowObjPutPol((void *)0xc5e0600);
        break;
    }
}

void gdc_CourseTexLoad(void)
{
    int i = 0;

    nlSetCommonTextureOffset(2000);
    for (; D_0c0e91c8[i].id != -1; i++) nlDispStripLoadTexture(2000 + i, &D_0c0e91c8[i]);
}

int gdc_CourseTexFreeOnce(int id)
{
    int i = 100;
    unsigned int before, now;

    before = texFreeMem();
    for (; i > 0; i--) {
        nlDispStripFreeTexture(id);
        now = texFreeMem();
        if (now > before) return 1;
    }
    return 0;
}

void gdc_CourseTexFree(void)
{
    int i = 0;

    nlSetCommonTextureOffset(2000);
    if (D_0c0e91c8 != 0) {
        for (; D_0c0e91c8[i].id != -1; i++) gdc_CourseTexFreeOnce(2000 + i);
    }
}

void gdc_CourseSet(int city)
{
    int i;

    switch (city) {
    case 0:
        i = 0;
        while (ADXF_LoadPartition(0, D_0c08ca14, D_0c269ee4, 505) != 0) {
            i++;
            if (i > 10) D_0c1ebf28++;
        }
        D_0c26be1c = D_0c08b9d8;
        D_0c26be20 = D_0c08bdd4;
        D_0c26be24 = 255;
        D_0c26be28 = 240;
        D_0c0e91c8 = D_0c144cb0;
        D_0c1ec520 = D_0c0e413c;
        D_0c1ec524 = D_0c0e553c;
        break;
    case 1:
        i = 0;
        while (ADXF_LoadPartition(0, D_0c08ca20, D_0c269ee4, 505) != 0) {
            i++;
            if (i > 10) D_0c1ebf28++;
        }
        D_0c26be1c = D_0c08c194;
        D_0c26be20 = D_0c08c544;
        D_0c26be24 = 236;
        D_0c26be28 = 164;
        D_0c0e91c8 = D_0c1461c0;
        D_0c1ec520 = D_0c0e6810;
        D_0c1ec524 = D_0c0e7a94;
        break;
    case 2:
        i = 0;
        while (ADXF_LoadPartition(0, D_0c08ca2c, D_0c269ee4, 505) != 0) {
            i++;
            if (i > 10) D_0c1ebf28++;
        }
        D_0c26be1c = D_0c08c7d4;
        D_0c26be20 = D_0c08c9dc;
        D_0c26be24 = 130;
        D_0c26be28 = 0;
        D_0c0e91c8 = D_0c147610;
        D_0c1ec520 = D_0c0e8778;
        D_0c1ec524 = D_0c0e91b4;
        break;
    }
}

void gdc_CourseSetupAll(void)
{
    PIECE *p, *q;
    ADXF *f;
    int i, j, sct;

    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            ADXF_LoadPartition(0, D_0c08ca14, D_0c269ee4, 500);
            D_0c26be1c = D_0c08b9d8;
            D_0c26be20 = D_0c08bdd4;
            D_0c26be24 = 255;
            D_0c26be28 = 240;
            p = D_0c0e413c;
            q = D_0c0e553c;
            nlSetFontSize(16, 16);
            nlLocate(10, 12);
            nlPrintf(D_0c08ca38);
            frameFlip();
            frameFlip();
            nlSetFontSize(8, 8);
            break;
        case 1:
            ADXF_LoadPartition(0, D_0c08ca20, D_0c269ee4, 500);
            D_0c26be1c = D_0c08c194;
            D_0c26be20 = D_0c08c544;
            D_0c26be24 = 236;
            D_0c26be28 = 164;
            p = D_0c0e6810;
            q = D_0c0e7a94;
            nlSetFontSize(16, 16);
            nlLocate(10, 12);
            nlPrintf(D_0c08ca48);
            frameFlip();
            frameFlip();
            nlSetFontSize(8, 8);
            break;
        case 2:
            ADXF_LoadPartition(0, D_0c08ca2c, D_0c269ee4, 500);
            D_0c26be1c = D_0c08c7d4;
            D_0c26be20 = D_0c08c9dc;
            D_0c26be24 = 130;
            D_0c26be28 = 0;
            p = D_0c0e8778;
            q = D_0c0e91b4;
            nlSetFontSize(16, 16);
            nlLocate(10, 12);
            nlPrintf(D_0c08ca58);
            frameFlip();
            frameFlip();
            nlSetFontSize(8, 8);
            break;
        }
        for (j = 0; j < D_0c26be24; j++) {
            do {
                f = ADXF_OpenAfs(0, D_0c26be1c[j]);
            } while (f == 0);
            sct = ADXF_GetFsizeSct(f);
            ADXF_ReadNw32(f, 4, PIECE_BUF);
            while (ADXF_GetStat(f) != 3) ;
            ADXF_Close(f);
            p->pos = MODEL_POS;
            p->r = MODEL_R;
            p->blocks = sct * 2048 / 8192 + 1;
            p++;
        }
        p->pos.x = 0.0f;
        p->pos.y = 0.0f;
        p->pos.z = 0.0f;
        p->r = 0.0f;
        p->blocks = -1;
        for (j = 0; j < D_0c26be28; j++) {
            do {
                f = ADXF_OpenAfs(0, D_0c26be20[j]);
            } while (f == 0);
            sct = ADXF_GetFsizeSct(f);
            ADXF_ReadNw32(f, 4, PIECE_BUF);
            while (ADXF_GetStat(f) != 3) ;
            ADXF_Close(f);
            q->pos = MODEL_POS;
            q->r = MODEL_R;
            q->blocks = sct * 2048 / 8192 + 1;
            q++;
        }
        q->pos.x = 0.0f;
        q->pos.y = 0.0f;
        q->pos.z = 0.0f;
        q->r = 0.0f;
        q->blocks = -1;
    }
    nlSetFontSize(16, 16);
    nlLocate(10, 12);
    nlPrintf(D_0c08ca68);
    frameFlip();
    frameFlip();
    nlSetFontSize(8, 8);
}

void loadCity(int city, int old)
{
    switch (old) {
    case -1:
        break;
    default:
        gdc_FileLoadStop();
        break;
    }
    nlSetCommonTextureOffset(2000);
    switch (city) {
    case 0:
        nlsndPackFree(5);
        nlsndPackFree(4);
        gdc_FileLoad(LOAD_BUF, D_0c08ca74, 0);
        nlsndPackLoad(LOAD_BUF, 4);
        if (D_0c1ebf30 == 2 && D_0c177208 < 4) {
            gdc_FileLoad(LOAD_BUF, D_0c08ca80, 0);
            nlsndPackLoad(LOAD_BUF, 5);
        } else {
            gdc_FileLoad(LOAD_BUF, D_0c08ca8c, 0);
            nlsndPackLoad(LOAD_BUF, 5);
        }
        gdc_FileLoad(LOAD_BUF, D_0c08ca98, 0);
        gdc_FileLoad((void *)0xc5e0000, D_0c08caa4, 0);
        if (old != -1) gdc_CourseTexFree();
        gdc_CourseSet(city);
        gdc_CourseTexLoad();
        gdc_CourseObjTexLoad(D_0c0e91d8);
        gdc_FileLoad(LOAD_BUF, D_0c08cab0, 0);
        gdc_FileLoad((void *)0xce90000, D_0c08cabc, 0x8000);
        gdc_FileLoad((void *)0xc328000, D_0c08cac8, 0);
        break;
    case 1:
        nlsndPackFree(5);
        nlsndPackFree(4);
        gdc_FileLoad(LOAD_BUF, D_0c08cad4, 0);
        nlsndPackLoad(LOAD_BUF, 4);
        if (D_0c1ebf30 == 2 && D_0c177208 < 4) {
            gdc_FileLoad(LOAD_BUF, D_0c08ca80, 0);
            nlsndPackLoad(LOAD_BUF, 5);
        } else {
            gdc_FileLoad(LOAD_BUF, D_0c08ca8c, 0);
            nlsndPackLoad(LOAD_BUF, 5);
        }
        gdc_FileLoad(LOAD_BUF, D_0c08cae0, 0);
        gdc_FileLoad((void *)0xc5e0000, D_0c08caec, 0);
        if (old != -1) gdc_CourseTexFree();
        gdc_CourseSet(city);
        gdc_CourseTexLoad();
        gdc_CourseObjTexLoad(D_0c0e9268);
        gdc_FileLoad(LOAD_BUF, D_0c08caf8, 0);
        gdc_FileLoad((void *)0xce90000, D_0c08cb04, 0x8000);
        gdc_FileLoad((void *)0xc328000, D_0c08cb10, 0);
        break;
    case 2:
        nlsndPackFree(5);
        nlsndPackFree(4);
        gdc_FileLoad(LOAD_BUF, D_0c08cb1c, 0);
        nlsndPackLoad(LOAD_BUF, 4);
        if (D_0c177208 < 4) {
            gdc_FileLoad(LOAD_BUF, D_0c08ca80, 0);
            nlsndPackLoad(LOAD_BUF, 5);
        } else {
            gdc_FileLoad(LOAD_BUF, D_0c08ca8c, 0);
            nlsndPackLoad(LOAD_BUF, 5);
        }
        gdc_FileLoad(LOAD_BUF, D_0c08cb28, 0);
        gdc_FileLoad((void *)0xc5e0000, D_0c08cb34, 0);
        if (old != -1) gdc_CourseTexFree();
        gdc_CourseSet(city);
        gdc_CourseTexLoad();
        gdc_CourseObjTexLoad(D_0c0e9380);
        gdc_FileLoad(LOAD_BUF, D_0c08cb40, 0);
        gdc_FileLoad((void *)0xce90000, D_0c08cb4c, 0x8000);
        gdc_FileLoad((void *)0xc328000, D_0c08cb58, 0);
        break;
    }
    nlSetCommonTextureOffset(1500);
    gdc_CourseObjGroupSet(city);
    gdc_FileLoadSetup(city);
}

void gdc_CarSoundLoad(void)
{
    if (D_0c177208 < 4) {
        nlsndPackFree(5);
        gdc_FileLoad(LOAD_BUF, D_0c08ca80, 0);
        nlsndPackLoad(LOAD_BUF, 5);
    } else {
        nlsndPackFree(5);
        gdc_FileLoad(LOAD_BUF, D_0c08ca8c, 0);
        nlsndPackLoad(LOAD_BUF, 5);
    }
    gdc_FileLoad(LOAD_BUF, D_0c08cb40, 0);
    gdc_FileLoad((void *)0xce90000, D_0c08cb4c, 0x8000);
}

void gdc_FileLoadExec(void)
{
    if (D_0c26bea0 == 1) {
        gdc_CourseLoadExec();
        gdc_LandmarkLoadExec();
    }
}

void FUN_0c02f65c(void)
{
    D_0c26bea0 = 1;
}

void gdc_FileLoadStop(void)
{
    D_0c26bea0 = 0;
    if (D_0c26be18 == 1) {
        if (D_0c26a2fc[D_0c26be14].state == 3) {
            ADXF_Stop(D_0c26a2f8);
            ADXF_Close(D_0c26a2f8);
        }
        D_0c26be18 = 0;
        D_0c26a2fc[D_0c26be14].state = 1;
    }
    if (D_0c26be98 == 1) ADXF_Close(D_0c26be94);
}

void gdc_FileLoadInit(void)
{
    D_0c26be14 = -1;
    D_0c26be18 = 0;
    gdc_CourseBlockInit();
    gdc_LandmarkInit();
    D_0c26bea0 = 1;
}

void gdc_FileLoadSetup(int city)
{
    gdc_CourseBlockReset();
    gdc_FileLoadInitAll(city);
    D_0c26bea0 = 1;
}

void FUN_0c02f766(void)
{
}

void gdc_SpriteSetInit(void)
{
    nlSetPaletteData(0, D_0c08a688, 256);
    nlSetPaletteData(256, D_0c08a828, 256);
    nlSetPaletteData(512, D_0c08aa28, 256);
    nlSetPaletteData(768, D_0c08a808, 16);
    nlSetCommonTextureOffset(0);
    gdc_FileLoad(LOAD_BUF, D_0c08cb64, 0);
    nlObjPutSetReplaceTextureDirName(D_0c1420e0, D_0c08abc8);
    if (D_0c29eec8 == 0) {
        nlSetCommonTextureOffset(140);
        gdc_FileLoad(LOAD_BUF, D_0c08cb70, 0);
        nlObjPutSetReplaceTextureDirName(D_0c1428a0, D_0c08add0);
    } else {
        nlSetCommonTextureOffset(175);
        gdc_FileLoad(LOAD_BUF, D_0c08cb7c, 0);
        nlObjPutSetReplaceTextureDirName(D_0c1429e0, D_0c08add0);
    }
    nlSetCommonTextureOffset(630);
    gdc_FileLoad(LOAD_BUF, D_0c08cb88, 0);
    nlObjPutSetReplaceTextureDirName(D_0c143990, D_0c08add0);
    if (D_0c29eec8 == 0) {
        nlSetCommonTextureOffset(720);
        gdc_FileLoad(LOAD_BUF, D_0c08cb94, 0);
        nlObjPutSetReplaceTextureDirName(D_0c143d00, D_0c08add0);
    } else {
        nlSetCommonTextureOffset(860);
        gdc_FileLoad(LOAD_BUF, D_0c08cba0, 0);
        nlObjPutSetReplaceTextureDirName(D_0c144310, D_0c08af60);
    }
    nlSetCommonTextureOffset(0);
    D_0c26bea4 = 2;
}

void gdc_SpriteSetMenu(void)
{
    if (D_0c26bea4 == 2 || D_0c26bea4 == 5) return;
    gdc_CourseTexFree();
    if (D_0c26bea4 == 3) {
        nlSetCommonTextureOffset(240);
        nlSpriteFreeTexture(D_0c142b20, D_0c08b578);
        if (D_0c29eec8 == 0) {
            nlSetCommonTextureOffset(510);
            nlSpriteFreeTexture(D_0c1438c0, D_0c08b140);
        } else {
            nlSetCommonTextureOffset(520);
            nlSpriteFreeTexture(D_0c143940, D_0c08b140);
        }
    }
    if (D_0c26bea4 == 1) {
        nlSetCommonTextureOffset(210);
        nlSpriteFreeTexture(D_0c144bd0, 0);
    }
    nlSetCommonTextureOffset(630);
    gdc_FileLoad(LOAD_BUF, D_0c08cb88, 0);
    nlObjPutSetReplaceTextureDirName(D_0c143990, D_0c08add0);
    if (D_0c29eec8 == 0) {
        nlSetCommonTextureOffset(720);
        gdc_FileLoad(LOAD_BUF, D_0c08cb94, 0);
        nlObjPutSetReplaceTextureDirName(D_0c143d00, D_0c08add0);
    } else {
        nlSetCommonTextureOffset(860);
        gdc_FileLoad(LOAD_BUF, D_0c08cba0, 0);
        nlObjPutSetReplaceTextureDirName(D_0c144310, D_0c08af60);
    }
    nlSetCommonTextureOffset(0);
    D_0c26bea4 = 2;
    D_0c0e4108 = 3;
}

void gdc_SpriteSetGame(void)
{
    if (D_0c26bea4 == 3) return;
    if (D_0c26bea4 == 5) {
        gdc_CourseTexFree();
        nlSetCommonTextureOffset(530);
        nlSpriteFreeTexture(D_0c144a30, 0);
    }
    nlSetCommonTextureOffset(630);
    nlSpriteFreeTexture(D_0c143990, D_0c08add0);
    if (D_0c29eec8 == 0) {
        nlSetCommonTextureOffset(720);
        nlSpriteFreeTexture(D_0c143d00, D_0c08add0);
    } else {
        nlSetCommonTextureOffset(860);
        nlSpriteFreeTexture(D_0c144310, D_0c08af60);
    }
    nlSetCommonTextureOffset(240);
    gdc_FileLoad(LOAD_BUF, D_0c08cbac, 0);
    nlObjPutSetReplaceTextureDirName(D_0c142b20, D_0c08b578);
    if (D_0c29eec8 == 0) {
        nlSetCommonTextureOffset(510);
        gdc_FileLoad(LOAD_BUF, D_0c08cbb8, 0);
        nlObjPutSetReplaceTextureDirName(D_0c1438c0, D_0c08b140);
    } else {
        nlSetCommonTextureOffset(520);
        gdc_FileLoad(LOAD_BUF, D_0c08cbc4, 0);
        nlObjPutSetReplaceTextureDirName(D_0c143940, D_0c08b140);
    }
    nlSetCommonTextureOffset(0);
    D_0c26bea4 = 3;
    D_0c0e4108 = 3;
}

void gdc_SpriteSetMode4(void)
{
    if (D_0c26bea4 == 4) return;
    nlSetCommonTextureOffset(630);
    nlSpriteFreeTexture(D_0c143990, D_0c08add0);
    if (D_0c29eec8 == 0) {
        nlSetCommonTextureOffset(720);
        nlSpriteFreeTexture(D_0c143d00, D_0c08add0);
    } else {
        nlSetCommonTextureOffset(860);
        nlSpriteFreeTexture(D_0c144310, D_0c08af60);
    }
    nlSetCommonTextureOffset(530);
    gdc_FileLoad(LOAD_BUF, D_0c08cbd0, 0);
    nlObjPutSetReplaceTextureDirName(D_0c144a30, 0);
    nlSetCommonTextureOffset(0);
    D_0c26bea4 = 4;
    D_0c0e4108 = 3;
}

void gdc_SpriteSetMBox(void)
{
    if (D_0c26bea4 != 5) {
        nlSetCommonTextureOffset(530);
        gdc_FileLoad(LOAD_BUF, D_0c08cbd0, 0);
        nlObjPutSetReplaceTextureDirName(D_0c144a30, 0);
        nlSetCommonTextureOffset(0);
        D_0c26bea4 = 5;
        D_0c0e4108 = 3;
    }
}

void gdc_SpriteSetAdv(void)
{
    if (D_0c26bea4 == 1) return;
    if (D_0c26bea4 == 2) {
        nlSetCommonTextureOffset(630);
        nlSpriteFreeTexture(D_0c143990, D_0c08add0);
        if (D_0c29eec8 == 0) {
            nlSetCommonTextureOffset(720);
            nlSpriteFreeTexture(D_0c143d00, D_0c08add0);
        } else {
            nlSetCommonTextureOffset(860);
            nlSpriteFreeTexture(D_0c144310, D_0c08af60);
        }
    }
    if (D_0c26bea4 == 3) {
        gdc_CourseTexFree();
        nlSetCommonTextureOffset(240);
        nlSpriteFreeTexture(D_0c142b20, D_0c08b578);
        if (D_0c29eec8 == 0) {
            nlSetCommonTextureOffset(510);
            nlSpriteFreeTexture(D_0c1438c0, D_0c08b140);
        } else {
            nlSetCommonTextureOffset(520);
            nlSpriteFreeTexture(D_0c143940, D_0c08b140);
        }
    }
    if (D_0c26bea4 == 5) {
        gdc_CourseTexFree();
        nlSetCommonTextureOffset(530);
        nlSpriteFreeTexture(D_0c144a30, 0);
        nlSetCommonTextureOffset(630);
        nlSpriteFreeTexture(D_0c143990, D_0c08add0);
        if (D_0c29eec8 == 0) {
            nlSetCommonTextureOffset(720);
            nlSpriteFreeTexture(D_0c143d00, D_0c08add0);
        } else {
            nlSetCommonTextureOffset(860);
            nlSpriteFreeTexture(D_0c144310, D_0c08af60);
        }
    }
    nlSetCommonTextureOffset(210);
    gdc_FileLoad(LOAD_BUF, D_0c08cbdc, 0);
    nlObjPutSetReplaceTextureDirName(D_0c144bd0, 0);
    nlSetCommonTextureOffset(0);
    D_0c26bea4 = 1;
    D_0c0e4108 = 3;
}

void InitAdvLogoSprite(void)
{
    SPR *s = &D_0c26bea8;

    s->z = 1.0f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->ang = 0;
    s->flag = 0x80a;
    s->f2c = 1.0f;
    s->i30 = 2;
    s->sx = s->sy = 1.0f;
    nlSetBackColor(0xffbfbfbf, 0xffbfbfbf, 0xffbfbfbf);
}

void PutAdvLogoSprite(void)
{
    D_0c26bea8.no = 219;
    D_0c26bea8.x = 320.0f;
    D_0c26bea8.y = 384.0f;
    D_0c07d018(&D_0c26bea8);
    D_0c26bea8.no = 220;
    D_0c26bea8.x = 320.0f;
    D_0c26bea8.y = 224.0f;
    D_0c07d018(&D_0c26bea8);
}
