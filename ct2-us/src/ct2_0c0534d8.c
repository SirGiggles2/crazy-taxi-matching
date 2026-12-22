/* @unit 0C0534D8-0C054420 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C0534D8-0C054420: attract, title and SEGA logo screens (names from Crazy Taxi 1 where the twin has one) */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { char c[6]; } STR6;
typedef struct { VEC pos; SVEC ang; } LETTER;       /* one model of the SEGA logo */

typedef struct {
    int no;                     /* 00 */
    float x, y, z;              /* 04 */
    float sx, sy;               /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int ang;                    /* 28 */
    float f2c;                  /* 2C */
    int i30, flag;              /* 30 */
    char pad[0x18];             /* 38 */
} SPR;

typedef struct { int i0; float f4, f8, fc, f10, f14, f18, f1c, f20; char pad[176 - 36]; } LIGHT;

extern unsigned short D_0c2b0db4;
extern SPR D_0c2b0db8;
extern SPR D_0c2b0e58;
extern int D_0c2b0ea8;
extern int D_0c2b0eac;
extern int D_0c2b0eb0;
extern int D_0c2b0eb4;
extern LETTER D_0c2b0eb8[10];
extern int D_0c2b0f80;
extern VEC D_0c2b0f84;
extern float D_0c2b0f90;
extern float D_0c2b0f94;
extern float D_0c2b0f98;
extern float D_0c2b0f9c;
extern float D_0c2b0fa0;
extern float D_0c2b0fa4;
extern float D_0c2b0fa8;
extern SPR D_0c2b0fb8;
extern float D_0c1ea980[];
extern char *D_0c09e124;
extern float D_0c10bda8[16];
extern char D_0c10bde8[];
extern char D_0c10bdf4[];
extern char D_0c10be04[];
extern char D_0c10be18[];
extern char D_0c10be2c[];
extern char D_0c10be48[];
extern char D_0c10be60[];
extern char D_0c10be78[];
extern char D_0c10be8c[];
extern char D_0c10be98[];
extern char D_0c10be9c[];
extern STR6 D_0c10be9e;
extern int D_0c11c30c[];
extern void *D_0c13014c[10];
extern int D_0c130174[10][3];            /* sprites of a screen: number, x, y */
extern int D_0c1301ec[3][3];
extern float D_0c130214;
extern int D_0c13021c[13][3];
extern int D_0c3f99b0[];

void FUN_0c027f28(int font);
void FUN_0c02803a(int c0, int c1, int c2, int c3);
void pfSize(float w, float h);
void FUN_0c027fbe(float x, float y);
void FUN_0c02842e(char *s);
float FUN_0c02806c(char *s);
void FUN_0c028196(void);
void FUN_0c0281b6(char *s);
void FUN_0c0281d4(int n, int width);
void pfPutSEGALogo(void);
void FUN_0c026ce6(void);
void FUN_0c052dba(SPR *spr, int no, float x, float y);
void FUN_0c058f64(int *voice, int ch, int vol, int pan);
void FUN_0c06f550(int a, int b, int c);
void FUN_0c06f860(int color);
void FUN_0c06f880(int color);
void thunk_kmSetFogTable(float *tab);
void kmSetFogDensity(int density);
float nlRoundOff(float x);
void FUN_0c072230(VEC *in, VEC *out);
void nlMatrixMode(int mode);
void nlPushMatrix(float *m);
void nlPopMatrix(int n);
void nlUnitMatrix(void);
void FUN_0c073360(void);
void FUN_0c073a30(float x, float y, float z);
void FUN_0c073a60(VEC *v);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlScale(float x, float y, float z);
void nlPerspective(int ang, float aspect, float n, float f);
void FUN_0c074f20(float s);
void FUN_0c076230(float r, float g, float b);
void nlObjPut(void *obj);
void nlObjPutCheapEnvMap(void *obj);
void D_0c0768a0(float a, float b, float c);
void FUN_0c07ada0(SPR *spr);

void Init_Adv_Global_Parm(void);
void FUN_0c052eca(void);
void FUN_0c052f8c(void);
void FUN_0c053158(void);
void Put_Adv_Logo_Sprite(void);
void SEGA_LOGO_SetColor(void);
void FUN_0c053c00(int color);

/* Init_Adv_Sprite */
void mpvvlc_InitMbai(void)
{
    FUN_0c052eca();
    Init_Adv_Global_Parm();
    FUN_0c052f8c();
}

void Init_Adv_Global_Parm(void)
{
    float w;

    D_0c2b0db4 = 0;
    D_0c2b0ea8 = 0;
    FUN_0c027f28(1);
    pfSize(1.0f, 1.0f);
    w = FUN_0c02806c(D_0c10bde8);
    D_0c2b0f90 = nlRoundOff(320.0f - w * 0.5f);
    w = FUN_0c02806c(D_0c10bdf4);
    D_0c2b0f94 = nlRoundOff(320.0f - w * 0.5f);
    w = FUN_0c02806c(D_0c10be04);
    D_0c2b0f98 = nlRoundOff(320.0f - w * 0.5f);
    w = FUN_0c02806c(D_0c10be18);
    D_0c2b0f9c = nlRoundOff(320.0f - w * 0.5f);
    pfSize(1.0f, 1.0f);
    w = FUN_0c02806c(D_0c10be2c);
    D_0c2b0fa0 = nlRoundOff(320.0f - w * 0.5f);
    pfSize(1.0f, 1.0f);
    w = FUN_0c02806c(D_0c10be48);
    D_0c2b0fa4 = nlRoundOff(320.0f - w * 0.5f);
    pfSize(1.5f, 1.5f);
    w = FUN_0c02806c(D_0c10be60);
    D_0c2b0fa8 = nlRoundOff(320.0f - w * 0.5f);
}

/* Init_Adv_Title_LOGO */
void FUN_0c052eca(void)
{
    SPR *p = &D_0c2b0db8;

    p->x = 0.0f;
    p->y = 0.0f;
    p->z = 500.0f;
    p->sx = 1.0f;
    p->sy = 1.0f;
    p->u0 = 0.0f;
    p->v0 = 0.0f;
    p->u1 = 1.0f;
    p->v1 = 1.0f;
    p->ang = 0;
    p->flag = 5;
    p->f2c = 1.0f;
    p->i30 = 2;
    D_0c2b0eac = 640;
    D_0c2b0eb0 = 0;
    D_0c2b0eb4 = -1;
}

void FUN_0c052f8c(void)
{
    SPR *p = &D_0c2b0e58;

    p->x = 0.0f;
    p->y = 0.0f;
    p->z = 0.15f;
    p->sx = 1.0f;
    p->sy = 1.0f;
    p->u0 = 0.0f;
    p->v0 = 0.0f;
    p->u1 = 1.0f;
    p->v1 = 1.0f;
    p->ang = 0;
    p->flag = 10;
    p->f2c = 1.0f;
    p->i30 = 2;
}

/* Init_SEGA_LOGO */
void FUN_0c052fcc(void)
{
    LETTER *p;
    int i;

    nlMatrixMode(3);
    nlUnitMatrix();
    nlPerspective(0x1d28, 1.3333334f, 0.3f, 300.0f);
    nlMatrixMode(1);
    p = D_0c2b0eb8;
    for (i = 0; i < 10; i++) {
        p->pos.x = 320.0f;
        p->pos.y = 240.0f;
        p->pos.z = 0.0f;
        p->ang.x = 0;
        p->ang.y = 0;
        p->ang.z = 0;
        p++;
    }
    D_0c2b0f80 = 0;
    D_0c2b0f84.x = 0.0f;
    D_0c2b0f84.z = 0.0f;
    D_0c2b0f84.y = 36.0f;
    SEGA_LOGO_SetColor();
    FUN_0c053c00(0xffffff);
    D_0c0768a0(0.0f, 0.6f, 0.8f);
}

void FUN_0c05304a(void)
{
    if ((D_0c2b0db4 & 1) == 1) {
        FUN_0c053158();
    }
}

/* Start_Adv_Title_LOGO */
void FUN_0c05305e(int no, int press)
{
    FUN_0c06f550(0xffffc500, 0xffffc500, 0xffffc500);
    FUN_0c052eca();
    D_0c2b0eb0 = press;
    D_0c2b0db4 |= 1;
    if (no == 0) {
        FUN_0c058f64(D_0c11c30c, 0, 120, 0);
    } else if (no == -1) {
        D_0c2b0ea8 = 1;
        D_0c2b0eac = 0;
    }
    D_0c2b0eb4 = no;
}

void End_Adv_Title_LOGO(void)
{
    FUN_0c06f550(0xff000000, 0xff000000, 0xff000000);
    D_0c2b0db4 &= 0xfffe;
}

void FUN_0c053158(void)
{
    int x, i;

    if (D_0c2b0ea8 == 1) {
        Put_Adv_Logo_Sprite();
    }
    if (D_0c2b0eac > 0) {
        D_0c2b0eac -= 128;
    }
    D_0c2b0db8.z = 600.0f;
    for (x = 0; x < 640; x += 8) {
        FUN_0c052dba(&D_0c2b0db8, D_0c130174[0][0], D_0c130174[0][1] + x, D_0c130174[0][2]);
    }
    D_0c2b0db8.z = 500.0f;
    for (i = 1; i < sizeof(D_0c130174) / sizeof(D_0c130174[0]); i++) {
        FUN_0c052dba(&D_0c2b0db8, D_0c130174[i][0], D_0c130174[i][1] + D_0c2b0eac + 54, D_0c130174[i][2] + 95);
    }
    for (i = 0; i < sizeof(D_0c1301ec) / sizeof(D_0c1301ec[0]); i++) {
        FUN_0c052dba(&D_0c2b0db8, D_0c1301ec[i][0], D_0c1301ec[i][1] + D_0c2b0eac + 255, D_0c1301ec[i][2] + 421);
    }
    if (D_0c2b0eb0 == 1) {
        if (D_0c2b0eb4 != -1) {     /* two ifs, not &&: changes the registers of the calls */
            FUN_0c027f28(1);
            FUN_0c02803a(-1, -1, -1, -1);
            pfSize(1.0f, 1.0f);
            FUN_0c027fbe(380.0f, 320.0f);
            FUN_0c02842e(D_0c10be78);
        }
    }
}

void Put_Adv_Logo_Sprite(void)
{
    D_0c2b0e58.no = 95;
    D_0c2b0e58.flag = 0x2005;
    D_0c2b0e58.sx = 40.0f;
    D_0c2b0e58.sy = 30.0f;
    D_0c2b0e58.z = 490.0f;
    D_0c2b0e58.f2c = 0.5f;
    FUN_0c076230(0.0f, 0.0f, 0.0f);
    FUN_0c07ada0(&D_0c2b0e58);
}

/* Put_Adv_InsertCoin */
void FUN_0c05332a(void)
{
    FUN_0c027f28(1);
    FUN_0c02803a(-1, -1, -1, -1);
    pfSize(1.0f, 1.0f);
    FUN_0c027fbe(D_0c2b0f90, 424.0f);
    FUN_0c02842e(D_0c10bde8);
}

/* Put_Adv_InsertMoreCoin */
void FUN_0c053360(void)
{
    FUN_0c027f28(1);
    FUN_0c02803a(-1, -1, -1, -1);
    pfSize(1.0f, 1.0f);
    FUN_0c027fbe(D_0c2b0f94, 376.0f);
    FUN_0c02842e(D_0c10bdf4);
}

/* Put_Press_Start */
void FUN_0c053396(void)
{
    FUN_0c027f28(1);
    FUN_0c02803a(-1, -1, -1, -1);
    pfSize(1.0f, 1.0f);
    FUN_0c027fbe(D_0c2b0f98, 376.0f);
    FUN_0c02842e(D_0c10be04);
}

void Put_Adv_FreePlay(void)
{
    FUN_0c027f28(1);
    FUN_0c02803a(-1, -1, -1, -1);
    pfSize(1.0f, 1.0f);
    FUN_0c027fbe(D_0c2b0f9c, 378.0f);
    FUN_0c02842e(D_0c10be18);
}

/* Put_Adv_Credits */
void FUN_0c053456(int credit, int num, int den)
{
    float w;

    if (credit > 99) credit = 99;
    if (num > 9) num = 9;
    if (den > 9) den = 9;
    FUN_0c028196();
    FUN_0c027f28(1);
    FUN_0c02803a(-1, -1, -1, -1);
    pfSize(1.0f, 1.0f);
    FUN_0c0281b6(D_0c10be8c);
    if (credit != 0 || num == 0) {
        FUN_0c0281d4(credit, 0);
    }
    if (num != 0) {
        FUN_0c0281b6(D_0c10be98);
        FUN_0c0281d4(num, 0);
        FUN_0c0281b6(D_0c10be9c);
        FUN_0c0281d4(den, 0);
    }
    w = FUN_0c02806c(D_0c09e124) * 0.5f;
    FUN_0c027fbe(nlRoundOff(320.0f - w), 422.0f);
    FUN_0c02842e(D_0c09e124);
}

/* Put_Adv_Rating */
void FUN_0c053510(void)
{
    STR6 s;

    s = D_0c10be9e;
    FUN_0c027f28(1);
    FUN_0c02803a(0xff00ff00, 0xff00ff00, 0xff00ff00, 0xff00ff00);
    pfSize(1.0f, 1.0f);
    FUN_0c027fbe(D_0c2b0fa0, 70.0f);
    FUN_0c02842e(D_0c10be2c);
    pfSize(1.0f, 1.0f);
    FUN_0c027fbe(D_0c2b0fa4, 200.0f);
    FUN_0c02842e(D_0c10be48);
    pfSize(1.5f, 1.5f);
    FUN_0c027fbe(D_0c2b0fa8, 250.0f);
    FUN_0c02842e(D_0c10be60);
    FUN_0c02803a(-1, -1, -1, -1);
    pfSize(1.0f, 1.0f);
    FUN_0c027fbe(239.0f, 386.0f);
    pfPutSEGALogo();
    FUN_0c076230(0.0f, 0.0f, 1.0f);
    FUN_0c026ce6();
}

/* Model_Put_Sprite */
void FUN_0c053668(int x, int y, void *obj, SVEC ang, float scale)
{
    nlMatrixMode(3);
    nlPushMatrix(D_0c10bda8);
    nlMatrixMode(2);
    FUN_0c073360();
    nlMatrixMode(1);
    FUN_0c073360();
    FUN_0c073a30(x - 320, 240 - y, -0.3f);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlRotateAZ(ang.z);
    nlScale(scale, scale, 1.0f);
    nlObjPut(obj);
    nlPopMatrix(1);
    nlMatrixMode(2);
    nlPopMatrix(1);
    nlMatrixMode(3);
    nlPopMatrix(1);
    nlMatrixMode(1);
}

/* Model_Put_Sprite2 */
void FUN_0c05370e(int x, int y, void *obj, SVEC ang, float scale)
{
    nlMatrixMode(3);
    nlPushMatrix(D_0c10bda8);
    nlMatrixMode(2);
    FUN_0c073360();
    nlMatrixMode(1);
    FUN_0c073360();
    FUN_0c073a30(x - 320, 240 - y, 10.0f);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlRotateAZ(ang.z);
    nlScale(scale, scale, 1.0f);
    nlObjPut(obj);
    nlPopMatrix(1);
    nlMatrixMode(2);
    nlPopMatrix(1);
    nlMatrixMode(3);
    nlPopMatrix(1);
    nlMatrixMode(1);
}

void Model_Put_Sprite3D(int x, int y, void *obj, SVEC ang, float scale)
{
    nlMatrixMode(3);
    nlPushMatrix(D_0c10bda8);
    nlMatrixMode(2);
    FUN_0c073360();
    nlMatrixMode(1);
    FUN_0c073360();
    FUN_0c073a30((x - 320) * 0.001f, (240 - y) * 0.001f, -0.6f);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlRotateAZ(ang.z);
    nlScale(scale, scale, scale);
    nlScale(scale * 0.001f, scale * 0.001f, scale * 0.001f);
    FUN_0c074f20(scale * 0.001f);
    nlObjPut(obj);
    nlPopMatrix(1);
    nlMatrixMode(2);
    nlPopMatrix(1);
    nlMatrixMode(3);
    nlPopMatrix(1);
    nlMatrixMode(1);
}

/* Put_Motion2D */
void FUN_0c0538f4(int x, int y, SVEC ang, float scale)
{
    nlMatrixMode(3);
    nlPushMatrix(D_0c10bda8);
    nlMatrixMode(2);
    FUN_0c073360();
    nlMatrixMode(1);
    FUN_0c073360();
    FUN_0c073a30(x - 320, 240 - y, -0.3f);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlRotateAZ(ang.z);
    nlScale(scale, scale, scale);
    nlPopMatrix(1);
    nlMatrixMode(2);
    nlPopMatrix(1);
    nlMatrixMode(3);
    nlPopMatrix(1);
    nlMatrixMode(1);
}

/* Put_SEGA_LOGO2 */
void FUN_0c053992(void)
{
    VEC pos[10];
    int i;

    nlPushMatrix(0);
    FUN_0c073a30(0.0f, 0.0f, -38.0f);
    if (D_0c2b0f80 < 120) {
        for (i = 0; i < 10; i++) {
            FUN_0c073360();
            nlRotateAZ(i * 0x1999);
            FUN_0c072230(&D_0c2b0f84, &pos[i]);
            nlPopMatrix(1);
            if (D_0c2b0f84.y > 0.0f) {
                if (i < 3 || i > 7) {
                    D_0c2b0eb8[i].ang.x -= 0x222;
                } else {
                    D_0c2b0eb8[i].ang.x += 0x222;
                }
            }
            nlPushMatrix(0);
            FUN_0c073a60(&pos[i]);
            nlRotateAX(D_0c2b0eb8[i].ang.x);
            nlObjPutCheapEnvMap(D_0c13014c[i]);
            nlObjPut(D_0c13014c[i]);
            nlPopMatrix(1);
        }
        if (D_0c2b0f84.y > 0.0f) {
            D_0c2b0f84.y -= 0.3f;
        }
        D_0c2b0f80++;
        FUN_0c06f550(0xff000000, 0xff000000, 0xff000000);
    } else {
        nlObjPut(D_0c3f99b0);
        D_0c2b0e58.flag = 0x2005;
        FUN_0c052dba(&D_0c2b0e58, 27, 109.0f, 148.0f);
        FUN_0c052dba(&D_0c2b0e58, 28, 237.0f, 148.0f);
        D_0c2b0e58.z -= 0.02f;
        FUN_0c052dba(&D_0c2b0e58, 95, 525.0f, 184.0f);
        D_0c2b0e58.z -= 0.02f;
        FUN_0c052dba(&D_0c2b0e58, 32, 493.0f, 180.0f);
        D_0c2b0e58.z += 0.04f;
        FUN_0c06f550(-1, -1, -1);
    }
    nlPopMatrix(1);
}

void SEGA_LOGO_SetColor(void)
{
    LIGHT l;

    l.f4 = 0.0f;
    l.f8 = 1.0f;
    l.fc = 1.0f;
    l.f10 = 1.0f;
    l.f14 = 0.0f;
    l.f18 = 1.0f;
    l.f1c = 1.0f;
    l.f20 = 1.0f;
}

/* SEGA_LOGO_SetFog */
void FUN_0c053c00(int color)
{
    int i;
    float d = 1.1f, step = 0.005f;

    FUN_0c06f860(color);
    FUN_0c06f880(0xffffff);
    D_0c130214 = 0.0f;
    for (i = 0; i <= 128; i++) {
        D_0c1ea980[i] = D_0c130214 / d;
        d += step;
        if (i > 32) step += 0.0015f;
    }
    thunk_kmSetFogTable(D_0c1ea980);
    kmSetFogDensity(0x808f);
}

void FUN_0c053c5c(void)
{
    SPR *p = &D_0c2b0fb8;

    p->z = 1.0f;
    p->sx = 1.0f;
    p->sy = 1.0f;
    p->u0 = 0.0f;
    p->v0 = 0.0f;
    p->u1 = 1.0f;
    p->v1 = 1.0f;
    p->ang = 0;
    p->f2c = 1.0f;
    p->i30 = 2;
    p->flag = 5;
    FUN_0c06f550(-1, -1, -1);
}

void FUN_0c053c98(void)
{
    int i;

    for (i = 0; i < sizeof(D_0c13021c) / sizeof(D_0c13021c[0]); i++) {
        D_0c2b0fb8.no = D_0c13021c[i][0];
        D_0c2b0fb8.x = D_0c13021c[i][1] + 122;
        D_0c2b0fb8.y = D_0c13021c[i][2] + 118;
        FUN_0c07ada0(&D_0c2b0fb8);
    }
}
