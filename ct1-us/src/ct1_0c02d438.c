/* @unit 0C02D438-0C02DDF4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02D438-0C02DDF4: files and sound streams from the disc: loading a file, music and voices, the disc error message
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct {
    int no;                     /* 00 */
    float x, y, z;              /* 04 */
    float sx, sy;               /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int ang;                    /* 28 */
    float f2c;                  /* 2C */
    int i30, flag;              /* 30 */
} SPR;
typedef struct { int w; } ADXT;
typedef struct { int w; } ADXF;

extern int D_0c1ebf28, D_0c1ebf54, D_0c1ebf58, D_0c29eec8, D_0c29eeb8;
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
void D_0c07d018(SPR *spr);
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
