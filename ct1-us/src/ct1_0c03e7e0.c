/* @unit 0C03E7E0-0C03EEB0 -macsave=1 -extra=a=400 -round=zero +r01 +asmfunc=windowGotBike,menuSetMode */
/* Crazy Taxi 1 US 0C03E7E0-0C03EEB0: menu window for winning the bike, setting the mode, going back,
 * and the menus that show a player's records and the controller
 * port.py: six halfwords differ, all in windowGotBike: the divisor f and D_0c29f7bc.z take fr5 and fr4, Sega has fr4 and fr5.
 * All five functions share two literal pools, so no part of the range can be linked without the others. */

typedef struct { int depth, pos[4], state, f18; } CURSOR;
typedef struct { char c[1928]; } PLAYER;
typedef struct { int hold, push; } PAD;
typedef struct { float x, y, z; } VEC;
typedef struct { float x, y; } POS;
typedef struct { unsigned short x, y, z; } ANGLE;

extern CURSOR D_0c29eee0[2];
extern PAD D_0c1ebfa0[];
extern int D_0c1ebf30, D_0c1ebf38, D_0c1ebf54, D_0c1ebf58, D_0c1ec050;
extern int CourseMode, MiniGame_No;
extern int D_0c29eec4, D_0c29eed0, D_0c29ef4c, D_0c29f798;
extern int D_0c29f7b0;                  /* frames left */
extern POS D_0c29f7b4;                  /* text */
extern VEC D_0c29f7bc;                  /* bike */
extern ANGLE D_0c29f7c8;
extern float D_0c29f7d0, D_0c29f7d4;    /* text size, height of the front parts */
extern int D_0c0ee328[];
extern void *D_0c0ee594[4];
extern VEC D_0c0a0f14[4];
extern PLAYER D_0c288200[4];
extern char D_0c0a0f44[], D_0c0a0f5c[], D_0c0a0f70[], D_0c0a0f80[], D_0c0a0ec4[], D_0c09e7ac[], D_0c09e4c0[];

int windowOpenStep(int n);
int windowEnterStep(int n);
void NextWindow(int no);
int menuOpenStep(void);
void menuEnterStep(void);
int menuCursor(int no, int num, int off);
void menuPutFrame(void);
void menuPutHelpBar(float x, float y, int no);
void putLevelCTFontAssist(int color, char *text, int num, int cur, int off);
void putString(int color, float x, float y, float size, char *text);
void PutStringFixPfont(int color, float x, float y, PLAYER *s, float w, float h);
void Voice_Request(int *voice, int ch, int vol, int pan);
void nlsndSeqRequest(int no);
float nlFastSin(int ang);
void nlPushUnitMatrix(void);
void nlSetTranslate(VEC *v);
void nlTranslate(float x, float y, float z);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlPushMatrix(int m);
void nlPopMatrix(int n);
void nlObjPut(void *obj);
void req_load(void);
void SetScreen(int no);
void End_Adv_Title_LOGO(void);
void callGoBackAdvertise(void);
int GetMenuMode(int no);
void syCfgSetSoundMode(int mode);
void callSaveData(int no);
int padPortAConnected(void);

int windowGotBike(void)
{
    CURSOR *p = &D_0c29eee0[1];
    int i, k;
    float f;

    if (D_0c1ebfa0[0].push & 0x400) p->state = 2;
    if (windowOpenStep(0) == 1) {
        D_0c29f7b4.x = 2560.0f;
        D_0c29f7b4.y = -32.0f;
        D_0c29f7bc.x = 150.0f;
        D_0c29f7bc.y = 0.0f;
        D_0c29f7bc.z = 500.0f;
        D_0c29f7c8.x = 0;
        D_0c29f7c8.y = 0x4000;
        D_0c29f7c8.z = 0x800;
        D_0c29f7d0 = 10.0f;
        D_0c29f7d4 = -1.0f;
        D_0c29f7b0 = 180;
        D_0c0ee328[0] = 698;
        Voice_Request(D_0c0ee328, 0, 127, 0);
    }
    if (p->state & 4) {
        k = D_0c29f7b0;
        if ((k -= 30.0f) > 0) {
            D_0c29f7b4.x -= 40.0f;
            D_0c29f7c8.y = (int)(nlFastSin(0x10000 - (k << 7)) * 65536.0f);
            f = k;
            if (D_0c29f7bc.x > 0.0f) D_0c29f7bc.x -= D_0c29f7bc.x / f;
            if (D_0c29f7bc.z > 0.0f) D_0c29f7bc.z -= D_0c29f7bc.z / f;
            if (k == 30) nlsndSeqRequest(0x40ba9);
        } else {
            D_0c29f7d0 = 1.0f;
            if (D_0c29f7b0 == 0) D_0c29f7b4.x = 0.0f;
            else D_0c29f7b4.x -= D_0c29f7b4.x / (float)D_0c29f7b0;
            D_0c29f7b4.y = 32.0f;
            D_0c29f7bc.x = 0.0f;
            D_0c29f7bc.z = 0.0f;
            D_0c29f7c8.y = 0;
            if (D_0c29f7d4 < 0.0f) D_0c29f7d4 += 0.1f;
            if (D_0c29f7c8.x > 0) D_0c29f7c8.x -= 256;
            if (D_0c29f7c8.z > 0) D_0c29f7c8.z -= 256;
            if (D_0c29f7b0 == 10) nlsndSeqRequest(0xa04a9);
        }
        if (D_0c29f7b0 > 0) {
            if (D_0c29f7b0 == 1) {
                p->state |= 8;
                nlsndSeqRequest(0x308a9);
            }
            D_0c29f7b0--;
        }
    }
    if ((float)D_0c29f7b0 > 30.0f) putString(38, D_0c29f7b4.x + 320.0f, D_0c29f7b4.y + 240.0f, D_0c29f7d0, D_0c0a0f44);
    else putString(38, D_0c29f7b4.x + 320.0f, D_0c29f7b4.y + 240.0f, D_0c29f7d0, D_0c0a0f5c);
    nlPushUnitMatrix();
    nlSetTranslate(&D_0c29f7bc);
    nlTranslate(0.0f, -8.0f, -60.0f);
    nlRotateAY(D_0c29f7c8.y + 0xf000);
    nlRotateAY(D_0c29f7c8.y);
    for (i = 0; i < 4; i++) {
        nlPushMatrix(0);
        nlTranslate(D_0c0a0f14[i].x, D_0c0a0f14[i].y, D_0c0a0f14[i].z);
        if (i < 2 && (float)D_0c29f7b0 > 30.0f) nlRotateAX((unsigned short)(D_0c1ec050 << 10));
        if (i >= 1) {
            nlRotateAX(D_0c29f7c8.x);
            nlRotateAZ(D_0c29f7c8.z);
        }
        if (i >= 2) nlTranslate(0.0f, D_0c29f7d4 + -3.5f, 0.0f);
        nlObjPut(D_0c0ee594[i]);
        nlPopMatrix(1);
    }
    nlPopMatrix(1);
    NextWindow(0);
    return windowEnterStep(60);
}

void menuSetMode(void)
{
    CURSOR *p = &D_0c29eee0[0];

    D_0c1ebf54 = 1;
    switch (p->pos[0]) {
    default:
    case 0:
        D_0c1ebf58 = 4;
        D_0c1ebf30 = 0;
        MiniGame_No = 0;
        break;
    case 1:
        D_0c1ebf58 = 4;
        D_0c1ebf30 = 1;
        MiniGame_No = 0;
        break;
    case 2:
        D_0c1ebf58 = 0;
        D_0c1ebf30 = 2;
        MiniGame_No = p->pos[1] - 2;
        break;
    }
    D_0c29eed0 = 0;
    D_0c1ebf38 = 0;
    if (D_0c1ebf30 == 2 && MiniGame_No == 15) CourseMode = 0;
    else CourseMode = D_0c1ebf30;
    req_load();
    SetScreen(0);
    End_Adv_Title_LOGO();
}

void menuGoBack(void)
{
    CURSOR *p = &D_0c29eee0[0];

    if (p->depth <= 1) {
        callGoBackAdvertise();
    } else {
        p->depth = p->depth - 2;
        if (p->depth == 0) {
            if (GetMenuMode(0) == 3 || GetMenuMode(0) == 5) {
                if (p->pos[p->depth] == 3) syCfgSetSoundMode(D_0c29eec4);
                callSaveData(1);
            }
        }
    }
}

void menuRecordViewHandler(void)
{
    register CURSOR *p = &D_0c29eee0[0];
    int color;

    if (menuOpenStep() == 1) D_0c29ef4c = 0;
    if (menuCursor(0, 4, 0) == 1) D_0c29ef4c = 0;
    menuPutFrame();
    color = 0x20013;
    if (p->pos[1] == 0) {
        putString(color, D_0c29f798 + 32, 36.0f, 1.52f, D_0c0a0f70);
    } else {
        PutStringFixPfont(color, D_0c29f798 + 32, 36.0f, &D_0c288200[p->pos[1] - 1], 30.0f, 1.52f);
        putString(color, D_0c29f798 + 132, 36.0f, 1.52f, D_0c0a0ec4);
    }
    if (p->pos[p->depth] == 3) menuPutHelpBar(-D_0c29f798, 416.0f, 0);
    else menuPutHelpBar(-D_0c29f798, 416.0f, 4);
    putLevelCTFontAssist(1047, D_0c09e7ac, 4, p->pos[p->depth], 0);
    menuEnterStep();
}

void menuControllerHandler(void)
{
    CURSOR *p = &D_0c29eee0[0];
    int off = 0;

    menuOpenStep();
    if (!padPortAConnected()) off = 1;
    menuCursor(0, 2, off);
    menuPutFrame();
    putString(0x20013, D_0c29f798 + 32, 36.0f, 1.52f, D_0c0a0f80);
    if (p->pos[p->depth] == 0) menuPutHelpBar(-D_0c29f798, 416.0f, 2);
    else menuPutHelpBar(-D_0c29f798, 416.0f, 0);
    putLevelCTFontAssist(535, D_0c09e4c0, 2, p->pos[p->depth], off);
    menuEnterStep();
}
