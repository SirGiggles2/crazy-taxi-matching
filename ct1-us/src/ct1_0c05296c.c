/* @unit 0C05296C-0C054A18 @data 0C0CF714-0C0CF798 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05296C-0C054A18: HERE WE GO, time left, the drum with all the money earned, time and fare display
 * Drafts of Put_Remain_Time_Frame to Put_TotalDrum_Money from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern int D_0c1ebf30, CourseMode, MiniGame_No;
extern SPR D_0c2a586c, D_0c2a58dc;
extern int D_0c12f820[], D_0c12f880[], D_0c12f8dc[6], D_0c12f8f4[4], D_0c0cfa68[10];
extern int D_0c2a621c;              /* frames since the start */
extern float D_0c2a6220, D_0c2a6224, D_0c2a6228;
extern int D_0c2a622c;
extern int D_0c2a6234;              /* frames of the blinking */
extern int D_0c2a6238, D_0c2a6dfc;
extern int D_0c2a6244;              /* 0 frame opens, 1 drum opens, 2 open */
extern int *D_0c2a61dc;             /* time left */
extern int *D_0c2a61e0;
extern SPR D_0c2a5834, D_0c2a594c;
extern int *D_0c2a5230;             /* all money earned */
extern int D_0c2a5248;
extern int *D_0c2a61e4;             /* money to add */
extern float D_0c2a6214;            /* how far open */
extern int D_0c2a6218, D_0c2a623c, D_0c2a6240;
extern int D_0c2a62fc, D_0c2a6300;
extern int D_0c2a6304[8];           /* turns left */
extern int D_0c2a6324[8];           /* digit shown */
extern int D_0c2a6344[8];           /* digit stopped */
extern int D_0c2a6364, D_0c2a6368, D_0c2a636c;
extern int D_0c2a6430, D_0c2a6434, D_0c2a6438;
extern int D_0c2a6708, D_0c2a6744, D_0c29eeb8;
extern int D_0c12f77c[], D_0c12f788[], D_0c12f904[11], D_0c12f930[10];
extern int D_0c12f80c;              /* frames until the next zoom step */
extern int *D_0c2a6204;
extern int *D_0c2a6208;
extern int *D_0c2a620c;             /* money to add to the fare */
extern int D_0c2a641c;              /* fare */
extern int D_0c2a6420;
extern int D_0c2a643c;              /* zoom step */
extern int D_0c2a670c;
extern int D_0c2a6748;
extern SPR D_0c2a5f34;
extern int D_0c12f95c[11];
extern int D_0c12f988[10];
extern int D_0c2a63bc[7];           /* turns left */
extern int D_0c2a63d8[7];           /* digit shown, 10 is empty */
extern int D_0c2a63f4[7];           /* digit stopped */
extern int D_0c2a6410;
extern int D_0c2a6414;
extern int D_0c2a6418;
extern float D_0c2a6428;            /* how far open */
extern float D_0c2a6440;            /* height */
extern int D_0c2a523c;              /* mark, -1 to 2 */
extern int D_0c12f814[];
extern int D_0c2a651c;              /* frames shown */
void Voice_ShutUp(int ch);
void Voice_Request(int *voice, int ch, int vol, int pan);
void nlObjPutSetFadeColor(float r, float g, float b);
void HomingPosX(float rate, float to, float *x);
void nd_SprPut(SPR *s, int tex, float x, float y);
void ResetFadeColor(void);
int GetMenuMode(int no);
void Put_GearBox(void);
void pfSetFont(int no);
void pfSize(float w, float h);
void pfColor(int a, int b, int c, int d);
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
void D_0c07d018(SPR *s);
void Sound_Request(int no, int a);
void Money_Array(int *digit, int money, int n);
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
