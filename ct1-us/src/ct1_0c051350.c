/* @unit 0C051350-0C055528 @data 0C0CF6D8-0C0CF798 -macsave=1 -extra=a=400 -round=zero +r01 +asmfunc=Init_Pass_Fare:0C051D84 */
/* Crazy Taxi 1 US 0C051350-0C055528: the screen display of a drive: clock, money drum, fare, marks, rank panel and combo line
 * First drafts from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct {
    int tex;
    float x, y, z;
    float w, h;                     /* 10 */
    float u0, v0, u1, v1;           /* 18 */
    int turn;                       /* 28 */
    float alpha;                    /* 2C */
    int fade;                       /* 30 */
    int attr;                       /* 34 */
} SPR;
typedef struct { int score, a, b, c; } BEST;                    /* 16 bytes */
typedef struct { int score; unsigned int order; } TOTAL;
typedef struct { BEST best[20]; TOTAL total[80]; } RANK;        /* 960 bytes */
typedef struct { char f0[0x1e30]; RANK rank[4]; } SAVE;
typedef struct { char pad[20]; float x; int kind, num, time; } COMBO;
typedef struct { char f0[40]; int fare[3]; } TAXIINFO;

extern SAVE D_0c2881f0;
extern int D_0c1ebf30;
extern int D_0c1ec060;
extern int D_0c2a6560[100];          /* scores to beat, best first */
extern int D_0c2a66f0;
extern int D_0c2a66f8;
extern float D_0c2a66fc;             /* how far open, 0 to 2 */
extern SPR D_0c2a586c;
extern SPR D_0c2a58a4;
extern SPR D_0c2a5f6c;
extern SPR D_0c2a58dc;
extern SPR D_0c2a594c;
extern SPR D_0c2a5984;
extern SPR D_0c2a59bc;
extern SPR D_0c2a5834;
extern SPR D_0c2a5f34;
extern float D_0c2a6214;             /* how far open */
extern float D_0c2a5234;
extern float D_0c2a5238;
extern int D_0c2a6218;
extern int D_0c2a623c;
extern int D_0c2a6240;
extern int D_0c2a6234;               /* frames of the blinking */
extern int D_0c2a6244;               /* 0 frame opens, 1 drum opens, 2 open */
extern int D_0c2a6304[8];            /* turns left */
extern int D_0c2a6324[8];            /* digit shown */
extern int D_0c2a6344[8];            /* digit stopped */
extern int D_0c2a62fc;
extern int D_0c2a6300;
extern int D_0c2a6364;
extern int D_0c2a6368;
extern int D_0c2a636c;
extern int D_0c2a637c;
extern int D_0c2a6380;
extern int D_0c2a6384;
extern int D_0c2a63b8;
extern int D_0c2a64fc[2];
extern int D_0c2a6500;
extern int D_0c2a6504[2];
extern int D_0c2a650c[2];
extern int D_0c2a6514;
extern int D_0c2a6518;
extern int D_0c2a63bc[7];            /* turns left */
extern int D_0c2a63d8[7];            /* digit shown, 10 is empty */
extern int D_0c2a63f4[7];            /* digit stopped */
extern int D_0c2a6410;
extern int D_0c2a6414;
extern int D_0c2a6418;
extern int D_0c2a642c;
extern int D_0c2a6430;
extern int D_0c2a6434;
extern int D_0c2a6438;
extern int D_0c2a643c;               /* zoom step */
extern float D_0c2a6440;             /* height */
extern int D_0c2a64e4;
extern int D_0c2a64e8;
extern int D_0c2a64ec;
extern int D_0c2a64f4;
extern int D_0c2a64f8;
extern SPR D_0c2a5fa4;
extern SPR D_0c2a5fdc;
extern SPR D_0c2a6014[8];
extern int D_0c0cf6b8[8];
extern int D_0c2a6370;
extern float D_0c2a6374;
extern short D_0c2a6378;
extern int D_0c2a6548;
extern int D_0c2a654c;
extern int D_0c2a6550;
extern int D_0c2a6554;
extern int D_0c2a6558;
extern int D_0c2a655c;
extern int D_0c2a5210;               /* which parts are shown, one bit each */
extern float D_0c2a61ec;
extern float D_0c2a61f0;
extern float D_0c2a61f4;
extern float D_0c2a61f8;
extern float D_0c2a61fc;
extern int *D_0c2a6200;
extern int D_0c2a6420;
extern int D_0c2a64f0;
extern int D_0c2a523c;               /* mark, -1 to 2 */
extern int D_0c2a651c;               /* frames shown */
extern int D_0c2a652c;               /* wobbles */
extern short D_0c2a6528;             /* angle */
extern float D_0c2a6530;
extern float D_0c2a6534;             /* size, scale now */
extern int *D_0c2a61d4;
extern int D_0c0cfa40[10];
extern char *D_0c08cbe8;
extern int CourseMode;
extern int MiniGame_No;
extern int D_0c12f820[];
extern int D_0c12f880[];
extern int D_0c12f8dc[6];
extern int D_0c12f8f4[4];
extern int D_0c0cfa68[10];
extern int D_0c2a621c;               /* frames since the start */
extern float D_0c2a6220;
extern float D_0c2a6224;
extern float D_0c2a6228;
extern int D_0c2a622c;
extern int D_0c2a6238;
extern int D_0c2a6dfc;
extern int *D_0c2a61dc;              /* time left */
extern int *D_0c2a61e0;
extern int *D_0c2a5230;              /* all money earned */
extern int D_0c2a5248;
extern int *D_0c2a61e4;              /* money to add */
extern int D_0c2a6708;
extern int D_0c2a6744;
extern int D_0c29eeb8;
extern int D_0c12f77c[];
extern int D_0c12f788[];
extern int D_0c12f904[11];
extern int D_0c12f930[10];
extern int D_0c12f80c;               /* frames until the next zoom step */
extern int *D_0c2a6204;
extern int *D_0c2a6208;
extern int *D_0c2a620c;              /* money to add to the fare */
extern int D_0c2a641c;               /* fare */
extern int D_0c2a670c;
extern int D_0c2a6748;
extern int D_0c12f95c[11];
extern int D_0c12f988[10];
extern float D_0c2a6428;             /* how far open */
extern int D_0c12f814[];
extern int D_0c2a6700;               /* step */
extern int D_0c2a66f4;
extern int D_0c2a6710;
extern int D_0c2a674c;
extern int D_0c12f9b8[10];
extern int D_0c12f9e0[10];
extern int D_0c12fa08[10];
extern int D_0c2a673c;
extern int D_0c2a6740;
extern COMBO *D_0c2a6754;
extern int D_0c12f700;               /* a zero to point at */
extern int *D_0c2a61d8;
extern int *D_0c2a61e8;
extern int *D_0c2a6210;
extern int D_0c2a6714[10];
extern int D_0c2a5240;
extern int D_0c2a5244;
extern int D_0c2a6750;
extern int D_0c2a6230;
extern int D_0c12f850[];
extern int D_0c12f868[];
extern int D_0c2a5010;
extern int D_0c2a5014;
extern int D_0c17720c;
extern int D_0c2a6538;
extern int D_0c2a653c;
extern int D_0c2a6540;
extern int D_0c2a6544;
extern int D_0c1ebf64;
extern int D_0c2a6704;
extern int D_0c12f9b4;
extern TAXIINFO D_0c1ec4a8;
extern SPR D_0c2a59f4[3][8];
extern int D_0c2a6424;
extern int D_0c2a6444[8];
extern int D_0c2a6464[8];
extern int D_0c2a6484[3][8];
#define fabsf(x) _builtin_fabsf(x)
extern float _builtin_fabsf(float);
void Sound_Request(int id, int a);
void Money_Array(int *digit, int money, int n);
void pfCleanString(void);
void pfSetFont(int no);
void pfColor(int a, int b, int c, int d);
void pfSize(float w, float h);
void pfAddNumber(int n, int keta);
void pfLocate(float x, float y);
void pfPuts(char *s);
void D_0c07d018(SPR *s);
void Voice_ShutUp(int ch);
void Voice_Request(int *voice, int ch, int vol, int pan);
void nlObjPutSetFadeColor(float r, float g, float b);
void HomingPosX(float rate, float to, float *x);
void nd_SprPut(SPR *s, int tex, float x, float y);
void ResetFadeColor(void);
int GetMenuMode(int no);
void Put_GearBox(void);
void hudPutHereWe(void);
void hudPutHereWe2(void);
void hudPutGo(void);
void Put_Remain_Time(void);
void Put_Remain_Time_Mode2(void);
void Put_Remain_Time_Gauge(void);
void Put_Remain_Time_Flash(void);
void Put_Remain_Time_Frame(void);
void Put_Remain_Time_Add(void);
void Put_TotalDrum_Update(void);
void Start_Pass_Ranking(void);
void Put_TotalDrum_SetDigits(int *old, int *digit);
void Put_TotalDrum(void);
void Put_TotalDrum_Roll(void);
void Put_TotalDrum_Digits(void);
void Put_TotalDrum_Meter(int i);
void Put_TotalDrum_Money(void);
void End_Pass_Judgement2(void);
void End_Pass_Default2_Sprite(void);
float nlPow(float x, float y);
void hudUpdateFareState(void);
void hudSplitFareDigits(int *old, int *digit);
void hudDrawFare(void);
void hudStepFareRoll(void);
void hudDrawFareDigits(void);
void hudDrawFareFrame(void);
void End_Pass_Judgement(void);
float nlFastSin(int angle);
void hudJudgementWobble(void);
void nlCloseEvent(COMBO *p);
COMBO *set_event(int size, void (*func)(COMBO *p));
void Exec_Combo_Entry(COMBO *p);
void Init_Combo_Entry(COMBO *p, int kind, int num);
void hudInit(void);
void hudLoadRanking(void);
void Init_Standard(void);
void Init_Time_Count(void);
void Init_sprCombo(void);
void Init_Remain_Time(void);
void Init_TotalDrum(void);
void Init_Pass_Time(void);
void Init_RankDrum(void);
void Init_Drum_Fare(void);
void Init_Pass_Fare(void);
void Init_Shift(void);
void Init_TimeUp(void);
int rankingInsert(void);
void rankingCalcDigitRoll(int *from, int *to);
void Voice_Clear(void);
void Sound_Init(void);
void gdc_StopStreamVoice(int a);
void pfSetZ(float z);
void pfTextPut(int x, int y, char *s);
void Put_Time_Count(int a);
void Put_Pass_Time(void);
void hudDrawTime(void);
void Put_Time_Bonus(void);
void hudDrawJudgement(void);
void hudDrawJudgement2(void);
void hudDrawPassRanking(void);
void Put_Default2_Sprite(void);
void Put_Default_Sprite(void);
void Put_ReverseDriving(void);
void Put_PickUp_Nag(void);
void Put_OverArea(void);
void Put_TimeUp(void);
void hudRankPanelSlide(void);
void hudStepRankRoll(void);
void hudScaleRankPanel(void);
void hudUpdateRankDrum(void);
void hudDrawRankDrum(void);
void End_Pass_Ranking(void);

void hudInit(void);

void Init_nd_Sprite(void)
{
    int i;

    D_0c2a61d4 = &D_0c12f700;
    D_0c2a61d8 = &D_0c12f700;
    D_0c2a61dc = &D_0c12f700;
    D_0c2a5230 = &D_0c12f700;
    D_0c2a61e4 = &D_0c12f700;
    D_0c2a61e8 = &D_0c12f700;
    D_0c2a6200 = &D_0c12f700;
    D_0c2a6204 = &D_0c12f700;
    D_0c2a6208 = &D_0c12f700;
    D_0c2a620c = &D_0c12f700;
    D_0c2a6210 = &D_0c12f700;
    for (i = 0; i < 10; i++) D_0c2a6714[i] = 0;
    D_0c2a6708 = 1;
    D_0c2a670c = 1;
    D_0c2a6710 = 1;
    hudInit();
    Init_Standard();
    Init_Time_Count();
    Init_Remain_Time();
    Init_TotalDrum();
    Init_Pass_Fare();
    Init_Drum_Fare();
    Init_RankDrum();
    Init_Shift();
    Init_TimeUp();
    Init_sprCombo();
    D_0c2a5240 = 0;
    D_0c2a5244 = 0;
    D_0c2a6744 = 0;
    D_0c2a6748 = 0;
    D_0c2a674c = 0;
    D_0c2a6750 = 0;
}

void hudInit(void)
{
    if (D_0c1ebf30 == 2 || GetMenuMode(1) == 0) {
        D_0c2a5248 = 1;
        hudLoadRanking();
    } else D_0c2a5248 = 0;
    D_0c2a5210 = 0;
    D_0c2a621c = 0;
    D_0c2a6220 = -320.0f;
    D_0c2a6224 = -320.0f;
    D_0c2a6228 = 320.0f;
    D_0c2a622c = 0;
    D_0c2a6230 = 0;
    D_0c2a6238 = 0;
    D_0c2a673c = 0;
    D_0c2a6740 = 99;
}

void hudLoadRanking(void)
{
    int i, n;

    for (i = 0; i < 20; i++) D_0c2a6560[i] = D_0c2881f0.rank[D_0c1ebf30].best[i].score;
    n = 0;
    for (i = 1; i < 80; i++) {
        if (D_0c2881f0.rank[D_0c1ebf30].total[n].order > D_0c2881f0.rank[D_0c1ebf30].total[i].order) n = i;
    }
    for (i = 0; i <= n - 1; i++) D_0c2a6560[i + 20] = D_0c2881f0.rank[D_0c1ebf30].total[i].score;
    if (n != 79) {
        for (i = n; i < 79; i++) D_0c2a6560[i + 20] = D_0c2881f0.rank[D_0c1ebf30].total[i + 1].score;
    }
    D_0c2a6560[99] = 0;
    D_0c2a66f0 = 100;
    D_0c1ec060 = 100;
}

void Init_Standard(void)
{
    D_0c2a586c.x = 320.0f;
    D_0c2a586c.y = 240.0f;
    D_0c2a586c.z = 0.2f;
    D_0c2a586c.w = 1.0f;
    D_0c2a586c.h = 1.0f;
    D_0c2a586c.u1 = 1.0f;
    D_0c2a586c.v1 = 1.0f;
    D_0c2a586c.alpha = 1.0f;
    D_0c2a586c.u0 = 0.0f;
    D_0c2a586c.v0 = 0.0f;
    D_0c2a586c.turn = 0;
    D_0c2a586c.attr = 10;
    D_0c2a586c.fade = 2;
}

void Init_Time_Count(void)
{
    D_0c2a58a4.x = 0.0f;
    D_0c2a58a4.y = 0.0f;
    D_0c2a58a4.z = 0.2f;
    D_0c2a58a4.w = 1.0f;
    D_0c2a58a4.h = 1.0f;
    D_0c2a58a4.u0 = 0.0f;
    D_0c2a58a4.v0 = 0.0f;
    D_0c2a58a4.u1 = 1.0f;
    D_0c2a58a4.v1 = 1.0f;
    D_0c2a58a4.turn = 0;
    D_0c2a58a4.attr = 10;
    D_0c2a58a4.alpha = 1.0f;
    D_0c2a58a4.fade = 2;
}

void Init_sprCombo(void)
{
    D_0c2a5f6c.x = 320.0f;
    D_0c2a5f6c.y = 240.0f;
    D_0c2a5f6c.z = 0.2f;
    D_0c2a5f6c.w = 1.0f;
    D_0c2a5f6c.h = 1.0f;
    D_0c2a5f6c.u0 = 0.0f;
    D_0c2a5f6c.v0 = 0.0f;
    D_0c2a5f6c.u1 = 1.0f;
    D_0c2a5f6c.v1 = 1.0f;
    D_0c2a5f6c.turn = 0;
    D_0c2a5f6c.attr = 0x200a;
    D_0c2a5f6c.alpha = 1.0f;
    D_0c2a5f6c.fade = 2;
}

void Init_Remain_Time(void)
{
    D_0c2a6214 = -2.0f;
    D_0c2a6218 = 0;
    D_0c2a623c = 0;
    D_0c2a6240 = 0;
    D_0c2a58dc.x = 32.0f;
    D_0c2a58dc.y = 84.0f;
    D_0c2a58dc.z = 0.05f;
    D_0c2a58dc.w = 1.0f;
    D_0c2a58dc.h = 1.0f;
    D_0c2a58dc.u0 = 0.0f;
    D_0c2a58dc.v0 = 0.0f;
    D_0c2a58dc.u1 = 1.0f;
    D_0c2a58dc.v1 = 1.0f;
    D_0c2a58dc.turn = 0;
    D_0c2a58dc.attr = 0x200a;
    D_0c2a58dc.alpha = 1.0f;
    D_0c2a58dc.fade = 2;
    D_0c2a6234 = 0;
}

void Init_TotalDrum(void)
{
    int i;

    D_0c2a594c.x = 0.0f;
    D_0c2a594c.y = 0.0f;
    D_0c2a594c.z = 0.2f;
    D_0c2a594c.w = 1.0f;
    D_0c2a594c.h = 1.0f;
    D_0c2a594c.u0 = 0.0f;
    D_0c2a594c.v0 = 0.0f;
    D_0c2a594c.u1 = 1.0f;
    D_0c2a594c.v1 = 1.0f;
    D_0c2a594c.turn = 0;
    D_0c2a594c.attr = 0x200a;
    D_0c2a594c.alpha = 1.0f;
    D_0c2a594c.fade = 2;
    for (i = 0; i < 8; i++) {
        D_0c2a6304[i] = 0;
        if (i >= 3) D_0c2a6324[i] = 10;
        else D_0c2a6324[i] = 0;
        D_0c2a6344[i] = 1;
    }
    D_0c2a636c = 2;
    D_0c2a6364 = 8;
    D_0c2a6368 = 3;
    D_0c2a6244 = 0;
    D_0c2a62fc = -6;
    D_0c2a6300 = 9;
}

void Init_Pass_Time(void)
{
    D_0c2a5984.x = D_0c2a5234;
    D_0c2a5984.y = D_0c2a5238;
    D_0c2a5984.z = 0.1f;
    D_0c2a5984.w = 0.5f;
    D_0c2a5984.h = 0.5f;
    D_0c2a5984.u0 = 0.0f;
    D_0c2a5984.v0 = 0.0f;
    D_0c2a5984.u1 = 1.0f;
    D_0c2a5984.v1 = 1.0f;
    D_0c2a5984.turn = 0;
    D_0c2a5984.attr = 0x300a;
    D_0c2a5984.alpha = 1.0f;
    D_0c2a5984.fade = 2;
    D_0c2a637c = 0;
    D_0c2a6380 = 0;
    D_0c2a6384 = 0;
    D_0c2a63b8 = 0;
}

void Init_RankDrum(void)
{
    int n, a, b;

    D_0c2a59bc.x = 0.0f;
    D_0c2a59bc.y = 0.0f;
    D_0c2a59bc.z = 0.2f;
    D_0c2a59bc.w = 1.0f;
    D_0c2a59bc.h = 2.0f;
    D_0c2a59bc.u0 = 0.0f;
    D_0c2a59bc.v0 = 0.0f;
    D_0c2a59bc.u1 = 1.0f;
    D_0c2a59bc.v1 = 1.0f;
    D_0c2a59bc.turn = 0;
    D_0c2a59bc.attr = 10;
    D_0c2a59bc.alpha = 1.0f;
    D_0c2a59bc.fade = 2;
    D_0c2a64fc[0] = 0;
    D_0c2a650c[0] = 1;
    D_0c2a6500 = 0;
    D_0c2a650c[1] = 1;
    D_0c2a6514 = 2;
    D_0c2a6518 = 0;
    D_0c2a66f8 = 0;
    D_0c2a66fc = 0.0f;
    if (D_0c2a66f0 == 100) {
        D_0c2a6504[1] = 0;
        D_0c2a6504[0] = 0;
    } else {
        a = D_0c2a66f0 / 10;
        b = D_0c2a66f0 % 10;
        D_0c2a6504[1] = 9 - a;
        D_0c2a6504[0] = 9 - b;
    }
}

void Init_Drum_Fare(void)
{
    int i;

    D_0c2a642c = 0;
    D_0c2a6430 = 0;
    D_0c2a6434 = 0;
    D_0c2a643c = 0;
    D_0c2a6440 = 36.0f;
    D_0c2a64f4 = 0;
    D_0c2a64f8 = 0;
    D_0c2a6438 = 1;
    D_0c2a64e4 = 0;
    D_0c2a64e8 = 0;
    D_0c2a64ec = 0;
    D_0c2a5834.turn = 0;
    D_0c2a5834.u0 = 0.0f;
    D_0c2a5834.v0 = 0.0f;
    D_0c2a5834.u1 = 1.0f;
    D_0c2a5834.alpha = 0.3f;
    D_0c2a5834.v1 = 1.0f;
    D_0c2a5834.attr = 0x2006;
    D_0c2a5834.x = 0.0f;
    D_0c2a5834.y = 0.0f;
    D_0c2a5834.z = 0.25f;
    D_0c2a5834.w = 1.0f;
    D_0c2a5834.h = 1.0f;
    D_0c2a5834.fade = 2;
    D_0c2a5f34.x = 0.0f;
    D_0c2a5f34.y = 0.0f;
    D_0c2a5f34.z = 0.28f;
    D_0c2a5f34.w = 1.0f;
    D_0c2a5f34.h = 1.0f;
    D_0c2a5f34.u0 = 0.0f;
    D_0c2a5f34.v0 = 0.0f;
    D_0c2a5f34.u1 = 1.0f;
    D_0c2a5f34.v1 = 1.0f;
    D_0c2a5f34.turn = 0;
    D_0c2a5f34.attr = 10;
    D_0c2a5f34.alpha = 1.0f;
    D_0c2a5f34.fade = 2;
    for (i = 0; i < 7; i++) {
        D_0c2a63bc[i] = 0;
        if (i >= 3) D_0c2a63d8[i] = 10;
        else D_0c2a63d8[i] = 0;
        D_0c2a63f4[i] = 1;
    }
    D_0c2a6418 = 2;
    D_0c2a6410 = 7;
    D_0c2a6414 = 3;
}

void Init_Pass_Fare(void)
{
    int i, k;

    D_0c2a6424 = 0;
    D_0c2a6428 = -2.0f;
    D_0c2a642c = 0;
    D_0c2a6430 = 0;
    D_0c2a6434 = 0;
    D_0c2a643c = -5;
    D_0c2a6440 = nlPow(-5.0f, 2.0f);
    D_0c2a64f4 = 0;
    D_0c2a64f8 = 0;
    D_0c2a5834.turn = 0;
    D_0c2a5834.u0 = 0.0f;
    D_0c2a5834.v0 = 0.0f;
    D_0c2a5834.u1 = 1.0f;
    D_0c2a5834.alpha = 1.0f;
    D_0c2a5834.v1 = 1.0f;
    D_0c2a5834.attr = 6;
    D_0c2a5834.x = 0.0f;
    D_0c2a5834.y = 0.0f;
    D_0c2a5834.z = 0.23f;
    D_0c2a5834.w = 1.0f;
    D_0c2a5834.h = 1.0f;
    for (i = 0; i < 8; i++) {
        D_0c2a59f4[0][i].u0 = 0.0f;
        D_0c2a59f4[0][i].v0 = 0.0f;
        D_0c2a59f4[0][i].u1 = 1.0f;
        D_0c2a59f4[0][i].v1 = 0.5f;
        D_0c2a59f4[1][i].u0 = -1.0f;
        D_0c2a59f4[1][i].v0 = -0.5f;
        D_0c2a59f4[1][i].u1 = 0.0f;
        D_0c2a59f4[1][i].v1 = 0.0f;
        D_0c2a59f4[2][i].u0 = -1.0f;
        D_0c2a59f4[2][i].v0 = -0.5f;
        D_0c2a59f4[2][i].u1 = 0.0f;
        D_0c2a59f4[2][i].v1 = 0.0f;
        D_0c2a59f4[0][i].attr = 14;
        D_0c2a59f4[1][i].attr = 6;
        D_0c2a59f4[2][i].attr = 6;
        for (k = 0; k < 3; k++) {
            D_0c2a59f4[k][i].turn = 0;
            D_0c2a59f4[k][i].x = 0.0f;
            D_0c2a59f4[k][i].y = 240.0f;
            if (k == 1) D_0c2a59f4[k][i].z = 0.23f;
            else D_0c2a59f4[k][i].z = 0.28f;
            D_0c2a59f4[k][i].w = 1.0f;
            D_0c2a59f4[k][i].h = 0.5f;
            D_0c2a59f4[k][i].turn = 0;
            D_0c2a59f4[k][i].alpha = 1.0f;
        }
        D_0c2a6464[i] = 0;
        if (i == 7 || i == 6 || i == 5 || i == 4) D_0c2a6484[0][i] = 10;
        else if (i == 3) D_0c2a6484[0][i] = 11;
        else D_0c2a6484[0][i] = 9;
        if (i == 7 || i == 6 || i == 5 || i == 4) D_0c2a6484[1][i] = 10;
        else if (i == 3) D_0c2a6484[1][i] = 11;
        else D_0c2a6484[1][i] = 9;
        D_0c2a6484[2][i] = 8;
        D_0c2a6444[i] = 10;
    }
    D_0c2a6438 = 0;
    D_0c2a64e4 = 0;
    D_0c2a64e8 = 0;
    D_0c2a64ec = 0;
}

void Init_Shift(void)
{
    D_0c2a5fa4.x = 582.0f;
    D_0c2a5fa4.y = 420.0f;
    D_0c2a5fa4.z = 0.2f;
    D_0c2a5fa4.w = 1.0f;
    D_0c2a5fa4.h = 1.0f;
    D_0c2a5fa4.u0 = 0.0f;
    D_0c2a5fa4.v0 = 0.0f;
    D_0c2a5fa4.u1 = 1.0f;
    D_0c2a5fa4.v1 = 1.0f;
    D_0c2a5fa4.turn = 0;
    D_0c2a5fa4.attr = 10;
    D_0c2a5fa4.alpha = 1.0f;
    D_0c2a5fa4.fade = 2;
    D_0c2a6370 = 0;
    D_0c2a6374 = 0.0f;
    D_0c2a6378 = 0;
}

void Init_TimeUp(void)
{
    D_0c2a5fdc.x = 320.0f;
    D_0c2a5fdc.y = 240.0f;
    D_0c2a5fdc.z = 0.2f;
    D_0c2a5fdc.w = 1.0f;
    D_0c2a5fdc.h = 1.0f;
    D_0c2a5fdc.u0 = 0.0f;
    D_0c2a5fdc.v0 = 0.0f;
    D_0c2a5fdc.u1 = 1.0f;
    D_0c2a5fdc.v1 = 1.0f;
    D_0c2a5fdc.turn = 0;
    D_0c2a5fdc.attr = 0x200a;
    D_0c2a5fdc.fade = 2;
    D_0c2a6548 = -480;
    D_0c2a654c = 0;
    D_0c2a5fdc.alpha = 1.0f;
    D_0c2a6550 = 0;
}

void Init_GameOver(void)
{
    SPR *s = D_0c2a6014;
    int i;

    for (i = 0; i < 8; i++) {
        s->tex = D_0c0cf6b8[i];
        s->x = 320.0f;
        s->y = 240.0f;
        s->z = 2.0f;
        s->w = 0.0f;
        s->h = 0.0f;
        s->u0 = 0.0f;
        s->v0 = 0.0f;
        s->u1 = 1.0f;
        s->v1 = 1.0f;
        s->attr = 0x200a;
        s->alpha = 0.0f;
        s->turn = 0;
        s->fade = 2;
        s++;
    }
    D_0c2a6554 = 0;
    D_0c2a6558 = 0;
    D_0c2a655c = 0;
}

void hudDraw(void)
{
    if ((D_0c2a5210 & 1) == 1) Put_Time_Count(0);
    if ((D_0c2a5210 & 0x80) == 0x80) {
        if ((D_0c2a5210 & 0x10000000) != 0x10000000 && CourseMode != 2) Put_Pass_Time();
        hudDrawTime();
    }
    if ((D_0c2a5210 & 0x100) == 0x100) Put_Time_Bonus();
    if (CourseMode != 2) {
        if ((D_0c2a5210 & 0x400) == 0x400) hudDrawJudgement();
        if ((D_0c2a5210 & 0x800) == 0x800) hudDrawJudgement2();
        if ((D_0c2a5210 & 0x1000) == 0x1000) hudDrawPassRanking();
    }
    if ((D_0c2a5210 & 0x10) == 0x10) Put_Default2_Sprite();
    if ((D_0c2a5210 & 0x20) == 0x20) Put_Default_Sprite();
    if ((D_0c2a5210 & 0x1000000) == 0x1000000) Put_ReverseDriving();
    if ((D_0c2a5210 & 0x2000000) == 0x2000000) Put_PickUp_Nag();
    if ((D_0c2a5210 & 0x4000000) == 0x4000000) Put_OverArea();
    if ((D_0c2a5210 & 0x10000000) == 0x10000000) Put_TimeUp();
    if (D_0c17720c) {
        pfSetFont(0);
        pfSize(1.0f, 1.0f);
        pfSetZ(0.15f);
        pfColor(0xff00ff00, 0xffffff00, 0xff00ff00, 0xffffff00);
        pfTextPut(35, 425, "another day");
    }
    if (!D_0c2a5014 && !D_0c2a5010) ;
    else {
        pfSetFont(0);
        pfSize(1.0f, 1.0f);
        pfSetZ(0.15f);
        if (D_0c2a5014 && !D_0c2a5010) {
            pfColor(0xffffff00, 0xffffffff, 0xffffff00, 0xffffffff);
            pfTextPut(35, 407, "no arrows");
        } else if (!D_0c2a5014 && D_0c2a5010) {
            pfColor(0xffff0000, 0xff88ffff, 0xffff0000, 0xff88ffff);
            pfTextPut(35, 407, "no destination mark");
        } else if (D_0c2a5014 && D_0c2a5010) {
            pfColor(0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);
            pfTextPut(35, 407, "EXPERT");
        }
    }
    if (!D_0c29eeb8) D_0c2a6750 = 0;
    if (D_0c29eeb8 && !D_0c2a6750) {
        gdc_StopStreamVoice(0);
        D_0c2a6750 = 1;
    }
}

void Start_Time_Count(int *time, int hide)
{
    D_0c2a61d4 = time;
    if (!hide) D_0c2a5210 |= 1;
}

void End_Time_Count(int keep)
{
    if (!keep) D_0c2a5210 &= ~1;
}

void Start_Here_We_Go(void)
{
    D_0c2a621c = 0;
    D_0c2a5210 |= 4;
}

void End_Here_We_Go(void)
{
    D_0c2a5210 &= ~4;
}

void Start_Default2_Sprite(int *a, int *b, int *c, int *d, int *e)
{
    D_0c2a61dc = a;
    D_0c2a61e0 = b;
    D_0c2a5230 = c;
    D_0c2a61e4 = d;
    D_0c2a61e8 = e;
    D_0c2a5210 |= 0x10;
    Init_Remain_Time();
    Init_Shift();
}

void End_Default2_Sprite(void)
{
    D_0c2a5210 &= ~0x10;
}

void Start_Default_Sprite(int *a, int *b, int *c, int *d, int *e)
{
    D_0c2a61dc = a;
    D_0c2a61e0 = b;
    D_0c2a5230 = c;
    D_0c2a61e4 = d;
    D_0c2a61e8 = e;
    D_0c2a5210 |= 0x20;
    Init_Remain_Time();
    if (CourseMode != 2) Init_TotalDrum();
    Init_Shift();
}

void End_Default_Sprite(void)
{
    D_0c2a5210 &= ~0x20;
}

void Start_Pass_Default2_Sprite(int *time)
{
    D_0c2a6200 = time;
    D_0c2a6204 = &D_0c1ec4a8.fare[0];
    D_0c2a6208 = &D_0c1ec4a8.fare[1];
    D_0c2a620c = &D_0c1ec4a8.fare[2];
    D_0c2a5210 |= 0x40;
    D_0c2a641c = 0;
    Init_Pass_Time();
    Init_Pass_Fare();
    D_0c2a6420 = 0;
}

void End_Pass_Default2_Sprite(void)
{
    D_0c2a5210 &= ~0x40;
}

void Start_Pass_Default_Sprite(int *time)
{
    D_0c2a6200 = time;
    D_0c2a6204 = &D_0c1ec4a8.fare[0];
    D_0c2a6208 = &D_0c1ec4a8.fare[1];
    D_0c2a620c = &D_0c1ec4a8.fare[2];
    D_0c2a5210 |= 0x80;
    D_0c2a641c = 0;
    Init_Pass_Time();
    Init_Drum_Fare();
    D_0c2a6420 = 0;
}

void End_Pass_Default_Sprite(void)
{
    D_0c2a5210 &= ~0x80;
}

void PTime_Pos_Set(float x, float y)
{
    D_0c2a5234 = x;
    D_0c2a5238 = y;
}

void PTime_Scale_Set(float x, float y)
{
    D_0c2a61ec = x;
    D_0c2a61f0 = y;
}

void PTime_Color_Set(float r, float g, float b)
{
    D_0c2a61f4 = r;
    D_0c2a61f8 = g;
    D_0c2a61fc = b;
}

void Pass_Rideoff(void)
{
    int *time;

    D_0c2a6438 = 3;
    D_0c2a6420 = 1;
    time = D_0c2a6200;
    if (*time % 60 != 59) *time = *time - *time % 60 + 59;
}

void Pass_Angry(void)
{
    D_0c2a64f8 = 1;
}

void Start_Time_Bonus(void)
{
    D_0c2a5210 |= 0x100;
    D_0c2a64f0 = 0;
}

void End_Time_Bonus(void)
{
    D_0c2a5210 &= ~0x100;
}

void Start_Time_Plus(void)
{
    D_0c2a5210 |= 0x200;
}

void End_Time_Plus(void)
{
    D_0c2a5210 &= ~0x200;
}

void Start_Pass_Judgement2(int sec)
{
    D_0c2a5210 |= 0x800;
    D_0c2a523c = sec;
    D_0c2a651c = 0;
}

void End_Pass_Judgement2(void)
{
    D_0c2a5210 &= ~0x800;
}

void Start_Pass_Judgement(int sec)
{
    if (D_0c1ebf30 == 2) return;
    D_0c2a5210 |= 0x400;
    D_0c2a523c = sec;
    D_0c2a651c = 0;
    D_0c2a6528 = 0;
    D_0c2a652c = 1;
    D_0c2a6530 = 0.5f;
    D_0c2a6534 = 0.0f;
    Sound_Request(0x405a9, 0);
}

void End_Pass_Judgement(void)
{
    D_0c2a5210 &= ~0x400;
}

void Add_Sec(int sec)
{
    D_0c2a523c = sec;
}

void Add_Sec_End(void)
{
    D_0c2a523c = -2;
}

void Start_Pass_Ranking(void)
{
    Init_RankDrum();
    if (rankingInsert()) {
        D_0c2a5210 |= 0x1000;
        D_0c2a66f4 = 0;
        D_0c2a6700 = 0;
        D_0c2a6704 = 0;
    }
}

void End_Pass_Ranking(void)
{
    D_0c2a5210 &= ~0x1000;
}

/* find the place of the money earned in the rank list; the two digits of the old and the new place go to the drum */
int rankingInsert(void)
{
    int from[2], to[2];
    int i, last = D_0c2a66f0, tens;

    if (last == 100) last = 99;
    for (i = 0; i < D_0c2a66f0; i++) {
        tens = last / 10;
        if (*D_0c2a5230 > D_0c2a6560[i]) {
            if ((i + 1 == last && D_0c2a66f0 != 100) || i + 1 == 100) break;
            D_0c2a66f0 = i + 1;
            from[1] = last / 10;
            from[0] = last % 10;
            to[1] = D_0c2a66f0 / 10;
            to[0] = D_0c2a66f0 % 10;
            rankingCalcDigitRoll(&from[0], &to[0]);
            D_0c1ec060 = D_0c2a66f0;
            return 1;
        }
    }
    return 0;
}

void rankingCalcDigitRoll(int *from, int *to)
{
    D_0c2a6514 = 0;
    if (from[1] >= to[1]) D_0c2a64fc[1] = from[1] - to[1];
    else D_0c2a64fc[1] = from[1] - to[1] + 10;
    if (D_0c2a64fc[1] == 0) D_0c2a650c[1] = 1;
    else D_0c2a650c[1] = 0;
    if (from[0] >= to[0]) D_0c2a64fc[0] = from[0] - to[0];
    else D_0c2a64fc[0] = from[0] - to[0] + 10;
    if (D_0c2a64fc[0] == 0) D_0c2a650c[0] = 1;
    else D_0c2a650c[0] = 0;
}

void Start_ReverseDriving(void)
{
    if (D_0c1ebf30 == 2) return;
    if (D_0c2a5014) return;
    D_0c2a5210 |= 0x1000000;
    Init_Standard();
    Voice_ShutUp(0);
    Voice_Request(D_0c12f850, 0, 127, 0);
    D_0c2a6538 = 0;
    D_0c2a6544 = D_0c1ebf64;
}

void End_ReverseDriving(void)
{
    D_0c2a5210 &= ~0x1000000;
}

void hudShowPickUpNag(void)
{
    if (D_0c1ebf30 != 2) {
        D_0c2a5210 |= 0x2000000;
        Init_Standard();
        Voice_ShutUp(0);
        Voice_Request(D_0c12f868, 0, 127, 0);
        D_0c2a653c = 0;
        D_0c2a6544 = D_0c1ebf64;
    }
}

void hudHidePickUpNag(void)
{
    D_0c2a5210 &= ~0x2000000;
}

void Start_OverArea(void)
{
    if (D_0c1ebf30 == 2) return;
    if (D_0c2a5014) return;
    D_0c2a5210 |= 0x4000000;
    Init_Standard();
    Voice_ShutUp(0);
    Voice_Request(D_0c12f850, 0, 127, 0);
    D_0c2a6540 = 0;
    D_0c2a6544 = D_0c1ebf64;
}

void End_OverArea(void)
{
    D_0c2a5210 &= ~0x4000000;
}

void Start_TimeUp(void)
{
    Init_TimeUp();
    D_0c2a5210 &= ~0x1000000;
    D_0c2a5210 &= ~0x2000000;
    D_0c2a5210 &= ~0x4000000;
    D_0c2a5210 |= 0x10000000;
}

void End_TimeUp(void)
{
    Sound_Init();
    Voice_Clear();
    D_0c2a5210 &= ~0x10000000;
}

void Put_Time_Count(int big)
{
    int dig[2] = { 0, 0 };
    int frame;
    float f;

    Money_Array(dig, *D_0c2a61d4 / 60, 2);
    frame = *D_0c2a61d4 % 60;
    D_0c2a58a4.x = 590.0f;
    D_0c2a58a4.y = 430.0f;
    if (*D_0c2a61d4 < 60 || big == 0) {
        pfCleanString();
        pfSetFont(1);
        pfColor(-1, -1, -1, -1);
        pfSize(1.0f, 1.0f);
        pfAddNumber(*D_0c2a61d4 / 60, 1);
        pfLocate(574.0f, 414.0f);
        pfPuts(D_0c08cbe8);
    } else {
        if (frame >= 30) {
            D_0c2a58a4.w = 1.0f;
            D_0c2a58a4.tex = D_0c0cfa40[dig[0]];
        } else {
            f = *D_0c2a61d4 % 30;
            D_0c2a58a4.w = fabsf((int)f - 15) / 15.0f;
            if (f < 15.0f) {
                if (dig[0] > 0) D_0c2a58a4.tex = D_0c0cfa40[(dig[0] - 1) % 10];
                else D_0c2a58a4.tex = D_0c0cfa40[0];
            } else {
                if (dig[0] > 0) D_0c2a58a4.tex = D_0c0cfa40[dig[0] % 10];
                else D_0c2a58a4.tex = D_0c0cfa40[0];
            }
        }
        D_0c2a58a4.turn = 0;
        D_0c07d018(&D_0c2a58a4);
    }
}

void Put_Here_We_Go(int time)
{
    if (time > 0 && time <= 336) {
        D_0c2a621c++;
        D_0c2a586c.attr = 0x200a;
        if (D_0c2a621c == 1) {
            Voice_ShutUp(0);
            Voice_Request(D_0c12f820, 0, 127, 0);
        }
        if (D_0c2a621c > 221 && D_0c2a621c <= 241) hudPutHereWe();
        else if (D_0c2a621c > 243 && D_0c2a621c <= 263) hudPutHereWe2();
        else if (D_0c2a621c >= 266 && D_0c2a621c <= 326) hudPutGo();
    }
}

void hudPutHereWe(void)
{
    nlObjPutSetFadeColor(1.0f, 164.0f / 255.0f, 41.0f / 255.0f);
    HomingPosX(0.2f, 0.0f, &D_0c2a6220);
    if (D_0c2a6220 >= -6.0f) D_0c2a586c.alpha = 1.0f;
    else D_0c2a586c.alpha = 0.5f;
    D_0c2a586c.turn = 0;
    nd_SprPut(&D_0c2a586c, 410, D_0c2a6220 + 320.0f, 240.0f);
    nd_SprPut(&D_0c2a586c, 410, 320.0f - D_0c2a6220, 240.0f);
    ResetFadeColor();
}

void hudPutHereWe2(void)
{
    nlObjPutSetFadeColor(1.0f, 164.0f / 255.0f, 41.0f / 255.0f);
    HomingPosX(0.2f, 0.0f, &D_0c2a6224);
    D_0c2a586c.turn = 0;
    if (D_0c2a6224 >= -6.0f) D_0c2a586c.alpha = 1.0f;
    else D_0c2a586c.alpha = 0.5f;
    nd_SprPut(&D_0c2a586c, 411, D_0c2a6224 + 320.0f, 240.0f);
    nd_SprPut(&D_0c2a586c, 411, 320.0f - D_0c2a6224, 240.0f);
    ResetFadeColor();
}

void hudPutGo(void)
{
    D_0c2a622c = (D_0c2a622c + 1) % 30;
    nlObjPutSetFadeColor(254.0f / 255.0f, 73.0f / 255.0f, 0.0f);
    D_0c2a586c.w += 0.1f;
    D_0c2a586c.h = D_0c2a586c.w;
    D_0c2a586c.turn = 0;
    if (D_0c2a586c.alpha > 0.0f) D_0c2a586c.alpha -= 0.02f;
    nd_SprPut(&D_0c2a586c, 99, D_0c2a6228, 240.0f);
    ResetFadeColor();
}

void Put_Default2_Sprite(void)
{
    if (D_0c1ebf30 == 2 || GetMenuMode(1) != 0) Put_Remain_Time_Mode2();
    else Put_Remain_Time();
    Put_GearBox();
}

void Put_Default_Sprite(void)
{
    if (D_0c1ebf30 != 2) {
        if (GetMenuMode(1) != 0) Put_Remain_Time_Mode2();
        else Put_Remain_Time();
        Put_TotalDrum_Update();
    } else {
        Put_Remain_Time_Mode2();
    }
    Put_GearBox();
}

void Put_Remain_Time(void)
{
    int sec, n, rest, hund = 0, ten, one;

    Put_Remain_Time_Add();
    sec = *D_0c2a61dc / 60;
    if (*D_0c2a61dc == 659) {
        Voice_ShutUp(0);
        Voice_Request(D_0c12f880, 0, 127, 0);
    }
    if (sec > 999) n = 999;
    else n = sec;
    rest = n;
    if (sec >= 100) {
        hund = rest / 100;
        rest -= hund * 100;
    }
    ten = rest / 10;
    one = rest % 10;
    Put_Remain_Time_Gauge();
    D_0c2a58dc.attr = 0x200e;
    D_0c2a58dc.v1 = 1.0f;
    D_0c2a58dc.h = 1.0f;
    D_0c2a58dc.turn = 0;
    if (D_0c2a6420 == 1 || n >= 11 || n < 1) {
        if (n < 11) nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
        else nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
        D_0c2a58dc.x = 32.0f;
        D_0c2a58dc.y = 84.0f;
        if (hund != 0) {
            D_0c2a58dc.tex = D_0c0cfa68[hund];
            D_0c07d018(&D_0c2a58dc);
        }
        D_0c2a58dc.tex = D_0c0cfa68[ten];
        D_0c2a58dc.x = 74.0f;
        D_0c07d018(&D_0c2a58dc);
        D_0c2a58dc.tex = D_0c0cfa68[one];
        D_0c2a58dc.x = 116.0f;
        D_0c07d018(&D_0c2a58dc);
    } else if ((D_0c2a6234 < 10 && n < 11 && n > 6) || (D_0c2a6234 < 7 && n < 7 && n > 3) ||
               (D_0c2a6234 < 5 && n < 4 && n > 0)) {
        nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
        D_0c2a58dc.x = 32.0f;
        D_0c2a58dc.y = 84.0f;
        if (hund != 0) {
            D_0c2a58dc.tex = D_0c0cfa68[hund];
            D_0c07d018(&D_0c2a58dc);
        }
        D_0c2a58dc.tex = D_0c0cfa68[ten];
        D_0c2a58dc.x = 74.0f;
        D_0c07d018(&D_0c2a58dc);
        D_0c2a58dc.tex = D_0c0cfa68[one];
        D_0c2a58dc.x = 116.0f;
        D_0c07d018(&D_0c2a58dc);
    }
    if (n < 11) nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
    Put_Remain_Time_Frame();
    ResetFadeColor();
    if ((D_0c2a6234 > 20 && n < 11 && n > 6) || (D_0c2a6234 > 15 && n < 7 && n > 3) ||
        (D_0c2a6234 > 10 && n < 4 && n > 0)) {
        if (D_0c2a6420 == 0) {
            if (n < 11 && n > 6) Sound_Request(0x505A9, 0);
            if (n < 7 && n > 3) Sound_Request(0x505A9, 0);
            if (n < 4 && n > 0) Sound_Request(0x505A9, 0);
        }
        D_0c2a6234 = 0;
    }
    D_0c2a6234++;
}

void Put_Remain_Time_Mode2(void)
{
    int dig[6];
    int off = 0, time, min, sec, cent, i;

    if (CourseMode == 2 && MiniGame_No == 0) return;
    if (D_0c1ebf30 == 2 && D_0c2a6dfc != 0) time = *D_0c2a61dc + 1;
    else time = *D_0c2a61dc;
    if (time >= 360000) time = 359999;
    min = time / 3600;
    sec = (time - min * 3600) / 60;
    cent = time % 60 * 100 / 60;
    if (time == 600) {
        Voice_ShutUp(0);
        Voice_Request(D_0c12f880, 0, 127, 0);
    }
    dig[0] = min / 10;
    dig[1] = min % 10;
    dig[2] = sec / 10;
    dig[3] = sec % 10;
    dig[4] = cent / 10;
    dig[5] = cent % 10;
    if (D_0c1ebf30 != 2) Put_Remain_Time_Gauge();
    D_0c2a58dc.attr = 0x200e;
    D_0c2a58dc.v1 = 1.0f;
    D_0c2a58dc.turn = 0;
    D_0c2a58dc.z = 0.04f;
    if (time <= 600) nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
    else nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
    D_0c2a58dc.y = 84.0f;
    if (dig[0] != 0 || dig[1] != 0) {
        if (dig[0] != 0) {
            D_0c2a58dc.x = D_0c12f8dc[0];
            D_0c2a58dc.tex = D_0c0cfa68[dig[0]];
            D_0c2a58dc.w = 1.0f;
            D_0c2a58dc.h = 1.0f;
            D_0c07d018(&D_0c2a58dc);
        } else {
            off = 36;
        }
        for (i = 1; i < 6; i++) {
            D_0c2a58dc.x = D_0c12f8dc[i] - off;
            D_0c2a58dc.tex = D_0c0cfa68[dig[i]];
            if (i >= 4) {
                D_0c2a58dc.w = 0.5f;
                D_0c2a58dc.h = 0.5f;
            } else {
                D_0c2a58dc.w = 1.0f;
                D_0c2a58dc.h = 1.0f;
            }
            D_0c07d018(&D_0c2a58dc);
        }
        pfSetFont(2);
        pfSize(1.0f, 1.0f);
        if (time <= 600) pfColor(0xffff0000, 0xffff0000, 0xffff0000, 0xffff0000);
        else pfColor(0xffffff00, 0xffffff00, 0xffffff00, 0xffffff00);
        if (dig[0] != 0) {
            nd_SprPut(&D_0c2a58dc, 16, 96.0f, 34.0f);
            nd_SprPut(&D_0c2a58dc, 16, 174.0f, 34.0f);
            nd_SprPut(&D_0c2a58dc, 16, 182.0f, 34.0f);
        } else {
            nd_SprPut(&D_0c2a58dc, 16, 64.0f, 34.0f);
            nd_SprPut(&D_0c2a58dc, 16, 142.0f, 34.0f);
            nd_SprPut(&D_0c2a58dc, 16, 150.0f, 34.0f);
        }
    } else {
        for (i = 2; i < 6; i++) {
            D_0c2a58dc.x = D_0c12f8f4[i - 2];
            D_0c2a58dc.tex = D_0c0cfa68[dig[i]];
            if (i >= 4) {
                D_0c2a58dc.w = 0.5f;
                D_0c2a58dc.h = 0.5f;
            } else {
                D_0c2a58dc.w = 1.0f;
                D_0c2a58dc.h = 1.0f;
            }
            D_0c07d018(&D_0c2a58dc);
        }
        pfSetFont(2);
        pfSize(1.0f, 1.0f);
        if (time <= 600) pfColor(0xffff0000, 0xffff0000, 0xffff0000, 0xffff0000);
        else pfColor(0xffffff00, 0xffffff00, 0xffffff00, 0xffffff00);
        nd_SprPut(&D_0c2a58dc, 16, 142.0f, 34.0f);
        nd_SprPut(&D_0c2a58dc, 16, 150.0f, 34.0f);
    }
    if (time <= 600) nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
    Put_Remain_Time_Frame();
    ResetFadeColor();
    if (time <= 600 && time > 0 && time % 60 == 0) {
        if (D_0c2a6420 == 0 && D_0c2a6238 == 0) {
            Sound_Request(0x505A9, 0);
            D_0c2a6238 = 1;
        }
    }
    if (time % 60 != 0 && D_0c2a6238 == 1) D_0c2a6238 = 0;
}

void Put_Remain_Time_Gauge(void)
{
    if (D_0c2a6244 == 0) {
        if (D_0c2a6218 < 10) {
            D_0c2a6218++;
        } else {
            D_0c2a6218 = 10;
            D_0c2a6244 = 1;
        }
    } else if (D_0c2a6244 == 1) {
        if (D_0c2a6214 < 1.0f) {
            D_0c2a6214 += 0.1f;
        } else {
            Sound_Request(0x705A9, 0);
            D_0c2a6244 = 2;
        }
        if (D_0c2a6214 > 1.0f) D_0c2a6214 = 1.0f;
    }
    Put_Remain_Time_Flash();
}

void Put_Remain_Time_Flash(void)
{
    if (D_0c2a6244 == 2 && D_0c2a6240 < 48) {
        D_0c2a6240++;
        if (D_0c2a6240 > 0 && D_0c2a6240 <= 3) D_0c2a623c = 1;
        else if (D_0c2a6240 > 3 && D_0c2a6240 <= 5) D_0c2a623c = 2;
        else if (D_0c2a6240 > 5 && D_0c2a6240 <= 8) D_0c2a623c = 1;
        else if (D_0c2a6240 > 12 && D_0c2a6240 <= 15) D_0c2a623c = 1;
        else if (D_0c2a6240 > 15 && D_0c2a6240 <= 17) D_0c2a623c = 2;
        else if (D_0c2a6240 > 17 && D_0c2a6240 <= 20) D_0c2a623c = 1;
        else if (D_0c2a6240 >= 48) D_0c2a623c = 2;
        else D_0c2a623c = 0;
    }
    if (D_0c2a6438 == 2 && D_0c2a6434 < 48) {
        D_0c2a6434++;
        if (D_0c2a6434 > 0 && D_0c2a6434 <= 3) D_0c2a6430 = 1;
        else if (D_0c2a6434 > 3 && D_0c2a6434 <= 5) D_0c2a6430 = 2;
        else if (D_0c2a6434 > 5 && D_0c2a6434 <= 8) D_0c2a6430 = 1;
        else if (D_0c2a6434 > 12 && D_0c2a6434 <= 15) D_0c2a6430 = 1;
        else if (D_0c2a6434 > 15 && D_0c2a6434 <= 17) D_0c2a6430 = 2;
        else if (D_0c2a6434 > 17 && D_0c2a6434 <= 20) D_0c2a6430 = 1;
        else if (D_0c2a6434 >= 48) D_0c2a6430 = 2;
        else D_0c2a6430 = 0;
    }
}

void Put_Remain_Time_Frame(void)
{
    D_0c2a58dc.x = 158.0f;
    D_0c2a58dc.y = 96.0f;
    D_0c2a58dc.attr = 0x200b;
    D_0c2a58dc.tex = 15;
    D_0c2a58dc.u0 = 0.0f;
    D_0c2a58dc.u1 = 1.0f;
    D_0c2a58dc.v0 = 0.0f;
    D_0c2a58dc.v1 = 1.0f;
    D_0c2a58dc.w = 1.0f;
    D_0c2a58dc.h = 1.0f;
    D_0c2a58dc.turn = 0;
    D_0c07d018(&D_0c2a58dc);
    D_0c2a58dc.w = 1.0f;
    D_0c2a58dc.h = 1.0f;
}

void Put_Remain_Time_Add(void)
{
    if (*D_0c2a61e0 > 0) {
        if (*D_0c2a61e0 < 60) {
            *D_0c2a61dc += *D_0c2a61e0;
            *D_0c2a61e0 = 0;
        } else {
            *D_0c2a61dc += 60;
            *D_0c2a61e0 -= 60;
        }
    }
}

void Put_TotalDrum_Update(void)
{
    int old[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    int digit[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };

    if (D_0c2a6438 == 9) {
        if (*D_0c2a61e4 != 0) {
            *D_0c2a5230 += *D_0c2a61e4;
            if (*D_0c2a5230 > 99999999) *D_0c2a5230 = 99999999;
            Money_Array(digit, *D_0c2a5230, 8);
            Put_TotalDrum_SetDigits(old, digit);
            *D_0c2a61e4 = 0;
            Sound_Request(0x604A9, 0);
            D_0c2a6708 = 0;
            if (D_0c2a5248 != 0) Start_Pass_Ranking();
        }
    }
    if (D_0c2a6344[7] == 1 && D_0c2a6344[6] == 1 && D_0c2a6344[5] == 1 && D_0c2a6344[4] == 1 &&
        D_0c2a6344[3] == 1 && D_0c2a6344[2] == 1 && D_0c2a6344[1] == 1 && D_0c2a6344[0] == 1 && D_0c2a6708 == 0) {
        Sound_Request(0x704A9, 0);
        D_0c2a6708 = 1;
    }
    if (D_0c29eeb8 == 0) D_0c2a6744 = 0;
    if (D_0c29eeb8 != 0 && D_0c2a6744 == 0) {
        Sound_Request(0x704A9, 0);
        D_0c2a6744 = 1;
    }
    Put_TotalDrum();
}

void Put_TotalDrum_SetDigits(int *old, int *digit)
{
    int i, neg = 0;

    D_0c2a6364 = 0;
    for (i = 7; i >= 0; i--) {
        if (digit[i] != 0 && digit[i] != 10 && i > D_0c2a636c) D_0c2a636c = i;
        D_0c2a6304[i] = i + 11;
        if (digit[i] - i - 1 < 0) {
            neg = 1;
            if (D_0c2a636c < i) digit[i] += 11;
            else digit[i] += 10;
        }
        if (D_0c2a636c < i) D_0c2a6324[i] = (digit[i] - i - 1) % 11;
        else D_0c2a6324[i] = (digit[i] - i - 1) % 10;
        if (neg == 1) {
            if (D_0c2a636c < i) digit[i] -= 11;
            else digit[i] -= 10;
        }
        D_0c2a6344[i] = 0;
    }
}

void Put_TotalDrum(void)
{
    float c;

    if (D_0c2a623c == 0) {
        if (D_0c2a6434 > 0) {
            if (D_0c2a6240 == 48) c = 0.55f;
            else c = 1.0f;
        } else c = 1.0f;
    } else c = 1.0f;
    nlObjPutSetFadeColor(c, c, c);
    Put_TotalDrum_Roll();
    Put_TotalDrum_Digits();
    Put_TotalDrum_Money();
}

void Put_TotalDrum_Roll(void)
{
    if (D_0c2a6344[7] == 0 || D_0c2a6344[6] == 0 || D_0c2a6344[5] == 0 || D_0c2a6344[4] == 0 ||
        D_0c2a6344[3] == 0 || D_0c2a6344[2] == 0 || D_0c2a6344[1] == 0 || D_0c2a6344[0] == 0)
        D_0c2a6368 = (D_0c2a6368 + 1) % 4;
}

void Put_TotalDrum_Digits(void)
{
    int i, dx;

    for (i = 0; i < 8; i++) {
        if (D_0c2a6368 == 0) {
            if (D_0c2a6304[i] > 0) {
                D_0c2a6304[i]--;
                if (i > D_0c2a636c) D_0c2a6324[i] = (D_0c2a6324[i] + 1) % 11;
                else D_0c2a6324[i] = (D_0c2a6324[i] + 1) % 10;
            } else if (D_0c2a6344[i] == 0) {
                D_0c2a6344[i] = 1;
                Sound_Request(0x205A9, 0);
            }
        }
        if (i == 1 || i == 2) dx = -6;
        else if (i == 3) dx = 2;
        else if (i == 4 || i == 5) dx = 10;
        else if (i == 6) dx = 18;
        else if (i == 7) dx = 26;
        else dx = -14;
        if (i <= 1) D_0c2a594c.tex = D_0c12f930[D_0c2a6324[i]];
        else D_0c2a594c.tex = D_0c12f904[D_0c2a6324[i]];
        D_0c2a594c.attr = 0x200e;
        D_0c2a594c.v0 = 0.0f;
        if (D_0c2a6344[i] == 0) {
            D_0c2a594c.v1 = 1.0f - D_0c2a6368 * 0.25f;
            D_0c2a594c.h = 1.0f - D_0c2a6368 * 0.25f;
        } else {
            D_0c2a594c.v1 = 1.0f;
            D_0c2a594c.h = 1.0f;
        }
        D_0c2a594c.x = (8 - i) * 24 + dx + 426;
        D_0c2a6300 = D_0c2a62fc * D_0c2a62fc;
        D_0c2a594c.y = D_0c2a6300 + 27;
        Put_TotalDrum_Meter(i);
        D_0c2a594c.turn = 0;
        D_0c07d018(&D_0c2a594c);
        if (D_0c2a6344[i] == 0 && D_0c2a6244 == 2) {
            D_0c2a594c.y -= 16.0f;
            if (i <= 1) D_0c2a594c.tex = D_0c12f930[(D_0c2a6324[i] + 1) % 10];
            else if (i > D_0c2a636c) D_0c2a594c.tex = D_0c12f904[(D_0c2a6324[i] + 1) % 11];
            else D_0c2a594c.tex = D_0c12f904[(D_0c2a6324[i] + 1) % 10];
            D_0c2a594c.attr = 0x2006;
            D_0c2a594c.h = D_0c2a6368 * 0.25f;
            D_0c2a594c.v0 = 1.0f - D_0c2a6368 * 0.25f;
            D_0c2a594c.v1 = 1.0f;
            D_0c07d018(&D_0c2a594c);
        }
    }
    if (D_0c2a6344[D_0c2a6364] == 1) D_0c2a6364++;
}

void Put_TotalDrum_Meter(int i)
{
    if (D_0c2a6244 == 0) {
        D_0c2a594c.h = 0.0f;
    } else if (D_0c2a6244 == 1) {
        if (D_0c2a6214 >= 0.0f) {
            D_0c2a594c.h = D_0c2a6214;
            D_0c2a594c.u1 = 0.0f;
            D_0c2a594c.v1 = 0.0f;
            D_0c2a594c.u0 = -1.0f;
            D_0c2a594c.v0 = -D_0c2a6214;
            D_0c2a594c.attr = 0x2006;
            D_0c2a594c.y = D_0c2a6300 + 12;
        } else {
            D_0c2a594c.u0 = 0.0f;
            D_0c2a594c.v0 = 0.0f;
            D_0c2a594c.u1 = 0.0f;
            D_0c2a594c.v1 = 0.0f;
            D_0c2a594c.h = 0.0f;
        }
    }
}

void Put_TotalDrum_Money(void)
{
    float t, dy;

    D_0c2a5834.attr = 6;
    D_0c2a5834.tex = 296;
    D_0c2a5834.u0 = 0.0f;
    D_0c2a5834.u1 = 1.0f;
    D_0c2a5834.x = 532.0f;
    if (D_0c2a6214 < 0.2f) t = 0.2f;
    else t = D_0c2a6214;
    D_0c2a5834.y = D_0c2a6300 - 4 + 20.0f * (t - 0.2f);
    D_0c2a5834.z = 0.05f;
    D_0c2a5834.w = 10.0f;
    if (D_0c2a6214 < 0.0f) t = 0.0f;
    else t = D_0c2a6214 * 5.0f;
    if (t > 1.0f) t = 1.0f;
    D_0c2a5834.h = t * 2.0f;
    D_0c2a5834.alpha = 0.7f;
    D_0c07d018(&D_0c2a5834);
    D_0c2a5834.turn = 0;
    D_0c2a5834.w = 1.0f;
    D_0c2a5834.h = 1.0f;
    D_0c2a5834.alpha = 1.0f;
    D_0c2a5834.y = D_0c2a6300 + 2;
    D_0c2a5834.v0 = 0.0f;
    if (D_0c2a6218 != 0) {
        D_0c2a5834.v1 = 1.0f;
        D_0c2a5834.x = 532.0f;
        D_0c2a5834.attr = 11;
        D_0c2a5834.tex = D_0c12f77c[D_0c2a623c];
        D_0c2a5834.u0 = 0.0f;
        D_0c2a5834.w = D_0c2a6218 * 0.05f;
        D_0c2a5834.u1 = D_0c2a5834.w;
        D_0c2a5834.alpha = 1.0f;
        D_0c2a5834.z = 0.1f;
        D_0c2a5834.turn = 0;
        D_0c07d018(&D_0c2a5834);
        if (D_0c2a6214 < 0.0f) dy = 0.0f;
        else dy = D_0c2a6214 * 16.0f;
        D_0c2a5834.tex = D_0c12f788[D_0c2a6430];
        D_0c2a5834.y = D_0c2a6300 + dy + 19.0f;
        D_0c07d018(&D_0c2a5834);
        D_0c2a5834.tex = D_0c12f77c[D_0c2a623c];
        D_0c2a5834.attr = 9;
        D_0c2a5834.y = D_0c2a6300 + 2;
        D_0c2a5834.u0 = 1.0f - D_0c2a6218 * 0.05f;
        D_0c2a5834.x = 532.0f;
        D_0c2a5834.u1 = 1.0f;
        D_0c07d018(&D_0c2a5834);
        D_0c2a5834.tex = D_0c12f788[D_0c2a6430];
        D_0c2a5834.y = D_0c2a6300 + dy + 19.0f;
        D_0c07d018(&D_0c2a5834);
        D_0c2a5834.z = 0.2f;
    }
    D_0c2a5834.x = 532.0f;
    D_0c2a5834.y = D_0c2a6300 + 2;
    D_0c2a5834.attr = 6;
    D_0c2a5834.v0 = 0.0f;
    D_0c2a5834.turn = 0;
    if (D_0c2a6244 == 0) {
        D_0c2a5834.h = 0.0f;
    } else if (D_0c2a6244 == 1) {
        if (D_0c2a6214 >= 0.0f) {
            D_0c2a5834.h = D_0c2a6214;
            D_0c2a5834.v0 = 1.0f - D_0c2a6214;
            D_0c2a5834.v1 = 1.0f;
        } else {
            D_0c2a5834.h = 0.0f;
            D_0c2a5834.v0 = 0.0f;
            D_0c2a5834.v1 = 0.0f;
        }
    } else {
        D_0c2a5834.h = 1.0f;
        D_0c2a5834.v1 = 1.0f;
    }
    D_0c2a5834.attr = 0x2006;
    D_0c2a5834.tex = 432;
    D_0c2a5834.u0 = 0.0f;
    D_0c2a5834.u1 = 1.0f;
    D_0c2a5834.x = 460.0f;
    D_0c2a5834.y = D_0c2a6300 + 11;
    D_0c2a5834.w = 1.0f;
    D_0c07d018(&D_0c2a5834);
    if (*D_0c2a5230 >= 100000) D_0c2a5834.tex = 431;
    else D_0c2a5834.tex = 445;
    D_0c2a5834.w = 1.0f;
    D_0c2a5834.x = 520.0f;
    D_0c2a5834.y = D_0c2a6300 + 11;
    D_0c07d018(&D_0c2a5834);
    D_0c2a5834.tex = 433;
    D_0c2a5834.w = 1.0f;
    D_0c2a5834.x = 576.0f;
    D_0c2a5834.y = D_0c2a6300 + 11;
    D_0c07d018(&D_0c2a5834);
    D_0c2a5834.tex = 258;
    D_0c2a5834.u0 = 0.0f;
    D_0c2a5834.u1 = 1.0f;
    D_0c2a5834.v1 = 1.0f;
    D_0c2a5834.x = 450.0f;
    D_0c2a5834.y = D_0c2a6300 + 11;
    D_0c2a5834.z = 0.29f;
    D_0c2a5834.w = 1.0f;
    if (D_0c2a6214 >= 0.0f) {
        D_0c2a5834.h = D_0c2a6214 * 0.5f;
        D_0c2a5834.v0 = (1.0f - D_0c2a6214) * 0.5f;
        D_0c2a5834.v1 = 1.0f;
    }
    D_0c07d018(&D_0c2a5834);
    D_0c2a5834.attr = 14;
    D_0c2a5834.u0 = 0.0f;
    D_0c2a5834.u1 = 1.0f;
    D_0c2a5834.x = 614.0f;
    D_0c2a5834.y = D_0c2a6300 + 11;
    D_0c2a5834.z = 0.29f;
    D_0c2a5834.w = 1.0f;
    D_0c2a5834.turn = 0x8000;
    D_0c07d018(&D_0c2a5834);
    D_0c2a5834.attr = 6;
    D_0c2a5834.turn = 0;
    D_0c2a5834.h = 1.0f;
    D_0c2a5834.v1 = 1.0f;
}

const int D_0c0cf754 = 11;          /* nobody reads it */

void hudDrawTime(void)
{
    int old[7] = { 0, 0, 0, 0, 0, 0, 0 };
    int digit[7] = { 0, 0, 0, 0, 0, 0, 0 };

    if (D_0c2a6438 == 9) {
        End_Pass_Default2_Sprite();
        D_0c2a6420 = 0;
        return;
    }
    hudUpdateFareState();
    if (D_0c2a6438 >= 2 &&
        (*D_0c2a6204 != 0 || *D_0c2a6208 != 0 || *D_0c2a620c != 0) &&
        D_0c2a63bc[6] == 0 && D_0c2a63bc[5] == 0 && D_0c2a63bc[4] == 0 && D_0c2a63bc[3] == 0 &&
        D_0c2a63bc[2] == 0 && D_0c2a63bc[1] == 0 && D_0c2a63bc[0] == 0) {
        Money_Array(old, D_0c2a641c, 7);
        D_0c2a641c += *D_0c2a6204 + *D_0c2a6208 + *D_0c2a620c;
        if (D_0c2a641c > 9999999) D_0c2a641c = 9999999;
        Money_Array(digit, D_0c2a641c, 7);
        hudSplitFareDigits(old, digit);
        *D_0c2a6204 = 0;
        *D_0c2a6208 = 0;
        *D_0c2a620c = 0;
        Sound_Request(0x604A9, 0);
        D_0c2a670c = 0;
    }
    hudDrawFare();
    if (D_0c2a63f4[6] == 1 && D_0c2a63f4[5] == 1 && D_0c2a63f4[4] == 1 && D_0c2a63f4[3] == 1 &&
        D_0c2a63f4[2] == 1 && D_0c2a63f4[1] == 1 && D_0c2a63f4[0] == 1 && D_0c2a670c == 0) {
        Sound_Request(0x704A9, 0);
        D_0c2a670c = 1;
    }
    if (D_0c29eeb8 == 0) D_0c2a6748 = 0;
    if (D_0c29eeb8 != 0 && D_0c2a6748 == 0) {
        Sound_Request(0x704A9, 0);
        D_0c2a6748 = 1;
    }
}

void hudUpdateFareState(void)
{
    switch (D_0c2a6438) {
    case 1:                         /* slide in */
        D_0c2a6428 = 1.0f;
        D_0c2a6440 -= 4.0f;
        if (D_0c2a6440 <= 0.0f) {
            Sound_Request(0x705A9, 0);
            D_0c2a6440 = 0.0f;
            D_0c2a6438 = 2;
            D_0c2a6434 = 0;
            D_0c2a623c = 0;
        }
        break;
    case 4:                         /* fall, faster and faster */
        if (D_0c2a643c == 0) {
            D_0c12f80c++;
            if (D_0c12f80c == 8) {
                D_0c2a643c++;
                D_0c12f80c = 0;
            }
        } else {
            D_0c2a643c++;
        }
        D_0c2a6440 = nlPow((float)D_0c2a643c, 2.0f) * 2.0f;
        if (D_0c2a6440 >= 36.0f) {
            D_0c2a643c = 0;
            D_0c2a6440 = 36.0f;
            Sound_Request(0x905A9, 0);
            D_0c2a6430 = 0;
            D_0c2a6438 = 8;
            *D_0c2a61e4 = D_0c2a641c;
        }
        break;
    case 8:                         /* shake the total */
        D_0c2a62fc++;
        if (D_0c2a62fc == 6) {
            D_0c2a62fc = -6;
            Sound_Request(0x905A9, 0);
            D_0c2a6240 = 0;
            D_0c2a6438 = 9;
        }
        break;
    case 6:                         /* slide out */
        if (D_0c2a6420 == 0) {
            D_0c2a6428 = 1.0f;
            D_0c2a6440 += 4.0f;
            if (D_0c2a6440 >= 36.0f) {
                D_0c2a6440 = 36.0f;
                D_0c2a6430 = 0;
                D_0c2a6240 = 0;
                D_0c2a6438 = 9;
            }
        }
        Put_Remain_Time_Flash();
        break;
    }
}

void hudSplitFareDigits(int *old, int *digit)
{
    int i;

    D_0c2a6410 = 0;
    for (i = 6; i >= 0; i--) {
        if (digit[i] != 0 && digit[i] != 10 && i > D_0c2a6418) D_0c2a6418 = i;
        if (digit[i] >= old[i]) {
            if (D_0c2a6418 > i && D_0c2a63d8[i] == 10) {
                if (digit[i] == old[i] && digit[i] == 0) D_0c2a63bc[i] = 1;
                else D_0c2a63bc[i] = digit[i] - old[i] + 1;
            } else {
                D_0c2a63bc[i] = digit[i] - old[i];
            }
        } else if (digit[i] < old[i]) {
            if (D_0c2a6418 < i) D_0c2a63bc[i] = digit[i] - old[i] + 11;
            else D_0c2a63bc[i] = digit[i] - old[i] + 10;
        }
        if (D_0c2a63bc[i] == 0) D_0c2a63f4[i] = 1;
        else D_0c2a63f4[i] = 0;
    }
}

void hudDrawFare(void)
{
    if (D_0c2a6438 < 8) {
        hudStepFareRoll();
        hudDrawFareDigits();
        hudDrawFareFrame();
    }
}

void hudStepFareRoll(void)
{
    if (D_0c2a6438 >= 2 && D_0c2a6438 <= 5) {
        if (D_0c2a63f4[6] == 0 || D_0c2a63f4[5] == 0 || D_0c2a63f4[4] == 0 || D_0c2a63f4[3] == 0 ||
            D_0c2a63f4[2] == 0 || D_0c2a63f4[1] == 0 || D_0c2a63f4[0] == 0)
            D_0c2a6414 = (D_0c2a6414 + 1) % 4;
    }
}

void hudDrawFareDigits(void)
{
    int i, dx;

    for (i = 0; i < 7; i++) {
        if (D_0c2a6414 == 0) {
            if (D_0c2a63bc[i] > 0) {
                D_0c2a63bc[i]--;
                if (i > D_0c2a6418) {
                    D_0c2a63d8[i] = (D_0c2a63d8[i] + 1) % 11;
                } else {
                    if (D_0c2a63d8[i] == 10) {
                        if (i < D_0c2a6418) D_0c2a63d8[i] = (D_0c2a63d8[i] + 1) % 11;
                        else D_0c2a63d8[i] = (D_0c2a63d8[i] + 1) % 10;
                    } else {
                        D_0c2a63d8[i] = (D_0c2a63d8[i] + 1) % 10;
                    }
                }
            } else if (D_0c2a63f4[i] == 0) {
                D_0c2a63f4[i] = 1;
                Sound_Request(0x205A9, 0);
            }
        }
        if (i == 1 || i == 2) dx = -6;
        else if (i == 3) dx = 2;
        else if (i == 4 || i == 5) dx = 10;
        else if (i == 6) dx = 18;
        else if (i == 7) dx = 26;
        else dx = -14;
        if (i <= 1) D_0c2a5f34.tex = D_0c12f988[D_0c2a63d8[i]];
        else D_0c2a5f34.tex = D_0c12f95c[D_0c2a63d8[i]];
        if (D_0c2a6438 == 1 || D_0c2a6438 == 6) {
            D_0c2a5f34.attr = 6;
            D_0c2a5f34.v0 = 1.0f - D_0c2a6428;
            D_0c2a5f34.v1 = 1.0f;
            D_0c2a5f34.h = D_0c2a6428;
            D_0c2a5f34.x = (8 - i) * 24 + dx + 418;
            D_0c2a5f34.y = 79.0f - D_0c2a6440;
        } else {
            D_0c2a5f34.attr = 14;
            D_0c2a5f34.v0 = 0.0f;
            if (D_0c2a63f4[i] == 0) {
                D_0c2a5f34.v1 = 1.0f - D_0c2a6414 * 0.25f;
                D_0c2a5f34.h = D_0c2a5f34.v1;
            } else {
                D_0c2a5f34.v1 = 1.0f;
                D_0c2a5f34.h = 1.0f;
            }
            D_0c2a5f34.x = (8 - i) * 24 + dx + 418;
            D_0c2a5f34.y = 111.0f - D_0c2a6440;
        }
        D_0c2a5f34.turn = 0;
        D_0c07d018(&D_0c2a5f34);
        if (D_0c2a6438 != 1) {
            if (D_0c2a63f4[i] == 0) {
                D_0c2a5f34.y -= 32.0f;
                if (i <= 1) D_0c2a5f34.tex = D_0c12f988[(D_0c2a63d8[i] + 1) % 10];
                else if (i > D_0c2a6418) D_0c2a5f34.tex = D_0c12f95c[(D_0c2a63d8[i] + 1) % 11];
                else D_0c2a5f34.tex = D_0c12f95c[(D_0c2a63d8[i] + 1) % 10];
                D_0c2a5f34.attr = 6;
                D_0c2a5f34.h = D_0c2a6414 * D_0c2a6428 * 0.25f;
                D_0c2a5f34.v0 = (1.0f - D_0c2a6414 * 0.25f) * D_0c2a6428;
                D_0c2a5f34.v1 = 1.0f;
                D_0c2a5f34.turn = 0;
                D_0c07d018(&D_0c2a5f34);
            }
        }
    }
    if (D_0c2a63f4[D_0c2a6410] == 1) D_0c2a6410++;
}

void hudDrawFareFrame(void)
{
    if (D_0c2a6438 == 1 || D_0c2a6438 == 6) D_0c2a5834.v0 = 1.0f - D_0c2a6428;
    else D_0c2a5834.v0 = 0.0f;
    D_0c2a5834.v1 = 1.0f;
    D_0c2a5834.tex = 296;
    D_0c2a5834.u0 = 0.0f;
    D_0c2a5834.u1 = 1.0f;
    D_0c2a5834.x = 532.0f;
    D_0c2a5834.y = 96.0f;
    D_0c2a5834.z = 0.05f;
    D_0c2a5834.w = 9.0f;
    D_0c2a5834.h = 2.0f;
    D_0c2a5834.alpha = 0.7f;
    D_0c2a5834.turn = 0x8000;
    D_0c07d018(&D_0c2a5834);
    D_0c2a5834.y = 96.0f - D_0c2a6440;
    D_0c2a5834.turn = 0;
    D_0c07d018(&D_0c2a5834);
    D_0c2a5834.w = 1.0f;
    D_0c2a5834.h = 1.0f;
    D_0c2a5834.alpha = 1.0f;
    D_0c2a5834.tex = 258;
    D_0c2a5834.u0 = 0.0f;
    D_0c2a5834.u1 = 1.0f;
    D_0c2a5834.x = 458.0f;
    D_0c2a5834.y = 79.0f - D_0c2a6440;
    D_0c2a5834.z = 0.29f;
    D_0c2a5834.w = 1.0f;
    D_0c2a5834.h = D_0c2a6428;
    D_0c07d018(&D_0c2a5834);
    D_0c2a5834.z = 0.28f;
    D_0c2a5834.tex = 270;
    D_0c2a5834.x = 468.0f;
    D_0c07d018(&D_0c2a5834);
    if (D_0c2a63d8[5] != 10) D_0c2a5834.tex = 269;
    else D_0c2a5834.tex = 254;
    D_0c2a5834.w = 1.0f;
    D_0c2a5834.x = 512.0f;
    D_0c07d018(&D_0c2a5834);
    D_0c2a5834.tex = 271;
    D_0c2a5834.w = 1.0f;
    D_0c2a5834.x = 568.0f;
    D_0c07d018(&D_0c2a5834);
    D_0c2a5834.tex = 258;
    D_0c2a5834.attr = 0x200e;
    D_0c2a5834.u0 = 0.0f;
    D_0c2a5834.u1 = 1.0f;
    D_0c2a5834.x = 606.0f;
    D_0c2a5834.y = 79.0f - D_0c2a6440;
    D_0c2a5834.z = 0.29f;
    D_0c2a5834.w = 1.0f;
    D_0c2a5834.h = D_0c2a6428;
    D_0c2a5834.turn = 0x8000;
    D_0c07d018(&D_0c2a5834);
    D_0c2a5834.attr = 0x2006;
    D_0c2a5834.turn = 0;
    D_0c2a5834.tex = 418;
    D_0c2a5834.u0 = 0.0f;
    D_0c2a5834.u1 = 1.0f;
    D_0c2a5834.x = 532.0f;
    D_0c2a5834.y = 111.0f - D_0c2a6440;
    D_0c2a5834.z = 0.29f;
    D_0c2a5834.w = 1.0f;
    D_0c2a5834.h = D_0c2a6428;
    D_0c07d018(&D_0c2a5834);
    D_0c2a5834.h = 1.0f;
    D_0c2a5834.v1 = 1.0f;
}

void hudDrawJudgement2(void)
{
    if (D_0c2a523c > -2 && D_0c2a523c <= 2) {
        D_0c2a586c.tex = D_0c12f814[D_0c2a523c];
        D_0c2a586c.x = 320.0f;
        D_0c2a586c.y = 430.0f;
        D_0c2a586c.w = 1.0f;
        D_0c2a586c.h = 1.0f;
        D_0c2a586c.alpha = 1.0f;
        D_0c2a586c.turn = 0;
        D_0c2a586c.attr = 10;
        D_0c07d018(&D_0c2a586c);
        D_0c2a651c++;
        if (D_0c2a651c > 180) End_Pass_Judgement2();
    }
}

const int D_0c0cf790 = 11;          /* nobody reads them */
const int D_0c0cf794 = 10;

void hudDrawJudgement(void)
{
    if (D_0c2a523c <= -2) return;
    if (!(D_0c2a523c > 2)) { } else return;
    hudJudgementWobble();
    D_0c2a586c.tex = D_0c12f814[D_0c2a523c];
    D_0c2a586c.x = 320.0f;
    D_0c2a586c.y = 360.0f;
    D_0c2a586c.z = 0.2f;
    D_0c2a586c.w = D_0c2a586c.h = 1.0f + D_0c2a6534;
    D_0c2a586c.alpha = 1.0f;
    D_0c2a586c.turn = 0;
    D_0c2a586c.attr = 0x200A;
    nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
    D_0c07d018(&D_0c2a586c);
    D_0c2a586c.z = 0.1f;
    D_0c2a586c.x = 318.0f;
    D_0c2a586c.y = 358.0f;
    D_0c2a586c.fade = 2;
    D_0c2a586c.tex = D_0c12f814[D_0c2a523c];
    if (D_0c2a523c == 2) {
        nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
    } else if (D_0c2a523c == 1) {
        nlObjPutSetFadeColor(1.0f, 230.0f / 255.0f, 0.0f);
    } else if (D_0c2a523c != 0 && D_0c2a523c == -1) {
        nlObjPutSetFadeColor(175.0f / 255.0f, 25.0f / 255.0f, 143.0f / 255.0f);
    } else {
        nlObjPutSetFadeColor(252.0f / 255.0f, 0.0f, 0.0f);
    }
    D_0c07d018(&D_0c2a586c);
    ResetFadeColor();
    D_0c2a651c++;
    if (D_0c2a651c > 180) End_Pass_Judgement();
}

void hudJudgementWobble(void)
{
    if (D_0c2a652c == 1) {
        D_0c2a6528 += 0x4000;
        D_0c2a6530 *= 0.9f;
        if (D_0c2a6530 < 0.1f) {
            D_0c2a6534 = 0.0f;
        } else {
            D_0c2a6534 = -(D_0c2a6530 * nlFastSin((unsigned short)D_0c2a6528));
        }
    }
}

void hudDrawPassRanking(void)
{
    int step;

    hudRankPanelSlide();
    step = D_0c2a6700;
    if (step >= 1 && D_0c2a6700 <= 5) {
        if (step == 3) hudStepRankRoll();
        hudScaleRankPanel();
        hudUpdateRankDrum();
        hudDrawRankDrum();
    }
    if (D_0c2a6700 == 2 && D_0c12f9b4 > 60) {
        D_0c2a6700 = 3;
        D_0c12f9b4 = 0;
        if (D_0c2a66f0 != 99) Sound_Request(0x604a9, 0);
        D_0c2a6710 = 0;
    }
    if (D_0c2a6700 == 4 && D_0c12f9b4 > 120) {
        D_0c2a6700 = 5;
        D_0c12f9b4 = 0;
    }
    if (D_0c2a6700 == 3 && D_0c2a650c[1] == 1 && D_0c2a650c[0] == 1) D_0c2a6700 = 4;
    if (D_0c2a6700 == 2 || D_0c2a6700 == 4) D_0c12f9b4++;
}

void hudRankPanelSlide(void)
{
    if (D_0c2a6700 == 0) {
        D_0c2a66f8++;
        if (D_0c2a66f8 > 10) {
            D_0c2a6700 = 1;
            D_0c2a66f8 = 10;
        }
    } else if (D_0c2a6700 == 6) {
        D_0c2a66f8--;
        if (D_0c2a66f8 < 0) {
            D_0c2a66f8 = 0;
            End_Pass_Ranking();
        }
    }
    D_0c2a59bc.x = 532.0f;
    D_0c2a59bc.y = 190.0f;
    D_0c2a59bc.z = 0.1f;
    D_0c2a59bc.u0 = 0.0f;
    D_0c2a59bc.u1 = D_0c2a59bc.w = D_0c2a66f8 * 0.05f;
    D_0c2a59bc.h = 1.0f;
    D_0c2a59bc.v0 = 0.0f;
    D_0c2a59bc.v1 = 1.0f;
    D_0c2a59bc.attr = 11;
    D_0c2a6704++;
    if (D_0c2a6704 % 61 < 50) D_0c2a59bc.tex = 343;
    else D_0c2a59bc.tex = 344;
    D_0c2a59bc.alpha = 1.0f;
    D_0c2a59bc.turn = 0;
    D_0c07d018(&D_0c2a59bc);
    D_0c2a59bc.attr = 9;
    D_0c2a59bc.u0 = 1.0f - D_0c2a66f8 * 0.05f;
    D_0c2a59bc.u1 = 1.0f;
    D_0c07d018(&D_0c2a59bc);
}

void hudStepRankRoll(void)
{
    if (D_0c2a650c[1] == 0 || D_0c2a650c[0] == 0) D_0c2a6518 = (D_0c2a6518 + 1) % 4;
}

void hudScaleRankPanel(void)
{
    if (D_0c2a6700 == 1) {
        D_0c2a66fc += 0.2f;
        D_0c2a59bc.v0 = 1.0f - D_0c2a66fc * 0.5f;
        D_0c2a59bc.v1 = 1.0f;
        if (D_0c2a66fc > 2.0f) {
            D_0c2a6700 = 2;
            D_0c2a66fc = 2.0f;
        }
    } else if (D_0c2a6700 == 5) {
        D_0c2a66fc -= 0.2f;
        D_0c2a59bc.v0 = 1.0f - D_0c2a66fc * 0.5f;
        D_0c2a59bc.v1 = 1.0f;
        if (D_0c2a66fc <= 0.0f) {
            D_0c2a6700 = 6;
            D_0c2a66fc = 0.0f;
        }
    } else if (D_0c2a6700 == 0 || D_0c2a6700 == 6) {
        D_0c2a59bc.v0 = 0.0f;
        D_0c2a59bc.v1 = 0.0f;
    } else {
        D_0c2a59bc.v0 = 0.0f;
        D_0c2a59bc.v1 = 1.0f;
    }
    D_0c2a59bc.attr = 6;
    D_0c2a59bc.tex = 258;
    D_0c2a59bc.u0 = 0.0f;
    D_0c2a59bc.u1 = 1.0f;
    D_0c2a59bc.x = 482.0f;
    D_0c2a59bc.y = 200.0f;
    D_0c2a59bc.z = 0.29f;
    D_0c2a59bc.w = 1.0f;
    D_0c2a59bc.h = D_0c2a66fc;
    D_0c07d018(&D_0c2a59bc);
    D_0c2a59bc.tex = 258;
    D_0c2a59bc.attr = 14;
    D_0c2a59bc.x = 582.0f;
    D_0c2a59bc.turn = 0x8000;
    D_0c07d018(&D_0c2a59bc);
    D_0c2a59bc.attr = 6;
    D_0c2a59bc.turn = 0;
    D_0c2a59bc.tex = 418;
    D_0c2a59bc.x = 532.0f;
    D_0c2a59bc.y = 184.0f + 40.0f * D_0c2a66fc;
    D_0c2a59bc.z = 0.1f;
    D_0c2a59bc.w = 0.7f;
    D_0c2a59bc.h = 1.0f;
    D_0c07d018(&D_0c2a59bc);
    D_0c2a59bc.w = 1.0f;
    D_0c2a59bc.z = 0.29f;
}

void hudUpdateRankDrum(void)
{
    int i, dx;

    if (D_0c2a6700 != 0 && D_0c2a6700 != 6) {
        for (i = 0; i <= 1; i++) {
            if (D_0c2a6518 == 0 && D_0c2a6700 == 3) {
                if (D_0c2a64fc[i] > 0) {
                    D_0c2a64fc[i]--;
                    D_0c2a6504[i] = (D_0c2a6504[i] + 1) % 10;
                    if (D_0c2a64fc[i] == 0 && D_0c2a650c[i] == 0) {
                        if (D_0c2a6710 == 0) {
                            Sound_Request(0x704A9, 0);
                            D_0c2a6710 = 1;
                        }
                        Sound_Request(0x205A9, 0);
                        D_0c2a650c[i] = 1;
                        D_0c2a6514++;
                    }
                }
            }
            dx = i == 1 ? -6 : -14;
            if (i == 1 && D_0c2a6504[i] == 9) D_0c2a59bc.tex = 338;
            else D_0c2a59bc.tex = D_0c12f9b8[D_0c2a6504[i]];
            if (D_0c2a6700 == 1 || D_0c2a6700 == 5) {
                D_0c2a59bc.attr = 6;
                D_0c2a59bc.v0 = 1.0f - D_0c2a66fc * 0.5f;
                D_0c2a59bc.v1 = 1.0f;
                D_0c2a59bc.h = D_0c2a66fc * 0.5f;
                D_0c2a59bc.x = (1 - i) * 40 + dx + 506;
                D_0c2a59bc.y = 200.0f;
            } else {
                D_0c2a59bc.attr = 14;
                D_0c2a59bc.v0 = 0.0f;
                if (D_0c2a650c[i] == 0) {
                    D_0c2a59bc.v1 = 1.0f - D_0c2a6518 * 0.25f;
                    D_0c2a59bc.h = D_0c2a59bc.v1;
                } else {
                    D_0c2a59bc.v1 = 1.0f;
                    D_0c2a59bc.h = 1.0f;
                }
                D_0c2a59bc.x = (1 - i) * 40 + dx + 506;
                D_0c2a59bc.y = 264.0f;
            }
            D_0c2a59bc.turn = 0;
            D_0c07d018(&D_0c2a59bc);
            if (D_0c2a6700 != 1 && D_0c2a6700 != 5) {
                if (D_0c2a650c[i] == 0) {
                    D_0c2a59bc.y -= 64.0f;
                    D_0c2a59bc.tex = D_0c12f9b8[(D_0c2a6504[i] + 1) % 10];
                    D_0c2a59bc.attr = 6;
                    D_0c2a59bc.h = D_0c2a6518 * 0.25f;
                    D_0c2a59bc.v0 = 1.0f - D_0c2a6518 * 0.25f;
                    D_0c2a59bc.v1 = 1.0f;
                    D_0c2a59bc.turn = 0;
                    D_0c07d018(&D_0c2a59bc);
                }
            }
        }
        D_0c2a66f4++;
    }
    if (D_0c29eeb8 == 0) D_0c2a674c = 0;
    if (D_0c29eeb8 != 0 && D_0c2a674c == 0) {
        Sound_Request(0x704A9, 0);
        D_0c2a674c = 1;
    }
}

void hudDrawRankDrum(void)
{
    if (D_0c2a6700 != 0 && D_0c2a6700 != 6) {
        if (D_0c2a6504[1] == 8) D_0c2a59bc.tex = D_0c12fa08[D_0c2a6504[0]];
        else D_0c2a59bc.tex = D_0c12f9e0[D_0c2a6504[0]];
        if (D_0c2a6700 == 1 || D_0c2a6700 == 5) {
            D_0c2a59bc.attr = 6;
            D_0c2a59bc.v0 = 1.0f - D_0c2a66fc * 0.5f;
            D_0c2a59bc.v1 = 1.0f;
            D_0c2a59bc.h = D_0c2a66fc * 0.5f;
            D_0c2a59bc.x = 564.0f;
            D_0c2a59bc.y = 200.0f;
        } else {
            D_0c2a59bc.attr = 14;
            D_0c2a59bc.v0 = 0.0f;
            if (D_0c2a650c[0] == 0) {
                D_0c2a59bc.v1 = 1.0f - D_0c2a6518 * 0.25f;
                D_0c2a59bc.h = D_0c2a59bc.v1;
            } else {
                D_0c2a59bc.v1 = 1.0f;
                D_0c2a59bc.h = 1.0f;
            }
            D_0c2a59bc.x = 564.0f;
            D_0c2a59bc.y = 264.0f;
        }
        D_0c2a59bc.turn = 0;
        D_0c07d018(&D_0c2a59bc);
        if (D_0c2a6700 != 1 && D_0c2a6700 != 5) {
            if (D_0c2a650c[0] == 0) {
                D_0c2a59bc.y -= 64.0f;
                if (D_0c2a6504[1] == 8) D_0c2a59bc.tex = D_0c12fa08[(D_0c2a6504[0] + 1) % 10];
                else D_0c2a59bc.tex = D_0c12f9e0[(D_0c2a6504[0] + 1) % 10];
                D_0c2a59bc.attr = 6;
                D_0c2a59bc.h = D_0c2a6518 * 0.25f;
                D_0c2a59bc.v0 = 1.0f - D_0c2a6518 * 0.25f;
                D_0c2a59bc.v1 = 1.0f;
                D_0c07d018(&D_0c2a59bc);
            }
        }
    }
    D_0c2a59bc.tex = 296;
    D_0c2a59bc.x = 532.0f;
    D_0c2a59bc.y = 212.0f + 26.0f * D_0c2a66fc;
    D_0c2a59bc.z = 0.05f;
    D_0c2a59bc.w = 6.0f;
    D_0c2a59bc.h = D_0c2a66fc * 2.0f;
    D_0c2a59bc.v0 = 1.0f - D_0c2a66fc * 0.5f;
    D_0c2a59bc.v1 = 1.0f;
    D_0c2a59bc.alpha = 0.7f;
    D_0c2a59bc.attr = 0x200e;
    D_0c2a59bc.turn = 0;
    if (D_0c2a66fc >= 1.4f) D_0c07d018(&D_0c2a59bc);
    D_0c2a59bc.y = 200.0f;
    D_0c2a59bc.h = D_0c2a66fc * 3.0f;
    if (D_0c2a59bc.h > 4.0f) D_0c2a59bc.h = 4.0f;
    D_0c2a59bc.turn = 0x8000;
    D_0c07d018(&D_0c2a59bc);
    D_0c2a59bc.turn = 0;
}

void Put_Combo_Entry(int kind, int num)
{
    COMBO *p;

    if (D_0c2a673c == 1) {
        D_0c2a6740 = D_0c2a6754->kind;
        nlCloseEvent(D_0c2a6754);
        D_0c2a673c = 0;
    }
    p = set_event(36, Exec_Combo_Entry);
    Init_Combo_Entry(p, kind, num);
    D_0c2a673c = 1;
    D_0c2a6754 = p;
}

void Init_Combo_Entry(COMBO *p, int kind, int num)
{
    p->x = 100.0f;
    p->kind = kind;
    p->num = num;
    p->time = 0;
}
