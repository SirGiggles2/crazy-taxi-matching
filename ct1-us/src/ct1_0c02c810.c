/* @unit 0C02C810-0C02D330 -macsave=1 -extra=a=400 -round=zero +r01 +asmfunc=GS_GameMain,GS_GuestIn,init_GameSystem,exec_GameSystem */
/* Crazy Taxi 1 US 0C02C810-0C02D330: replay loop, end roll states, and the taxi game itself (time, fares, scores)
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC pos; int c0c; float ground; int c14; float y; } HIT;
typedef struct { char c00[84]; int i54; char c58[32]; VEC pos; short rx, ry, rz; char c8a[34]; short ax, aae, az, ab2; float mat[16]; char cf4[44]; int i120; } CAR;
typedef struct { VEC p; int i0c, i10, i14; } SPOT;                     /* 24 bytes */
typedef struct { char c00[8]; VEC pos; int c14; signed char spot[16]; } POINT;    /* 40 bytes */
typedef struct {
    int mode, ride, frames, time, bonus, i14, i18;
    float rate;                                     /* 1c */
    int i20, i24, i28, i2c, i30;
    float trip, combo;                              /* 34, 38 */
    int count, i40, limit, good, normal, bad;       /* 3c, 40, 44, 48, 4c, 50 */
    int in, i58, total, nag;                        /* 54, 58, 5c, 60 */
} GS;
typedef struct { char c00[28]; float len[1]; } FARE;
typedef struct { char c00[20]; FARE *fare; char c18[388]; int i19c; } KYAKU;

extern int CourseMode, D_0c1ebf30, MiniGame_No, D_0c1ebf54, D_0c1ebf58, D_0c1ebf60, D_0c177208, D_0c2a2b10;
extern GS D_0c1ec4a8;
extern int D_0c1ec4b4, D_0c1ec4c8, D_0c1ec50c, D_0c1ec510, D_0c1ec514;
extern int D_0c2a6dfc, D_0c0e4128, D_0c29eed0, D_0c29f7e8, D_0c29f7ec;
extern CAR D_0c176e4c[];
extern short D_0c1775da;
extern char D_0c1775c0[], D_0c5aa130[], D_0c5aa228[];
extern void *D_0c0e4114[];
extern POINT D_0c0d9e08[246];
extern SPOT D_0c177274[64];
extern void (*D_0c08a554[16])(void), (*D_0c08a678[3])(void);
extern int D_0c08a598[], D_0c08a5c8[], D_0c08a5f8[], D_0c08a620, D_0c08a658[];
extern float D_0c08a628[];
typedef struct { unsigned char c0, limit; } RULES;
extern RULES D_0c2881f0;
extern unsigned char D_0c2881f2;
extern int D_0c0896c0[], D_0c0cfc30[], D_0c0c2b64[];
typedef struct { int i0; int *p4; int i8; } CITY;
extern CITY *D_0c2a4350;

void ExecAdvCamera(void);
void camUpdate(int n);
void Exec_Fog(void);
void execPlayer(int n);
void execPlayerADV(int n);
int replay(int n);
void exec_CarMain(void);
int getKyakuOffFlag(void);
void exec_KyakuMain(void);
void ExecSetObject(void);
void ExecKyakuArea(void);
void ExecHelicopter(void);
void Act_Execute(void);
void nlPushUnitMatrix(void);
void nlTranslateV(VEC *v);
void nlRotateAY(int a);
void nlRotateAX(int a);
void nlRotateAZ(int a);
void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlTranslate(float x, float y, float z);
void nlGetMatrix(float *m);
void nlObjPutUseViewMatrix(void *obj);
HIT *GetCollision2D(VEC *v, float r);
void entryCarPut(int n);
void trafficControl(int n);
void crowdSpawn(void);
void nlExecuteEvent(void);
void ExecColliObj(void);
void PutCourse(void);
void GoiTool(int n);
void Sound_Init(void);
void gdc_StopStreamSongAll(void);
void nlSetBackColor(int a, int b, int c);
int replayChangeControl(int n);
void Initialize_Replay(void);
void setReplayType(int n);
void SetAdvCamera(void *p, int n);
void MotionBlurOn(void);
void SetMotionBlurStrength(float f);
void SetMotionBlurColor(float r, float g, float b);
void InitEndRoll(void);
void ExecRenderTexture1st(void);
void ExecRenderTexture2nd(void);
void ExecEndRoll(void);
void Put_Here_We_Go(void);
void Put_ReadySetGo(void);
void ExecStartCamera(void);
void camSetMode(int n);
void gdc_PlayStreamSongDisk(void);
void Start_TimeUp(void);
void End_TimeUp(void);
void hudShowPickUpNag(int n);
void hudHidePickUpNag(void);
void SetLandmark(int n);
int GetMenuMode(int n);
void Pass_Rideoff(void);
void Start_Pass_Judgement(int n);
void Sound_Request(int no);
void Start_Default_Sprite(int *time, int *bonus, int *c, int *d, int *e);

void exec_loop_Replay(void)
{
    VEC v;
    HIT *h;
    POINT *p;
    int i;
    VEC *w;

    if (0) ExecAdvCamera();                         /* code left out of the release, by the registers */
    ExecAdvCamera();
    camUpdate(0);
    Exec_Fog();
    if (D_0c1ebf54 == 0) execPlayer(0);
    else execPlayerADV(0);
    if (replay(0) != 4) {
        exec_CarMain();
        if (!getKyakuOffFlag()) exec_KyakuMain();
        ExecSetObject();
        ExecKyakuArea();
        if (CourseMode == 0) ExecHelicopter();
        Act_Execute();
    } else {
        w = &(*D_0c176e4c).pos;
        nlPushUnitMatrix();
        nlTranslateV(&(*D_0c176e4c).pos);
        nlRotateAY((unsigned short)(*D_0c176e4c).ry);
        nlRotateAX((unsigned short)(*D_0c176e4c).rx);
        nlRotateAZ((unsigned short)(*D_0c176e4c).rz);
        nlPushMatrix(0);
        nlRotateAX((unsigned short)(*D_0c176e4c).ax);
        nlRotateAZ((unsigned short)(*D_0c176e4c).az);
        nlTranslate(0.0f, -2.5f, 0.0f);
        nlGetMatrix((*D_0c176e4c).mat);
        nlObjPutUseViewMatrix(D_0c0e4114[D_0c177208]);
        nlPopMatrix(1);
        nlPopMatrix(1);
        p = D_0c0d9e08;
        i = 246;
        do {
            v = p->pos;
            h = GetCollision2D(&v, 0.0f);
            v.y = h->y;
            nlPushMatrix(0);
            nlTranslateV(&v);
            nlRotateAY((unsigned short)D_0c1775da);
            nlObjPutUseViewMatrix(D_0c5aa130);
            nlPopMatrix(1);
            v = D_0c177274[p->spot[0]].p;
            h = GetCollision2D(&v, 0.0f);
            v.y = h->y;
            nlPushMatrix(0);
            nlTranslateV(&v);
            nlRotateAY((unsigned short)D_0c1775da);
            nlObjPutUseViewMatrix(D_0c5aa228);
            nlPopMatrix(1);
            p++;
        } while (--i);
    }
    entryCarPut(1);
    if (replay(0) != 4) trafficControl(1);
    if (replay(0) != 4) crowdSpawn();
    if (replay(0) != 4) {
        nlExecuteEvent();
        ExecColliObj();
    }
    PutCourse();
    GoiTool(1);
}

void gameState12(void)
{
    void (*init)(void);

    Sound_Init();
    gdc_StopStreamSongAll();
    nlSetBackColor(0, 0, 0);
    D_0c2a2b10 = 1;
    replayChangeControl(-1);
    init = Initialize_Replay;
    init();
    setReplayType(3);
    SetAdvCamera(D_0c1775c0, 1);
    MotionBlurOn();
    MotionBlurOn();
    SetMotionBlurStrength(0.5f);
    SetMotionBlurColor(0.9f, 0.8f, 0.5f);
    InitEndRoll();
    D_0c1ebf58++;
    D_0c1ebf60 = 0;
}

void gameState13(void)
{
    void (*exec)(void);

    D_0c1ebf60++;
    ExecRenderTexture1st();
    if (!replayChangeControl(3)) {
        exec = exec_loop_Replay;
        exec();
    }
    ExecRenderTexture2nd();
    ExecEndRoll();
}

void GameExecState(void)
{
    void (*exec)(void) = D_0c08a554[D_0c1ebf58 % 16];

    if (exec == 0) D_0c1ebf58 = 0;
    else exec();
}

void GS_StartWait(void)
{
    int n;

    D_0c1ec510--;
    if (D_0c1ebf30 == 2 && MiniGame_No != 0 && D_0c1ec4a8.mode == 1 && D_0c2a6dfc == 0) D_0c1ec4a8.time--;
    n = D_0c1ec510;
    if (!(n > 0)) {
        D_0c1ec50c++;
        return;
    }
    if (D_0c1ebf30 != 2) Put_Here_We_Go();
    else Put_ReadySetGo();
    if (D_0c1ebf30 != 2) ExecStartCamera();
    else camSetMode(0);
    if (D_0c1ec510 == 60) {
        (*D_0c176e4c).i54 = 1;
        gdc_PlayStreamSongDisk();
        D_0c1ec4a8.mode = 1;
    }
}

void GS_GameMain(void)
{
    GS *g = &D_0c1ec4a8;
    int mode;

    if (g->ride == 1 && g->limit > 0) {
        if (D_0c1ebf30 != 2) g->limit--;
        else g->normal = 0;
    }
    if (g->combo > 1200.0f) {
        g->combo -= 1200.0f;
        g->count++;
        g->i40 = 1;
    }
    g->frames++;
    mode = D_0c1ebf30;
    if (D_0c0e4128 == 0 && D_0c1ec50c == 1 && D_0c1ec4a8.mode == 1 && g->time > 0) {
        if (mode != 2 || (mode == 2 && MiniGame_No != 0 && D_0c2a6dfc == 0)) g->time--;
    }
    if (D_0c1ebf30 == 2) return;
    if (g->time == 0 && D_0c1ec50c != 2) {
        D_0c1ec50c = 2;
        D_0c1ec510 = 150;
        Start_TimeUp();
        g->mode = 3;
        return;
    }
    if (g->total <= 1 && g->ride != 1) {
        if (D_0c1ec514 >= g->nag) {
            hudShowPickUpNag(0);
            g->nag = 600;
            D_0c1ec514 = 0;
        }
        D_0c1ec514++;
    }
}

void GS_GameOver(void)
{
    (*D_0c176e4c).i54 = 0;
    SetLandmark(3);
    D_0c29eed0 = D_0c1ec4c8;
    D_0c1ec510--;
    if (D_0c1ec510 < 0) {
        if (D_0c1ebf30 != 2) D_0c1ebf58 = 8;
        End_TimeUp();
    }
}

void GS_GuestIn(KYAKU *k)
{
    GS *g = &D_0c1ec4a8;
    float len;
    VEC v;                                          /* never used */
    int n;

    g->ride = 1;
    len = k->fare->len[k->i19c];
    g->rate = len;
    len = len * 0.11f;
    if (D_0c1ebf54 == 1) len += D_0c08a658[D_0c2881f2] + 240.0f;
    else len += D_0c08a658[3] + 240.0f;
    n = g->frames / 3600;
    if (n < 10) len *= D_0c08a628[n];
    else len *= D_0c08a628[10];
    if (len < 300.0f) len = 300.0f;
    n = g->count;
    if (n < 10) {
        g->good = D_0c08a598[n];
        g->normal = D_0c08a5c8[g->count];
        g->bad = D_0c08a5f8[g->count];
    } else {
        g->good = D_0c08a598[10];
        g->normal = D_0c08a5c8[10];
        g->bad = D_0c08a620;
    }
    n = g->time + g->bonus;
    if (g->good > n) g->good = n;
    g->limit = (int)len + g->good;
    g->bonus = g->bonus + len;
    if (D_0c1ebf30 == 2 || GetMenuMode(1)) {
        if (D_0c1ebf30 == 2) g->limit = g->time;
        g->bonus = 0;
    }
    g->i2c += (int)(g->rate * 2.5f);
    if (D_0c1ebf30 != 2) hudHidePickUpNag();
    g->total++;
}

int GS_GuestResult(void)
{
    int n = D_0c1ec4a8.limit;
    GS *g = &D_0c1ec4a8;

    if (n <= D_0c1ec4a8.normal) return 0;
    else
    if (n < D_0c1ec4a8.bad) return 1;
    return 2;
}

int GS_GuestOut(void)
{
    GS *g = &D_0c1ec4a8;
    int r, n;

    if (D_0c1ebf30 != 2) {
        n = g->limit;
        if (n <= g->normal) {
            r = 0;
        } else if (n < g->bad) {
            r = 1;
            if (D_0c1ebf30 != 2 && !GetMenuMode(1)) g->bonus += 120;
        } else {
            r = 2;
            if (D_0c1ebf30 != 2 && !GetMenuMode(1)) g->bonus += 300;
        }
    }
    g->ride = 0;
    g->i14++;
    g->in = 1;
    g->i58++;
    g->i28 = g->limit * 10;
    g->i18 = 0;
    g->limit = 0;
    Pass_Rideoff();
    Start_Pass_Judgement(r);
    g->nag = 900;
    D_0c1ec514 = 0;
    return r;
}

void GS_GuestEject(void)
{
    GS *g = &D_0c1ec4a8;

    g->i18 = 0;
    g->limit = 0;
    g->ride = 0;
    if (g->in != 0 && g->i58 > 0) {
        g->i58--;
        g->in = 0;
    }
    if (g->i40 != 0 && g->count > 0) {
        g->count--;
        g->i40 = 0;
    }
}

void GS_TripMetor(float len)
{
    float f;

    f = len;
    f *= 0.1f;

    D_0c1ec4a8.trip += len * 0.1f;
    D_0c1ec4a8.combo += len * 0.1f;
}

void init_GameSystem(int n)
{
    int z;
    GS *g = &D_0c1ec4a8;
    RULES *rules;
    int *tab, *no;

    D_0c1ec50c = 0;
    if (D_0c1ebf30 != 2) D_0c1ec510 = 366;
    else D_0c1ec510 = 190;
    Sound_Request(0x605a9);
    g->mode = z;
    g->ride = z;
    g->frames = z;
    tab = D_0c0896c0;
    if (D_0c1ebf54 == 1) {
        rules = &D_0c2881f0;
        g->time = tab[rules->limit] * 60;
        switch (GetMenuMode(1)) {
        case 0:
        default:
            g->time = tab[rules->limit] * 60;
            break;
        case 1:
            g->time = 10800;
            break;
        case 2:
            g->time = 18000;
            break;
        case 3:
            g->time = 36000;
            break;
        }
    } else {
        g->time = tab[3] * 60;
    }
    if (D_0c1ebf30 == 2) g->time = D_0c0cfc30[MiniGame_No] * 60;
    g->bonus = 0;
    g->i14 = 0;
    g->i18 = 0;
    g->rate = 0.0f;
    g->i24 = 0;
    g->i20 = 0;
    g->i2c = 0;
    g->i28 = 0;
    g->i30 = 0;
    g->trip = 0.0f;
    g->combo = 0.0f;
    g->count = 0;
    g->i40 = 1;
    g->limit = 0;
    g->good = D_0c08a598[0];
    g->normal = D_0c08a5c8[0];
    g->in = 1;
    g->i58 = 0;
    g->total = 0;
    g->nag = 900;
    D_0c1ec514 = 0;
    Start_Default_Sprite(&g->time, &g->bonus, &g->i20, &g->i24, &(*D_0c176e4c).i120);
    no = &D_0c0c2b64[D_0c1ebf30 + MiniGame_No];
    D_0c29f7e8 = D_0c2a4350[*no].i0;
    D_0c29f7ec = *D_0c2a4350[*no].p4;
}

void exec_GameSystem(int n)
{
    void (*exec)(void) = D_0c08a678[D_0c1ec50c % 3];

    if (exec) exec();
}
