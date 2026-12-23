/* @unit 0C04F410-0C04FDCC @data 0C0CE414-0C0CE568 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C04F410-0C04FDCC: the "press start" scene: the taxi drives in, the passenger gets on, and it drives off
 * First draft from consolesplayingconsoles/crazy-taxi-decomp, src/game_p.c, gen_anx.c, gen_kx.c, gen_ny.c and gen_aed.c (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } ANG;
typedef struct { VEC dir; float ambience; unsigned short x, y; } LIGHT;
typedef struct {
    int no;                     /* 00 */
    float x, y, z;              /* 04 */
    float sx, sy;               /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int ang;                    /* 28 */
    float f2c;                  /* 2C */
    int i30, flag;              /* 30 */
} SPR;

extern int D_0c2a4ec8;          /* frames so far */
extern int D_0c2a4ecc;          /* step: 0 drives in, 1 waits, 2 drives, 3 waits, 4 drives off */
extern int D_0c2a4ed0[];        /* ring on the road */
extern int D_0c2a4f78;          /* blink */
extern int D_0c2a4f7c;          /* driver's frame */
extern unsigned short D_0c2a4f80;       /* passenger's turn */
extern float D_0c2a4f84, D_0c2a4f88;    /* arrow height and speed */
extern VEC D_0c2a4f8c;          /* taxi */
extern int D_0c2a4f98;          /* driver */
extern int D_0c2a4f9c;
extern VEC D_0c2a4fa0;          /* camera */
extern ANG D_0c2a4fac;
extern LIGHT D_0c2a4fb4;
extern int D_0c2a4fd0;
extern SPR D_0c2a4fd4;
extern int D_0c12ecc8;          /* passenger's frame */
extern float D_0c12ecd0;        /* fog start */
extern int D_0c12ecd4;
extern int *D_0c12ecf0[2];
extern short D_0c12ecf8;        /* wheel turn */
extern int D_0c12ecfc, D_0c12ed00;
extern int *D_0c12ed04[5];      /* passenger's motion for each step */
extern int D_0c12f170;          /* passenger: 0 on the road, 1 in the taxi, 2 out again */
extern int D_0c1ebf64;          /* language */
extern float D_0c1ec080[129];   /* fog table */
extern int D_0c46d618[], D_0c9ce170[], D_0c954d58[];

const VEC D_0c0ce414 = { -80.0f, 54.0f, -10.0f };      /* where the camera starts */
const VEC D_0c0ce420[4] = {      /* not used here */
    { 14.828f, 7.5f, -6.2039996f },
    { 14.828f, 7.5f, -5.314f },
    { 14.828f, 7.5f, -6.8639994f },
    { 14.828f, 8.71f, -4.464f },
};
const VEC D_0c0ce450[4] = {      /* where each driver sits */
    { 4.36f, 0.0f, -1.012f },
    { 4.36f, 0.0f, -0.12199998f },
    { 4.36f, 0.0f, -1.672f },
    { 4.36f, 1.21f, 0.72800005f },
};
const int D_0c0ce480 = 5;        /* not used here */
const VEC D_0c0ce484[4] = {      /* where the passenger stands by each taxi */
    { -6.9759994f, 0.0f, -19.0f },
    { -6.0859995f, 0.0f, -19.0f },
    { -7.6359993f, 0.0f, -19.0f },
    { -5.236f, 1.21f, -19.0f },
};
const VEC D_0c0ce4b4[4] = {      /* where the passenger sits */
    { 0.0f, 0.0f, -9.975999f },
    { 0.0f, 0.0f, -9.085999f },
    { 0.0f, 0.0f, -10.635999f },
    { 0.0f, 1.21f, -8.236f },
};
const VEC D_0c0ce4e4[4] = {      /* where the passenger stands after the ride */
    { -6.2039996f, 0.0f, -14.828f },
    { -5.314f, 0.0f, -14.828f },
    { -6.8639994f, 0.0f, -14.828f },
    { -4.464f, 1.21f, -14.828f },
};
const VEC D_0c0ce514 = { 0.0f, 0.0f, 0.0f };      /* camera */
const VEC D_0c0ce520 = { 0.0f, 0.0f, -1.0f };      /* camera, looking */
const VEC D_0c0ce52c[4] = {      /* not used here */
    { 0.0f, 0.0f, -1.0f },
    { 1.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f },
};
const VEC D_0c0ce55c = { 0.0f, 0.0f, 1.0f };      /* light */

extern int nlRand(void);
void nlMatrixMode(int mode);
void nlUnitMatrix(void);
void nlPerspective(int ang, float aspect, float n, float f);
void nlPushMatrix(int n);
void nlPushUnitMatrix(void);
void nlPopMatrix(int n);
void nlTranslate(float x, float y, float z);
void nlTranslateV(const VEC *v);
void nlTranslateNV(VEC *v);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlAddVector(VEC *a, VEC *b);
void nlCalcPoint(VEC *in, VEC *out);
void nlMakeModelViewMatrix(void);
void nlObjPutSetFadeColorBase(float r, float g, float b);
void nlObjPutSetFadeColor(float r, float g, float b);
void nlObjPutSetLightDirectionV(VEC *v);
void nlObjPutSetGlobalAmbience(float a);
void nlObjPutUseViewMatrix(int *model);
void nlMultiLineUseViewMatrixTrnsl(int *p);
void D_0c073b30(int color);
void nlSetFogVertexColor(int color);
void thunk_kmSetFogTable(float *tab);
void kmSetFogDensity(int w);
void MakeKyakuTakeArea(int *area, VEC *pos, float r, int type);
void ExecKyakuArea(void);
void PutKyakuStopArea(int a, int b, float c);
void nd_CarSel_PutCar(int driver, int wheel, int a, int b);
void FcvPlay(int *motion, int a, float frame);
void D_0c07d018(SPR *spr);

void nd_StartWait_InitSprite(void);
void nd_StartWait_MoveCar(void);
void nd_StartWait_PutCar(void);
void nd_StartWait_PutDriver(void);
void nd_StartWait_PutKyaku(void);
void nd_StartWait_PutMessage(void);
void nd_StartWait_Camera(void);
void nd_StartWait_Stub(void);
void nd_StartWait_SetLight(void);
void nd_StartWait_SetFog(void);

void Init_nd_StartWait(void)
{
    VEC pos;

    nlMatrixMode(3);
    nlUnitMatrix();
    nlPerspective(7464, 1.3333333f, 0.3f, 300.0f);
    nlMatrixMode(1);
    D_0c2a4ec8 = 0;
    D_0c2a4f78 = 0;
    D_0c12ecd4 = nlRand() % 256;
    if (D_0c12ecd4 == 88) D_0c2a4f7c = 30;
    else D_0c2a4f7c = 0;
    D_0c2a4f80 = 0x3c00;
    D_0c2a4f84 = 35.0f;
    D_0c2a4f88 = 0.7f;
    D_0c2a4f8c.x = -140.0f;
    D_0c2a4f8c.y = 0.0f;
    D_0c2a4f8c.z = -160.0f;
    D_0c2a4f98 = nlRand() % 4;
    D_0c2a4fb4.x = 0xeb00;
    D_0c2a4fb4.y = 0xf200;
    D_0c2a4fb4.ambience = 1.2f;
    D_0c2a4fd0 = 8;
    nd_StartWait_SetLight();
    D_0c12ecd0 = 0.0f;
    nd_StartWait_SetFog();
    D_0c2a4fa0 = D_0c0ce414;
    D_0c2a4fac.x = 0xf800;
    D_0c2a4fac.y = 0;
    D_0c2a4fac.z = 0;
    D_0c2a4f9c = 0;
    nd_StartWait_InitSprite();
    D_0c2a4ecc = 0;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    MakeKyakuTakeArea(D_0c2a4ed0, &pos, 50.0f, 0);
}

void nd_StartWait_InitSprite(void)
{
    D_0c2a4fd4.x = 320.0f;
    D_0c2a4fd4.y = 240.0f;
    D_0c2a4fd4.z = 0.2f;
    D_0c2a4fd4.sx = 1.0f;
    D_0c2a4fd4.sy = 1.0f;
    D_0c2a4fd4.u0 = 0.0f;
    D_0c2a4fd4.v0 = 0.0f;
    D_0c2a4fd4.u1 = 1.0f;
    D_0c2a4fd4.v1 = 1.0f;
    D_0c2a4fd4.ang = 0;
    D_0c2a4fd4.flag = 0x200a;
    D_0c2a4fd4.f2c = 1.0f;
    D_0c2a4fd4.i30 = 2;
}

void Exec_nd_StartWait(void)
{
    ExecKyakuArea();
    nd_StartWait_Stub();
    nd_StartWait_SetLight();
    nd_StartWait_SetFog();
    nd_StartWait_Camera();
    nd_StartWait_PutCar();
    nd_StartWait_PutKyaku();
    nd_StartWait_PutMessage();
    PutKyakuStopArea(33, 5, 0.0f);
    nd_StartWait_MoveCar();
    D_0c2a4ec8++;
}

void nd_StartWait_MoveCar(void)
{
    int step, n;
    float x;

    x = D_0c2a4f8c.x;
    step = D_0c2a4ecc;
    if (step == 0) {
        if (x < -20.0f) {
            D_0c2a4f8c.x += 4.0f;
            D_0c2a4fa0.x += 3.0f;
            D_0c2a4f80 -= 0x200;
        } else {
            D_0c2a4ecc = 1;
            D_0c2a4f78 = 0;
        }
    } else {
        n = D_0c2a4ec8;
        if (step == 1) {
            if (n >= 100) D_0c2a4ecc = 2;
        } else if (step == 2) {
            if (x < 200.0f) {
                D_0c2a4f8c.x += 4.4f;
                D_0c2a4fa0.x += 3.2f;
            } else {
                D_0c2a4ecc = 3;
                D_0c2a4f78 = 0;
            }
        } else if (step == 3) {
            if (n >= 260) {
                D_0c2a4ecc = 4;
                D_0c2a4f80 = 0;
                D_0c12ecc8 = 30;
            }
        } else if (step == 4) {
            if (x < 300.0f) {
                D_0c2a4f8c.x += 2.0f;
                if (D_0c2a4f80 < 0x4000) D_0c2a4f80 += 0x100;
            } else {
                Init_nd_StartWait();
            }
        }
    }
}

void nd_StartWait_PutCar(void)
{
    switch (D_0c2a4ecc) {
    case 0:
        D_0c12ecfc = 0;
        break;
    case 1:
        D_0c12ecfc = 1;
        break;
    case 2:
        D_0c12ecfc = 0;
        break;
    case 3:
        D_0c12ecfc = 1;
        break;
    case 4:
        D_0c12ecfc = 0;
        break;
    }
    if (D_0c2a4ecc == 2) D_0c12ed00 = 0;
    else D_0c12ed00 = 1;
    nlPushMatrix(0);
    nlTranslateV(&D_0c2a4f8c);
    nlRotateAY(0x4000);
    nd_CarSel_PutCar(D_0c2a4f98, D_0c12ecf8, D_0c12ecfc, D_0c12ed00);
    nd_StartWait_PutDriver();
    nlPopMatrix(1);
    if (D_0c2a4ecc != 1 && D_0c2a4ecc != 3) D_0c12ecf8 += 0x2000;
}

void nd_StartWait_PutDriver(void)
{
    nlPushMatrix(0);
    nlTranslateV(&D_0c0ce450[D_0c2a4f98]);
    nlRotateAY(0x8000);
    FcvPlay(D_0c12ecf0[0], D_0c2a4f7c, 0.0f);
    nlPopMatrix(1);
}

void nd_StartWait_PutKyaku(void)
{
    int step, n;

    if (D_0c2a4ecc == 2 || D_0c2a4ecc == 3) D_0c12f170 = 1;
    else if (D_0c2a4ecc == 0 || D_0c2a4ecc == 1) D_0c12f170 = 0;
    else D_0c12f170 = 2;
    nlObjPutSetFadeColorBase(1.0f, 1.0f, 0.0f);
    nlPushMatrix(0);
    if (D_0c12f170 == 0) {
        nlTranslate(-20.0f, 0.0f, -160.0f);
        nlTranslateV(&D_0c0ce484[D_0c2a4f98]);
        nlRotateAY(0x8000);
        if (D_0c2a4ec8 <= 51) {
            nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
            nlPushMatrix(0);
            nlTranslate(0.0f, D_0c2a4f84, 0.0f);
            nlRotateAY(0x8000);
            nlObjPutUseViewMatrix(D_0c46d618);
            nlPopMatrix(1);
        }
        nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
        nlRotateAY(-D_0c2a4f80);
        D_0c2a4f84 += D_0c2a4f88;
        if (D_0c2a4f84 < 35.0f) {
            D_0c2a4f84 = 35.0f;
            D_0c2a4f88 = 0.7f;
        }
        D_0c2a4f88 -= 0.025f;
        nlMultiLineUseViewMatrixTrnsl(D_0c2a4ed0);
    } else if (D_0c12f170 == 1) {
        nlTranslateV(&D_0c2a4f8c);
        nlRotateAY(0x4000);
        nlTranslateV(&D_0c0ce4b4[D_0c2a4f98]);
        nlRotateAY(0x8000);
    } else {
        nlTranslate(204.4f, 0.0f, -160.0f);
        nlTranslateV(&D_0c0ce4e4[D_0c2a4f98]);
        nlRotateAY(D_0c2a4f80 + 0x8000);
    }
    if (D_0c2a4ecc == 1 && D_0c2a4ec8 > 51) {
        if (D_0c2a4ec8 == 52) D_0c12ecc8 = 0;
        nlRotateAY(0x4000);
        FcvPlay(D_0c9ce170, 0, (float)D_0c12ecc8);
    } else if (D_0c2a4ecc == 3 && D_0c2a4ec8 > 171) {
        if (D_0c2a4ec8 == 172) D_0c12ecc8 = 0;
        FcvPlay(D_0c954d58, 0, (float)D_0c12ecc8);
    } else {
        FcvPlay(D_0c12ed04[D_0c2a4ecc], 0, (float)D_0c12ecc8);
    }
    if (D_0c2a4ecc == 4) D_0c12ecc8 = (D_0c12ecc8 + 2) % 200;
    else D_0c12ecc8 = (D_0c12ecc8 + 1) % 200;
    nlPopMatrix(1);
    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
}

void nd_StartWait_PutMessage(void)
{
    if (D_0c1ebf64 == 0) D_0c2a4fd4.no = 516;
    else D_0c2a4fd4.no = 523;
    D_0c2a4fd4.x = 320.0f;
    D_0c2a4fd4.y = 160.0f;
    D_0c07d018(&D_0c2a4fd4);
    nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
    if (D_0c2a4ec8 <= 50 || (D_0c2a4ec8 >= 120 && D_0c2a4ec8 <= 170)) {
        if (D_0c1ebf64 == 0) D_0c2a4fd4.no = 515;
        else D_0c2a4fd4.no = 522;
        if (D_0c2a4f8c.x < 0.0f) D_0c2a4fd4.x = 140.0f;
        else D_0c2a4fd4.x = 500.0f;
        D_0c2a4fd4.y = 210.0f;
        D_0c2a4f78 = (D_0c2a4f78 + 1) % 30;
        if (D_0c2a4f78 < 20) D_0c07d018(&D_0c2a4fd4);
    }
    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
}

void nd_StartWait_Camera(void)
{
    VEC p, q;

    p = D_0c0ce514;
    q = D_0c0ce520;
    nlAddVector(&p, &D_0c2a4fa0);
    nlMatrixMode(2);
    nlUnitMatrix();
    nlRotateAZ(-D_0c2a4fac.z);
    nlRotateAX(-D_0c2a4fac.x);
    nlRotateAY(-D_0c2a4fac.y);
    nlTranslateNV(&p);
    nlMatrixMode(1);
    nlMakeModelViewMatrix();
}

void nd_StartWait_Stub(void)
{
}

void nd_StartWait_SetLight(void)
{
    VEC v;

    v = D_0c0ce55c;
    nlPushUnitMatrix();
    nlRotateAY(D_0c2a4fb4.y);
    nlRotateAX(D_0c2a4fb4.x);
    nlCalcPoint(&v, &D_0c2a4fb4.dir);
    nlPopMatrix(1);
    nlObjPutSetLightDirectionV(&D_0c2a4fb4.dir);
    nlObjPutSetGlobalAmbience(D_0c2a4fb4.ambience);
}

void nd_StartWait_SetFog(void)
{
    float d = 1.1f, step = 0.005f;
    int i;

    D_0c073b30(0xffffff);
    nlSetFogVertexColor(0xffffff);
    for (i = 0; i <= 128; i++) {
        D_0c1ec080[i] = D_0c12ecd0 / d;
        d += step;
        if (i > 32) step += 0.0015f;
    }
    thunk_kmSetFogTable(D_0c1ec080);
    kmSetFogDensity(0x808f);
}
