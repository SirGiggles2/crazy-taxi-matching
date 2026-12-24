/* @unit 0C04FDCC-0C0506E4 -macsave=1 -extra=a=400 -round=zero +r01 +asmfunc=CarSel_GotoMotion,CarSel_SetBackColor,nd_CarSelInit,nd_CarSelExec,CarSel_ChangeCar,CarSel_Select */
/* Crazy Taxi 1 US 0C04FDCC-0C0506E4: driver select screen: set up, run, read the buttons and the stick
 * Same source file as ct1_0c0506e4.c behind it: score and link the two joined (nd_CarSelExec and CarSel_Select show 0 only then).
 * Only CarSel_ChangeCar still differs: 44 instructions. The meaning is right; two registers are swapped, and the address of
 * D_0c2a51b8 loads at the function start where Sega loads it at the third if. Data for the link: 0C0CF630-0C0CF648. */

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
}
