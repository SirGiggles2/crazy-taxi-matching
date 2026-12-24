/* @unit 0C03FA58-0C04118C @data 0C0A0FB4-0C0A0FB6 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C03FA58-0C04118C: the menu mode: set-up, menu tree, going back, memory card, system settings, name entry,
 * records and rankings, secret flags, pause */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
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
typedef struct { unsigned char secret; char c1[13]; unsigned char num; char cf; PLAYER player[4]; } SAVE;
typedef struct { int hold, push; char c08[35]; unsigned char type; char c2c[8]; } PAD;
typedef struct { int push, rep, trig; } MENUPAD;
typedef struct { unsigned short year; unsigned char month, day, hour, minute, second, week; int count; } SYS_RTC_DATE;
typedef struct { unsigned short year; unsigned char month, day, hour, minute, second, week; } BUS_TIME;
typedef struct { char start[10]; BUS_TIME time; short rest; } BUS_FILEINFO;

extern CURSOR D_0c29eee0[2];
extern int D_0c1ebf30, D_0c1ebf54, D_0c1ebf58, D_0c1ec050, D_0c1ec054, D_0c1ec060;
extern int CourseMode, MiniGame_No;
extern PAD D_0c1ebf6c[];
extern char D_0c177768[];               /* heap */
extern char *D_0c177764;
extern int D_0c177208;
extern int D_0c17720c;
extern int D_0c2a2b10;
extern SAVE D_0c2881f0;                 /* save data */
extern unsigned char D_0c2881f5;        /* volume of the sound effects */
extern PLAYER D_0c288200[4];
extern BUS_TIME D_0c28a7a0;
extern int D_0c29eeb8, D_0c29eebc;      /* pause: now, one frame ago */
extern int D_0c29eec0;                  /* drive */
extern int D_0c29eec4;                  /* sound mode */
extern int D_0c29eec8;                  /* language */
extern int D_0c29eecc;                  /* player */
extern int D_0c29eed0;
extern MENUPAD D_0c29eed4;
extern int D_0c29eed8, D_0c29eedc;
extern void *D_0c29ef18;                /* open window */
extern int D_0c29ef1c;
extern int D_0c29ef24;                  /* state of the memory card */
extern int D_0c29ef28;
extern int D_0c29ef2c;
extern int D_0c29ef30, D_0c29ef34;      /* mode and step to go back to */
extern int D_0c29ef3c;                  /* secrets to announce */
extern char D_0c29ef40[];
extern int D_0c29ef44;
extern int D_0c29ef48;
extern int D_0c29ef4c;
extern char D_0c29ef50[];               /* name */
extern int D_0c29ef58;                  /* letter */
extern int D_0c29ef5c;
extern PLAYER D_0c29ef60;               /* records of all players */
extern SPR D_0c29f75c;
extern float D_0c29f794;
extern int D_0c29f798, D_0c29f79c;
extern int D_0c29f7a0;
extern int D_0c0ee320;
extern int D_0c0ee324;
extern int D_0c0ee328[];
extern int D_0c0ee5a4;
extern int D_0c09d118[16][3];
extern int D_0c09d358[];
extern MENUNODE D_0c09d560[];
extern int D_0c0a0e78[];
extern char D_0c0a0edc[];
extern int D_0c0a0fb8[];
extern void (*D_0c0a0fc8[])(void);

int abs(int x);
void *memset(void *p, int c, int n);
void *memmove(void *to, void *from, int n);
int memcmp(void *a, void *b, int n);
void nlInitHeapMemory(char *p, int size);
void nlInitEvent(void);
void nlSetBackColor(int r, int g, int b);
void nlsndSystemControl(int port, int cmd, int val);
void nlsndSeqRequest(int no);
void nlRenderTextureBegin(int n);
void nlRenderTextureEnd(void);
void pfSetZ(float z);
void pfSetAspectRatio(float ratio);
void pfOffsetOff(void);
void Voice_Clear(void);
void Voice_ShutUp(int ch);
void Voice_Request(int *voice, int ch, int vol, int pan);
void Sound_Init(void);
void gdc_StopStreamVoiceAll(void);
void gdc_StopStreamSongAll(void);
void gdc_PlayStreamSong(int no);
void gdc_VolStreamSong(int vol);
void gdc_SpriteSetMenu(void);
void adxStartAfs2(int ch, int no);
void Init_Adv_Sprite(void);
void Init_Window_Sprite(int no);
void LightEffect(int on);
void SetWindow(int no);
void NextWindow(int no);
void ExecWindow(void);
void SetScreen(int no);
void ExecScreen(void);
void menuReadPad(int port);
void menuSpriteAttrInit(SPR *s);
void menuPutBackground(void);
void CopyBackupBuffer(void);
int CompBackupBuffer(void);
void saveBufferInit(PLAYER *p);
int *pdGetPeripheralInfo(int port);
int buIsReady(int drive);
int buStat(int drive);
int buGetFileInfo(int drive, char *name, BUS_FILEINFO *info);
int syCfgGetSoundMode(int *mode);
int syCfgGetLanguage(int *lang);
void syRtcGetDate(SYS_RTC_DATE *date);
void PutVM_Message(int color, float x, float y, int no, PLAYER *p);
void PutStringFixPfont(int color, float x, float y, char *s, float w, float h);
void putString(int color, float x, float y, float size, char *text);
extern int D_0c03a65c;                  /* the code of putString. Sega had it in this source file, so SHC loads its address at each call */
#define PUT_STRING ((void (*)(int, float, float, float, char *))&D_0c03a65c)
int char2num(char c);
int num2char(int n);
void ndPuru2Reset(int port);
void usr_gd_err_func(int a, int b);
void End_LoadSave(int no);
void LCDAccessOK(void);
void DO_NOT_LCDAccess(void);
void MotionBlurOff(void);
void SetMotionBlurColor(float r, float g, float b);
void PutRenderTexture(int no);
void TitleWaitSet(int on);

void AnnounceSecretFlag(int on);
void SetMenuClass(int no);
void EditEntryName(int on);
void SetTotalRecords(void);
int GetMenuMode(int no);
int padPortAConnected(void);
void callGoBackAdvertise(void);

void menuModeInit(void)
{
    int n;

    D_0c177764 = D_0c177768;
    nlInitHeapMemory(D_0c177764, 0x30000);
    nlInitEvent();
    Voice_Clear();
    gdc_StopStreamVoiceAll();
    gdc_StopStreamSongAll();
    Sound_Init();
    gdc_SpriteSetMenu();
    Init_Adv_Sprite();
    Init_Window_Sprite(4);
    D_0c1ec054 = 17;
    nlSetBackColor(0xffffc500, 0xffffc500, 0xffffc500);
    LightEffect(0);
    D_0c29eee0[0].state = 2;
    D_0c29f798 = D_0c29f79c = 640;
    D_0c0ee320 = 0;
    D_0c0ee324 = 0;
    if (D_0c29ef18 == D_0c09d358) SetWindow(0);
    menuReadPad(0);
    menuSpriteAttrInit(&D_0c29f75c);
    if (D_0c29eeb8 == 0 && (D_0c29ef30 != 0 || D_0c29ef34 != 0)) {
        gdc_PlayStreamSong(0);
        gdc_VolStreamSong(127);
    }
    if (D_0c29ef30 == 0) {
        n = D_0c29ef34;
        if (n == 7 || n == 9) adxStartAfs2(0, 672);
    }
    if (D_0c29ef1c == 0) AnnounceSecretFlag(1);
    D_0c1ebf58++;
}

void menuDrawTree(void)
{
    CURSOR *p = &D_0c29eee0[0];
    int i;
    void (*func)(int, int);
    void (*all)(void);

    D_0c29f794 = 1.0f;
    p->node = D_0c09d560;
    for (i = 0; i < p->depth; i++)
        p->node = p->node[p->pos[i] + 1].next;
    for (i = 0; i < (int)p->node->func; i++) {
        func = p->node[i + 1].func;
        if (func != 0) {
            if (i != p->pos[p->depth]) func(0, i);
            else func(1, i);
        }
    }
    all = (void (*)(void))p->node->next;
    if (all != 0) all();
}

void callPause(void)
{
    D_0c29ef30 = D_0c1ebf54;
    D_0c29ef34 = D_0c1ebf58;
    Voice_Clear();
    gdc_StopStreamVoiceAll();
    Sound_Init();
    SetWindow(1);
}

void callTryAgain(void)
{
    D_0c29ef30 = D_0c1ebf54;
    D_0c29ef34 = D_0c1ebf58;
    Voice_Clear();
    gdc_StopStreamVoiceAll();
    gdc_StopStreamSongAll();
    Sound_Init();
    SetWindow(2);
    D_0c0ee328[0] = 629;
    Voice_Request(D_0c0ee328, 0, 127, 0);
}

void callRecordEntry(void)
{
    if (D_0c17720c == 1) return;
    D_0c29ef30 = D_0c1ebf54;
    D_0c29ef34 = D_0c1ebf58;
    if (D_0c1ebf54 != 3) {
    D_0c1ebf54 = 3;
    D_0c1ebf58 = 0;
    SetMenuClass(0);
    }
    SetScreen(6);
    SetWindow(10);
}

void callNameEntry(void)
{
    D_0c29ef30 = D_0c1ebf54;
    D_0c29ef34 = D_0c1ebf58;
    if (D_0c1ebf54 != 3) {
        D_0c1ebf54 = 3;
        D_0c1ebf58 = 0;
    }
    SetScreen(6);
    SetWindow(13);
    EditEntryName(0);
    nlsndSeqRequest(0x605a9);
}

void callNameDelete(void)
{
    D_0c29ef30 = D_0c1ebf54;
    D_0c29ef34 = D_0c1ebf58;
    if (D_0c1ebf54 != 3) {
        D_0c1ebf54 = 3;
        D_0c1ebf58 = 0;
    }
    SetScreen(6);
    SetWindow(12);
    nlsndSeqRequest(0x605a9);
}

void callBoxAdvice(void)
{
    D_0c29ef30 = D_0c1ebf54;
    D_0c29ef34 = D_0c1ebf58;
    if (D_0c1ebf54 != 3) {
        D_0c1ebf54 = 3;
        D_0c1ebf58 = 0;
    }
    SetScreen(6);
    SetWindow(15);
    D_0c29f7a0 = (D_0c29f7a0 + 1) % 3;
    D_0c0ee328[0] = D_0c0a0e78[D_0c29f7a0];
    Voice_Request(D_0c0ee328, 0, 127, 0);
}

void callLoadData(int on)
{
    D_0c29ef2c = 0;
    if (on == 0 && D_0c29ef24 == 0) D_0c29ef24 = 1;
    if (D_0c29ef24 != 0) {
        D_0c29ef30 = D_0c1ebf54;
        D_0c29ef34 = D_0c1ebf58;
        if (D_0c1ebf54 != 3) {
            D_0c1ebf54 = 3;
            D_0c1ebf58 = 0;
        }
        SetWindow(4);
    }
}

void callSaveData(int no)
{
    D_0c29ef2c = 1;
    if (no == 0 && D_0c29ef24 == 0) D_0c29ef24 = 1;
    D_0c29ef30 = D_0c1ebf54;
    D_0c29ef34 = D_0c1ebf58;
    if (D_0c1ebf54 != 3) {
        D_0c1ebf54 = 3;
        D_0c1ebf58 = 0;
    }
    SetTotalRecords();
    if (D_0c29ef24 == 0) {
        CopyBackupBuffer();
        return;
    }
    if (no != 0 && CompBackupBuffer() != 1) {
        SetWindow(0);
        return;
    }
    SetWindow(5);
}

/* SetWindow (0C03A9D0) is in the same Sega source file, which starts at 0C03A490 or before; until that front part is joined, the pragma
 * stops SHC from keeping its address in a register. */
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

void SetAudio(void)
{
    if (D_0c29eec4 == 1) nlsndSystemControl(0, 0x900a0, 0);
    else nlsndSystemControl(0, 0x800a0, 0);
}

void SetSEvolume(void)
{
    nlsndSystemControl(8, 0x10a0, (signed char)(D_0c2881f5 / 8.0f * 117.0f));
}

int CheckSoftReset(void)
{
    int on = 0;

    if (D_0c29ef24 != 0 && buStat(D_0c29eec0) != 0) return;
    switch (D_0c1ebf6c[0].type) {
    case 1: D_0c29ef44 = 1; break;
    case 0:
    case 2:
    default: D_0c29ef44 = 0; break;
    }
    if (D_0c29ef44 == 1) {
        if ((D_0c1ebf6c[0].hold & 6) == 6) on = 1;
    } else {
        if ((D_0c1ebf6c[0].hold & 0x606) == 0x606) on = 1;
    }
    if (((D_0c1ebf6c[0].push & 8) || (D_0c1ebf6c[0].hold & 8)) && on == 1) {
        if (D_0c0ee5a4 == 0) {
            ndPuru2Reset(2);
            if (D_0c1ebf54 == 0 || D_0c1ebf54 == 2 || (D_0c29ef30 == 0 && D_0c29ef34 == 0)) usr_gd_err_func(0, -23);
            else callGoBackAdvertise();
            Voice_Clear();
            gdc_StopStreamVoiceAll();
            gdc_StopStreamSongAll();
            Sound_Init();
            D_0c2a2b10 = 0;
            AnnounceSecretFlag(0);
            End_LoadSave(0);
            End_LoadSave(1);
            LCDAccessOK();
            pfOffsetOff();
            D_0c0ee5a4 = 1;
            return 1;
        }
    } else {
        D_0c0ee5a4 = 0;
    }
    return 0;
}

void EditEntryName(int on)
{
    int i;
    float x;

    if (on == 0) {
        D_0c29ef58 = 0;
        D_0c29ef5c = 0;
        D_0c29ef50[0] = 'A';
        D_0c29ef50[1] = 'A';
        D_0c29ef50[2] = 'A';
        D_0c29ef50[3] = 0;
        return;
    }
    if ((D_0c29eed4.push & 32) || (D_0c29eed4.trig == 0 && (D_0c29eed4.rep & 32))) {
        if (--D_0c29ef58 < 0) D_0c29ef58 = 2;
        D_0c29ef5c = char2num(D_0c29ef50[D_0c29ef58]);
        nlsndSeqRequest(0x804a9);
    }
    if ((D_0c29eed4.push & 64) || (D_0c29eed4.trig == 0 && (D_0c29eed4.rep & 64))) {
        if (++D_0c29ef58 >= 3) D_0c29ef58 = 0;
        D_0c29ef5c = char2num(D_0c29ef50[D_0c29ef58]);
        nlsndSeqRequest(0x804a9);
    }
    if ((D_0c29eed4.push & 8) || (D_0c29eed4.trig == 0 && (D_0c29eed4.rep & 8))) {
        if (++D_0c29ef5c > 42) D_0c29ef5c = 0;
        nlsndSeqRequest(0x504a9);
    } else if ((D_0c29eed4.push & 16) || (D_0c29eed4.trig == 0 && (D_0c29eed4.rep & 16))) {
        if (--D_0c29ef5c < 0) D_0c29ef5c = 42;
        nlsndSeqRequest(0x504a9);
    }
    D_0c29ef50[D_0c29ef58] = num2char(D_0c29ef5c);
    PutVM_Message(32, 235.0f, 208.0f, 19, 0);
    PutStringFixPfont(38, 320.0f, 260.0f, D_0c29ef50, 32.0f, 1.0f);
    for (i = 0; i < 3; i++) {
        x = (i - 1) * 32 + 320;
        if (i == D_0c29ef58) {
            if (D_0c1ec050 & 16) PUT_STRING(70, x, 276.0f, 1.0f, "-");
        } else {
            PUT_STRING(38, x, 276.0f, 1.0f, "-");
        }
    }
}

int InsertRankRecord(int up, RANK *r, RANK *table, int num)
{
    int i, n = 0;

    for (i = num - 1; i >= 0; i--) {
        if (up > 0) {
            if (r->score > table[i].score || (r->score == table[i].score && r->time < table[i].time) || table[i].score == -1) {
                if (i < num - 1) table[i + 1] = table[i];
                n++;
            } else break;
        } else {
            if (r->score < table[i].score || (r->score == table[i].score && r->time < table[i].time) || table[i].score == -1) {
                if (i < num - 1) table[i + 1] = table[i];
                n++;
            } else break;
        }
    }
    if (n != 0) {
        table[i + 1] = *r;
        return i + 1;
    }
    return -1;
}

void SetTotalRecords(void)
{
    RANK r;
    RANK work[20];
    RANK *q;
    int i, j, k, l, up;

    for (i = 0; i < 4; i++) {
        memset(D_0c29ef60.normal[i], -1, sizeof(D_0c29ef60.normal[i]));
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 10; k++) {
                r = D_0c2881f0.player[j].normal[i][k];
                if (r.score == -1) break;
                r.no = j;
                InsertRankRecord(1, &r, D_0c29ef60.normal[i], 10);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        memset(D_0c29ef60.rule[i], -1, sizeof(D_0c29ef60.rule[i]));
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 10; k++) {
                r = D_0c2881f0.player[j].rule[i][k];
                if (r.score == -1) break;
                r.no = j;
                InsertRankRecord(1, &r, D_0c29ef60.rule[i], 10);
            }
        }
    }
    for (i = 0; i < 16; i++) {
        memset(D_0c29ef60.mini[i], -1, sizeof(D_0c29ef60.mini[i]));
        memset(work, -1, sizeof(work));
        for (k = 0; k < 3; k++) work[k].score = D_0c09d118[i][k];
        switch (i) {
        default:
        case 0: case 4: case 12:
            up = 1;
            break;
        case 1: case 2: case 3: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 13: case 14: case 15:
            up = -1;
            break;
        }
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 5; k++) {
                r = D_0c2881f0.player[j].mini[i][k];
                if (r.score == -1) break;
                r.no = j;
                InsertRankRecord(up, &r, work, 20);
            }
        }
        memmove(D_0c29ef60.mini[i], work, sizeof(D_0c29ef60.mini[i]));
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 5; k++) {
                q = &D_0c2881f0.player[j].mini[i][k];
                q->no = -1;
                if (q->score == -1) break;
                for (l = 0; l < 20; l++) {
                    if (q->score == work[l].score) {
                        q->no = l + 1;
                        break;
                    }
                }
            }
        }
    }
}

int SeachRankTotal(int no, int mode, int rank)
{
    RANK *r, *table;
    int i, num, m;

    if (no >= 0 && rank >= 0) {
        if (mode == 0) {
            m = GetMenuMode(1);
            r = &D_0c2881f0.player[no].normal[m][rank];
            table = D_0c29ef60.normal[m];
            num = 10;
        } else if (mode == 1) {
            m = GetMenuMode(1);
            r = &D_0c2881f0.player[no].rule[m][rank];
            table = D_0c29ef60.rule[m];
            num = 10;
        } else {
            mode -= 2;
            r = &D_0c2881f0.player[no].mini[mode][rank];
            table = D_0c29ef60.mini[mode];
            num = 5;
        }
        for (i = 0; i < num; i++)
            if (r->score == table[i].score && r->time == table[i].time && no == table[i].no) return i;
    }
    return -1;
}

int CheckRanking(int *score)
{
    RANK r;
    SYS_RTC_DATE date;
    PLAYER *p = &D_0c288200[D_0c29eecc];
    CURSOR *c = &D_0c29eee0[0];
    int n;

    syRtcGetDate(&date);
    r.no = -1;
    r.score = *score;
    r.kind = D_0c177208;
    r.time = abs(date.year - 1958) << 24 | date.month << 20 | date.day << 15 | date.hour << 10 | date.minute << 4 | date.second >> 2;
    switch (c->pos[0]) {
    default:
    case 0:
        r.no = D_0c1ec060;
        n = InsertRankRecord(1, &r, p->normal[c->pos[1]], 10);
        break;
    case 1:
        r.no = D_0c1ec060;
        n = InsertRankRecord(1, &r, p->rule[c->pos[1]], 10);
        break;
    case 2:
        switch (c->pos[1] - 2) {
        default:
        case 0: case 4: case 12:
            n = InsertRankRecord(1, &r, p->mini[c->pos[1] - 2], 5);
            break;
        case 1: case 2: case 3: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 13: case 14: case 15:
            n = InsertRankRecord(-1, &r, p->mini[c->pos[1] - 2], 5);
            break;
        }
        if (n >= 0) p->box |= 1 << (c->pos[1] - 2);
        break;
    }
    return n;
}

void AnnounceSecretFlag(int on)
{
    int i, m;

    if (on == 0) {
        D_0c29ef3c = 0;
        return;
    }
    if (D_0c29ef3c & 1) {
        SetWindow(16);
        D_0c29ef3c &= ~1;
    } else {
        for (i = 0; i < 4; i++) {
            m = 2 << i;
            if (D_0c29ef3c & m) {
                Voice_ShutUp(0);
                D_0c0ee328[0] = D_0c0a0fb8[i];
                Voice_Request(D_0c0ee328, 0, 127, 0);
                D_0c29ef3c &= ~m;
            }
        }
        if (D_0c29ef3c & 32) {
            Voice_ShutUp(0);
            D_0c0ee328[0] = 161;
            Voice_Request(D_0c0ee328, 0, 127, 0);
            D_0c29ef3c &= ~32;
        }
    }
}

void CheckSecretFlag(void)
{
    int i, j, m, n;
    PLAYER *p;
    PLAYER *t = &D_0c29ef60;

    for (i = 0; i < 4; i++) {
        m = 2 << i;
        if ((D_0c2881f0.secret & m) == 0) {
            for (j = 0; j < 16; j++)
                if (t->mini[j][0].kind != i) break;
            if (j >= 16) {
                D_0c2881f0.secret |= m;
                D_0c29ef3c |= m;
            }
        }
    }
    if ((D_0c2881f0.secret & 32) == 0) {
        n = 0;
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 5; j++) {
                if (t->mini[i][j].kind == 2 || t->mini[i][j].kind == 6) n++;
                else break;
            }
        }
        if (n >= 80) {
            D_0c2881f0.secret |= 32;
            D_0c29ef3c |= 32;
        }
    }
    p = &D_0c2881f0.player[D_0c29eecc];
    if ((D_0c2881f0.secret & 1) == 0 && (p->box & 0xffff) == 0xffff) {
        D_0c2881f0.secret |= 1;
        D_0c29ef3c |= 1;
    }
}

int Pause_ExecRenderTexture1st(void)
{
    int push;

    menuReadPad(1);
    if (push = D_0c29eed4.push & 1, D_0c29eebc == 0) {
        if (push != 0 && D_0c29ef1c == 0) callPause();
        if (D_0c29eeb8 == 1) {
            D_0c29eebc = D_0c29eeb8;
            MotionBlurOff();
            SetMotionBlurColor(0.4f, 0.4f, 0.4f);
            pfSetAspectRatio(0.8f);
            nlRenderTextureBegin(0);
        }
    } else {
        if (D_0c29ef18 == D_0c09d358 && push != 0) D_0c29eeb8 = 0;
        if (D_0c29eeb8 == 0) {
            D_0c29eebc = D_0c29eeb8;
            SetWindow(0);
        } else {
            PutRenderTexture(3);
            ExecWindow();
            return 1;
        }
    }
    return 0;
}

void Pause_ExecRenderTexture2nd(void)
{
    if (D_0c29eeb8 == 1) {
        nlRenderTextureEnd();
        pfSetAspectRatio(1.0f);
        PutRenderTexture(3);
    }
}

int GetMenuMode(int no)
{
    return D_0c29eee0[0].pos[no];
}

void SetMenuClass(int no)
{
    D_0c29eee0[0].depth = no;
}

void GotoMenu(void)
{
    D_0c29ef30 = D_0c1ebf54;
    D_0c29ef34 = D_0c1ebf58;
    D_0c1ebf54 = 3;
    D_0c1ebf58 = 0;
    TitleWaitSet(0);
}

void InitMenu(void)
{
    int i;

    D_0c29eee0[0].depth = 0;
    for (i = 0; i < 4; i++) D_0c29eee0[0].pos[i] = 0;
    D_0c29ef1c = D_0c29eeb8 = D_0c29eebc = 0;
    NextWindow(0);
    D_0c29ef30 = 0;
    D_0c29ef34 = 0;
    D_0c29ef2c = -1;
    D_0c29eec0 = 0;
    D_0c29ef44 = 0;
    sysCfgRead();
    D_0c29eecc = 0;
    D_0c29ef48 = 0;
    D_0c29ef4c = 0;
    D_0c29f7a0 = 0;
    D_0c29eed0 = 0;
    D_0c29ef28 = 0;
    D_0c29ef24 = 1;
    CheckDrive();
    CopyBackupBuffer();
    saveBufferInit(&D_0c29ef60);
    SetTotalRecords();
    D_0c29ef40[0] = '2';
    D_0c29ef40[1] = '3';
    D_0c29ef40[2] = 0;
    AnnounceSecretFlag(0);
    menuReadPad(0);
    D_0c29f794 = 1.0f;
    D_0c29f798 = D_0c29f79c = 640;
    SetScreen(0);
    SetWindow(0);
    callLoadData(1);
}

void Menu(void)
{
    void (*func)(void);

    menuReadPad(1);
    func = D_0c0a0fc8[D_0c1ebf58];
    if (func == 0) D_0c1ebf58 = 0;
    else func();
    menuPutBackground();
    ExecScreen();
    ExecWindow();
    if (D_0c29ef1c == 1) DO_NOT_LCDAccess();
    else LCDAccessOK();
}
