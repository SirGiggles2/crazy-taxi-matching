/* @unit 0C04EDBC-0C0502EC -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C04EDBC-0C0502EC: driver select screen: set up, run, read the buttons and the stick, draw the driver and the sprites (names in comments from Crazy Taxi 1). */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { VEC dir; float ambience; unsigned short x, y; } LIGHT;
typedef struct {
    int on, trg, i8, ic;        /* 00: buttons held, just pressed */
    unsigned short x[4];        /* 10: stick left and right, right and left trigger, stick up and down */
    char p18[0x13];
    unsigned char type;         /* 2B: kind of controller */
} PAD;
typedef struct { unsigned int len; } MOTION;        /* frames */
typedef struct {
    unsigned short ang;         /* 00: the way he stands */
    int idle, pick;             /* 04: motions waiting and picked, offsets from FUN_0c06cbe2() */
    int kind;                   /* 0C */
} DRIVER;
typedef struct {                /* blend of two motions */
    MOTION *from;
    float a;
    MOTION *to;
    float b;
    float t;
} BLEND;
typedef struct {
    int no;                     /* 00 */
    float x, y, z;              /* 04 */
    float sx, sy;               /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int ang;                    /* 28 */
    float alpha;                /* 2C */
    int fade, flag;             /* 30 */
    int color;                  /* 38 */
    char pad[0x14];             /* 3C */
} SPR;
typedef struct { float x, y; } POS2;

extern int D_0c2afdf8;              /* driver chosen with 0x202 held */
extern int D_0c2afdfc;              /* driver chosen with 8 held */
extern SPR D_0c2afe00;              /* bar */
extern SPR D_0c2afe50;              /* panel */
extern SPR D_0c2afea0;              /* car icon */
extern SPR D_0c2afef0;              /* driver tile */
extern float D_0c2aff40;            /* tiles: x, y */
extern float D_0c2aff44;
extern float D_0c2aff48;            /* driver: x */
extern float D_0c2aff4c;            /* panels: x and y */
extern int D_0c2aff50;
extern int D_0c2aff54;
extern int D_0c2aff58;              /* 0 choosing, 1 chosen, 2 wait, 3 change of motion, 4 blend, 5 picked motion, 6 done */
extern int *D_0c2aff5c;             /* driver picked */
extern VEC D_0c2aff60;              /* driver */
extern unsigned short D_0c2aff6c;
extern int D_0c2aff70;              /* driver drawn before */
extern int D_0c2aff74;
extern int D_0c2aff78[8];           /* frame of each driver's motion */
extern VEC D_0c2aff98;              /* camera */
extern SVEC D_0c2affa4;
extern LIGHT D_0c2affac;
extern int D_0c2affc8;
extern int D_0c2affcc;              /* time left */
extern int D_0c2affd0;
extern char D_0c2affd4;             /* triggers used */
extern int D_0c2affd8;              /* buttons and stick, repeated */
extern int D_0c2affdc;              /* the same, before */
extern int D_0c2affe0;
extern int D_0c2affe4;
extern int D_0c2affe8;              /* frames to the next repeat */
extern int D_0c2affec;              /* step */
extern int D_0c2afff0;
extern int D_0c2afff4;
extern int D_0c2afff8;
extern int D_0c2afffc;
extern int D_0c2b0000;              /* frames of the blend */
extern int D_0c2b0004;              /* stick before */
extern int D_0c2b0008;
extern int D_0c2b000c;
extern int D_0c2b0010;              /* 8, 16: second and third set of drivers */
extern int D_0c2b0014;              /* set shown: 0, 1, 2 */
extern int D_0c12f8ac[3][3];         /* sprite, x, y */
extern int D_0c12f8d0[];            /* color of each driver */
extern POS2 D_0c12fa10[9];
extern int **D_0c12fa58[];
extern int *D_0c12fab8[];
extern POS2 D_0c12fc38[6];
extern POS2 D_0c12fc68[];
extern int *D_0c12fcb8[];
extern float D_0c12fd48;            /* fog start */
extern int D_0c12fd4c[];
extern int *D_0c12fe24[];
extern int *D_0c12ff04[];
extern int D_0c12ff24;
extern int D_0c12ff28;
extern DRIVER D_0c12ff2c[];
extern int D_0c173d80;              /* driver */
extern PAD D_0c1ea858[];
extern float D_0c1ea900;            /* stick, triggers */
extern float D_0c1ea904;
extern float D_0c1ea908;
extern float D_0c1ea980[];          /* fog table */
extern unsigned short D_0c28ce98;   /* controllers plugged in and pressed */

extern VEC D_0c10bbec;              /* where the driver stands */
extern VEC D_0c10bbf8;              /* where the camera is */
extern VEC D_0c10bc04;              /* light */
extern VEC D_0c10bc10;              /* camera */
extern VEC D_0c10bc1c;              /* camera, looking */
extern VEC D_0c10bc28;
extern VEC D_0c10bc34;
extern VEC D_0c10bc40;
extern VEC D_0c10bc4c;
extern VEC D_0c10bc58;

void nlMatrixMode(int mode);
void nlUnitMatrix(void);
void nlPerspective(int ang, float aspect, float n, float f);
void nlPopMatrix(int n);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlAddVector(VEC *a, VEC *b);
void nlObjPutSetLightDirectionV(VEC *v);
void thunk_kmSetFogTable(float *tab);
void kmSetFogDensity(int w);
void Voice_ShutUp(int ch);
void FUN_0c01e9e2(int vol, int time);               /* gdc_FadeStopStreamSong */
void US_0c0345f8(float x, float y, int n);          /* menuPutHelpBar */
void FUN_0c048fd6(float *x, float rate, float to);  /* HomingPosX */
void FUN_0c04fbf0(void);                            /* Init_nd_Sprite */
void FUN_0c050104(void);                            /* hudDraw */
void FUN_0c058ca6(int no, int a);                   /* Sound_Request */
void FUN_0c058f64(int *v, int ch, int vol, int pan);/* Voice_Request */
int FUN_0c059074(int ch);
void FUN_0c05a338(void);
void FUN_0c05d1b4(MOTION *motion, float frame, int a);
void FUN_0c05d1bc(int kind, int a);
void FUN_0c05f1b6(BLEND *b, int a);
void FUN_0c05f43a(VEC *v);
char *FUN_0c06cbe2(void);                           /* start of the motion data */
void FUN_0c06f550(int a, int b, int c);             /* nlSetBackColor */
void FUN_0c06f860(int color);
void FUN_0c06f880(int color);                       /* nlSetFogVertexColor */
void FUN_0c072230(VEC *in, VEC *out);               /* nlCalcPoint */
void FUN_0c072290(VEC *in, VEC *out);               /* nlCalcVector */
void FUN_0c073360(void);                            /* nlPushUnitMatrix */
void FUN_0c073a30(float x, float y, float z);       /* nlTranslate */
void FUN_0c073a40(VEC *v);                          /* nlTranslateNV */
void FUN_0c073a60(VEC *v);                          /* nlTranslateV */
void FUN_0c074070(void);                            /* nlMakeModelViewMatrix */
void FUN_0c076130(float power);                     /* nlObjPutSetGlobalAmbience */
void FUN_0c07ada0(SPR *s);
#define fabsf(x) _builtin_fabsf(x)
extern float _builtin_fabsf(float);

void FUN_0c04e9ac(void);
void FUN_0c04eb10(void);
void FUN_0c04ebe2(void);
void FUN_0c04ec04(void);
void FUN_0c04edcc(void);
void FUN_0c04ede4(void);
void FUN_0c04ef02(int driver);
void FUN_0c04f050(void);
void FUN_0c04f224(void);
void CarSel_SetFog(void);
void CarSel_Camera(void);
void FUN_0c04f40a(void);
void FUN_0c04f41c(void);
void FUN_0c04f45c(void);
void FUN_0c04f494(void);
void FUN_0c04f4d8(void);
void FUN_0c04f518(void);
void FUN_0c04f574(void);
void FUN_0c04f660(void);
void FUN_0c04f70e(void);
void FUN_0c04f826(void);

/* nd_CarSelInit */
void FUN_0c04e6bc(void)
{
    int i;

    nlMatrixMode(3);
    nlUnitMatrix();
    nlPerspective(7464, 1.3333334f, 0.3f, 300.0f);
    nlMatrixMode(1);
    D_0c2affac.x = 0xeb00;
    D_0c2affac.y = 0xf200;
    D_0c2affac.ambience = 0.8f;
    D_0c2affc8 = 8;
    FUN_0c04f224();
    CarSel_SetFog();
    D_0c2aff98 = D_0c10bbf8;
    D_0c2affa4.x = 0;
    D_0c2affa4.y = 0;
    D_0c2affa4.z = 0;
    for (i = 0; i < 8; i++) D_0c2aff78[i] = 0;
    D_0c2aff50 = 0;
    D_0c2aff54 = 0;
    D_0c2aff60 = D_0c10bbec;
    D_0c2aff6c = D_0c12ff2c[0].ang;
    D_0c2aff70 = 25;
    D_0c2aff74 = 25;
    D_0c2b0010 = 0;
    D_0c12fd48 = 0.0f;
    FUN_0c04fbf0();
    FUN_0c04f40a();
    D_0c2affcc = 959;
    D_0c2aff58 = 0;
    D_0c2affd0 = 0;
    D_0c2affec = 2;
    D_0c2affe0 = 0;
    D_0c2affe4 = 0;
    D_0c2affd4 = 0;
    D_0c2affd8 = 0;
    D_0c2affe8 = 0;
    D_0c2afff0 = 0;
    D_0c2afff4 = 0;
    D_0c2afff8 = 0;
    D_0c2afffc = 0;
    D_0c2b0000 = 0;
    D_0c2b0004 = (int)D_0c1ea900;
    D_0c2b0008 = 0;
    D_0c2b000c = 0;
    D_0c2afdf8 = 0;
    D_0c2afdfc = 0;
    D_0c2aff40 = 0.0f;
    D_0c2aff44 = 0.0f;
    D_0c2b0014 = 0;
    D_0c12ff24 = 1;
}

/* nd_CarSelExec */
void FUN_0c04e88e(int *driver)
{
    nlUnitMatrix();
    D_0c2aff5c = driver;
    FUN_0c04f224();
    CarSel_SetFog();
    FUN_0c06f550(-1, -1, -1);
    if (D_0c2aff58 == 0) {
        if (D_0c2affcc < 944) FUN_0c04ebe2();
        FUN_0c04e9ac();
        FUN_0c04eb10();
    }
    FUN_0c050104();
    FUN_0c04f518();
    FUN_0c04edcc();
    CarSel_Camera();
    if (D_0c2affcc >= 944) D_0c2affcc--;
    if (D_0c12ff24 != 0 && FUN_0c059074(0) == 0) {
        Voice_ShutUp(0);
        FUN_0c058f64(D_0c12fd4c, 0, 110, 0);
        D_0c12ff24 = 0;
    }
    D_0c2b0004 = (int)D_0c1ea900;
}

/* CarSel_SetBackColor; not called here */
void FUN_0c04e92c(void)
{
    int color = D_0c12f8d0[D_0c173d80 % 8];

    FUN_0c06f550(color, color, color);
}

/* CarSel_Time_Count */
void FUN_0c04e9ac(void)
{
    int end = 0, n = 0;
    int port, rep;

    if (D_0c2aff58 == 0) if (D_0c2affcc < 944) {
        port = D_0c28ce98;
        if (port & 4) n++;
        if (port & 8) n++;
        rep = D_0c2affd8;
        if ((rep & 0x10000) && D_0c2b0014 < n) {
            D_0c2b0014++;
            D_0c2aff44 = 480.0f;
        } else if ((rep & 0x20000) && D_0c2b0014 > 0) {
            D_0c2b0014--;
            D_0c2aff44 = 480.0f;
        }
        switch (D_0c2b0014) {
        default:
        case 0: D_0c2b0010 = 0; break;
        case 1: D_0c2b0010 = 8; break;
        case 2: D_0c2b0010 = 16; break;
        }
        if ((D_0c1ea858[0].type != 1 && !(D_0c1ea858[0].on & ~0x20c)) || (D_0c1ea858[0].type == 1 && !(D_0c1ea858[0].on & ~14))) {
            if (D_0c1ea858[0].trg == 4 && (D_0c1ea858[0].on & 0x202)) D_0c2afdf8 = 1;
            if (D_0c1ea858[0].trg == 4 && (D_0c1ea858[0].on & 8)) D_0c2afdfc = 1;
        }
        if (D_0c2affcc == 0 || (D_0c1ea858[0].trg & 4)) end = 1;
        if (end) {
            D_0c2aff58 = 1;
            D_0c2afff4++;
            FUN_0c01e9e2(60, 240);
            Voice_ShutUp(0);
            FUN_0c058f64(D_0c12fe24[*D_0c2aff5c], 0, 110, 0);
        }
    }
}

/* CarSel_IO */
void FUN_0c04eb10(void)
{
    if (D_0c2aff70 != *D_0c2aff5c) {
        D_0c2aff70 = *D_0c2aff5c;
        D_0c2aff60 = D_0c10bbec;
        D_0c2aff6c = D_0c12ff2c[*D_0c2aff5c].ang;
        if (D_0c2affec == 0) {
            D_0c2aff40 = -320.0f;
        } else if (D_0c2affec == 1) {
            D_0c2aff4c = -179.0f;
            D_0c2aff40 = 322.0f;
            D_0c2aff48 = -17.0f;
        } else if (D_0c2affec == 2) {
            D_0c2aff40 = 320.0f;
            D_0c2aff48 = -9.0f;
            D_0c2aff4c = 0.0f;
        }
    }
}

/* CarSel_ChangeCar */
void FUN_0c04ebe2(void)
{
    if (D_0c1ea904 < 0.2f) D_0c2affd4 |= 1;
    if (D_0c1ea908 < 0.2f) D_0c2affd4 |= 16;
    FUN_0c04ec04();
}

/* buttons and stick with repeat, step the driver (FUN_0c04ebe2 runs on into it; not in functions.txt) */
void FUN_0c04ec04(void)
{
    D_0c2affd8 = 0;
    if ((D_0c1ea858[0].on & 128) || (D_0c1ea858[0].trg & 128) || D_0c1ea858[0].x[0] > 0xb000) D_0c2affd8 |= 128;
    else if ((D_0c1ea858[0].on & 64) || (D_0c1ea858[0].trg & 64) || D_0c1ea858[0].x[0] < 0x5000) D_0c2affd8 |= 64;
    if ((D_0c1ea858[0].on & 16) || (D_0c1ea858[0].trg & 16) || D_0c1ea858[0].x[3] < 0x5000) D_0c2affd8 |= 16;
    else if ((D_0c1ea858[0].on & 32) || (D_0c1ea858[0].trg & 32) || D_0c1ea858[0].x[3] > 0xb000) D_0c2affd8 |= 32;
    if ((D_0c1ea858[0].on & 0x10000) || (D_0c1ea858[0].trg & 0x10000) || D_0c1ea858[0].x[1] > 0x8000) D_0c2affd8 |= 0x10000;
    if ((D_0c1ea858[0].on & 0x20000) || (D_0c1ea858[0].trg & 0x20000) || D_0c1ea858[0].x[2] > 0x8000) D_0c2affd8 |= 0x20000;
    if (D_0c2affd8 != D_0c2affdc) {
        if (D_0c2affdc == 0 && D_0c2affd8 != 0) {
            D_0c2affe8 = 40;
            D_0c2affdc = D_0c2affd8;
        } else {
            D_0c2affdc = D_0c2affd8;
            D_0c2affd8 = 0;
        }
    } else if (D_0c2affd8 != 0) {
        if (D_0c2affe8 == 0) D_0c2affe8 = 20;
        else {
            D_0c2affd8 = 0;
            D_0c2affe8--;
        }
    }
    if (D_0c2aff44 == 0.0f) {
        if (D_0c28ce98 & 32) {
            if (D_0c2affd8 & 16) if (*D_0c2aff5c >= 4) *D_0c2aff5c -= 4;
            if (D_0c2affd8 & 32) if (*D_0c2aff5c < 4) *D_0c2aff5c += 4;
        }
        if (D_0c2affd8 & 128) if ((*D_0c2aff5c & 3) < 3) (*D_0c2aff5c)++;
        if (D_0c2affd8 & 64) if ((*D_0c2aff5c & 3) > 0) (*D_0c2aff5c)--;
    }
}

/* CarSel_Select */
void FUN_0c04edcc(void)
{
    if (D_0c2aff54 == 0) FUN_0c04ede4();
    FUN_0c04ef02(*D_0c2aff5c);
}

/* CarSel_GotoMotion */
void FUN_0c04ede4(void)
{
    switch (D_0c2aff58) {
    case 1:
        if (*D_0c2aff5c == 2) {
            if (D_0c2aff78[*D_0c2aff5c] < 21 || D_0c2aff78[*D_0c2aff5c] > 98) {
                D_0c2aff58 = 2;
                D_0c2b0000 = 16;
            }
        } else if (*D_0c2aff5c == 3) {
            if (D_0c2aff78[*D_0c2aff5c] < 5 || (D_0c2aff78[*D_0c2aff5c] > 92 && D_0c2aff78[*D_0c2aff5c] <= 97) || D_0c2aff78[*D_0c2aff5c] > (int)((MOTION *)(FUN_0c06cbe2() + D_0c12ff2c[*D_0c2aff5c].idle))->len - 5) {
                D_0c2aff58 = 2;
                D_0c2b0000 = 8;
            }
        } else {
            D_0c2aff58 = 2;
            D_0c2b0000 = 16;
        }
        D_0c12ff28 = 32 - D_0c2b0000;
        break;
    case 2:
        D_0c12ff28--;
        if (D_0c12ff28 <= 0) D_0c2aff58 = 3;
        break;
    case 3:
        D_0c2afffc = D_0c2aff78[*D_0c2aff5c];
        D_0c2aff78[*D_0c2aff5c] = 0;
        D_0c2aff58 = 4;
        break;
    }
}

/* selectDrawDriver */
void FUN_0c04ef02(int driver)
{
    FUN_0c073360();
    FUN_0c073a60(&D_0c2aff60);
    if (D_0c2affec == 1 || D_0c2affec == 2) FUN_0c073a30(D_0c2aff48, 0.0f, 0.0f);
    nlRotateAY(D_0c2aff6c);
    if (D_0c2aff58 <= 3) {
        FUN_0c05d1b4((MOTION *)(FUN_0c06cbe2() + D_0c12ff2c[driver].idle), (float)D_0c2aff78[driver], 0);
        FUN_0c05d1bc(D_0c12ff2c[driver].kind, 0);
        if ((int)((MOTION *)(FUN_0c06cbe2() + D_0c12ff2c[driver].idle))->len - 1 > D_0c2aff78[driver]) D_0c2aff78[driver]++;
        else D_0c2aff78[driver] = 0;
    } else {
        FUN_0c04f050();
        if (D_0c2aff58 == 5) {
            if ((int)((MOTION *)(FUN_0c06cbe2() + D_0c12ff2c[*D_0c2aff5c].pick))->len - 1 > D_0c2aff78[*D_0c2aff5c]) {
                if (D_0c2aff58 >= 5 && *D_0c2aff5c == driver) D_0c2aff78[*D_0c2aff5c]++;
            }
        } else if (D_0c2aff58 >= 4) D_0c2aff78[*D_0c2aff5c]++;
        if ((int)((MOTION *)(FUN_0c06cbe2() + D_0c12ff2c[*D_0c2aff5c].pick))->len - 1 <= D_0c2aff78[*D_0c2aff5c]) {
            D_0c2aff58 = 6;
            *D_0c2aff5c += D_0c2b0010;
        }
    }
    nlPopMatrix(1);
}

/* selectPlayPickMotion */
void FUN_0c04f050(void)
{
    BLEND b;
    float t;

    switch (D_0c2afff4) {
    case 1:
        t = (float)D_0c2aff78[*D_0c2aff5c] / (float)D_0c2b0000;
        b.from = (MOTION *)(FUN_0c06cbe2() + D_0c12ff2c[*D_0c2aff5c].idle);
        b.a = (float)D_0c2afffc;
        b.to = (MOTION *)(FUN_0c06cbe2() + D_0c12ff2c[*D_0c2aff5c].pick);
        b.b = 0.0f;
        b.t = t;
        FUN_0c05f1b6(&b, 0);
        FUN_0c05d1bc(D_0c12ff2c[*D_0c2aff5c].kind, 0);
        if (D_0c2aff78[*D_0c2aff5c] == D_0c2b0000 - 1) {
            D_0c2afff4++;
            D_0c2aff78[*D_0c2aff5c] = 0;
            D_0c2aff58 = 5;
            Voice_ShutUp(1);
            FUN_0c058f64(D_0c12ff04[*D_0c2aff5c], 1, 120, 0);
            if (D_0c2b0010 == 8) FUN_0c058ca6(0xa05a9, 0);
            else if (D_0c2b0010 == 16) FUN_0c058ca6(0xc05a9, 0);
        }
        break;
    case 2:
        FUN_0c05d1b4((MOTION *)(FUN_0c06cbe2() + D_0c12ff2c[*D_0c2aff5c].pick), (float)D_0c2aff78[*D_0c2aff5c], 0);
        FUN_0c05d1bc(D_0c12ff2c[*D_0c2aff5c].kind, 0);
        break;
    }
}

/* CarSel_SetLight */
void FUN_0c04f224(void)
{
    VEC v, w;

    v = D_0c10bc04;
    FUN_0c073360();
    nlRotateAY(D_0c2affac.y);
    nlRotateAX(D_0c2affac.x);
    FUN_0c072230(&v, &D_0c2affac.dir);
    nlPopMatrix(1);
    nlObjPutSetLightDirectionV(&D_0c2affac.dir);
    FUN_0c076130(D_0c2affac.ambience);
    FUN_0c073360();
    nlRotateAY(0xa80);
    nlRotateAX(0x3000);
    FUN_0c072290(&v, &w);
    FUN_0c05f43a(&w);
    nlPopMatrix(1);
}

void CarSel_SetFog(void)
{
    float d = 1.1f, step = 0.005f;
    int i;

    FUN_0c06f860(0xffffff);
    FUN_0c06f880(0xffffff);
    for (i = 0; i <= 128; i++) {
        D_0c1ea980[i] = D_0c12fd48 / d;
        d += step;
        if (i > 32) step += 0.0015f;
    }
    thunk_kmSetFogTable(D_0c1ea980);
    kmSetFogDensity(0x808f);
}

void CarSel_Camera(void)
{
    VEC p, q;

    p = D_0c10bc10;
    q = D_0c10bc1c;
    nlAddVector(&p, &D_0c2aff98);
    nlMatrixMode(2);
    nlUnitMatrix();
    nlRotateAZ(-D_0c2affa4.z);
    nlRotateAX(-D_0c2affa4.x);
    nlRotateAY(-D_0c2affa4.y);
    FUN_0c073a40(&p);
    nlMatrixMode(1);
    FUN_0c074070();
    FUN_0c05a338();
}

/* not called: copies the four directions and throws them away */
void selectLoadAxes(void)
{
    VEC a, b, c, d;

    a = D_0c10bc28;
    b = D_0c10bc34;
    c = D_0c10bc40;
    d = D_0c10bc4c;
}

/* selectInitSprites */
void FUN_0c04f40a(void)
{
    FUN_0c04f41c();
    FUN_0c04f45c();
    FUN_0c04f494();
    FUN_0c04f4d8();
}

/* selectInitBarSprite */
void FUN_0c04f41c(void)
{
    SPR *s = &D_0c2afe00;

    s->z = 500.0f;
    s->x = 0.0f;
    s->y = 0.0f;
    s->sx = 1.0f;
    s->sy = 1.0f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->ang = 0;
    s->flag = 0x20005;
    s->alpha = 1.0f;
    s->fade = 2;
}

/* selectInitPanelSprite */
void FUN_0c04f45c(void)
{
    SPR *s = &D_0c2afe50;

    s->z = 500.9f;
    s->sx = 1.0f;
    s->sy = 1.0f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->ang = 0;
    s->flag = 5;
    s->alpha = 1.0f;
    s->fade = 2;
}

/* selectInitIconSprite */
void FUN_0c04f494(void)
{
    SPR *s = &D_0c2afea0;

    s->x = 0.0f;
    s->y = 0.0f;
    s->z = 500.8f;
    s->sx = 0.5f;
    s->sy = 0.5f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->ang = 0;
    s->flag = 5;
    s->alpha = 1.0f;
    s->fade = 2;
}

/* selectInitTileSprite */
void FUN_0c04f4d8(void)
{
    SPR *s = &D_0c2afef0;

    s->x = 0.0f;
    s->y = 0.0f;
    s->z = 500.0f;
    s->sx = 1.0f;
    s->sy = 1.0f;
    s->u0 = 0.0f;
    s->v0 = 0.0f;
    s->u1 = 1.0f;
    s->v1 = 1.0f;
    s->ang = 0;
    s->flag = 10;
    s->alpha = 1.0f;
    s->fade = 2;
}

/* selectDrawSprites */
void FUN_0c04f518(void)
{
    FUN_0c04f574();
    FUN_0c04f660();
    FUN_0c04f70e();
    FUN_0c04f826();
    if (D_0c28ce98 & 12) {
        if (D_0c28ce98 & 32) US_0c0345f8(0.0f, 416.0f, 6);
        else US_0c0345f8(0.0f, 416.0f, 5);
    } else {
        if (D_0c28ce98 & 32) US_0c0345f8(0.0f, 416.0f, 1);
        else US_0c0345f8(0.0f, 416.0f, 3);
    }
}

/* selectDrawBar */
void FUN_0c04f574(void)
{
    int i;

    D_0c2afe00.ang = 0;
    for (i = 0; i < 3u; i++) {
        D_0c2afe00.no = D_0c12f8ac[i][0];
        D_0c2afe00.x = (float)D_0c12f8ac[i][1];
        D_0c2afe00.y = (float)(D_0c12f8ac[i][2] + 53);
        D_0c2afe00.color = D_0c12f8d0[*D_0c2aff5c];
        FUN_0c07ada0(&D_0c2afe00);
    }
}

/* selectDrawPanels */
void FUN_0c04f660(void)
{
    int i;

    for (i = 0; i < sizeof(D_0c12fa10) / sizeof(POS2); i++) {
        if (D_0c2affec == 1) {
            if (D_0c2aff4c < 0.0f) D_0c2aff4c += 30.0f;
            else FUN_0c048fd6(&D_0c2aff4c, 0.6f, 0.0f);
        }
        D_0c2afe50.x = D_0c12fa10[i].x + D_0c2aff4c + 160.0f;
        D_0c2afe50.y = D_0c12fa10[i].y + D_0c2aff4c + 32.0f;
        D_0c2afe50.no = (int)D_0c12fa58[*D_0c2aff5c][i];
        D_0c2afe50.ang = 0;
        FUN_0c07ada0(&D_0c2afe50);
    }
}

/* selectDrawCarIcons */
void FUN_0c04f70e(void)
{
    int i, n, off;

    if (D_0c28ce98 & 32) n = 8;
    else n = 4;
    for (i = 0; i < n; i++) {
        if (i == *D_0c2aff5c) {
            off = 0;
            D_0c2afea0.flag = 5;
        } else {
            off = 1;
            D_0c2afea0.flag = 0x20005;
            D_0c2afea0.color = 0xff808080;
        }
        D_0c2afea0.x = i % 4 * 36 + i / 4 * 3 + 464;
        D_0c2afea0.y = i / 4 * 36 - i % 4 * 3 + 36;
        D_0c2afea0.no = D_0c12fab8[i][off];
        D_0c2afea0.ang = 728;
        FUN_0c07ada0(&D_0c2afea0);
    }
}

/* selectDrawDriverTiles */
void FUN_0c04f826(void)
{
    int i, j, k;
    VEC v;

    v = D_0c10bc58;
    if (D_0c2affec == 0) {
        if (D_0c2aff40 < 0.0f) D_0c2aff40 += 90.0f;
        else FUN_0c048fd6(&D_0c2aff40, 0.6f, 0.0f);
    } else if (D_0c2affec == 1) {
        if (D_0c2aff40 > 0.0f) D_0c2aff40 -= 60.0f;
        else FUN_0c048fd6(&D_0c2aff40, 0.6f, 0.0f);
        if (D_0c2aff48 < 0.0f) D_0c2aff48 += 2.0f;
        else FUN_0c048fd6(&D_0c2aff48, 0.6f, 0.0f);
    }
    if (D_0c2affec == 2) {
        if (D_0c2aff40 > 0.0f) D_0c2aff40 -= 30.0f;
        else if (fabsf(D_0c2aff40) < 0.1f) D_0c2aff40 = 0.0f;
        else FUN_0c048fd6(&D_0c2aff40, 0.6f, 0.0f);
        if (D_0c2aff48 < 0.0f) D_0c2aff48 += 1.0f;
        else D_0c2aff48 = 0.0f;
        if (D_0c2aff40 >= 0.0f && D_0c2aff40 < 0.01f) {
            if (D_0c2aff44 > 0.0f) D_0c2aff44 -= 49.0f;
            else if (D_0c2aff44 < 0.0f) D_0c2aff44 += 10.0f;
            else D_0c2aff44 = 0.0f;
        }
    }
    switch (D_0c2b0014) {
    default:
    case 0: k = *D_0c2aff5c; break;
    case 1: k = 8; break;
    case 2: k = 9; break;
    }
    if (D_0c2b0014 != 0) {
        D_0c2afef0.flag = 5;
        for (i = 0; i < sizeof(D_0c12fc38) / sizeof(POS2); i++) {
            D_0c2afef0.no = D_0c12fcb8[k][i];
            if (D_0c2afef0.no != 0) {
                D_0c2afef0.x = (int)(D_0c12fc68[k].x + D_0c2aff40 + D_0c12fc38[i].x);
                D_0c2afef0.y = (int)(D_0c12fc68[k].y + D_0c2aff44 + D_0c12fc38[i].y);
                FUN_0c07ada0(&D_0c2afef0);
            }
        }
    } else if (*D_0c2aff5c >= 4) {
        D_0c2afef0.flag = 10;
        for (i = 0; i < 4; i = i + 1) {
            for (j = 0; j < 3; j++) {
                if (i != 3 || j != 2 || D_0c2b0014 == 0) {
                    D_0c2afef0.x = (int)(D_0c12fc68[k].x + D_0c2aff40 + (float)((i - 2) * 128) + 320.0f);
                    D_0c2afef0.y = (int)(D_0c12fc68[k].y + D_0c2aff44 + (float)((j - 1) * 128) + 192.0f);
                    D_0c2afef0.no = D_0c12fcb8[k][j * 4 + i];
                    FUN_0c07ada0(&D_0c2afef0);
                }
            }
        }
    } else {
        D_0c2afef0.flag = 5;
        for (i = 0; i < 7u; i++) {
            D_0c2afef0.no = D_0c12fcb8[k][i];
            if (D_0c2afef0.no != 0) {
                if (i < 2) {
                    D_0c2afef0.x = (int)(D_0c12fc68[k].x + D_0c2aff40 + (float)(i * 256));
                    D_0c2afef0.y = (int)(D_0c12fc68[k].y + D_0c2aff44);
                } else {
                    if (i < 5) D_0c2afef0.x = (int)(D_0c12fc68[k].x + D_0c2aff40 + (float)((i - 2) * 64));
                    else D_0c2afef0.x = (int)(D_0c12fc68[k].x + D_0c2aff40 + (float)((i - 5) * 128) + 256.0f);
                    D_0c2afef0.y = (int)(D_0c12fc68[k].y + D_0c2aff44 + 256.0f);
                }
                FUN_0c07ada0(&D_0c2afef0);
            }
        }
    }
}
