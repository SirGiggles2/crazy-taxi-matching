/* Partial, not a build unit yet: 0C053F48-0C054A18, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Crazy Taxi 1 US 0C053F48-0C054A18: time and fare display: the fare drum, its digits and frame, and the second passenger mark.
 * This is not a source file of its own. hudUpdateFareState ends in a direct branch to Put_Remain_Time_Flash (0C0533AC), so the file starts
 * before 0C053302 and also holds ct1_0c0534c4.c and ct1_0c053570.c. Compiled behind those functions, all code and pools here are Sega's;
 * alone, hudUpdateFareState gets a jump through a register instead of the branch. Link it only as part of the joined file.
 * Constant data: two zero tables at 0C0CF758, then two words nobody reads, 11 and 10 (another 11 stands at 0C0CF754, in front). */
typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern int D_0c29eeb8;
extern int D_0c12f80c;              /* frames until the next zoom step */
extern int *D_0c2a61e4;             /* money to add to the total */
extern int *D_0c2a6204;
extern int *D_0c2a6208;
extern int *D_0c2a620c;  /* money to add to the fare */
extern int D_0c2a623c;
extern int D_0c2a6240;
extern int D_0c2a62fc;
extern int D_0c2a641c;              /* fare */
extern int D_0c2a6420;
extern int D_0c2a6430;
extern int D_0c2a6434;
extern int D_0c2a643c;              /* zoom step */
extern int D_0c2a670c;
extern int D_0c2a6748;
extern SPR D_0c2a5834;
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
extern int D_0c2a6438;              /* state of the fare drum */
extern float D_0c2a6440;            /* height */
void D_0c07d018(SPR *s);
void Sound_Request(int no, int a);
extern int D_0c2a523c;              /* mark, -1 to 2 */
extern SPR D_0c2a586c;
extern int D_0c12f814[];
extern int D_0c2a651c;              /* frames shown */
void End_Pass_Judgement2(void);
void Money_Array(int *digit, int money, int n);
void End_Pass_Default2_Sprite(void);
void Put_Remain_Time_Flash(void);
float nlPow(float x, float y);
void hudUpdateFareState(void);
void hudSplitFareDigits(int *old, int *digit);
void hudDrawFare(void);
void hudStepFareRoll(void);
void hudDrawFareDigits(void);
void hudDrawFareFrame(void);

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

const int D_0c0cf790 = 11;
const int D_0c0cf794 = 10;
