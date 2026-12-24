/* @unit 0C03FF20-0C0402BC -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C03FF20-0C0402BC: going back to the title, Crazy Box flags, looking for the memory card, system settings.
 * Part of Sega's menu file (from 0C03A490 or before to 0C04118C). SHC never keeps the address of a function of the same file in a
 * register; SetWindow is outside this unit, so callWarnning has #pragma noregalloc until the whole file can be linked. */

typedef struct MENUNODE {               /* row 0: drawing function and number of items; then one row for each item */
    struct MENUNODE *next;
    void (*func)(int on, int no);
} MENUNODE;
typedef struct { int depth, pos[4], state; MENUNODE *node; } CURSOR;
typedef struct { unsigned int score; int time; char kind, no; short pad; } RANK;                 /* 12 bytes */
typedef struct {
    char mark[4];
    int box;                    /* Crazy Box courses done */
    RANK normal[4][10];         /* 008 */
    RANK rule[4][10];           /* 1E8 */
    RANK mini[16][5];           /* 3C8 */
} PLAYER;                       /* 1928 bytes */
typedef struct { unsigned short year; unsigned char month, day, hour, minute, second, week; } BUS_TIME;
typedef struct { char start[10]; BUS_TIME time; short rest; } BUS_FILEINFO;

extern CURSOR D_0c29eee0[2];
extern int D_0c1ebf30;
extern int D_0c1ebf54;
extern int D_0c1ebf58;
extern int D_0c1ec050;
extern int CourseMode;
extern int MiniGame_No;
extern PLAYER D_0c288200[4];
extern BUS_TIME D_0c28a7a0;
extern int D_0c29eec0;                /* drive */
extern int D_0c29eec4;                /* sound mode */
extern int D_0c29eec8;                /* language */
extern int D_0c29ef24;                /* state of the memory card */
extern int D_0c29ef28;
extern int D_0c29ef30;                /* mode and step to go back to */
extern int D_0c29ef34;                /* mode and step to go back to */
extern char D_0c0a0edc[];

int memcmp(void *a, void *b, int n);
void pfSetZ(float z);
void Voice_Clear(void);
void Sound_Init(void);
void gdc_StopStreamVoiceAll(void);
void gdc_StopStreamSongAll(void);
void SetWindow(int no);
void SetScreen(int no);
int *pdGetPeripheralInfo(int port);
int buIsReady(int drive);
int buStat(int drive);
int buGetFileInfo(int drive, char *name, BUS_FILEINFO *info);
int syCfgGetSoundMode(int *mode);
int syCfgGetLanguage(int *lang);
void PutVM_Message(int color, float x, float y, int no, PLAYER *p);

int padPortAConnected(void);
void callGoBackAdvertise(void);

#pragma noregalloc(callWarnning)
void callWarnning(int no)
{
    SetWindow(0);
    switch (no) {
    case -255: SetWindow(7); break;
    case -252: SetWindow(8); break;
    default: SetWindow(6);
    }
}

void callGoBackAdvertise(void)
{
    CURSOR *p = &D_0c29eee0[0];

    D_0c1ebf54 = 0;
    D_0c1ebf58 = 8;
    p->depth = 0;
    p->pos[p->depth] = 0;
    SetScreen(0);
    SetWindow(0);
    Voice_Clear();
    gdc_StopStreamVoiceAll();
    gdc_StopStreamSongAll();
    Sound_Init();
    pfSetZ(0.1f);
    CourseMode = MiniGame_No = D_0c1ebf30 = 0;
}

int CheckBoxFlag(int no)
{
    int i, done, off = 0xf888;

    done = D_0c288200[no].box & 0xffff;
    for (i = 0; i < 4; i++) {
        if ((done & (7 << (i * 4))) == (7 << (i * 4))) off &= ~(8 << (i * 4));
    }
    for (i = 0; i < 4; i++) {
        if ((done & (0x111 << i)) == (0x111 << i)) off &= ~(0x1000 << i);
    }
    if ((done & 0x7fff) == 0x7fff) off &= ~0x8000;
    else off |= 0x8000;
    return off;
}

int padPortAConnected(void)
{
    int *p = pdGetPeripheralInfo(0);

    if (*p == 0) return 0;
    return 1;
}

void CheckSetDrive(int drive, int op)
{
    if (D_0c29ef24 != 3 || drive == D_0c29eec0 || buIsReady(D_0c29eec0) != 1)
        D_0c29ef28 = op == 2 ? 32 : 32;
}

void CheckDrive(void)
{
    BUS_FILEINFO info;
    int i, r, found = -1;

    if (D_0c29ef28 > 0) {
        if (--D_0c29ef28 != 0) return;
        D_0c29ef24 = 1;
    }
    if (D_0c29ef24 == 1) {
        for (i = 0; i <= 7; i++) {
            if (buIsReady(i) == 1) {
                if (found == -1) found = i;
                while (buStat(i) == -1) ;
                r = buGetFileInfo(i, D_0c0a0edc, &info);
                if (r == 0) {
                    if (memcmp(&info.time, &D_0c28a7a0, 8) == 0) {
                        found = i;
                        break;
                    }
                }
            }
        }
        if (found != -1) {
            if (D_0c29eec0 != found) D_0c29ef24 = 1;
            D_0c29eec0 = found;
        }
    }
}

void PutVMSMessage(void)
{
    if ((D_0c29ef30 != 0 || D_0c29ef34 != 0) &&
        ((D_0c29ef24 != 0 && buIsReady(D_0c29eec0) == 0) || padPortAConnected() == 0) &&
        (D_0c1ebf54 != 0 || (D_0c1ebf58 & ~1)) && (D_0c1ec050 & 32))
        PutVM_Message(32, 138.0f, 414.0f, 14, 0);
}

int pdVibIsReady(int port);
int D_0c0401f0(void)
{
    return pdVibIsReady(2) == 1 ? 1 : 0;
}

void sysCfgRead(void)
{
    int n;

    if (syCfgGetSoundMode(&D_0c29eec4) != 0) D_0c29eec4 = 0;
    if (syCfgGetLanguage(&D_0c29eec8) != 0) D_0c29eec8 = 0;
    else {
        n = D_0c29eec8;
        if (n == 0) D_0c29eec8 = 0;
        else if (n == 1) D_0c29eec8 = 1;
        else D_0c29eec8 = 2;
    }
}

int GetNowLanguage(void)
{
    int n;
    int m = n = D_0c29eec8;

    if (n == 2) m = 1;
    return m;
}
