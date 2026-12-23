/* @unit 0C0506E4-0C051254 @data 0C0CF648-0C0CF6A8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0506E4-0C051254: driver select screen: draw the driver, light, fog, camera, set up and draw the pictures
 * The functions in front, 0C04FDCC-0C0506E4, belong to the same source file: ct1_0c04fdcc.c.
 * From selectInitSprites on: SirGiggles2's C, unchanged; first draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } ANG;
typedef struct { VEC dir; float ambience; unsigned short x, y; } LIGHT;
typedef struct { int c[6]; } VOICE;
typedef struct { unsigned int len; } MOTION;    /* frames */
typedef struct {
    unsigned short ang;         /* 00: the way he stands */
    MOTION *idle, *pick;        /* 04: waiting, picked */
    int kind;                   /* 0C */
} DRIVER;

extern SPR D_0c2a5018;              /* bar */
extern SPR D_0c2a5050;              /* panel */
extern SPR D_0c2a5088;              /* car icon */
extern SPR D_0c2a50c0;              /* driver tile */
extern SPR D_0c2a50f8;              /* front */
extern float D_0c2a5130;
extern float D_0c2a5134;
extern float D_0c2a5138;
extern float D_0c2a513c;
extern int D_0c2a5148;              /* 0 choosing, 1 chosen, 2 change of motion, 3 picked motion, 4 done */
extern int *D_0c2a514c;             /* driver picked */
extern VEC D_0c2a5150;              /* driver */
extern unsigned short D_0c2a515c;
extern int D_0c2a5168[4];           /* frame of each driver's motion */
extern VEC D_0c2a5178;              /* camera */
extern ANG D_0c2a5184;
extern LIGHT D_0c2a518c;
extern int D_0c2a51cc;              /* step */
extern int D_0c2a51d4;
extern int D_0c2a51dc;
extern int D_0c2a51e0;
extern int D_0c2a51f0;              /* 4: second set of drivers */
extern int D_0c2a51f4;
extern int *D_0c12f1a4[], *D_0c12f1d4[], *D_0c12f2d0[], *D_0c12f2e0[], D_0c12f430[];
extern float D_0c12f32c;            /* fog start */
extern VOICE *D_0c12f418[];
extern DRIVER D_0c12f450[];
extern int D_0c131dcc[];              /* faces: open and closed eyes and mouths */
extern int D_0c131df8[];
extern int D_0c131e4c[];
extern int D_0c131e78[];
extern int D_0c132454[];
extern int D_0c132474[];
extern int D_0c132498[];
extern int D_0c1324bc[];
extern int D_0c17720c;
extern float D_0c1ec080[129];       /* fog table */

const VEC D_0c0cf648 = { 0.0f, 0.0f, 1.0f };        /* light */
const VEC D_0c0cf654 = { 0.0f, 0.0f, 0.0f };        /* camera */
const VEC D_0c0cf660 = { 0.0f, 0.0f, -1.0f };       /* camera, looking */
const VEC D_0c0cf66c = { 0.0f, 0.0f, -1.0f };
const VEC D_0c0cf678 = { 1.0f, 0.0f, 0.0f };
const VEC D_0c0cf684 = { 0.0f, 1.0f, 0.0f };
const VEC D_0c0cf690 = { 0.0f, 0.0f, 1.0f };

void nlMatrixMode(int mode);
void nlUnitMatrix(void);
void nlPushUnitMatrix(void);
void nlPopMatrix(int n);
void nlTranslate(float x, float y, float z);
void nlTranslateV(VEC *v);
void nlTranslateNV(VEC *v);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlAddVector(VEC *a, VEC *b);
void nlCalcPoint(VEC *in, VEC *out);
void nlMakeModelViewMatrix(void);
void nlObjPutSetLightDirectionV(VEC *v);
void nlObjPutSetGlobalAmbience(float a);
void D_0c073b30(int color);
void nlSetFogVertexColor(int color);
void thunk_kmSetFogTable(float *tab);
void kmSetFogDensity(int w);
void Voice_ShutUp(int ch);
void Voice_Request(VOICE *v, int ch, int vol, int pan);
void Sound_Request(int no, int a);
void humanDraw(MOTION *motion, int kind, int frame, int a);
void VSklIpPlay(MOTION *from, int a, MOTION *to, int b, int kind, int c, float t);

void selectDrawDriver(int driver);
void selectSetDriverFace(void);
void selectPlayPickMotion(void);
void CarSel_SetLight(void);
void CarSel_SetFog(void);
void CarSel_Camera(void);
void selectInitSprites(void);
void selectDrawSprites(void);

void D_0c07d018(SPR *s);
void HomingPosX(float *x, float rate, float to);
void menuPutHelpBar(float x, float y, int n);
void selectInitBarSprite(void);
void selectInitPanelSprite(void);
void selectInitIconSprite(void);
void selectInitTileSprite(void);
void selectInitFrontSprite(void);
void selectDrawBar(void);
void selectDrawPanels(void);
void selectDrawCarIcons(void);
void selectDrawDriverTiles(void);
void selectPutHelpBar(void);

void selectDrawDriver(int driver)
{
    nlPushUnitMatrix();
    nlTranslateV(&D_0c2a5150);
    if (D_0c2a51cc == 1 || D_0c2a51cc == 2) nlTranslate(D_0c2a5138, 0.0f, 0.0f);
    nlRotateAY(D_0c2a515c);
    if (D_0c2a5148 <= 1) {
        humanDraw(D_0c12f450[driver].idle, D_0c12f450[driver].kind, D_0c2a5168[driver], 0);
        if (D_0c12f450[driver].idle->len - 1 > D_0c2a5168[driver]) D_0c2a5168[driver]++;
        else D_0c2a5168[driver] = 0;
    } else {
        selectSetDriverFace();
        selectPlayPickMotion();
        if (D_0c2a5148 == 3) {
            if (D_0c12f450[*D_0c2a514c].pick->len - 1 > D_0c2a5168[*D_0c2a514c]) {
                if (D_0c2a5148 >= 3 && *D_0c2a514c == driver) {
                    D_0c2a5168[*D_0c2a514c]++;
                    if (D_0c2a5168[*D_0c2a514c] == 30 && D_0c17720c != 0 && D_0c2a51f0 == 4) Sound_Request(0x501a9, 0);
                }
            }
        } else if (D_0c2a5148 >= 2) D_0c2a5168[*D_0c2a514c]++;
        if (D_0c12f450[*D_0c2a514c].pick->len - 1 <= D_0c2a5168[*D_0c2a514c]) {
            D_0c2a5148 = 4;
            *D_0c2a514c += D_0c2a51f0;
        }
    }
    nlPopMatrix(1);
}

void selectSetDriverFace(void)
{
    switch (*D_0c2a514c) {
    case 0:
        if (D_0c2a5168[*D_0c2a514c] >= 86) D_0c131dcc[0] = D_0c132454[1];
        else if (D_0c2a5168[*D_0c2a514c] >= 50) D_0c131dcc[0] = D_0c132454[3];
        else D_0c131dcc[0] = D_0c132454[1];
        break;
    case 1:
        if (D_0c2a5168[*D_0c2a514c] >= 111) D_0c131df8[5] = D_0c132474[3];
        else if (D_0c2a5168[*D_0c2a514c] >= 23) D_0c131df8[5] = D_0c132474[5];
        else D_0c131df8[5] = D_0c132474[3];
        if (D_0c2a5168[*D_0c2a514c] >= 124) D_0c131df8[2] = D_0c132474[6];
        else if (D_0c2a5168[*D_0c2a514c] >= 89) D_0c131df8[2] = D_0c132474[0];
        else if (D_0c2a5168[*D_0c2a514c] >= 23) D_0c131df8[2] = D_0c132474[4];
        else D_0c131df8[2] = D_0c132474[6];
        break;
    case 2:
        D_0c131e4c[0] = D_0c132498[0];
        break;
    case 3:
        D_0c131e78[5] = D_0c1324bc[1];
        D_0c131e78[2] = D_0c1324bc[0];
        break;
    }
}

void selectPlayPickMotion(void)
{
    float t;

    switch (D_0c2a51d4) {
    case 1:
        t = (float)D_0c2a5168[*D_0c2a514c] / (float)D_0c2a51e0;
        VSklIpPlay(D_0c12f450[*D_0c2a514c].idle, D_0c2a51dc, D_0c12f450[*D_0c2a514c].pick, 0, D_0c12f450[*D_0c2a514c].kind, 0, t);
        if (D_0c2a5168[*D_0c2a514c] == D_0c2a51e0 - 1) {
            D_0c2a51d4++;
            D_0c2a5168[*D_0c2a514c] = 0;
            D_0c2a5148 = 3;
            Voice_ShutUp(0);
            Voice_Request(D_0c12f418[*D_0c2a514c], 0, 127, 0);
            if (D_0c2a51f0 == 4) Sound_Request(0x308a9, 0);
            if (D_0c17720c != 0 && D_0c2a51f0 != 4) Sound_Request(0x501a9, 0);
        }
        break;
    case 2:
        humanDraw(D_0c12f450[*D_0c2a514c].pick, D_0c12f450[*D_0c2a514c].kind, D_0c2a5168[*D_0c2a514c], 0);
        break;
    }
}

void CarSel_SetLight(void)
{
    VEC v;

    v = D_0c0cf648;
    nlPushUnitMatrix();
    nlRotateAY(D_0c2a518c.y);
    nlRotateAX(D_0c2a518c.x);
    nlCalcPoint(&v, &D_0c2a518c.dir);
    nlPopMatrix(1);
    nlObjPutSetLightDirectionV(&D_0c2a518c.dir);
    nlObjPutSetGlobalAmbience(D_0c2a518c.ambience);
}

void CarSel_SetFog(void)
{
    float d = 1.1f, step = 0.005f;
    int i;

    D_0c073b30(0xffffff);
    nlSetFogVertexColor(0xffffff);
    for (i = 0; i <= 128; i++) {
        D_0c1ec080[i] = D_0c12f32c / d;
        d += step;
        if (i > 32) step += 0.0015f;
    }
    thunk_kmSetFogTable(D_0c1ec080);
    kmSetFogDensity(0x808f);
}

void CarSel_Camera(void)
{
    VEC p, q;

    p = D_0c0cf654;
    q = D_0c0cf660;
    nlAddVector(&p, &D_0c2a5178);
    nlMatrixMode(2);
    nlUnitMatrix();
    nlRotateAZ(-D_0c2a5184.z);
    nlRotateAX(-D_0c2a5184.x);
    nlRotateAY(-D_0c2a5184.y);
    nlTranslateNV(&p);
    nlMatrixMode(1);
    nlMakeModelViewMatrix();
}

void selectLoadAxes(void)       /* not called: copies the four directions and throws them away */
{
    VEC a, b, c, d;

    a = D_0c0cf66c;
    b = D_0c0cf678;
    c = D_0c0cf684;
    d = D_0c0cf690;
}

void selectInitSprites(void)
{
    selectInitBarSprite();
    selectInitPanelSprite();
    selectInitIconSprite();
    selectInitTileSprite();
    selectInitFrontSprite();
}

void selectInitBarSprite(void)
{
    SPR *s = &D_0c2a5018;

    s->tex = 98;
    s->z = 501.0f;
    s->x = 0.0f;
    s->y = 0.0f;
    s->w = 40.0f;
    s->h = 8.5f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->turn = 0;
    s->attr = 5;
    s->alpha = 1.0f;
    s->fade = 2;
}

void selectInitPanelSprite(void)
{
    SPR *s = &D_0c2a5050;

    s->y = 72.0f;
    s->z = 500.9f;
    s->w = 1.0f;
    s->h = 1.0f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->turn = 0;
    s->attr = 10;
    s->alpha = 1.0f;
    s->fade = 2;
}

void selectInitIconSprite(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        D_0c2a5088.x = 0.0f;
        D_0c2a5088.y = 0.0f;
        D_0c2a5088.z = 500.8f;
        D_0c2a5088.w = 1.0f;
        D_0c2a5088.h = 1.0f;
        D_0c2a5088.u0 = 0.0f;
        D_0c2a5088.v0 = 0.0f;
        D_0c2a5088.u1 = 1.0f;
        D_0c2a5088.v1 = 1.0f;
        D_0c2a5088.turn = 0;
        D_0c2a5088.attr = 10;
        D_0c2a5088.alpha = 1.0f;
        D_0c2a5088.fade = 2;
    }
}

void selectInitTileSprite(void)
{
    SPR *s = &D_0c2a50c0;

    s->x = 0.0f;
    s->y = 0.0f;
    s->z = 500.0f;
    s->w = 1.0f;
    s->h = 1.0f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->turn = 0;
    s->attr = 10;
    s->alpha = 1.0f;
    s->fade = 2;
}

void selectInitFrontSprite(void)
{
    SPR *s = &D_0c2a50f8;

    s->z = 499.5f;
    s->w = 1.0f;
    s->h = 1.0f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->turn = 0;
    s->attr = 10;
    s->alpha = 1.0f;
    s->fade = 2;
}

void selectDrawSprites(void)
{
    selectDrawBar();
    selectDrawPanels();
    selectDrawCarIcons();
    selectDrawDriverTiles();
    selectPutHelpBar();
}

void selectDrawBar(void)
{
    D_0c2a5018.turn = 0;
    D_0c07d018(&D_0c2a5018);
}

void selectDrawPanels(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (*D_0c2a514c == 3 && i == 2) break;
        if (D_0c2a51cc == 1) {
            if (D_0c2a513c < 0.0f) D_0c2a513c += 30.0f;
            else HomingPosX(&D_0c2a513c, 0.6f, 0.0f);
        }
        D_0c2a5050.x = i * 128 + 80 + D_0c2a513c;
        D_0c2a5050.tex = D_0c12f1a4[*D_0c2a514c][i];
        D_0c2a5050.turn = 0;
        D_0c07d018(&D_0c2a5050);
    }
}

void selectDrawCarIcons(void)
{
    int i, off;

    for (i = 0; i <= 3; i++) {
        if (i == *D_0c2a514c) {
            off = 0;
            D_0c2a5088.w = 0.5f;
            D_0c2a5088.h = 0.5f;
        } else {
            off = 1;
            D_0c2a5088.w = 1.0f;
            D_0c2a5088.h = 1.0f;
        }
        D_0c2a5088.x = i * 72 + 376;
        D_0c2a5088.y = 42.0f;
        D_0c2a5088.tex = D_0c12f1d4[i][off];
        D_0c2a5088.turn = 0;
        D_0c07d018(&D_0c2a5088);
    }
}

void selectDrawDriverTiles(void)
{
    int i, j, y = 0;
    VEC v = { 1.0f, 0.0f, 0.0f };

    if (D_0c2a51cc == 0) {
        if (D_0c2a5130 < 0.0f) D_0c2a5130 += 90.0f;
        else HomingPosX(&D_0c2a5130, 0.6f, 0.0f);
    } else if (D_0c2a51cc == 1) {
        if (D_0c2a5130 > 0.0f) D_0c2a5130 -= 60.0f;
        else HomingPosX(&D_0c2a5130, 0.6f, 0.0f);
        if (D_0c2a5138 < 0.0f) D_0c2a5138 += 2.0f;
        else HomingPosX(&D_0c2a5138, 0.6f, 0.0f);
    }
    if (D_0c2a51cc == 2) {
        if (D_0c2a5130 < 0.0f) D_0c2a5130 += 30.0f;
        else HomingPosX(&D_0c2a5130, 0.6f, 0.0f);
        if (D_0c2a5138 > 0.0f) D_0c2a5138 -= 1.0f;
        else D_0c2a5138 = 0.0f;
        if (D_0c2a5130 >= 0.0f && D_0c2a5130 < 0.01f) {
            if (D_0c2a5134 > 0.0f) D_0c2a5134 -= 49.0f;
            else if (D_0c2a5134 < 0.0f) D_0c2a5134 += 10.0f;
            else D_0c2a5134 = 0.0f;
        }
    }
    if (*D_0c2a514c == 3) y = -24;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (i != 3 || j != 2 || D_0c2a51f4 != 1) {
            D_0c2a50c0.x = (int)((float)((i - 2) * 128 + 334) + D_0c2a5130);
            D_0c2a50c0.y = (int)((j - 1) * 128 - D_0c12f430[*D_0c2a514c] + y + 280 + D_0c2a5134);
            D_0c2a50c0.turn = 0;
            if (D_0c2a51f4 == 0) D_0c2a50c0.tex = D_0c12f2d0[*D_0c2a514c][j * 4 + i];
            else D_0c2a50c0.tex = D_0c12f2e0[0][j * 4 + i];
            D_0c07d018(&D_0c2a50c0);
            }
        }
    }
}

void selectPutHelpBar(void)
{
    menuPutHelpBar(0.0f, 416.0f, 3);
}
