/* @unit 0C05A9D8-0C05C308 @data 0C0CFD74-0C0CFD88 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05A9D8-0C05C308: run one Crazy Box game: the game's own step, jump distance, Ready/Go, EXCELLENT and fault signs,
 * Crazy Jump, Crazy Bowling and its pins, and the end check. The part from Put_Pin_Count on was drafted from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { char a[84]; int go; char b[32]; VEC pos; char c[284]; int ground; } CAR;
typedef struct { int x, y; } XY;
typedef struct { int run, a, b, sec; } GAMETIME;
typedef struct { int no, ch, vol, pan, a, b; } VOICE;
extern SPR D_0c2a6da8;
extern CAR D_0c176e4c[];
extern VEC D_0c130084[7];
extern int D_0c130034[10][2];
extern int D_0c12ff1c[7][10];
extern int D_0c12ff0c[], D_0c12ff10[], D_0c12ff14[];
extern int D_0c2a6e4c, D_0c2a6e50, D_0c2a6e54, D_0c2a6e58, D_0c2a6e5c;
extern int D_0c2a6e14, D_0c177250, D_0c1ec4b4;
extern unsigned short D_0c2a6e24;       /* signs on screen */
extern int D_0c2a6e28;                  /* fault shown */
extern int D_0c2a6e2c;                  /* EXCELLENT shown */
extern int D_0c2a6e30;                  /* frames of EXCELLENT */
extern int D_0c2a6e34;                  /* frames of the fault */
extern int D_0c2a703c;                  /* which fault */
extern int D_0c2a6e68;                  /* step of the jump */
extern int D_0c2a6dec;                  /* record */
extern int D_0c2a6df0;                  /* time used, in frames */
extern int D_0c2a6df8;
extern int D_0c2a6dfc;
extern int D_0c2a6f60;
extern int D_0c2a6f20;
extern int D_0c12fec0;                  /* distance in cm */
extern int D_0c2a523c;
extern int MiniGame_No;
extern int D_0c1ebf58;
extern int D_0c29eeb8;
extern int D_0c29eec8;                  /* language */
extern int D_0c2a5244;
extern int D_0c1775e0;
extern int D_0c2a6f3c;
extern int D_0c2a6f48;
extern float *D_0c2a6e64;               /* the distance to show */
extern float D_0c2a6e44;
extern float D_0c2a6f1c;
extern float D_0c2a6f40;
extern float D_0c2a6f44;
extern float D_0c2a6f4c;
extern float D_0c2a6f50;
extern VEC D_0c12fec4;
extern VOICE D_0c12fed8;
extern VOICE D_0c12fef0;
extern int D_0c0cfc30[];                /* seconds for each game */
extern GAMETIME D_0c1ec4a8;
void nlObjPutSetFadeColor(float r, float g, float b);
void nd_SprPut(SPR *s, int tex, float x, float y);
void D_0c07d018(SPR *s);
void ResetFadeColor(void);
int ReturnBreakPinNum(void);
int ReturnBreakPin(int no);
int ReturnBreakBeachFlag(void);
void InitArrow(VEC *p);
void ExecArrow(float len, int a);
float nlLength(VEC *a, VEC *b);
float nlRoundUp(float x);
void HomingPosX(float rate, float to, float *x);
void Start_CrazyBox_Voice(int no);
void Sound_Request(int no, int a);
void Voice_ShutUp(int ch);
void Voice_Request(VOICE *v, int ch, int vol, int pan);
void gdc_StopStreamVoice(int ch);
void callTryAgain(void);
void pfSetFont(int font);
void pfLocate(float x, float y);
void pfColor(int a, int b, int c, int d);
void pfSize(float w, float h);
void pfPuts(char *s);
/* US 0C0CFD88 is the yards label. Its last padding byte at 0C0CFD8B
 * differs from SHC zero padding. Leave all four bytes outside @data. */
extern char D_0c0cfd88[];
void Start_Record_Window(void);
void End_Record_Window(void);
void Wobble_Record_Window(void);
void Put_Record_Window(void);
void Put_PoleMarriageKiss(void);
void Put_Max_Combo(void);
void Exec_DCmini_Game7(void);
void Exec_DCmini_Game8(void);
void Exec_DCmini_Game9(int no);
void Exec_DCmini_Game12(void);
void Exec_Crazy_Balloons(void);
void Exec_Check_Point(void);
void Check_DCmini_End(void);
void Put_Ready(void);
void Put_Go(void);
void Put_JumpDistance(void);
void Exec_Excellent(void);
void Exec_Fault(void);
void Set_Record_Time(void);
void Exec_Crazy_Jump(void);
void Exec_DCmini_Game4(void);
void Exec_DCmini_Game1(void);
void Exec_Crazy_Bowling(void);
void Start_Excellent(void);
void End_Excellent(void);
void Start_Fault(int no);
void Put_Pin_Count(void);
void Exec_Bowling_Pins(void);
void Exec_Bowling_Arrow(void);
void Check_Bowling_Pins(void);
void Start_Bowling_Message(void);
void Put_Bowling_Message(void);
void Reset_Bowling_Timer(void);
void Put_Bowling_Pins(void);

void execDCmini(void)
{
    switch (MiniGame_No) {
    case 0:
        Exec_Crazy_Jump();
        break;
    case 4:
        Exec_DCmini_Game4();
        break;
    case 8:
        Exec_DCmini_Game8();
        break;
    case 12:
        Exec_DCmini_Game12();
        break;
    case 1:
        Exec_DCmini_Game1();
        break;
    case 5:
    case 6:
    case 13:
        Check_DCmini_End();
        break;
    case 7:
    case 11:
    case 17:
        Exec_DCmini_Game7();
        break;
    case 2:
        Exec_Crazy_Balloons();
        break;
    case 9:
    case 10:
    case 14:
    case 18:
        Exec_DCmini_Game9(D_0c2a6df8);
        break;
    case 3:
        Exec_Crazy_Bowling();
        break;
    case 15:
        Exec_Check_Point();
    default:
        Check_DCmini_End();
        break;
    }
    if ((D_0c2a6e24 & 4) == 4) Put_JumpDistance();
    if ((D_0c2a6e24 & 16) == 16) Exec_Excellent();
    if ((D_0c2a6e24 & 32) == 32) Exec_Fault();
    if ((D_0c2a6e24 & 64) == 64) Put_Record_Window();
    if ((D_0c2a6e24 & 256) == 256) Put_PoleMarriageKiss();
    if (D_0c1ec4a8.run == 1) {
        if (D_0c0cfc30[MiniGame_No] * 60 > D_0c2a6df0) { if (D_0c2a6dfc == 0) D_0c2a6df0 = D_0c0cfc30[MiniGame_No] * 60 - D_0c1ec4a8.sec; }
    }
    if (D_0c2a6e2c == 0 && D_0c2a6e28 == 0) { if (MiniGame_No != 0 && MiniGame_No != 20) Set_Record_Time(); }
    if (D_0c29eeb8 == 0) D_0c2a6f60 = 0;
    if (D_0c29eeb8 != 0 && D_0c2a6f60 == 0) {
        gdc_StopStreamVoice(0);
        D_0c2a6f60 = 1;
    }
}

void Start_JumpDistance(float *dist)
{
    D_0c2a6f20 = 0;
    D_0c2a6e64 = dist;
    D_0c12fec0 = (int)*dist;
    D_0c2a6e24 |= 4;
}

void Reset_JumpDistance(void)
{
    D_0c12fec0 = 0;
    D_0c2a6e24 &= 0xfffb;
}

void Start_Excellent(void)
{
    if (D_0c2a6e2c == 0 && D_0c2a6e28 == 0) {
        D_0c2a6e24 |= 16;
        D_0c2a6e2c = 1;
        D_0c2a523c = 2;
        D_0c2a6e30 = 0;
        if (D_0c1ec4b4 > 0) D_0c2a6dfc = 1;
        gdc_StopStreamVoice(0);
    }
}

void End_Excellent(void)
{
    D_0c2a6e24 &= 0xffef;
    D_0c1ebf58 = 2;
}

void Start_Fault(int no)
{
    if (D_0c2a6e28 == 0 && D_0c2a6e2c == 0) {
        D_0c2a6e24 |= 32;
        D_0c2a6e28 = 1;
        D_0c2a6e34 = 0;
        if (D_0c1ec4b4 > 0) D_0c2a6dfc = 1;
        gdc_StopStreamVoice(0);
    }
    D_0c2a703c = no;
}

void thunk_callTryAgain(void)
{
    callTryAgain();
}

void Put_ReadySetGo(int time)
{
    if (time > 0 && time <= 260) {
        D_0c2a6f3c++;
        D_0c2a6da8.attr = 0x200a;
        if (D_0c2a6f3c == 1) {
            Voice_ShutUp(0);
            Voice_Request(&D_0c12fed8, 0, 127, 0);
        }
        if (D_0c2a6f3c <= 140) {
            Put_Ready();
        } else if (D_0c2a6f3c > 140 && D_0c2a6f3c <= 180) {
            if (D_0c2a6f3c == 141) {
                D_0c2a6f50 = 1.0f;
                Voice_ShutUp(0);
                Voice_Request(&D_0c12fef0, 0, 127, 0);
            }
            Put_Go();
        }
    }
}

void Put_Ready(void)
{
    float alpha;

    alpha = D_0c2a6da8.alpha;
    D_0c2a6da8.alpha = D_0c2a6f50;
    nlObjPutSetFadeColor(1.0f, 0.64313722f, 0.16078431f);
    HomingPosX(0.1f, 0.0f, &D_0c2a6f40);
    D_0c2a6f40 = (float)(int)D_0c2a6f40;
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
    if (D_0c2a6f40 >= -6.0f) D_0c2a6da8.alpha = 1.0f;
    else D_0c2a6da8.alpha = 0.5f;
    D_0c2a6da8.turn = 0;
    nd_SprPut(&D_0c2a6da8, 117, D_0c2a6f40 + 320.0f, 240.0f);
    nd_SprPut(&D_0c2a6da8, 117, 320.0f - D_0c2a6f40, 240.0f);
    ResetFadeColor();
    D_0c2a6f50 = D_0c2a6da8.alpha;
    D_0c2a6da8.alpha = alpha;
}

void Put_Go(void)
{
    float alpha, w, h;

    alpha = D_0c2a6da8.alpha;
    w = D_0c2a6da8.w;
    h = D_0c2a6da8.h;
    D_0c2a6da8.w = D_0c2a6f4c;
    D_0c2a6da8.w += 0.1f;
    D_0c2a6da8.alpha = D_0c2a6f50;
    D_0c2a6da8.h = D_0c2a6da8.w;
    D_0c2a6f48 = (D_0c2a6f48 + 1) % 30;
    nlObjPutSetFadeColor(0.99607843f, 0.28627452f, 0.0f);
    D_0c2a6da8.turn = 0;
    if (D_0c2a6da8.alpha > 0.0f) D_0c2a6da8.alpha -= 0.02f;
    nd_SprPut(&D_0c2a6da8, 99, D_0c2a6f44, 240.0f);
    ResetFadeColor();
    D_0c2a6f4c = D_0c2a6da8.w;
    D_0c2a6f50 = D_0c2a6da8.alpha;
    D_0c2a6da8.alpha = alpha;
    D_0c2a6da8.w = w;
    D_0c2a6da8.h = h;
}

/* the taxi is where the distance counts */
#define JUMPING ((MiniGame_No == 0 && car->pos.y > -5100.0f) \
    || (MiniGame_No == 20 && car->pos.z >= 1350.0f && car->pos.z <= 1950.0f))

/* a digit, read by its address: with d[k] SHC keeps the addresses across the blocks */
#define DIGIT(k) *(int *)((int)d + (k) * 4)
void Put_JumpDistance(void)
{
    int d[5] = { 0, 0, 0, 0, 0 };
    CAR *car = D_0c176e4c;
    int n;

    pfSetFont(0);
    pfColor(0xffffaa00, -1, 0xffffaa00, -1);
    pfSize(1.0f, 1.0f);
    if (MiniGame_No == 0) {
        nlObjPutSetFadeColor(0.0f, 0.8f, 0.4f);
        D_0c2a6da8.w = 1.0f;
        D_0c2a6da8.h = 1.0f;
        nd_SprPut(&D_0c2a6da8, 551, 523.0f, 80.0f);
    } else {
        nlObjPutSetFadeColor(1.0f, 0.5f, 0.9f);
        D_0c2a6da8.w = 1.0f;
        D_0c2a6da8.h = 1.0f;
        nd_SprPut(&D_0c2a6da8, 550, 555.0f, 83.0f);
    }
    ResetFadeColor();
    D_0c12fec0 = (int)(*D_0c2a6e64 * 100.0f);
    n = D_0c12fec0;
    if (n < 0) n = 0;
    if (n > 99999) n = 99999;
    d[4] = n / 10000;
    d[3] = n / 1000 % 10;
    d[2] = n / 100 % 10;
    d[1] = n / 10 % 10;
    d[0] = (n - d[4] * 10000) % 10;
    if (MiniGame_No == 0 && *D_0c2a6e64 >= 150.0f) nlObjPutSetFadeColor(0.0f, 1.0f, 1.0f);
    else nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
    if (D_0c29eec8 == 1) {
        pfSetFont(0);
        pfLocate(590.0f, 100.0f);
        if (MiniGame_No == 0 && *D_0c2a6e64 >= 150.0f) pfColor(0xff00ffff, 0xff00ffff, 0xff00ffff, 0xff00ffff);
        else pfColor(0xffffff00, 0xffffff00, 0xffffff00, 0xffffff00);
        pfSize(1.0f, 1.0f);
        pfPuts(D_0c0cfd88);
    } else {
        nd_SprPut(&D_0c2a6da8, 539, 601.0f, 108.0f);
    }
    D_0c2a6da8.y = 102.0f;
    D_0c2a6da8.alpha = 1.0f;
    D_0c2a6da8.turn = 0;
    D_0c2a6da8.attr = 0x200a;
    D_0c2a6da8.x = 464.0f;
    if (JUMPING) {
        int p = (int)d + 4 * 4;

        D_0c2a6da8.tex = *(int *)p + 80;
        D_0c2a6da8.w = 1.0f;
        D_0c2a6da8.h = 1.0f;
        if (*(int *)p != 0) D_0c07d018(&D_0c2a6da8);
    } else if (MiniGame_No == 0) {
        D_0c2a6da8.tex = 530;
        D_0c07d018(&D_0c2a6da8);
    }
    D_0c2a6da8.x = 488.0f;
    if (JUMPING) {
        char *p = (char *)d + 3 * 4; /* (int)d here too makes SHC keep it in a register from the block above */

        D_0c2a6da8.tex = *(int *)p + 80;
        D_0c2a6da8.w = 1.0f;
        D_0c2a6da8.h = 1.0f;
        if (*(int *)p != 0 || DIGIT(4) != 0) D_0c07d018(&D_0c2a6da8);
    } else {
        D_0c2a6da8.tex = 530;
        D_0c07d018(&D_0c2a6da8);
    }
    if (JUMPING) {
        D_0c2a6da8.tex = DIGIT(2) + 80;
        D_0c2a6da8.w = 1.0f;
        D_0c2a6da8.h = 1.0f;
    } else {
        D_0c2a6da8.tex = 530;
    }
    D_0c2a6da8.x = 512.0f;
    D_0c07d018(&D_0c2a6da8);
    /* a stand-in: some use of this call and of 0.0f that SHC drops late makes it load both at the top, as Sega does */
    if (0) nlObjPutSetFadeColor(0.0f, 1.0f, 1.0f);
    D_0c2a6da8.tex = 92;
    D_0c2a6da8.x = 532.0f;
    D_0c2a6da8.y += 16.0f;
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
    D_0c07d018(&D_0c2a6da8);
    D_0c2a6da8.y -= 16.0f;
    if (JUMPING) {
        D_0c2a6da8.tex = DIGIT(1) + 80;
        D_0c2a6da8.w = 1.0f;
        D_0c2a6da8.h = 1.0f;
    } else {
        D_0c2a6da8.tex = 530;
    }
    D_0c2a6da8.x = 548.0f;
    D_0c07d018(&D_0c2a6da8);
    if (JUMPING) {
        D_0c2a6da8.tex = DIGIT(0) + 80;
        D_0c2a6da8.w = 1.0f;
        D_0c2a6da8.h = 1.0f;
    } else {
        D_0c2a6da8.tex = 530;
    }
    D_0c2a6da8.x = 572.0f;
    D_0c07d018(&D_0c2a6da8);
    ResetFadeColor();
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
}

void Exec_Excellent(void)
{
    if (D_0c2a6e30 == 0) Start_Record_Window();
    if (++D_0c2a6e30 >= 210) {
        End_Record_Window();
        End_Excellent();
    }
}

void Exec_Fault(void)
{
    if (++D_0c2a6e34 >= 180) thunk_callTryAgain();
    Wobble_Record_Window();
    D_0c2a6da8.tex = 115;
    D_0c2a6da8.attr = 10;
    D_0c2a6da8.x = 320.0f;
    D_0c2a6da8.y = 88.0f;
    D_0c2a6da8.h = D_0c2a6da8.w = D_0c2a6e44 + 1.0f;
    D_0c07d018(&D_0c2a6da8);
    D_0c2a6da8.attr = 0x200a;
    if (D_0c2a6e34 == 20) {
        switch (D_0c2a703c) {
        case 0:
            Start_CrazyBox_Voice(9);
            break;
        case 1:
            Start_CrazyBox_Voice(10);
            break;
        case 2:
            Start_CrazyBox_Voice(11);
            break;
        case 3:
            Start_CrazyBox_Voice(12);
            break;
        }
    }
    if ((MiniGame_No == 7 || MiniGame_No == 11 || MiniGame_No == 5 || MiniGame_No == 6 || MiniGame_No == 14) && D_0c2a6e34 == 30)
        D_0c1775e0 = 7;
}

void Set_Record_Time(void)
{
    int n, min;

    n = (int)nlRoundUp((float)D_0c2a6df0 / 60.0f * 100.0f);
    min = n / 6000;
    n -= min * 6000;
    D_0c2a6dec = min * 10000 + n;
}

void Exec_Crazy_Jump(void)
{
    CAR *car = D_0c176e4c;
    int *ground = &car->ground;

    nlObjPutSetFadeColor(1.0f, 0.7f, 0.0f);
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
    nd_SprPut(&D_0c2a6da8, 537, 491.0f, 57.0f);
    nd_SprPut(&D_0c2a6da8, 538, 531.0f, 57.0f);
    if (D_0c29eec8 == 1) {
        D_0c2a6da8.w = 0.6f;
        D_0c2a6da8.u1 = 0.6f;
        nd_SprPut(&D_0c2a6da8, 532, 570.0f, 50.0f);
        pfSetFont(0);
        pfLocate(590.0f, 42.0f);
        pfColor(0xffffaa00, 0xffffaa00, 0xffffaa00, 0xffffaa00);
        pfSize(1.0f, 1.0f);
        pfPuts(D_0c0cfd88);
    } else {
        nd_SprPut(&D_0c2a6da8, 532, 580.0f, 50.0f);
    }
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.u1 = 1.0f;
    ResetFadeColor();
    if (car->pos.z >= 0.0f && D_0c2a6e68 == 0) D_0c2a6e68++;
    if (D_0c2a6e68 < 2) D_0c2a6f1c = car->pos.z * 0.1f;
    if (*ground == 0 && D_0c2a6e68 == 1) D_0c2a6e68++;
    if (car->pos.y <= 0.0f && D_0c2a6e68 <= 1 && D_0c2a6e14 == 0) {
        Start_Fault(0);
        D_0c2a6e14 = 1;
    }
    if (D_0c2a6e68 == 2) {
        D_0c2a6dec = (int)(D_0c2a6f1c * 100.0f);
        D_0c2a6e68++;
    }
    if (D_0c1ec4b4 == 0 && D_0c2a6e14 == 0) {
        Start_Fault(1);
        D_0c2a6e14 = 1;
        D_0c176e4c[0].go = 0;
    } else if (D_0c2a6e68 == 3 && D_0c2a6e14 == 0) {
        if (D_0c2a6f1c >= 150.0f) Start_Excellent();
        else Start_Fault(0);
        D_0c2a6e14 = 1;
    }
}

void Exec_DCmini_Game4(void)
{
    float zero = 0.0f;

    nlObjPutSetFadeColor(zero, 1.0f, 1.0f);
    D_0c2a6da8.h = D_0c2a6da8.w = 1.0f;
    nd_SprPut(&D_0c2a6da8, 81, 483.0f, 55.0f);
    nd_SprPut(&D_0c2a6da8, 85, 509.0f, 55.0f);
    nlObjPutSetFadeColor(zero, 0.3f, 1.0f);
    nd_SprPut(&D_0c2a6da8, 536, 458.0f, 67.0f);
    nd_SprPut(&D_0c2a6da8, 533, 559.0f, 60.0f);
    nd_SprPut(&D_0c2a6da8, 534, 595.0f, 60.0f);
    ResetFadeColor();
    Put_Max_Combo();
    if (D_0c1ec4b4 == 0 && D_0c2a6e14 == 0) {
        if (D_0c2a5244 >= 15) {
            D_0c2a6dec = D_0c2a5244;
            Start_Excellent();
        } else {
            Start_Fault(0);
        }
        D_0c2a6e14 = 1;
        D_0c176e4c[0].go = 0;
    }
}

void Exec_DCmini_Game1(void)
{
    float len;

    if (D_0c1ec4b4 == 0 && D_0c2a6e14 == 0) {
        Start_Fault(1);
        D_0c2a6e14 = 1;
        D_0c176e4c[0].go = 0;
    }
    if (ReturnBreakBeachFlag() && D_0c2a6e14 == 0) {
        Start_Excellent();
        D_0c2a6e14 = 1;
    }
    len = nlLength(&D_0c176e4c[0].pos, &D_0c12fec4);
    if (len < 2000.0f) {
        nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
        ExecArrow(len, 1);
        ResetFadeColor();
    }
}

void Exec_Crazy_Bowling(void)
{
    Exec_Bowling_Pins();
    Exec_Bowling_Arrow();
    Put_Pin_Count();
    if (D_0c2a6e14 == 0) {
        if (ReturnBreakPinNum() <= 0) {
            Start_Excellent();
        } else if (D_0c1ec4b4 == 0) {
            Start_Fault(1);
            D_0c2a6e14 = 1;
            D_0c176e4c[0].go = 0;
        }
    }
}

void Put_Pin_Count(void)
{
    int d[2], n;

    nlObjPutSetFadeColor(0.0f, 1.0f, 1.0f);
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
    nd_SprPut(&D_0c2a6da8, 540, 477.0f, 66.0f);
    nd_SprPut(&D_0c2a6da8, 541, 501.0f, 66.0f);
    ResetFadeColor();
    n = ReturnBreakPinNum();
    d[1] = n / 10;
    d[0] = n % 10;
    if (d[1] != 0) nd_SprPut(&D_0c2a6da8, d[1] + 80, 474.0f, 90.0f);
    nd_SprPut(&D_0c2a6da8, d[0] + 80, 498.0f, 90.0f);
    nd_SprPut(&D_0c2a6da8, 531, 523.0f, 90.0f);
    nd_SprPut(&D_0c2a6da8, 87, 550.0f, 90.0f);
    nd_SprPut(&D_0c2a6da8, 80, 574.0f, 90.0f);
}

void Exec_Bowling_Pins(void)
{
    if (D_0c176e4c[0].pos.z > D_0c130084[6].z + 50.0f) {
        if (D_0c2a6e54 < 7) {
            D_0c2a6e54 = 7;
            Check_Bowling_Pins();
        }
    } else if (D_0c176e4c[0].pos.x < D_0c130084[4].x + 450.0f && D_0c176e4c[0].pos.z > D_0c130084[5].z + 100.0f) {
        if (D_0c2a6e54 < 6) {
            D_0c2a6e54 = 6;
            Check_Bowling_Pins();
        }
    } else if (D_0c176e4c[0].pos.x < D_0c130084[4].x - 300.0f && D_0c176e4c[0].pos.z > D_0c130084[4].z - 300.0f) {
        if (D_0c2a6e54 < 5) {
            D_0c2a6e54 = 5;
            Check_Bowling_Pins();
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[3].z + 150.0f) {
        if (D_0c2a6e54 < 4) {
            D_0c2a6e54 = 4;
            Check_Bowling_Pins();
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[2].z + 150.0f) {
        if (D_0c2a6e54 < 3) {
            D_0c2a6e54 = 3;
            Check_Bowling_Pins();
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[1].z + 150.0f) {
        if (D_0c2a6e54 < 2) {
            D_0c2a6e54 = 2;
            Check_Bowling_Pins();
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[0].z + 150.0f) {
        if (D_0c2a6e54 < 1) {
            D_0c2a6e54 = 1;
            Check_Bowling_Pins();
        }
    }
    Put_Bowling_Message();
    Put_Bowling_Pins();
}

void Exec_Bowling_Arrow(void)
{
    float len;

    if (D_0c176e4c[0].pos.z > D_0c130084[5].z) {
        if (D_0c2a6e4c < 6) {
            D_0c2a6e4c = 6;
            InitArrow(&D_0c130084[6]);
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[4].z) {
        if (D_0c2a6e4c < 5) {
            D_0c2a6e4c = 5;
            InitArrow(&D_0c130084[5]);
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[3].z) {
        if (D_0c2a6e4c < 4) {
            D_0c2a6e4c = 4;
            InitArrow(&D_0c130084[4]);
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[2].z) {
        if (D_0c2a6e4c < 3) {
            D_0c2a6e4c = 3;
            InitArrow(&D_0c130084[3]);
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[1].z) {
        if (D_0c2a6e4c < 2) {
            D_0c2a6e4c = 2;
            InitArrow(&D_0c130084[2]);
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[0].z) {
        if (D_0c2a6e4c < 1) {
            D_0c2a6e4c = 1;
            InitArrow(&D_0c130084[1]);
        }
    } else {
        if (D_0c2a6e4c < 0) {
            D_0c2a6e4c = 0;
            InitArrow(&D_0c130084[0]);
        }
    }
    len = nlLength(&D_0c176e4c[0].pos, &D_0c130084[D_0c2a6e4c]);
    nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
    ExecArrow(len, 1);
    ResetFadeColor();
}

int Get_Bowling_Gate(void)
{
    return D_0c2a6e4c;
}

void Check_Bowling_Pins(void)
{
    if (ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 1)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 2)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 3)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 4)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 5)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 6)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 7)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 8)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 9)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 10)) {
        Start_Bowling_Message();
        if (ReturnBreakPinNum() > 0) {
            Start_CrazyBox_Voice(D_0c12ff0c[0] + 23);
            D_0c12ff0c[0] = (D_0c12ff0c[0] + 1) % 3;
        }
    } else {
        if (!ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 1)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 2)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 3)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 4)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 5)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 6)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 7)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 8)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 9)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 10)) {
            Start_CrazyBox_Voice(D_0c12ff10[0] + 29);
            D_0c12ff10[0] = (D_0c12ff10[0] + 1) % 2;
        } else if (ReturnBreakPinNum() > 0) {
            Start_CrazyBox_Voice(D_0c12ff14[0] + 26);
            D_0c12ff14[0] = (D_0c12ff14[0] + 1) % 3;
        }
        Reset_Bowling_Timer();
    }
    D_0c2a6e50 = ReturnBreakPinNum();
}

void Start_Bowling_Message(void)
{
    D_0c2a6e58 = 0;
}

void Put_Bowling_Message(void)
{
    if (++D_0c2a6e58 < 120) {
        D_0c2a6da8.w = 1.4f;
        D_0c2a6da8.h = 1.4f;
        nd_SprPut(&D_0c2a6da8, 547, 525.0f, 154.0f);
        nd_SprPut(&D_0c2a6da8, 548, 525.0f, 221.0f);
        D_0c2a6da8.w = 1.0f;
        D_0c2a6da8.h = 1.0f;
    }
}

void Reset_Bowling_Timer(void)
{
    D_0c2a6e5c = 0;
}

void Put_Bowling_Pins(void)
{
    int i;
    float b;

    if (++D_0c2a6e5c < 120) {
        if (ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 1)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 2)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 3)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 4)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 5)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 6)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 7)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 8)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 9)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 10)) {
            D_0c2a6e5c = 120;
            Start_Bowling_Message();
            Start_CrazyBox_Voice(D_0c12ff0c[0] + 23);
            D_0c12ff0c[0] = (D_0c12ff0c[0] + 1) % 3;
            return;
        }
        for (i = 0; i < 10; i++) {
            D_0c2a6da8.w = 2.0f;
            D_0c2a6da8.h = 2.0f;
            if (ReturnBreakPin(D_0c12ff1c[D_0c2a6e54 - 1][i])) { b = 0.75f; nlObjPutSetFadeColor(0.75f, 0.75f, b); }
            else { b = 0.0f; nlObjPutSetFadeColor(1.0f, 1.0f, b); }
            nd_SprPut(&D_0c2a6da8, 552, D_0c130034[i][0], D_0c130034[i][1]);
        }
        D_0c2a6da8.w = 1.0f;
        D_0c2a6da8.h = 1.0f;
    }
    ResetFadeColor();
}

void Check_DCmini_End(void)
{
    if (D_0c2a6e14 == 0) {
        if (D_0c177250 >= 1) {
            Start_Excellent();
            D_0c176e4c[0].go = 0;
        }
        if (D_0c1ec4b4 == 0) {
            Start_Fault(1);
            D_0c2a6e14 = 1;
            D_0c176e4c[0].go = 0;
        } else if ((MiniGame_No == 6 && D_0c176e4c[0].pos.y <= 20.0f) || (MiniGame_No == 5 && D_0c176e4c[0].pos.y <= 0.0f)) {
            Start_Fault(2);
            D_0c2a6e14 = 1;
            Sound_Request(0x10fa9, 0);
        }
    }
}
