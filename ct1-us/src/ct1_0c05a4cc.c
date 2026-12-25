/* @unit 0C05A4CC-0C05A9D8 -macsave=1 -extra=a=400 -round=zero +r01 +tail=JumpDistance_file_end */
/* Crazy Taxi 1 US 0C05A4CC-0C05A9D8: set up a Crazy Box game: its rules, signs, windows and the start position of the taxi
 * First drafts from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { float x, y, z; } VEC;
typedef struct { short x, y, z; } ANG;
typedef struct { int i0[30]; VEC pos; ANG ang; char c8a[2]; VEC old; } CAR;
typedef struct { VEC pos; short ang, pad; } START;

extern SPR D_0c2a6da8, D_0c2a6f64[3];
extern int D_0c2a700c[3];
extern float D_0c2a7018[3], D_0c2a7024[3];
extern CAR D_0c176e4c;
extern START D_0c0cfc70[];
extern VEC D_0c2a7030;
extern int MiniGame_No;
extern int D_0c17720c, D_0c2a5010, D_0c2a5014, D_0c2a5244;
extern int D_0c2a6de0, D_0c2a6de4, *D_0c2a6de8, D_0c2a6dec, D_0c2a6df0, D_0c2a6df4, D_0c2a6df8, D_0c2a6dfc, D_0c2a6e00[5];
extern int D_0c2a6e14, D_0c2a6e18, D_0c2a6e1c, D_0c2a6e20;
extern short D_0c2a6e24, D_0c2a6e38;
extern int D_0c2a6e28, D_0c2a6e2c, D_0c2a6e30, D_0c2a6e34, D_0c2a6e3c;
extern float D_0c2a6e40, D_0c2a6e44;
extern int D_0c2a6e48, D_0c2a6e4c, D_0c2a6e50, D_0c2a6e54, D_0c2a6e58, D_0c2a6e5c, D_0c2a6e60;
extern char *D_0c2a6e64;
extern int D_0c2a6e68, D_0c2a6e6c, D_0c2a6e70;
extern float D_0c2a6f1c;
extern int D_0c2a6f24, D_0c2a6f28, D_0c2a6f2c, D_0c2a6f30, D_0c2a6f34, D_0c2a6f38, D_0c2a6f3c;
extern float D_0c2a6f40, D_0c2a6f44;
extern int D_0c2a6f48;
extern float D_0c2a6f4c, D_0c2a6f50;
extern int D_0c2a6f54, D_0c2a6f58;
extern unsigned short D_0c2a6f5c;
extern int D_0c2a6f60;
extern char D_0c12fd38[], D_0c12fd8c[], D_0c12fdec[], D_0c12feb4[], D_0c12fec4[], D_0c12fed0[];
void nlMatrixMode(int n);
void nlUnitMatrix(void);
void nlPerspective(int ang, float aspect, float near, float far);
void Init_DCmini_Standard_Sprite(void);
void Init_Window_Sprite(int n);
void Init_DCmini_CarPos(void);
void ResetPinFlag(void);
void InitArrow(char *p);
void Proposal_Initialize(void);
void ResetBreakBeachFlag(void);
void Reset_JumpDistance(void);
void Start_JumpDistance(float *p);
void MakeKyakuTakeArea(int *area, char *p, float r, int n);
void Init_Balloon(void);

void Init_DCmini(void)
{
    int i;

    nlMatrixMode(3);
    nlUnitMatrix();
    nlPerspective(0x1d28, 4.0f / 3.0f, 0.3f, 300.0f);
    nlMatrixMode(1);
    Init_DCmini_Standard_Sprite();
    Init_Window_Sprite(4);
    Init_DCmini_CarPos();
    D_0c2a6e14 = 0;
    D_0c2a6e18 = 0;
    D_0c2a6e1c = 30;
    D_0c2a6de0 = 0;
    D_0c2a6dec = 0;
    D_0c2a6df0 = 0;
    D_0c2a6de8 = &D_0c2a6dec;
    D_0c2a6e20 = 999;
    D_0c2a6f30 = 180;
    D_0c2a6e38 = 0;
    D_0c2a6e3c = 1;
    D_0c2a6e40 = 0.5f;
    D_0c2a6e44 = 0.0f;
    D_0c2a6e48 = 0;
    D_0c2a6dfc = 0;
    if (MiniGame_No == 10) D_0c2a6df8 = 8;
    else if (MiniGame_No == 8) D_0c2a6df8 = 5;
    else if (MiniGame_No == 9) D_0c2a6df8 = 3;
    else if (MiniGame_No == 14 || MiniGame_No == 11) D_0c2a6df8 = 7;
    else D_0c2a6df8 = 1;
    D_0c2a6e24 = 0;
    D_0c2a6e64 = D_0c12fed0;
    D_0c2a6f38 = 290;
    D_0c2a6f3c = 0;
    D_0c2a6f40 = -320.0f;
    D_0c2a6f44 = 320.0f;
    D_0c2a6f48 = 0;
    D_0c2a6f4c = 1.0f;
    D_0c2a6f50 = 1.0f;
    if (MiniGame_No == 3) {
        D_0c2a6e5c = 120;
        D_0c2a6e58 = 120;
        ResetPinFlag();
        D_0c2a6e4c = -1;
        D_0c2a6e50 = 70;
        D_0c2a6e54 = 0;
    }
    D_0c2a6df4 = 0;
    switch (MiniGame_No) {
    case 10:
        D_0c2a6de4 = 8;
        InitArrow(D_0c12fd8c);
        D_0c2a6e60 = 120;
        D_0c2a6f5c = 0xc000;
        break;
    case 11:
    case 14:
        D_0c2a6de4 = 7;
        if (MiniGame_No == 11) InitArrow(D_0c12fd38);
        else InitArrow(D_0c12fdec);
        ResetPinFlag();
        D_0c2a6e60 = 120;
        D_0c2a6f2c = 0;
        break;
    case 8:
        D_0c2a6de4 = 5;
        D_0c2a6e60 = 120;
        for (i = 0; i < 5; i++) D_0c2a6e00[i] = 0;
        Proposal_Initialize();
        break;
    case 9:
        D_0c2a6de4 = 3;
        D_0c2a6e60 = 120;
        break;
    case 1:
        InitArrow(D_0c12fec4);
        ResetBreakBeachFlag();
        break;
    case 13:
        D_0c2a6f34 = 0;
        break;
    }
    if (MiniGame_No == 0 || MiniGame_No == 20) {
        Reset_JumpDistance();
        D_0c2a6f1c = 0.0f;
        Start_JumpDistance(&D_0c2a6f1c);
        D_0c2a6e68 = 0;
    }
    if (MiniGame_No == 20) {
        MakeKyakuTakeArea(&D_0c2a6e70, D_0c12feb4, 250.0f, 0);
        D_0c2a6e6c = 0;
    }
    if (MiniGame_No == 2) Init_Balloon();
    if (MiniGame_No == 14) {
        D_0c2a6f24 = 0;
        D_0c2a6f28 = -1;
    }
    D_0c2a6e28 = 0;
    D_0c2a6e2c = 0;
    D_0c2a6e30 = 0;
    D_0c2a6e34 = 0;
    D_0c2a5244 = 0;
    if (MiniGame_No == 15) {
        D_0c2a6f54 = 0;
        D_0c2a6f58 = 0;
    }
    D_0c17720c = 0;
    D_0c2a5010 = 0;
    D_0c2a5014 = 0;
    D_0c2a6f60 = 0;
}

void Init_DCmini_Standard_Sprite(void)
{
    D_0c2a6da8.x = 320.0f;
    D_0c2a6da8.y = 240.0f;
    D_0c2a6da8.z = 0.2f;
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
    D_0c2a6da8.u0 = 0.0f;
    D_0c2a6da8.v0 = 0.0f;
    D_0c2a6da8.u1 = 1.0f;
    D_0c2a6da8.v1 = 1.0f;
    D_0c2a6da8.turn = 0;
    D_0c2a6da8.attr = 0x200a;
    D_0c2a6da8.alpha = 1.0f;
    D_0c2a6da8.fade = 2;
}

void Init_Window_Sprite(int no)
{
    int i, end;
    SPR *s;

    if (no == 4) {
        i = 0;
        end = 3;
    } else {
        { int zz; zz = no - 1; i = zz; }
        end = no;
    }
    for (; i < end; i++) {
        s = &D_0c2a6f64[i];
        s->x = 320.0f;
        s->y = 240.0f;
        s->z = 0.2f;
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
        D_0c2a700c[i] = 0;
        D_0c2a7018[i] = 0.0f;
        D_0c2a7024[i] = 0.0f;
    }
}

void Init_DCmini_CarPos(void)
{
    CAR *car = &D_0c176e4c;

    car->pos = D_0c0cfc70[MiniGame_No].pos;
    car->ang.y = D_0c0cfc70[MiniGame_No].ang;
    car->old = car->pos;
    D_0c2a7030 = D_0c0cfc70[MiniGame_No].pos;
}

#define W1 _builtin_sleep();
#define W4 W1 W1 W1 W1
#define W16 W4 W4 W4 W4
#define W64 W16 W16 W16 W16

/* stand-ins: Sega's file goes on, and Init_DCmini calls these two directly (+tail).
   The first one is long, so that the pool in front of it goes where the game has it. */
void JumpDistance_file_end(void) { W64 W64 W64 W64 W64 W64 W64 W64 }
void Start_JumpDistance(float *p) { }
void Reset_JumpDistance(void) { }
