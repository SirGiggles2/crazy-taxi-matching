/* @unit 0C01E4E8-0C020D58 +res00 */
/* Crazy Taxi 2 US 0C01E4E8-0C020D58: files and sound streams from the disc: loading a file, music and voices, the disc error message;
 * the course pieces: 288 blocks of 8 KB, which piece sits where, loading pieces from the disc as the car comes near; the landmark
 * pictures, the city files and the sprite sets. Sega had all of it in one source file: calls between far functions are the proof.
 * Based on our Crazy Taxi 1 files ct1-us/src/ct1_0c02d438.c and ct1_0c02ddf4.c (first draft from consolesplayingconsoles/crazy-taxi-decomp).
 * New in this game: music starts by file name and can queue several files, pause, song lengths in a table, louder music. */

/* names of these functions elsewhere in this repo */
#define ADXF_Close                   FUN_0c14ff0c
#define ADXF_GetFsizeSct             FUN_0c1503dc
#define ADXF_GetStat                 FUN_0c150460
#define ADXF_LoadPartition           FUN_0c14f46a
#define ADXF_Open                    FUN_0c14fd82
#define ADXF_ReadNw32                FUN_0c1500d2
#define adxStartAfs2                 FUN_0c01edbc
#define frameFlip                    FUN_0c06f240
#define fsInit                       FUN_0c01ee58
#define gdc_CarSoundLoad             FUN_0c020176
#define gdc_CityDataLoad             US_0c0200f8
#define gdc_CourseBlockFind          FUN_0c01eeda
#define gdc_CourseBlockInit          FUN_0c01eea6
#define gdc_CourseBlockReadNext      FUN_0c01efd2
#define gdc_CourseBlockReset         FUN_0c01efc0
#define gdc_CourseLoadExec           FUN_0c01f098
#define gdc_CourseLoadWait           FUN_0c01f5fc
#define gdc_CourseObjTexLoad         FUN_0c01fc54
#define gdc_CoursePut                FUN_0c01f214
#define gdc_CourseReq                FUN_0c01f4ca
#define gdc_CourseSet                FUN_0c01fd96
#define gdc_CourseStartLoadReq       FUN_0c01f95a
#define gdc_CourseTexFree            FUN_0c01fd5c
#define gdc_CourseTexGet             FUN_0c01fd16
#define gdc_CourseTexLoad            FUN_0c01fcd0
#define gdc_Err                      FUN_0c01e474
#define gdc_ExecStreamSongDisk       FUN_0c01eb14
#define gdc_FadeStopStreamSong       FUN_0c01e9e2
#define gdc_FileLoadExec             FUN_0c02022a
#define gdc_FileLoadInitAll          FUN_0c01f9ca
#define gdc_FileLoadSetup            US_0c020328
#define gdc_FileLoadStart            FUN_0c020244
#define gdc_FileLoadStop             FUN_0c02024c
#define gdc_GetStreamSongPlayTime    FUN_0c01e742
#define gdc_GetStreamSongTotalTime   FUN_0c01e706
#define gdc_GetStreamStat            FUN_0c01e64a
#define gdc_GetStreamVoicePlayTime   FUN_0c01ed38
#define gdc_GetStreamVoiceStat       FUN_0c01ec32
#define gdc_LandmarkInit             FUN_0c01f9a6
#define gdc_LandmarkLoadExec         FUN_0c01fbda
#define gdc_LandmarkReq              FUN_0c01fb8c
#define gdc_PlayStreamSongDisk       FUN_0c01ea8e
#define gdc_SpriteFreeMBox           FUN_0c020ae8
#define gdc_SpriteFreeMenu           FUN_0c020388
#define gdc_SpriteSetAdv             FUN_0c020be0
#define gdc_SpriteSetGame            FUN_0c0209b6
#define gdc_SpriteSetInit            FUN_0c020488
#define gdc_SpriteSetMBox            FUN_0c020b54
#define gdc_SpriteSetMenu            FUN_0c020772
#define gdc_StopStreamSongAll        FUN_0c01e6f0
#define gdc_StopStreamSongDisk       FUN_0c01eaea
#define gdc_StopStreamVoice          FUN_0c01ec7a
#define gdc_StreamPlayF              FUN_0c01e5cc
#define gdc_StreamVoicePan           FUN_0c01ee10
#define loadCity                     FUN_0c01ff48
#define nlLog10                      FUN_0c070d90
#define nlObjPutFreeTextureOnce      FUN_0c0755f0
#define nlPrintColor                 FUN_0c071920
#define nlSetBackColor               FUN_0c06f550
#define nlSetCommonTextureOffset     FUN_0c06e990
#define nlSetPaletteData             FUN_0c07215c
#define nlsndPackFree                FUN_0c07c4d0
#define nlsndPackLoad                FUN_0c07bd84
#define texFreeMem                   FUN_0c06eab0
#define volumeToDb                   FUN_0c01e83e
/* the sprite pictures: load a set, free a set, and the same at another texture number */
#define spriteLoad nlSpriteLoadTexture
#define spriteFree nlSpriteFreeTexture
#define spriteFreeAt FUN_0c07acb0
#define spriteLoadAt FUN_0c07a970

typedef struct { int w; } ADXT;
typedef struct { int w; } ADXF;

extern int D_0c1ea818, D_0c1ea840, D_0c1ea844, D_0c2a274c;
extern signed char D_0c1eae50;
extern ADXT *D_0c1eae54[4], *D_0c1eae64[1];
extern char D_0c1eae68[], D_0c1fb6ec[], D_0c20bf70[], D_0c21c7f4[], D_0c22d078[], D_0c26613c[], D_0c266190[];
extern char D_0c099eb0[], D_0c099ebc[];
extern char D_0c099ec9[];     /* song file names, 32 bytes each */
extern int D_0c099f8c[];
extern struct { unsigned char other, song, voice; } D_0c28ce9c;
extern int D_0c2671d4, D_0c2671d8, D_0c2671dc, D_0c2671e0, D_0c2671e4, D_0c2671e8, D_0c2671ec, D_0c2671f0, D_0c2671f4;
extern int D_0c11c3a4;
void FUN_0c0345ec(int no, float x, float y, float z, int color, int flag);
ADXF *ADXF_Open(char *name, void *);
void ADXF_Close(ADXF *f);
int ADXF_GetFsizeSct(ADXF *f);
int ADXF_ReadNw32(ADXF *f, int sectors, void *to);
int ADXF_GetStat(ADXF *f);
int ADXF_LoadPartition(int no, char *name, void *work, int files);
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
void ADXT_Pause(ADXT *t, int sw);
void FUN_0c14dfa0(ADXT *t, char *name);
void FUN_0c14e0be(ADXT *t, int sw);
void FUN_0c14e02a(ADXT *t);
void gdc_SetStreamAFS(void);
void gdc_InitStreamSongDisk(void);
void gdc_StopStreamSongAll(void);
void gdc_PlayStreamSongDisk(void);
int gdc_GetStreamSongRemainTime(int ch);

#define FRAMES 0.0013605442f    /* 60 frames / 44100 samples */
#define NO_TIME 0x58764

typedef struct { float x, y, z; } VEC;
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
    int blocks;                 /* 10 */
} PIECE;
typedef struct { char c0[56]; int push; } PAD;

extern BLOCK D_0c26cdc0[289];
extern ADXF *D_0c26cdbc;
extern int D_0c26e8d8, D_0c26e8dc, D_0c123134;
extern int *D_0c26e8e0, *D_0c26e8e4;
extern PIECE *D_0c1eae40, *D_0c1eae44;
extern int D_0c26e8e8, D_0c26e8ec;
extern int D_0c11c374, D_0c173d84;
extern PAD D_0c1ea858;
extern float D_0c123138;
extern char D_0c09b588[], D_0c09b590[], D_0c09b594[], D_0c09b59c[];
ADXF *ADXF_OpenAfs(int part, int no);
void nlSetCommonTextureOffset(int no);
struct TEX;
void nlObjPutLoadTexture(int obj, struct TEX *tex);
void nlObjPutFreeTextureOnce(int obj);
void nlObjPutUseViewMatrix(int obj);
void frameFlip(void);
float nlLength(VEC *a, VEC *b);
void nlLocate(int x, int y);
void nlPrintColor(int color);
void nlPrintf(char *fmt, ...);
void gdc_CourseBlockReadNext(void);

typedef struct { VEC pos; float rest[5]; } START;
extern int D_0c1ea81c;
extern int D_0c1eae48, D_0c1eae4c, D_0c26e9b8, D_0c26e9bc, D_0c12313c;
extern ADXF *D_0c26e9b4;
extern char D_0c26e8f0[], D_0c09b56c[], D_0c09b578[], D_0c09b5a4[], D_0c09b5b4[], D_0c09b5c0[], D_0c09b5d0[];
extern int D_0c267200[], D_0c2686c8[];
int gdFsInit(int files, void *work, int buffers, void *work2);
void texLoadIndexed(int no, int tex);
void FUN_0c075d60(int obj);
void FUN_0c027f28(int font);
void FUN_0c02803a(int a, int b, int c, int d);
void pfSize(float x, float y);
void FUN_0c027fbe(float x, float y);
float FUN_0c02806c(char *text);
void FUN_0c02842e(char *text);
void FUN_0c01c4e2(void);
void FUN_0c01422e(START *at);
void FUN_0c04b1e6(void);
void FUN_0c028924(void);

typedef struct TEX { int i0, i4, id, iC; } TEX;     /* id -1 ends the list */
extern TEX *D_0c123130;                       /* pictures of the course */
#define LOAD_BUF ((void *)0xcb60000)
typedef struct { int no; float x, y, z, sx, sy, u0, v0, u1, v1; int ang; float f2c; int i30, flag; } SPR;
extern SPR D_0c26e9cc;
extern int D_0c26e9c0, D_0c26e9c4, D_0c26e9c8, D_0c2a2758, D_0c11c328, D_0c173d80, D_0c111edc;
extern int D_0c111ee0, D_0c111ee4;
extern int D_0c099f9c[], D_0c09a2ec[], D_0c09a87c[], D_0c09acd4[], D_0c09b2d0[], D_0c09b2f8[], D_0c10bf94[];
extern int D_0c1450d4[], D_0c14515c[], D_0c1453dc[];
extern char D_0c09b5dc[], D_0c09b5e8[], D_0c09b5f4[], D_0c09b600[], D_0c09b60c[], D_0c09b618[], D_0c09b624[];
extern char D_0c09b630[], D_0c09b63c[], D_0c09b648[], D_0c09b654[], D_0c09b660[], D_0c09b66c[], D_0c09b678[];
extern char D_0c09b684[], D_0c09b690[], D_0c09b69c[], D_0c09b6a8[], D_0c09b6b4[], D_0c09b6c0[], D_0c09b6cc[];
extern char D_0c09b6d8[], D_0c09b6e4[], D_0c09b6f0[], D_0c09b6fc[], D_0c09b708[], D_0c09b714[], D_0c09b720[];
extern char D_0c09b72c[], D_0c09b738[], D_0c09b748[], D_0c09b754[], D_0c09b760[], D_0c09b76c[], D_0c09b778[];
extern char D_0c09b784[], D_0c09b794[], D_0c09b7a0[], D_0c09b7ac[], D_0c09b7b8[], D_0c09b7c4[], D_0c09b7d0[];
extern char D_0c09b7e0[], D_0c09b7ec[], D_0c09b7f8[], D_0c09b804[], D_0c09b810[], D_0c26c82c[];
extern PIECE D_0c11c3a8[], D_0c11d44c[], D_0c11f030[], D_0c1205fc[], D_0c1223fc[], D_0c1224d8[];
extern TEX D_0c1410c4[], D_0c142824[], D_0c1440d4[];
extern int D_0c098424[], D_0c09875c[], D_0c098bd4[], D_0c098e04[], D_0c098f1c[], D_0c099354[], D_0c099998[];
extern int D_0c099ab0[], D_0c13d504[], D_0c13dc04[], D_0c13dc94[], D_0c13dd04[], D_0c13dd54[], D_0c13dda4[];
extern int D_0c13de04[], D_0c13f064[], D_0c13f0f4[], D_0c13f154[], D_0c13ffe4[], D_0c140494[], D_0c140614[];
extern int D_0c140624[], D_0c140884[], D_0c140ae4[], D_0c140d34[], D_0c140d74[], D_0c141014[], D_0c097e64[];
extern int D_0c097fe4[], D_0c098004[], D_0c098024[], D_0c098224[], D_0c0983c4[], D_0c0983e4[], D_0c098404[];
void nlDispStripLoadTexture(int id, TEX *tex);
void nlDispStripFreeTexture(int id);
unsigned int texFreeMem(void);
void nlsndPackFree(int no);
void nlsndPackLoad(void *buf, int no);
void nlSetPaletteData(int no, int *pal, int n);
void spriteLoad(int *set, int *names);
void spriteFree(int *set, int *names);
void spriteFreeAt(int *set, int *names, int ofs);
void spriteLoadAt(int *set, int *names, int ofs);
void nlSetBackColor(unsigned int a, unsigned int b, unsigned int c);
void gdc_FileLoadStop(void);
void gdc_FileLoadSetup(int city);
void ADXF_Stop(ADXF *f);

void gdc_Err(void)
{
    char unused[80];

    if (D_0c1ea840 == 0 && D_0c1ea844 == 1) return;
    FUN_0c0345ec(20, 75.0f, 335.0f, 0.1f, 15, 0);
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
        ADXF_ReadNw32(f, sct, to);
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
        D_0c1ea818 += 1;
        return 0;
    }
}

void gdc_StreamInit(void)
{
    D_0c1eae54[0] = ADXT_Create(1, D_0c1eae68, 0x10884);
    D_0c1eae54[1] = ADXT_Create(1, D_0c1fb6ec, 0x10884);
    D_0c1eae54[2] = ADXT_Create(1, D_0c20bf70, 0x10884);
    D_0c1eae54[3] = ADXT_Create(1, D_0c21c7f4, 0x10884);
    D_0c1eae64[0] = ADXT_Create(2, D_0c22d078, 0x390c4);
    ADXT_SetReloadSct(D_0c1eae64[0], 25);
    ADXT_SetAutoRcvr(D_0c1eae64[0], 2);
    gdc_SetStreamAFS();
    gdc_InitStreamSongDisk();
}

void gdc_StreamPlayF(int voice, int ch, char *name)
{
    if (voice == 1) ADXT_StartFname(D_0c1eae54[ch], name);
    else ADXT_StartFname(D_0c1eae64[ch], name);
}

void FUN_0c01e5f8(int voice, int ch, char (*name)[32], int n, int loop)
{
    ADXT **t;

    if (voice == 1) t = &D_0c1eae54[ch];
    else t = &D_0c1eae64[ch];
    while (n--) FUN_0c14dfa0(*t, *name++);
    FUN_0c14e0be(*t, loop);
    FUN_0c14e02a(*t);
}

int gdc_GetStreamStat(int voice, int ch)
{
    int stat;

    if (voice == 1) stat = ADXT_GetStat(D_0c1eae54[ch]);
    else stat = ADXT_GetStat(D_0c1eae64[ch]);
    return stat;
}

void gdc_SetStreamAFS(void)
{
    int i;

    i = 0;
    while (ADXF_LoadPartition(1, D_0c099eb0, D_0c26613c, 10) != 0) {
        i++;
        if (i > 10) D_0c1ea818++;
    }
    i = 0;
    while (ADXF_LoadPartition(2, D_0c099ebc, D_0c266190, 2048) != 0) {
        i++;
        if (i > 10) D_0c1ea818++;
    }
}

void gdc_StopStreamSong(int ch)
{
    ADXT_Stop(D_0c1eae64[ch]);
}

void gdc_StopStreamSongAll(void)
{
    ADXT_Stop(D_0c1eae64[0]);
}

void FUN_0c01e6f8(int sw)
{
    ADXT_Pause(D_0c1eae64[0], sw);
}

int gdc_GetStreamSongTotalTime(int ch)
{
    int time;

    if (ADXT_GetStat(D_0c1eae64[ch]) >= 2) time = (float)ADXT_GetNumSmpl(D_0c1eae64[ch]) * FRAMES;
    else time = NO_TIME;
    return time;
}

int gdc_GetStreamSongPlayTime(int ch)
{
    int n, rate;

    ADXT_GetTime(D_0c1eae64[ch], &n, &rate);
    n = (float)n * FRAMES;
    return n;
}

int gdc_GetStreamSongRemainTime(int ch)
{
    int n, rate, time;

    if (ADXT_GetStat(D_0c1eae64[ch]) >= 2) {
        ADXT_GetTime(D_0c1eae64[ch], &n, &rate);
        time = ADXT_GetNumSmpl(D_0c1eae64[ch]);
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

    if (D_0c2a274c == 1) {
        if (vol > 30) vol = 30;
    }
    if (vol) db = nlLog10((float)vol * 0.007874016f) * 200.0f;
    else db = -999;
    return db;
}

void gdc_VolStreamSong(signed char vol)
{
    D_0c1eae50 = vol * (D_0c28ce9c.song / 8.0f);
    ADXT_SetOutVol(D_0c1eae64[0], volumeToDb(D_0c1eae50));
    D_0c1eae50 = D_0c28ce9c.song / 8.0f * 127.0f;
}

void gdc_PlayStreamSong(int no)
{
    D_0c2671d4 = 0;
    D_0c1eae50 = D_0c28ce9c.song / 8.0f * 127.0f;
    gdc_StopStreamSongAll();
    ADXT_StartAfs(D_0c1eae64[0], 1, no);
    ADXT_SetOutVol(D_0c1eae64[0], volumeToDb(D_0c1eae50));
}

void FUN_0c01e990(char (*name)[32], int n, int loop)
{
    char (*p)[32];

    D_0c2671d4 = 0;
    D_0c1eae50 = D_0c28ce9c.song / 8.0f * 127.0f;
    gdc_StopStreamSongAll();
    p = name;
    FUN_0c01e5f8(2, 0, p, n, loop);
    ADXT_SetOutVol(D_0c1eae64[0], volumeToDb(D_0c1eae50));
}

void gdc_FadeStopStreamSong(int wait, int frames)
{
    D_0c2671d4 = 1;
    D_0c2671d8 = wait;
    D_0c2671dc = frames;
    D_0c2671e0 = frames;
}

void gdc_FadeManStreamSong(void)
{
    if (D_0c2671d4) {
        if (D_0c2671d8 > 0) {
            D_0c2671d8--;
        } else if (D_0c2671dc > 0) {
            ADXT_SetOutVol(D_0c1eae64[0], volumeToDb((float)D_0c2671dc / (float)D_0c2671e0 * D_0c1eae50));
            D_0c2671dc--;
        } else {
            D_0c2671d4 = 0;
            gdc_StopStreamSongAll();
        }
    }
}

void gdc_InitStreamSongDisk(void)
{
    D_0c1eae50 = D_0c28ce9c.song / 8.0f * 127.0f;
    D_0c2671e8 = 0;
    D_0c2671ec = 0;
    D_0c2671e4 = 0;
}

void gdc_PlayStreamSongDisk(void)
{
    gdc_StopStreamSongAll();
    D_0c2671f0 = 0;
    gdc_StreamPlayF(2, 0, D_0c099ec9 + D_0c2671e8 * 32);
    D_0c2671ec = gdc_GetStreamSongRemainTime(D_0c2671f0);
    D_0c2671e4 = 1;
    ADXT_SetOutVol(D_0c1eae64[0], gdc_GetVolGainMute(D_0c1eae50));
}

void FUN_0c01ead0(int no, int loop)
{
    FUN_0c01e990((char (*)[32])(D_0c099ec9 + no * 32), 1, loop);
}

void gdc_StopStreamSongDisk(void)
{
    gdc_StopStreamSongAll();
    D_0c2671e4 = 0;
    D_0c2671e8 = (D_0c2671e8 + 1) % 4;
}

void gdc_ExecStreamSongDisk(void)
{
    int no;

    if (D_0c2a274c == 1) {
        ADXT_SetOutVol(D_0c1eae64[0], gdc_GetVolGainMute(D_0c1eae50));
        D_0c11c3a4 = 1;
    } else if (D_0c11c3a4 == 1) {
        ADXT_SetOutVol(D_0c1eae64[0], gdc_GetVolGainMute(D_0c1eae50));
        D_0c11c3a4 = 0;
    }
    no = D_0c2671e8;
    switch (D_0c2671e4) {
    case 1:
        if (gdc_GetStreamSongPlayTime(0) >= D_0c099f8c[no]) {
            D_0c2671e4 = 2;
            D_0c2671f4 = 180;
        }
        break;
    case 2:
        if (D_0c2671f4 < 60) {
            D_0c2671e8 = (no + 1) % 4;
            gdc_PlayStreamSongDisk();
        } else {
            ADXT_SetOutVol(D_0c1eae64[0], gdc_GetVolGainMute((float)D_0c2671f4 / 180.0f * D_0c1eae50));
        }
        D_0c2671f4--;
        break;
    case 0:
        break;
    case -1:
        break;
    }
}

int gdc_GetStreamVoiceStat(int ch)
{
    int stat = ADXT_GetStat(D_0c1eae54[ch]);

    return stat;
}

int gdc_GetStreamVoiceStat2(int ch)
{
    int stat = ADXT_GetStat(D_0c1eae54[ch]);

    if (stat > 1 && stat < 5) return 1;
    return 0;
}

void gdc_StopStreamVoice(int ch)
{
    ADXT_Stop(D_0c1eae54[ch]);
}

void gdc_StopStreamVoiceAll(void)
{
    ADXT_Stop(D_0c1eae54[0]);
    ADXT_Stop(D_0c1eae54[1]);
    ADXT_Stop(D_0c1eae54[2]);
    ADXT_Stop(D_0c1eae54[3]);
}

void FUN_0c01ecaa(int sw)
{
    ADXT_Pause(D_0c1eae54[0], sw);
    ADXT_Pause(D_0c1eae54[1], sw);
    ADXT_Pause(D_0c1eae54[2], sw);
    ADXT_Pause(D_0c1eae54[3], sw);
}

int gdc_GetStreamVoiceTotalTime(int ch)
{
    int time;

    if (ADXT_GetStat(D_0c1eae54[ch]) >= 2) time = (float)ADXT_GetNumSmpl(D_0c1eae54[ch]) * FRAMES;
    else time = NO_TIME;
    return time;
}

int gdc_GetStreamVoicePlayTime(int ch)
{
    int n, rate;

    ADXT_GetTime(D_0c1eae54[ch], &n, &rate);
    n = (float)n * FRAMES;
    return n;
}

int gdc_GetStreamVoiceRemainTime(int ch)
{
    int n, rate, time;

    if (ADXT_GetStat(D_0c1eae54[ch]) >= 2) {
        ADXT_GetTime(D_0c1eae54[ch], &n, &rate);
        time = ADXT_GetNumSmpl(D_0c1eae54[ch]);
        time = (float)(time - n) * FRAMES;
    } else {
        time = NO_TIME;
    }
    return time;
}

void adxStartAfs2(int ch, int no)
{
    ADXT_StartAfs(D_0c1eae54[ch], 2, no);
}

void gdc_StreamVoiceVol(int ch, signed char vol)
{
    vol = vol * (D_0c28ce9c.voice / 8.0f);
    ADXT_SetOutVol(D_0c1eae54[ch], volumeToDb(vol));
}

void gdc_StreamVoicePan(int ch, signed char pan)
{
    ADXT_SetOutPan(D_0c1eae54[ch], 0, pan);
}

int fsInit(void)
{
    int n = 8;
    int r;

    do {
        r = gdFsInit(12, D_0c267200, 380, D_0c2686c8);
        if (r == -23 || r == -33) return 0;
        if (r == 0) break;
        n--;
    } while (n > 0);
    if (n == 0) return 0;
    return 1;
}

void gdc_CourseBlockInit(void)
{
    BLOCK *p = D_0c26cdc0;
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
    BLOCK *p = D_0c26cdc0;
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
    D_0c26e8d8 = -1;
    D_0c26e8dc = 0;
    D_0c123134 = 0;
    gdc_CourseBlockInit();
}

void gdc_CourseBlockReadNext(void)
{
    BLOCK *p = D_0c26cdc0;
    int i, age = 0, sct;
    ADXF *f;

    for (i = 0; i < 288; i++) {
        if (p->state == 1 && age < p->age) {
            D_0c26e8d8 = i;
            age = p->age;
        }
        i += p->len;
        p += p->len + 1;
    }
    if (D_0c26e8d8 != -1) {
        D_0c26e8dc = 1;
        D_0c26cdc0[D_0c26e8d8].state = 2;
        p = &D_0c26cdc0[D_0c26e8d8];
        D_0c26cdbc = ADXF_OpenAfs(0, p->no);
        if ((f = D_0c26cdbc) == 0) {
        } else {
            sct = ADXF_GetFsizeSct(D_0c26cdbc);
            ADXF_ReadNw32(D_0c26cdbc, sct, (void *)p->buf);
            p->state = 3;
        }
    } else {
        D_0c26e8dc = 0;
    }
}

void gdc_CourseLoadExec(void)
{
    BLOCK *p = D_0c26cdc0, *b;
    int i, age = 0, stat, sct;

    for (i = 0; i < 288; i++) {
        if (p->used <= 0) {
            if (p->state == 4) p->state = 0;
            p->age++;
        }
        if (p->state == 1) {
            p->age++;
            if (D_0c26e8dc != 1 && age < p->age) {
                D_0c26e8d8 = i;
                age = p->age;
            }
        }
        p->used = 0;
        i += p->len;
        p += p->len + 1;
    }
    if (D_0c26e8dc != 1) {
        if (D_0c26e8d8 != -1) {
            D_0c26e8dc = 1;
            D_0c26cdc0[D_0c26e8d8].state = 2;
        } else {
            D_0c26e8dc = 0;
        }
    }
    if (D_0c26e8dc == 1) {
        b = &D_0c26cdc0[D_0c26e8d8];
        switch (b->state) {
        case 2:
            D_0c26cdbc = ADXF_OpenAfs(0, b->no);
            if (D_0c26cdbc == 0) return;
            sct = ADXF_GetFsizeSct(D_0c26cdbc);
            ADXF_ReadNw32(D_0c26cdbc, sct, (void *)b->buf);
            b->state = 3;
        case 3:
            stat = ADXF_GetStat(D_0c26cdbc);
            if (stat == 3) {
                D_0c123134 = 0;
                b->state = 4;
                b->age = 0;
                D_0c26e8dc = 2;
                ADXF_Close(D_0c26cdbc);
                nlSetCommonTextureOffset(2500);
                nlObjPutLoadTexture(b->buf, D_0c123130);
                nlObjPutFreeTextureOnce(b->buf);
                nlSetCommonTextureOffset(0);
                D_0c26e8d8 = -1;
                gdc_CourseBlockReadNext();
            } else if (stat == 4) {
                ADXF_Close(D_0c26cdbc);
                b->state = 2;
                D_0c123134++;
                if (D_0c123134 > 10) D_0c1ea818++;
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
        id = D_0c26e8e0[no];
        n = D_0c1eae40[no].blocks;
    } else {
        id = D_0c26e8e4[no];
        n = D_0c1eae44[no].blocks;
    }
    p = D_0c26cdc0;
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
    p = &D_0c26cdc0[i];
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

int FUN_0c01f368(int no, int small, float dist)
{
    BLOCK *p;
    int i, id, n, drawn = 0;
    float f;

    if (small == 0) {
        id = D_0c26e8e0[no];
        n = D_0c1eae40[no].blocks;
    } else {
        id = D_0c26e8e4[no];
        n = D_0c1eae44[no].blocks;
    }
    p = D_0c26cdc0;
    for (i = 0; i < 288; i++) {
        if (p->no == id) {
            if (p->state == 4) {
                FUN_0c075d60(p->buf);
                drawn = 1;
            } else if (p->state == 0) {
                FUN_0c075d60(p->buf);
                p->state = 4;
                p->age = 0;
                drawn = 1;
            } else if (p->state == 1 && p->used == 0) {
                f = 5000.0f - dist;
                if (f < 0.0f) f = 0.0f;
                p->age = f * 1.2f;
            }
            p->used++;
            return drawn;
        }
        i += p->len;
        p += p->len + 1;
    }
    i = gdc_CourseBlockFind(n);
    if (i == -1) return 0;
    p = &D_0c26cdc0[i];
    p->state = 1;
    p->no = id;
    f = 5000.0f - dist;
    if (f < 0.0f) f = 0.0f;
    p->age = f * 1.2f;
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
    return 0;
}

void gdc_CourseReq(int no, int small, float dist)
{
    BLOCK *p;
    int i, id, n;
    float f;

    if (small == 0) {
        id = D_0c26e8e0[no];
        n = D_0c1eae40[no].blocks;
    } else {
        id = D_0c26e8e4[no];
        n = D_0c1eae44[no].blocks;
    }
    p = D_0c26cdc0;
    for (i = 0; i < 288; i++) {
        if (p->no == id) {
            if (p->state == 0) {
                p->state = 4;
                p->age = 0;
            } else if (p->state == 1 && p->used == 0) {
                f = 4000.0f - dist;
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
    p = &D_0c26cdc0[i];
    p->state = 1;
    p->no = id;
    f = 4000.0f - dist;
    if (f < 0.0f) f = 0.0f;
    p->age = f * 0.9f;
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
    int i = 1;

    gdc_CourseLoadExec();
    if (D_0c1ea840 != 0) {
        FUN_0c027f28(0);
        FUN_0c02803a(-1, -1, -1, -1);
        pfSize(1.0f, 1.0f);
        FUN_0c027fbe(-(FUN_0c02806c(D_0c09b56c) * 0.5f) + 320.0f, 240.0f);
        FUN_0c02842e(D_0c09b578);
        FUN_0c01c4e2();
    }
    frameFlip();
    while (D_0c26e8dc != 0) {
        gdc_CourseLoadExec();
        if (D_0c1ea840 != 0) {
            FUN_0c027f28(0);
            pfSize(1.0f, 1.0f);
            FUN_0c027fbe(-(FUN_0c02806c(D_0c09b56c) * 0.5f) + 320.0f, 240.0f);
            FUN_0c02842e(D_0c09b578);
            if (i % 60 == 0) D_0c11c374++;
            FUN_0c01c4e2();
        }
        i++;
        frameFlip();
    }
    frameFlip();
    D_0c11c374 = 0;
}

void gdc_CoursePointLoadReq(VEC pos, float dist)
{
    PIECE *c;
    VEC v;
    int i;
    float len;

    pos.y = 0.0f;
    c = D_0c1eae40;
    if (D_0c1ea840 == 0 && D_0c1ea81c == 1) {
        for (i = 0; i < D_0c26e8e8; i++) {
            if (i < 9 || i > 28) {
                v = c->pos;
                v.y = 0.0f;
                len = nlLength(&v, &pos);
                if (c->r + dist > len) gdc_CourseReq(i, 0, len);
            }
            c++;
        }
    } else {
        for (i = 0; i < D_0c26e8e8; i++) {
            v = c->pos;
            v.y = 0.0f;
            len = nlLength(&v, &pos);
            if (c->r + dist > len) gdc_CourseReq(i, 0, len);
            c++;
        }
    }
    c = D_0c1eae44;
    for (i = 0; i < D_0c26e8ec; i++) {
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
    c = D_0c1eae40;
    if (D_0c1ea858.push & 16) D_0c123138 += 10.0f;
    if (D_0c1ea858.push & 32) D_0c123138 -= 10.0f;
    nlLocate(1, 40);
    nlPrintColor(0xffff0000);
    nlPrintf(D_0c09b588, D_0c123138);
    nlPrintf(D_0c09b590);
    for (i = 0; i < D_0c26e8e8; i++) {
        v = c->pos;
        v.y = 0.0f;
        len = nlLength(&v, &pos);
        if (c->r + D_0c123138 > len) nlPrintf(D_0c09b594, i);
        c++;
    }
    nlPrintf(D_0c09b59c);
    c = D_0c1eae44;
    for (i = 0; i < D_0c26e8ec; i++) {
        v = c->pos;
        v.y = 0.0f;
        len = nlLength(&v, &pos);
        if (c->r + D_0c123138 > len) nlPrintf(D_0c09b594, i);
        c++;
    }
    nlPrintColor(-1);
}

void gdc_CourseStartLoadReq(void)
{
    START at;

    switch (D_0c1ea81c) {
    case 0:
        FUN_0c01422e(&at);
        gdc_CoursePointLoadReq(at.pos, 2500.0f);
        break;
    case 1:
        FUN_0c01422e(&at);
        gdc_CoursePointLoadReq(at.pos, 2500.0f);
        break;
    case 2:
        FUN_0c04b1e6();
        break;
    }
}

void gdc_LandmarkInit(void)
{
    FUN_0c028924();
    D_0c1eae48 = -1;
    D_0c1eae4c = 0;
    D_0c26e9bc = 0;
    D_0c26e9b8 = 0;
    D_0c12313c = 0;
}

void gdc_FileLoadInitAll(int mode)
{
    int i = 0;

    D_0c12313c = 0;
    if (mode == 0) {
        if (D_0c173d84 == 1) {
            while (ADXF_LoadPartition(3, D_0c09b5a4, D_0c26e8f0, 66) != 0) {
                i++;
                if (i > 10) D_0c1ea818++;
            }
        } else {
            while (ADXF_LoadPartition(3, D_0c09b5b4, D_0c26e8f0, 66) != 0) {
                i++;
                if (i > 10) D_0c1ea818++;
            }
        }
    } else {
        if (D_0c173d84 == 1) {
            while (ADXF_LoadPartition(3, D_0c09b5c0, D_0c26e8f0, 66) != 0) {
                i++;
                if (i > 10) D_0c1ea818++;
            }
        } else {
            while (ADXF_LoadPartition(3, D_0c09b5d0, D_0c26e8f0, 66) != 0) {
                i++;
                if (i > 10) D_0c1ea818++;
            }
        }
    }
    do {
        D_0c26e9b4 = ADXF_OpenAfs(3, 0);
    } while (D_0c26e9b4 == 0);
    ADXF_ReadNw32(D_0c26e9b4, 16, (void *)0xce98000);
    while (ADXF_GetStat(D_0c26e9b4) != 3);
    ADXF_Close(D_0c26e9b4);
    nlSetCommonTextureOffset(0);
    texLoadIndexed(106, 0xce98000);
    D_0c1eae48 = 0;
    D_0c1eae4c = 0;
    D_0c26e9bc = 0;
    D_0c26e9b8 = 0;
}

int gdc_LandmarkReq(int no, int slot)
{
    D_0c26e9bc = slot;
    if (D_0c26e9b8 == 1) ADXF_Close(D_0c26e9b4);
    D_0c26e9b4 = ADXF_OpenAfs(3, no);
    if (D_0c26e9b4 != 0) {
        D_0c1eae4c = no;
        ADXF_ReadNw32(D_0c26e9b4, 16, (void *)0xce98000);
        D_0c26e9b8 = 1;
    } else {
        return -1;
    }
}

void gdc_LandmarkLoadExec(void)
{
    int stat;

    if (D_0c26e9b8 == 1) {
        stat = ADXF_GetStat(D_0c26e9b4);
        if (stat == 3) {
            D_0c12313c = 0;
            ADXF_Close(D_0c26e9b4);
            D_0c1eae48 = D_0c1eae4c;
            D_0c26e9b8 = 0;
            nlSetCommonTextureOffset(0);
            texLoadIndexed(D_0c26e9bc + 106, 0xce98000);
        } else if (stat == 4) {
            D_0c12313c++;
            gdc_LandmarkReq(D_0c1eae4c, D_0c26e9bc);
            if (D_0c12313c > 10) D_0c1ea818++;
        }
    }
}

void gdc_CourseObjTexLoad(int *obj, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        nlObjPutLoadTexture(*obj, D_0c123130);
        obj++;
    }
}

void gdc_CourseTexLoad(void)
{
    int i = 0;

    for (; D_0c123130[i].id != -1; i++) nlDispStripLoadTexture(2500 + i, &D_0c123130[i]);
}

int gdc_CourseTexGet(void)
{
    return D_0c26e9c0;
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

    if (D_0c123130 != 0) {
        for (; D_0c123130[i].id != -1; i++) gdc_CourseTexFreeOnce(2500 + i);
    }
}

void gdc_CourseSet(int city)
{
    int i;

    switch (city) {
    case 0:
        i = 0;
        while (ADXF_LoadPartition(0, D_0c09b5dc, D_0c26c82c, 680) != 0) {
            i++;
            if (i > 10) D_0c1ea818++;
        }
        D_0c26e8e0 = D_0c099f9c;
        D_0c26e8e4 = D_0c09a2ec;
        D_0c26e8e8 = 212;
        D_0c26e8ec = 356;
        D_0c123130 = D_0c1410c4;
        D_0c1eae40 = D_0c11c3a8;
        D_0c1eae44 = D_0c11d44c;
        break;
    case 1:
        i = 0;
        while (ADXF_LoadPartition(0, D_0c09b5e8, D_0c26c82c, 680) != 0) {
            i++;
            if (i > 10) D_0c1ea818++;
        }
        D_0c26e8e0 = D_0c09a87c;
        D_0c26e8e4 = D_0c09acd4;
        D_0c26e8e8 = 278;
        D_0c26e8ec = 383;
        D_0c123130 = D_0c142824;
        D_0c1eae40 = D_0c11f030;
        D_0c1eae44 = D_0c1205fc;
        break;
    case 2:
        i = 0;
        while (ADXF_LoadPartition(0, D_0c09b5f4, D_0c26c82c, 680) != 0) {
            i++;
            if (i > 10) D_0c1ea818++;
        }
        D_0c26e8e0 = D_0c09b2d0;
        D_0c26e8e4 = D_0c09b2f8;
        D_0c26e8e8 = 10;
        D_0c26e8ec = 157;
        D_0c123130 = D_0c1440d4;
        D_0c1eae40 = D_0c1223fc;
        D_0c1eae44 = D_0c1224d8;
        break;
    }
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
    nlSetCommonTextureOffset(2500);
    switch (city) {
    case 0:
        if (D_0c173d84 == 1) gdc_FileLoad(LOAD_BUF, D_0c09b600, 0);
        else gdc_FileLoad(LOAD_BUF, D_0c09b60c, 0);
        gdc_FileLoad((void *)0xc5c0000, D_0c09b618, 0);
        if (old != -1) gdc_CourseTexFree();
        gdc_CourseSet(city);
        gdc_CourseTexLoad();
        gdc_CourseObjTexLoad(D_0c1450d4, D_0c111edc);
        gdc_FileLoad((void *)0xc328000, D_0c09b624, 0);
        break;
    case 1:
        if (D_0c173d84 == 1) gdc_FileLoad(LOAD_BUF, D_0c09b630, 0);
        else gdc_FileLoad(LOAD_BUF, D_0c09b630, 0);
        gdc_FileLoad((void *)0xc5c0000, D_0c09b63c, 0);
        if (old != -1) gdc_CourseTexFree();
        gdc_CourseSet(city);
        gdc_CourseTexLoad();
        gdc_CourseObjTexLoad(D_0c14515c, D_0c111ee0);
        gdc_FileLoad((void *)0xc328000, D_0c09b648, 0);
        break;
    case 2:
        gdc_FileLoad(LOAD_BUF, D_0c09b654, 0);
        gdc_FileLoad((void *)0xc5c0000, D_0c09b660, 0);
        if (old != -1) gdc_CourseTexFree();
        gdc_CourseSet(city);
        gdc_CourseTexLoad();
        gdc_CourseObjTexLoad(D_0c1453dc, D_0c111ee4);
        gdc_FileLoad((void *)0xc328000, D_0c09b66c, 0);
        break;
    }
    nlSetCommonTextureOffset(1500);
    gdc_FileLoadSetup(city);
}

void gdc_CityDataLoad(int city)
{
    switch (city) {
    case 0:
        gdc_FileLoad(LOAD_BUF, D_0c09b678, 0);
        gdc_FileLoad((void *)0xce90000, D_0c09b684, 0x8000);
        gdc_FileLoad((void *)0xc310000, D_0c09b690, 0x8000);
        break;
    case 1:
        gdc_FileLoad(LOAD_BUF, D_0c09b69c, 0);
        gdc_FileLoad((void *)0xce90000, D_0c09b6a8, 0x8000);
        gdc_FileLoad((void *)0xc310000, D_0c09b6b4, 0x8000);
        break;
    case 2:
        gdc_FileLoad(LOAD_BUF, D_0c09b6c0, 0);
        gdc_FileLoad((void *)0xce90000, D_0c09b6cc, 0x8000);
        break;
    }
}

void gdc_CarSoundLoad(void)
{
    nlsndPackFree(7);
    nlsndPackFree(6);
    switch (D_0c1ea81c) {
    case 0:
    case 1:
        gdc_FileLoad(LOAD_BUF, D_0c09b6d8, 0);
        break;
    case 2:
        gdc_FileLoad(LOAD_BUF, D_0c09b6e4, 0);
        break;
    }
    nlsndPackLoad(LOAD_BUF, 6);
    if (D_0c173d80 < 8) {
        switch (D_0c173d80 % 4) {
        case 0:
            gdc_FileLoad(LOAD_BUF, D_0c09b6f0, 0);
            break;
        case 1:
            gdc_FileLoad(LOAD_BUF, D_0c09b6fc, 0);
            break;
        case 2:
            gdc_FileLoad(LOAD_BUF, D_0c09b708, 0);
            break;
        case 3:
            gdc_FileLoad(LOAD_BUF, D_0c09b714, 0);
            break;
        }
    } else if (D_0c173d80 < 16) {
        gdc_FileLoad(LOAD_BUF, D_0c09b720, 0);
    } else {
        gdc_FileLoad(LOAD_BUF, D_0c09b72c, 0);
    }
    nlsndPackLoad(LOAD_BUF, 7);
}

void gdc_FileLoadExec(void)
{
    if (D_0c26e9c4 == 1) {
        gdc_CourseLoadExec();
        gdc_LandmarkLoadExec();
    }
}

void gdc_FileLoadStart(void)
{
    D_0c26e9c4 = 1;
}

void gdc_FileLoadStop(void)
{
    D_0c26e9c4 = 0;
    if (D_0c26e8dc == 1) {
        if (D_0c26cdc0[D_0c26e8d8].state == 3) {
            ADXF_Stop(D_0c26cdbc);
            ADXF_Close(D_0c26cdbc);
        }
        D_0c26e8dc = 0;
        D_0c26cdc0[D_0c26e8d8].state = 1;
    }
    if (D_0c26e9b8 == 1) ADXF_Close(D_0c26e9b4);
}

void gdc_FileLoadInit(void)
{
    D_0c26e8d8 = -1;
    D_0c26e8dc = 0;
    gdc_CourseBlockInit();
    gdc_LandmarkInit();
    D_0c26e9c4 = 1;
}

void gdc_FileLoadSetup(int city)
{
    gdc_CourseBlockReset();
    gdc_FileLoadInitAll(city);
    D_0c26e9c4 = 1;
}

void gdc_FileLoadNothing(void)
{
}

void gdc_SpriteFreeMenu(void)
{
    nlSetCommonTextureOffset(670);
    spriteFree(D_0c13f154, D_0c09875c);
    if (D_0c2a2758 == 0) {
        nlSetCommonTextureOffset(940);
        spriteFree(D_0c13ffe4, D_0c099ab0);
    } else {
        switch (D_0c2a2758) {
        case 2:
            nlSetCommonTextureOffset(1040);
            spriteFree(D_0c140614, D_0c098bd4);
            nlSetCommonTextureOffset(1190);
            spriteFree(D_0c140884, D_0c098e04);
            break;
        case 3:
            nlSetCommonTextureOffset(1040);
            spriteFree(D_0c140614, D_0c098bd4);
            nlSetCommonTextureOffset(1140);
            spriteFree(D_0c140624, D_0c098e04);
            break;
        case 4:
            nlSetCommonTextureOffset(1040);
            spriteFree(D_0c140614, D_0c099ab0);
            nlSetCommonTextureOffset(1240);
            spriteFree(D_0c140ae4, D_0c098e04);
            break;
        case 1:
        default:
            nlSetCommonTextureOffset(1040);
            spriteFree(D_0c140494, D_0c099ab0);
            break;
        }
    }
}

void gdc_SpriteSetInit(void)
{
    int *names;

    nlSetPaletteData(0, D_0c097e64, 256);
    nlSetPaletteData(256, D_0c098024, 256);
    nlSetPaletteData(512, D_0c098224, 256);
    nlSetPaletteData(768, D_0c097fe4, 16);
    nlSetPaletteData(784, D_0c098004, 16);
    nlSetPaletteData(800, D_0c0983c4, 16);
    nlSetPaletteData(816, D_0c0983e4, 16);
    nlSetPaletteData(832, D_0c098404, 16);
    nlSetCommonTextureOffset(0);
    gdc_FileLoad(LOAD_BUF, D_0c09b738, 0);
    spriteLoad(D_0c13d504, D_0c098424);
    if (D_0c2a2758 == 0) {
        nlSetCommonTextureOffset(165);
        gdc_FileLoad(LOAD_BUF, D_0c09b748, 0);
        spriteLoad(D_0c13dc04, D_0c099998);
    } else {
        nlSetCommonTextureOffset(190);
        gdc_FileLoad(LOAD_BUF, D_0c09b754, 0);
        spriteLoad(D_0c13dc94, D_0c099998);
        switch (D_0c2a2758) {
        case 2:
            nlSetCommonTextureOffset(220);
            gdc_FileLoad(LOAD_BUF, D_0c09b760, 0);
            spriteLoad(D_0c13dd54, D_0c098e04);
            break;
        case 3:
            nlSetCommonTextureOffset(215);
            gdc_FileLoad(LOAD_BUF, D_0c09b76c, 0);
            spriteLoad(D_0c13dd04, D_0c098e04);
            break;
        case 4:
            nlSetCommonTextureOffset(225);
            gdc_FileLoad(LOAD_BUF, D_0c09b778, 0);
            spriteLoad(D_0c13dda4, D_0c098e04);
            break;
        default:
            break;
        }
    }
    nlSetCommonTextureOffset(670);
    gdc_FileLoad(LOAD_BUF, D_0c09b784, 0);
    spriteLoad(D_0c13f154, D_0c09875c);
    if (D_0c2a2758 == 0) {
        nlSetCommonTextureOffset(940);
        gdc_FileLoad(LOAD_BUF, D_0c09b794, 0);
        spriteLoad(D_0c13ffe4, D_0c099ab0);
    } else {
        switch (D_0c2a2758) {
        case 2:
            nlSetCommonTextureOffset(1040);
            gdc_FileLoad(LOAD_BUF, D_0c09b7a0, 0);
            spriteLoad(D_0c140614, D_0c099ab0);
            nlSetCommonTextureOffset(1190);
            gdc_FileLoad(LOAD_BUF, D_0c09b7ac, 0);
            spriteLoad(D_0c140884, D_0c098e04);
            break;
        case 3:
            nlSetCommonTextureOffset(1040);
            gdc_FileLoad(LOAD_BUF, D_0c09b7a0, 0);
            spriteLoad(D_0c140614, names = D_0c099ab0);
            nlSetCommonTextureOffset(1140);
            gdc_FileLoad(LOAD_BUF, D_0c09b7b8, 0);
            spriteLoad(D_0c140624, names);
            break;
        case 4:
            nlSetCommonTextureOffset(1040);
            gdc_FileLoad(LOAD_BUF, D_0c09b7a0, 0);
            spriteLoad(D_0c140614, D_0c099ab0);
            nlSetCommonTextureOffset(1240);
            gdc_FileLoad(LOAD_BUF, D_0c09b7c4, 0);
            spriteLoad(D_0c140ae4, D_0c098e04);
            break;
        case 1:
        default:
            nlSetCommonTextureOffset(1040);
            gdc_FileLoad(LOAD_BUF, D_0c09b7a0, 0);
            spriteLoad(D_0c140494, D_0c099ab0);
            break;
        }
    }
    nlSetCommonTextureOffset(0);
    D_0c26e9c8 = 2;
}

void gdc_SpriteSetMenu(void)
{
    if (D_0c26e9c8 == 2 || D_0c26e9c8 == 5) return;
    gdc_CourseTexFree();
    if (D_0c26e9c8 == 3) {
        nlSetCommonTextureOffset(280);
        spriteFree(D_0c13de04, D_0c099354);
        if (D_0c2a2758 == 0) {
            nlSetCommonTextureOffset(610);
            spriteFree(D_0c13f064, D_0c098f1c);
        } else {
            nlSetCommonTextureOffset(620);
            spriteFree(D_0c13f0f4, D_0c098f1c);
        }
        nlSetCommonTextureOffset(1290);
        spriteFreeAt(D_0c141014, D_0c098f1c, D_0c10bf94[D_0c173d80 & 7] - 1290);
    }
    if (D_0c26e9c8 == 1) {
        nlSetCommonTextureOffset(265);
        spriteFree(D_0c140d74, 0);
    }
    nlSetCommonTextureOffset(670);
    gdc_FileLoad(LOAD_BUF, D_0c09b784, 0);
    spriteLoad(D_0c13f154, D_0c09875c);
    if (D_0c2a2758 == 0) {
        nlSetCommonTextureOffset(940);
        gdc_FileLoad(LOAD_BUF, D_0c09b794, 0);
        spriteLoad(D_0c13ffe4, D_0c099ab0);
    } else {
        switch (D_0c2a2758) {
        case 2:
            nlSetCommonTextureOffset(1040);
            gdc_FileLoad(LOAD_BUF, D_0c09b7a0, 0);
            spriteLoad(D_0c140614, D_0c099ab0);
            nlSetCommonTextureOffset(1190);
            gdc_FileLoad(LOAD_BUF, D_0c09b7ac, 0);
            spriteLoad(D_0c140884, D_0c098e04);
            break;
        case 3:
            nlSetCommonTextureOffset(1040);
            gdc_FileLoad(LOAD_BUF, D_0c09b7a0, 0);
            spriteLoad(D_0c140614, D_0c099ab0);
            nlSetCommonTextureOffset(1140);
            gdc_FileLoad(LOAD_BUF, D_0c09b7b8, 0);
            spriteLoad(D_0c140624, D_0c098e04);
            break;
        case 4:
            nlSetCommonTextureOffset(1040);
            gdc_FileLoad(LOAD_BUF, D_0c09b7a0, 0);
            spriteLoad(D_0c140614, D_0c099ab0);
            nlSetCommonTextureOffset(1240);
            gdc_FileLoad(LOAD_BUF, D_0c09b7c4, 0);
            spriteLoad(D_0c140ae4, D_0c098e04);
            break;
        case 1:
        default:
            nlSetCommonTextureOffset(1040);
            gdc_FileLoad(LOAD_BUF, D_0c09b7a0, 0);
            spriteLoad(D_0c140494, D_0c099ab0);
            break;
        }
    }
    nlSetCommonTextureOffset(0);
    D_0c26e9c8 = 2;
    D_0c11c328 = 3;
}

void gdc_SpriteSetGame(void)
{
    if (D_0c26e9c8 == 3) return;
    if (D_0c26e9c8 == 5) {
        gdc_CourseTexFree();
        nlSetCommonTextureOffset(630);
        spriteFree(D_0c140d34, 0);
    }
    gdc_SpriteFreeMenu();
    nlSetCommonTextureOffset(280);
    gdc_FileLoad(LOAD_BUF, D_0c09b7d0, 0);
    spriteLoad(D_0c13de04, D_0c099354);
    if (D_0c2a2758 == 0) {
        nlSetCommonTextureOffset(610);
        gdc_FileLoad(LOAD_BUF, D_0c09b7e0, 0);
        spriteLoad(D_0c13f064, D_0c098f1c);
    } else {
        nlSetCommonTextureOffset(620);
        gdc_FileLoad(LOAD_BUF, D_0c09b7ec, 0);
        spriteLoad(D_0c13f0f4, D_0c098f1c);
    }
    nlSetCommonTextureOffset(1290);
    gdc_FileLoad(LOAD_BUF, D_0c09b7f8, 0);
    spriteLoadAt(D_0c141014, D_0c098f1c, D_0c10bf94[D_0c173d80 & 7] - 1290);
    nlSetCommonTextureOffset(0);
    D_0c26e9c8 = 3;
    D_0c11c328 = 3;
}

void gdc_SpriteFreeMBox(void)
{
    if (D_0c26e9c8 == 5) {
        gdc_CourseTexFree();
        nlSetCommonTextureOffset(630);
        spriteFree(D_0c140d34, 0);
        D_0c26e9c8 = 2;
    }
}

void gdc_SpriteSetMode4(void)
{
    if (D_0c26e9c8 == 4) return;
    gdc_SpriteFreeMenu();
    nlSetCommonTextureOffset(630);
    gdc_FileLoad(LOAD_BUF, D_0c09b804, 0);
    spriteLoad(D_0c140d34, D_0c099ab0);
    nlSetCommonTextureOffset(0);
    D_0c26e9c8 = 4;
    D_0c11c328 = 3;
}

void gdc_SpriteSetMBox(void)
{
    if (D_0c26e9c8 != 5) {
        nlSetCommonTextureOffset(630);
        gdc_FileLoad(LOAD_BUF, D_0c09b804, 0);
        spriteLoad(D_0c140d34, D_0c099ab0);
        nlSetCommonTextureOffset(0);
        D_0c26e9c8 = 5;
        D_0c11c328 = 3;
    }
}

void gdc_SpriteSetAdv(void)
{
    if (D_0c26e9c8 == 1) return;
    if (D_0c26e9c8 == 2) gdc_SpriteFreeMenu();
    if (D_0c26e9c8 == 3) {
        gdc_CourseTexFree();
        nlSetCommonTextureOffset(280);
        spriteFree(D_0c13de04, D_0c099354);
        if (D_0c2a2758 == 0) {
            nlSetCommonTextureOffset(610);
            spriteFree(D_0c13f064, D_0c098f1c);
        } else {
            nlSetCommonTextureOffset(620);
            spriteFree(D_0c13f0f4, D_0c098f1c);
        }
    }
    if (D_0c26e9c8 == 5) {
        gdc_CourseTexFree();
        nlSetCommonTextureOffset(630);
        spriteFree(D_0c140d34, 0);
        gdc_SpriteFreeMenu();
    }
    nlSetCommonTextureOffset(265);
    gdc_FileLoad(LOAD_BUF, D_0c09b810, 0);
    spriteLoad(D_0c140d74, 0);
    nlSetCommonTextureOffset(0);
    D_0c26e9c8 = 1;
    D_0c11c328 = 3;
}

void InitAdvLogoSprite(void)
{
    SPR *s = &D_0c26e9cc;

    s->z = 1.0f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->ang = 0;
    s->flag = 10;
    s->f2c = 1.0f;
    s->i30 = 2;
    s->sx = s->sy = 1.0f;
    nlSetBackColor(0xffbfbfbf, 0xffbfbfbf, 0xffbfbfbf);
}
