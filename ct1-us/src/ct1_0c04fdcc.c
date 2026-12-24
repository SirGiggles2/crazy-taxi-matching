/* @unit 0C04FDCC-0C051254 @data 0C0CF630-0C0CF6A8 -macsave=1 -extra=a=400 -round=zero +r01 +asmfunc=CarSel_ChangeCar */
/* Crazy Taxi 1 US 0C04FDCC-0C051254: driver select screen: set up, run, read the buttons and the stick, draw.
 * CarSel_ChangeCar keeps its original instructions (+asmfunc): its C differs in 44 instructions. The meaning is right; two registers
 * are swapped, and the address of D_0c2a51b8 loads at the function start where Sega loads it at the third if. */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } ANG;
typedef struct { VEC dir; float ambience; unsigned short x, y; } LIGHT;
typedef struct { int on, trg; } PAD;            /* buttons held, just pressed */
typedef struct { int c[6]; } VOICE;
typedef struct { unsigned int len; } MOTION;    /* frames */
typedef struct {
    unsigned short ang;         /* 00: the way he stands */
    MOTION *idle, *pick;        /* 04: waiting, picked */
    int kind;                   /* 0C */
} DRIVER;

extern int D_0c2a5010;
extern int D_0c2a5014;
extern float D_0c2a5130;
extern float D_0c2a5134;
extern float D_0c2a5138;
extern float D_0c2a513c;
extern int D_0c2a5140;
extern int D_0c2a5144;
extern int D_0c2a5148;              /* 0 choosing, 1 chosen, 2 change of motion, 3 picked motion, 4 done */
extern int *D_0c2a514c;             /* driver picked */
extern VEC D_0c2a5150;              /* driver */
extern unsigned short D_0c2a515c;
extern int D_0c2a5160;              /* driver drawn before */
extern int D_0c2a5164;
extern int D_0c2a5168[4];           /* frame of each driver's motion */
extern VEC D_0c2a5178;              /* camera */
extern ANG D_0c2a5184;
extern LIGHT D_0c2a518c;
extern int D_0c2a51a8;
extern int D_0c2a51ac;              /* time left */
extern int D_0c2a51b0;
extern char D_0c2a51b4;             /* triggers used */
extern int D_0c2a51b8;  /* stick now and before: 1 right, 2 left */
extern int D_0c2a51bc;
extern int D_0c2a51c0;
extern int D_0c2a51c4;
extern int D_0c2a51c8;              /* frames the stick is held */
extern int D_0c2a51cc;              /* step */
extern int D_0c2a51d0;
extern int D_0c2a51d4;
extern int D_0c2a51d8;
extern int D_0c2a51dc;
extern int D_0c2a51e0;
extern int D_0c2a51e4;              /* stick before */
extern int D_0c2a51e8;              /* bike command */
extern int D_0c2a51ec;              /* reverse command */
extern int D_0c2a51f0;              /* 4: second set of drivers */
extern int D_0c2a51f4;
extern int D_0c12f2e4[];
extern float D_0c12f32c;            /* fog start */
extern VOICE D_0c12f330;
extern VOICE *D_0c12f3a8[];
extern int D_0c12f42c;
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
extern PAD D_0c1ebf6c[];
extern float D_0c1ec014;    /* stick, triggers */
extern float D_0c1ec018;
extern float D_0c1ec01c;
extern unsigned char D_0c2881f0;

const VEC D_0c0cf630 = { 12.0f, 1.0f, -33.0f };     /* where the driver stands */
const VEC D_0c0cf63c = { 0.0f, 10.0f, 0.0f };       /* where the camera is */

void nlMatrixMode(int mode);
void nlUnitMatrix(void);
void nlPerspective(int ang, float aspect, float n, float f);
void nlSetBackColor(int a, int b, int c);
void Init_nd_Sprite(void);
void hudDraw(void);
void Start_Time_Count(int *time, int a);
void End_Time_Count(int a);
void Voice_ShutUp(int ch);
void Voice_Request(VOICE *v, int ch, int vol, int pan);
void gdc_FadeStopStreamSong(int vol, int time);

void CarSel_SetBackColor(void);
void CarSel_Time_Count(void);
void DC_Chari_Command_Check(void);
void DC_Reverse_Command_Check(void);
void CarSel_IO(void);
void CarSel_ChangeCar(void);
void CarSel_Select(void);
void CarSel_GotoMotion(void);
void selectDrawDriver(int driver);
void CarSel_SetLight(void);
void CarSel_SetFog(void);
void CarSel_Camera(void);
void selectInitSprites(void);
void selectDrawSprites(void);

void nd_CarSelInit(void)
{
    int i;

    nlMatrixMode(3);
    nlUnitMatrix();
    nlPerspective(7464, 1.3333333f, 0.3f, 300.0f);
    nlMatrixMode(1);
    D_0c2a518c.x = 0xeb00;
    D_0c2a518c.y = 0xf200;
    D_0c2a518c.ambience = 0.8f;
    D_0c2a51a8 = 8;
    CarSel_SetLight();
    CarSel_SetFog();
    D_0c2a5178 = D_0c0cf63c;
    D_0c2a5184.x = 0;
    D_0c2a5184.y = 0;
    D_0c2a5184.z = 0;
    for (i = 0; i < 4; i++) D_0c2a5168[i] = 0;
    D_0c2a5140 = 0;
    D_0c2a5144 = 0;
    D_0c2a5150 = D_0c0cf630;
    D_0c2a515c = D_0c12f450[0].ang;
    D_0c2a5160 = 9;
    D_0c2a5164 = 9;
    D_0c2a51f0 = 0;
    D_0c12f32c = 0.0f;
    Init_nd_Sprite();
    selectInitSprites();
    D_0c2a51ac = 959;
    Start_Time_Count(&D_0c2a51ac, 0);
    D_0c2a5148 = 0;
    D_0c2a51b0 = 0;
    D_0c2a51cc = 2;
    D_0c2a51c0 = 0;
    D_0c2a51c4 = 0;
    D_0c2a51b4 = 0;
    D_0c2a51b8 = 0;
    D_0c2a51c8 = 0;
    D_0c2a51d0 = 0;
    D_0c2a51d4 = 0;
    D_0c2a51d8 = 0;
    D_0c2a51dc = 0;
    D_0c2a51e0 = 0;
    D_0c131dcc[0] = D_0c132454[1];
    D_0c131df8[5] = D_0c132474[3];
    D_0c131df8[2] = D_0c132474[6];
    D_0c131e4c[0] = D_0c132498[0];
    D_0c131e78[5] = D_0c1324bc[1];
    Voice_ShutUp(0);
    Voice_Request(&D_0c12f330, 0, 127, 0);
    D_0c2a51e4 = (int)D_0c1ec014;
    D_0c2a51e8 = 0;
    D_0c2a51ec = 0;
    if ((D_0c1ebf6c[0].on & 0x20000) && (D_0c1ebf6c[0].on & 8)) D_0c2a5010 = 1;
    else D_0c2a5010 = 0;
    if ((D_0c1ebf6c[0].on & 0x10000) && (D_0c1ebf6c[0].on & 8)) D_0c2a5014 = 1;
    else D_0c2a5014 = 0;
    D_0c17720c = 0;
    D_0c2a5130 = 0.0f;
    D_0c2a5134 = 0.0f;
    D_0c2a51f4 = 0;
}

void nd_CarSelExec(int *driver)
{
    nlUnitMatrix();
    D_0c2a514c = driver;
    CarSel_SetLight();
    CarSel_SetFog();
    CarSel_SetBackColor();
    if (D_0c2a5148 == 0) {
        if (D_0c2a51ac < 944) CarSel_ChangeCar();
        CarSel_Time_Count();
        CarSel_IO();
    }
    hudDraw();
    selectDrawSprites();
    CarSel_Select();
    CarSel_Camera();
    if (D_0c2a51ac > 0) D_0c2a51ac--;
    D_0c2a51e4 = (int)D_0c1ec014;
}

void CarSel_SetBackColor(void)
{
    switch (*D_0c2a514c % 4) {
    case 0: nlSetBackColor(0xffe64023, 0xffe64023, 0xffe64023); break;
    case 1: nlSetBackColor(0xff8aa028, 0xff8aa028, 0xff8aa028); break;
    case 2: nlSetBackColor(0xff762075, 0xff762075, 0xff762075); break;
    case 3: nlSetBackColor(0xfff3a028, 0xfff3a028, 0xfff3a028); break;
    }
}

void CarSel_Time_Count(void)
{
    int end = 0;

    if (D_0c2a5148 == 0) {
        if (D_0c2a51ac < 944) {
            DC_Chari_Command_Check();
            if (D_0c2a51f0 == 4) end = 1;
            DC_Reverse_Command_Check();
            if (D_0c17720c == 1 && end == 0) end = 1;
        }
        if (D_0c2881f0 & 1) {
            if ((D_0c1ebf6c[0].trg & 16) && D_0c2a51f4 == 0) {
                D_0c2a51f4 = 1;
                D_0c2a5134 = 480.0f;
            } else if ((D_0c1ebf6c[0].trg & 32) && D_0c2a51f4 != 0) {
                D_0c2a51f4 = 0;
                D_0c2a5134 = 480.0f;
            }
            if (D_0c2a51f4 && (D_0c1ebf6c[0].trg & 4) && D_0c2a51ac < 944) {
                D_0c2a51f0 = 4;
                end = 1;
            } else if (D_0c2a51f4 && D_0c2a51ac == 0) D_0c2a51f0 = 4;
        }
        if (D_0c2a51ac == 0 || (D_0c1ebf6c[0].trg & 4)) end = 1;
        if (end) {
            End_Time_Count(0);
            D_0c2a5148 = 1;
            D_0c2a51d4++;
            gdc_FadeStopStreamSong(60, 240);
            Voice_ShutUp(0);
            Voice_Request(D_0c12f3a8[*D_0c2a514c], 0, 127, 0);
        }
    }
}

/* Both triggers, let go, both again, let go, then A: the bike */
void DC_Chari_Command_Check(void)
{
    if (D_0c2a51e8 == 0 && (D_0c1ebf6c[0].on & 0x20000) && (D_0c1ebf6c[0].on & 0x10000)) D_0c2a51e8++;
    if (D_0c2a51e8 == 1) {
        if (!(D_0c1ebf6c[0].on & 0x20000) && (D_0c1ebf6c[0].on & 0x10000)) D_0c2a51e8++;
        else if (!(D_0c1ebf6c[0].on & 0x10000)) D_0c2a51e8 = 0;
    }
    if (D_0c2a51e8 == 2) {
        if (!(D_0c1ebf6c[0].on & 0x20000) && !(D_0c1ebf6c[0].on & 0x10000)) D_0c2a51e8++;
        else if (D_0c1ebf6c[0].on & 0x20000) D_0c2a51e8 = 0;
    }
    if (D_0c2a51e8 == 3 && (D_0c1ebf6c[0].on & 0x20000) && (D_0c1ebf6c[0].on & 0x10000)) D_0c2a51e8++;
    if (D_0c2a51e8 == 4 && !(D_0c1ebf6c[0].on & 0x20000) && !(D_0c1ebf6c[0].on & 0x10000)) D_0c2a51e8++;
    if (D_0c2a51e8 == 5 && D_0c1ebf6c[0].trg & 4) D_0c2a51f0 = 4;
}

/* Right trigger, let go, left trigger with A */
void DC_Reverse_Command_Check(void)
{
    if (D_0c2a51ec == 0 && !(D_0c1ebf6c[0].on & 0x20000) && (D_0c1ebf6c[0].on & 0x10000)) D_0c2a51ec++;
    if (D_0c2a51ec == 1 && !(D_0c1ebf6c[0].on & 0x10000)) D_0c2a51ec++;
    if (D_0c2a51ec == 2 && !(D_0c1ebf6c[0].on & 0x20000) && (D_0c1ebf6c[0].on & 0x10000) && (D_0c1ebf6c[0].trg & 4)) D_0c17720c = 1;
}

void CarSel_IO(void)
{
    if (D_0c2a5160 != *D_0c2a514c) {
        D_0c2a5160 = *D_0c2a514c;
        D_0c2a5150 = D_0c0cf630;
        D_0c2a515c = D_0c12f450[*D_0c2a514c].ang;
        if (D_0c2a51cc == 0) {
            D_0c2a5130 = -320.0f;
        } else if (D_0c2a51cc == 1) {
            D_0c2a513c = -179.0f;
            D_0c2a5130 = 322.0f;
            D_0c2a5138 = -17.0f;
        } else if (D_0c2a51cc == 2) {
            D_0c2a5130 = -320.0f;
            D_0c2a5138 = 9.0f;
        }
    }
}

void CarSel_ChangeCar(void)
{
    if (D_0c1ec018 < 0.2f) D_0c2a51b4 |= 1;
    if (D_0c1ec01c < 0.2f) D_0c2a51b4 |= 16;
    if (D_0c1ec014 > (float)D_0c2a51e4 - 0.1f) D_0c2a51b8 = 1;
    else if (D_0c1ec014 < (float)D_0c2a51e4 + 0.1f) D_0c2a51b8 = 2;
    if (D_0c2a51b8 == D_0c2a51bc) {
        if ((D_0c1ec014 > 0.3f || (D_0c1ebf6c[0].trg & 128)) && D_0c2a5134 == 0.0f) {
            if (D_0c12f42c == 0) {
                if (D_0c2a51c8 == 0) {
                    if (*D_0c2a514c < 3) (*D_0c2a514c)++;
                }
                if (D_0c2a51c8 > 70) {
                    if (*D_0c2a514c < 3) (*D_0c2a514c)++;
                    D_0c2a51c8 -= 35;
                }
            }
            D_0c2a51c8++;
            if (D_0c2a51c8 > 40) D_0c12f42c = 0;
            else D_0c12f42c = 1;
        } else if ((D_0c1ec014 < -0.3f || (D_0c1ebf6c[0].trg & 64)) && D_0c2a5134 == 0.0f) {
            if (D_0c12f42c == 0) {
                if (D_0c2a51c8 == 0 && *D_0c2a514c > 0) (*D_0c2a514c)--;
                if (D_0c2a51c8 > 70) {
                    if (*D_0c2a514c > 0) (*D_0c2a514c)--;
                    D_0c2a51c8 -= 35;
                }
            }
            D_0c2a51c8++;
            if (D_0c2a51c8 > 40) D_0c12f42c = 0;
            else D_0c12f42c = 1;
        } else {
            D_0c12f42c = 0;
            D_0c2a51c8 = 0;
        }
    } else D_0c2a51c8 = 0;
    D_0c2a51bc = D_0c2a51b8;
}

void CarSel_Select(void)
{
    if (D_0c2a5144 == 0) CarSel_GotoMotion();
    selectDrawDriver(*D_0c2a514c);
}

void CarSel_GotoMotion(void)
{
    if (D_0c2a5148 == 1) {
        if (D_0c2a51d8 > D_0c12f2e4[*D_0c2a514c]) {
            D_0c2a51dc = D_0c2a5168[*D_0c2a514c];
            if (*D_0c2a514c == 0) D_0c2a51e0 = 15;
            else if (*D_0c2a514c == 2) D_0c2a51e0 = 3;
            else D_0c2a51e0 = 8;
            D_0c2a5168[*D_0c2a514c] = 0;
            D_0c2a5148 = 2;
        } else D_0c2a51d8++;
    }
}/* Crazy Taxi 1 US 0C0506E4-0C051254: driver select screen: draw the driver, light, fog, camera, set up and draw the pictures
 * The functions in front, 0C04FDCC-0C0506E4, belong to the same source file: ct1_0c04fdcc.c.
 * From selectInitSprites on: SirGiggles2's C, unchanged; first draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;

extern SPR D_0c2a5018;              /* bar */
extern SPR D_0c2a5050;              /* panel */
extern SPR D_0c2a5088;              /* car icon */
extern SPR D_0c2a50c0;              /* driver tile */
extern SPR D_0c2a50f8;              /* front */
extern int *D_0c12f1a4[], *D_0c12f1d4[], *D_0c12f2d0[], *D_0c12f2e0[], D_0c12f430[];
extern VOICE *D_0c12f418[];
extern float D_0c1ec080[129];       /* fog table */

const VEC D_0c0cf648 = { 0.0f, 0.0f, 1.0f };        /* light */
const VEC D_0c0cf654 = { 0.0f, 0.0f, 0.0f };        /* camera */
const VEC D_0c0cf660 = { 0.0f, 0.0f, -1.0f };       /* camera, looking */
const VEC D_0c0cf66c = { 0.0f, 0.0f, -1.0f };
const VEC D_0c0cf678 = { 1.0f, 0.0f, 0.0f };
const VEC D_0c0cf684 = { 0.0f, 1.0f, 0.0f };
const VEC D_0c0cf690 = { 0.0f, 0.0f, 1.0f };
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
void Sound_Request(int no, int a);
void humanDraw(MOTION *motion, int kind, int frame, int a);
void VSklIpPlay(MOTION *from, int a, MOTION *to, int b, int kind, int c, float t);
void selectSetDriverFace(void);
void selectPlayPickMotion(void);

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
