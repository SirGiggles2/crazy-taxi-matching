/* @unit 0C01D4EC-0C01DBDC -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C01D4EC-0C01DBDC: the start of a game, and its main loop.
 * From ct1_0c02c810.c (Crazy Taxi 1), whose first draft came from consolesplayingconsoles/crazy-taxi-decomp (European release).
 * FUN_0c01dc1e stays Sega's bytes: its C does the same but picks other registers for the constant 1 and for D_0c1eae08. */

typedef struct { float x, y, z; } VEC;
typedef struct { char c00[24]; float y; } HIT;
typedef struct { char c00[84]; int i54; char c58[36]; VEC pos; short rx, ry, rz; char c8e[34]; short ax, ab2, az, ab6; float mat[16]; } CAR;
typedef struct { VEC p; int i0c, i10, i14, i18; } SPOT;                /* 28 bytes */
typedef struct { VEC pos; char c0c; signed char spot[7]; } POINT;      /* 20 bytes */
typedef struct {
    int mode, ride, frames, time, bonus, i14, i18;
    float rate;                                     /* 1c */
    int i20, i24, i28, i2c, i30;
    float trip, combo;                              /* 34, 38 */
    int count, i40, limit, good, normal, bad;       /* 3c, 40, 44, 48, 4c, 50 */
    int in, i58, total, nag;                        /* 54, 58, 5c, 60 */
} GS;

extern char D_0c175ff4[], *D_0c175ff0;         /* memory for the graphics library */
extern int D_0c1ea81c, D_0c173d84;                 /* the city; the hour or weather of it */
extern int D_0c1ea820, D_0c1ea840, D_0c1ea844, D_0c1ea84c, D_0c173d80, D_0c2aa3f4;
extern GS D_0c1eada4;
extern int D_0c1eae08, D_0c1eae10, D_0c1eae14;
extern int D_0c11c398, D_0c11c39c, D_0c2a2768, D_0c2aa3f0;
extern CAR D_0c1739b4[];
typedef struct { short x, y; } ANG;
extern ANG D_0c175e50[];
extern char D_0c175e38[], D_0c5101a0[], D_0c510298[];
extern void *D_0c11c378[8];
extern POINT D_0c117a40[300];
extern SPOT D_0c175a18[];
extern void (*D_0c097d34[16])(void);

void FUN_0c014364(void);
void FUN_0c0148f4(void);
void FUN_0c0164fc(void);
void FUN_0c016398(void);
void FUN_0c0164de(void);
void FUN_0c016ab8(int n);
void FUN_0c016cca(int n);
void FUN_0c018b00(int n);
void FUN_0c018de0(void);
void FUN_0c018df2(void);
void SetAdvCamera(void *p, int n);
void FUN_0c019466(void);
void nlInitHeapMemory(char *p, int size);
void nlInitEvent(void);
void nlExecuteEvent(void);
void US_0c01d4ec(void);
void execPlayer(int n);
void execPlayerADV(int n);
void FUN_0c01e15a(int n);
void FUN_0c01e43c(int n);
void initPlayerADV(int n);
void FUN_0c01e6f0(void);
void FUN_0c01ea8e(void);
void FUN_0c01ead0(int song, int n);
void FUN_0c01f5fc(void);
void FUN_0c020d78(int city);
void FUN_0c022d30(void);
void FUN_0c026c02(void);
void FUN_0c026d10(void);
void FUN_0c026ce6(void);
void FUN_0c026e8a(void);
void FUN_0c029528(void);
HIT *FUN_0c029b12(VEC *v, float r);
void FUN_0c02a5ca(int n);
void FUN_0c02a798(void);
void FUN_0c02d37c(void);
void FUN_0c02fe92(void);
void FUN_0c02ff06(void);
void FUN_0c030b34(void);
void FUN_0c030e54(void);
void SetMotionBlurStrength(float n);
void FUN_0c030eee(float r, float g, float b);
void ExecRenderTexture1st(void);
void FUN_0c0310f4(void);
void FUN_0c0311b4(void);
void FUN_0c0311f2(void);
int FUN_0c03b318(int n);
int FUN_0c03f154(int n);
void FUN_0c03ff4a(int n);
void FUN_0c0423e6(int n);
void FUN_0c046460(int seed);
void FUN_0c0464f0(int n);
void FUN_0c047624(int n);
int FUN_0c0476dc(int n);
int FUN_0c047aa4(void);
int FUN_0c048262(int n);
void FUN_0c0491d8(int city);
void FUN_0c0494a4(void);
void FUN_0c04d58c(void);
void FUN_0c04d5fa(void);
void Init_Standard(void);
void FUN_0c050600(int n);
void FUN_0c05072c(void);
void Start_TimeUp(void);
void FUN_0c050958(void);
void FUN_0c053fde(void);
void FUN_0c058be4(int n);
void FUN_0c0590a8(void);
void FUN_0c059298(void);
void FUN_0c05bef8(int seed);
void FUN_0c060104(void);
void FUN_0c06017e(void);
void FUN_0c060384(void);
void FUN_0c06b370(void);
void FUN_0c06b3a6(void);
void FUN_0c06f550(int a, int b, int c);
void FUN_0c070ea0(int seed);
void nlGetMatrix(float *m);
void FUN_0c073360(void);
void nlPopMatrix(int n);
void nlPushMatrix(int n);
void nlRotateAX(int a);
void nlRotateAZ(int a);
void FUN_0c073a30(float x, float y, float z);
void FUN_0c073a60(VEC *v);
void thunk_kmSetCheapShadowMode(int n);
void nlObjPutUseViewMatrix(void *obj);
void nlRotateAY(int a);

void US_0c01d4ec(void)
{
    FUN_0c022d30();
    FUN_0c06f550(0xff3d3d46, 0xff3d3d46, 0xff3d3d46);
    FUN_0c02a5ca(D_0c173d80);
    FUN_0c020d78(D_0c1ea81c);
    FUN_0c01f5fc();
    FUN_0c026c02();
    D_0c175ff0 = D_0c175ff4;
    nlInitHeapMemory(D_0c175ff0, 0x30000);
    nlInitEvent();
    FUN_0c046460(12345);
    FUN_0c05bef8(54321);
    FUN_0c070ea0(12345);
    if (D_0c1ea840 == 0) initPlayerADV(0);
    else FUN_0c01e43c(0);
    Init_Standard();
    FUN_0c01e15a(0);
    if (D_0c1ea820 != 2) {
        FUN_0c029528();
        FUN_0c0491d8(D_0c1ea81c);
    }
    FUN_0c014364();
    FUN_0c016ab8(0);
    FUN_0c016398();
    FUN_0c02ff06();
    FUN_0c060104();
    FUN_0c06017e();
    FUN_0c06b370();
    FUN_0c058be4(0);
    FUN_0c0423e6(0);
    FUN_0c03ff4a(0);
    if (D_0c1ea840 == 1 && D_0c2aa3f4 == 0) (*D_0c1739b4).i54 = 1;
    if (D_0c1ea840 == 0 || D_0c2aa3f4 == 1) FUN_0c0464f0(0);
    FUN_0c0590a8();
    FUN_0c026d10();
    FUN_0c04d58c();
    FUN_0c030b34();
    switch (D_0c1ea81c) {
    case 0:
        if (D_0c173d84 == 1) thunk_kmSetCheapShadowMode(160);
        else thunk_kmSetCheapShadowMode(100);
        break;
    case 1:
        thunk_kmSetCheapShadowMode(160);
        break;
    case 2:
        thunk_kmSetCheapShadowMode(140);
        break;
    }
    D_0c1ea84c = 0;
}

void FUN_0c01d69c(void)
{
    FUN_0c02a5ca(D_0c173d80);
    FUN_0c026c02();
    D_0c175ff0 = D_0c175ff4;
    nlInitHeapMemory(D_0c175ff0, 0x30000);
    nlInitEvent();
    FUN_0c046460(12345);
    FUN_0c05bef8(54321);
    FUN_0c070ea0(12345);
    Init_Standard();
    FUN_0c01e15a(0);
    FUN_0c014364();
    FUN_0c018de0();
    FUN_0c0164de();
    FUN_0c02ff06();
    FUN_0c060104();
    FUN_0c06017e();
    FUN_0c058be4(0);
    FUN_0c0423e6(0);
    FUN_0c03ff4a(0);
    (*D_0c1739b4).i54 = 1;
}

/* The people waiting are drawn as pictures only when the game is stopped. */
void FUN_0c01d7b0(void)
{
    VEC v;
    HIT *h;
    POINT *p;
    int i;

    FUN_0c026c02();
    FUN_0c026ce6();
    FUN_0c018df2();
    FUN_0c016cca(0);
    if (D_0c1ea840 == 0) execPlayer(0);
    else execPlayerADV(0);
    if (FUN_0c0476dc(0) != 4) {
        FUN_0c0148f4();
        if (!FUN_0c047aa4()) FUN_0c0164fc();
        FUN_0c02fe92();
        FUN_0c02d37c();
        FUN_0c060384();
        FUN_0c06b3a6();
    } else {
        CAR *c = D_0c1739b4;

        FUN_0c073360();
        FUN_0c073a60(&c->pos);
        nlRotateAY((unsigned short)c->ry);
        nlRotateAX((unsigned short)c->rx);
        nlRotateAZ((unsigned short)c->rz);
        nlPushMatrix(0);
        nlRotateAX((unsigned short)c->ax);
        nlRotateAZ((unsigned short)c->az);
        FUN_0c073a30(0.0f, -2.5f, 0.0f);
        nlGetMatrix(c->mat);
        nlObjPutUseViewMatrix(D_0c11c378[D_0c173d80 & 7]);
        nlPopMatrix(1);
        nlPopMatrix(1);
        p = D_0c117a40;
        for (i = 300; i > 0; i--) {
            v = p->pos;
            h = FUN_0c029b12(&v, 0.0f);
            v.y = h->y;
            nlPushMatrix(0);
            FUN_0c073a60(&v);
            nlRotateAY((unsigned short)(*D_0c175e50).y);
            nlObjPutUseViewMatrix(D_0c5101a0);
            nlPopMatrix(1);
            v = D_0c175a18[p->spot[0]].p;
            h = FUN_0c029b12(&v, 0.0f);
            v.y = h->y;
            nlPushMatrix(0);
            FUN_0c073a60(&v);
            nlRotateAY((unsigned short)(*D_0c175e50).y);
            nlObjPutUseViewMatrix(D_0c510298);
            nlPopMatrix(1);
            p++;
        }
    }
    FUN_0c0423e6(1);
    if (FUN_0c0476dc(0) != 4) {
        FUN_0c03ff4a(1);
        FUN_0c04d5fa();
        nlExecuteEvent();
        FUN_0c02a798();
    }
    FUN_0c0494a4();
    FUN_0c059298();
    FUN_0c026e8a();
    FUN_0c0464f0(1);
}

void FUN_0c01da32(void)
{
    void (*init)(void);

    FUN_0c058be4(0);
    FUN_0c01e6f0();
    FUN_0c06f550(0, 0, 0);
    D_0c2aa3f4 = 1;
    FUN_0c048262(-1);
    init = US_0c01d4ec;
    init();
    FUN_0c047624(3);
    SetAdvCamera(D_0c175e38, 1);
    FUN_0c030e54();
    FUN_0c030e54();
    SetMotionBlurStrength(0.7f);
    FUN_0c030eee(1.0f, 1.0f, 1.0f);
    FUN_0c0311b4();
    D_0c1ea844++;
    D_0c1ea84c = 0;
}

void gameState13(void)
{
    void (*exec)(void);

    D_0c1ea84c++;
    ExecRenderTexture1st();
    if (!FUN_0c048262(3)) {
        exec = FUN_0c01d7b0;
        exec();
    }
    FUN_0c0310f4();
    FUN_0c0311f2();
}

void FUN_0c01dadc(void)
{
    void (*exec)(void) = D_0c097d34[D_0c1ea844 % 16];

    if (exec == 0) D_0c1ea844 = 0;
    else exec();
}
