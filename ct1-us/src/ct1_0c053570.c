/* @unit 0C053570-0C053F48 @data 0C0CF714-0C0CF754 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C053570-0C053F48: roll and draw the drum with all the money earned
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern SPR D_0c2a5834, D_0c2a594c;
extern int *D_0c2a5230;             /* all money earned */
extern int D_0c2a5248;
extern int *D_0c2a61e4;             /* money to add */
extern float D_0c2a6214;            /* how far open */
extern int D_0c2a6218, D_0c2a623c, D_0c2a6240, D_0c2a6244;
extern int D_0c2a62fc, D_0c2a6300;
extern int D_0c2a6304[8];           /* turns left */
extern int D_0c2a6324[8];           /* digit shown */
extern int D_0c2a6344[8];           /* digit stopped */
extern int D_0c2a6364, D_0c2a6368, D_0c2a636c;
extern int D_0c2a6430, D_0c2a6434, D_0c2a6438;
extern int D_0c2a6708, D_0c2a6744, D_0c29eeb8;
extern int D_0c12f77c[], D_0c12f788[], D_0c12f904[11], D_0c12f930[10];
void D_0c07d018(SPR *s);
void Sound_Request(int no, int a);
void Money_Array(int *digit, int money, int n);
void Start_Pass_Ranking(void);
void nlObjPutSetFadeColor(float r, float g, float b);
void Put_TotalDrum_SetDigits(int *old, int *digit);
void Put_TotalDrum(void);
void Put_TotalDrum_Roll(void);
void Put_TotalDrum_Digits(void);
void Put_TotalDrum_Meter(int i);
void Put_TotalDrum_Money(void);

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
