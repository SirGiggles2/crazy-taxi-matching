/* @unit 0C0580B8-0C059D14 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0580B8-0C059D14: result screen: set up, skip, next state, the driver's voice, title, face, name, customers,
 * money, class, CRAZY, AWESOME and the word RANKING
 * First drafts from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { int score, time; } LOWRANK;
typedef struct { char top[320]; LOWRANK low[80]; } TABLE;
typedef struct { char c[0x1e30]; TABLE table[1]; } SAVE;
typedef struct { int i0, press; } PAD;
extern SAVE D_0c2881f0;
extern int D_0c1ebf30, D_0c1ebf58;  /* kind of game, next state */
extern PAD D_0c1ebf6c[];
extern int D_0c1ec060, D_0c17720c, D_0c177250;
extern int *D_0c2a5230;             /* money */
extern int D_0c2a5248;              /* 1: there is a ranking */
extern int D_0c2a6c18, D_0c2a6c1c;  /* driver, frame */
extern SPR D_0c2a6c20;
extern int D_0c2a6c58, D_0c2a6c64;  /* wobble: way, */
extern float D_0c2a6c5c, D_0c2a6c68;
extern short D_0c2a6c60;
extern int D_0c2a6c98, D_0c2a6c9c, D_0c2a6cb8;      /* the first is the step, the last the frame when the drum stops */
extern int D_0c2a6cbc[];           /* digits of the money */
extern int D_0c2a6cdc[], D_0c2a6ce8, D_0c2a6cec, D_0c2a6cf0, D_0c2a6cf4, D_0c2a6cf8;       /* ce8 class, cf0 skipped, cf8 spoken */
extern int D_0c2a6cfc[], D_0c2a6d1c[], D_0c2a6d3c[];     /* drum: turns left, digit, stopped */
extern int D_0c2a6d5c, D_0c2a6d60, D_0c2a6d64, D_0c2a6d68, D_0c2a6d6c, D_0c2a6d70, D_0c2a6d74, D_0c2a6d78, D_0c2a6d7c[];
extern char D_0c12fbd0[], D_0c12fbe8[], D_0c12fc00[];       /* voices */
extern char *D_0c12fcc0[];
extern int D_0c12fce0[];            /* length of the voices */
extern int D_0c12faf8[];
extern int D_0c0cfb90[], D_0c0cfba8[], D_0c0cfbb8[];        /* textures: title, faces, names */
void nlMatrixMode(int n);
void nlUnitMatrix(void);
void nlPerspective(int ang, float aspect, float near, float far);
void nlPrintColor(int color);
void D_0c07d018(SPR *s);
int GetMenuMode(int n);
void Money_Array(int *to, int money, int n);
void Result_Insert_Rank(void);
void Init_RS_Light(void);
void Init_RS_Fog(void);
void Result_Light(void);
void Result_SetFog(void);
void Result_SetBackColor(void);
void Result_Wobble(void);
void gdc_StopStreamVoice(int n);
void Voice_ShutUp(int n);
void Voice_Request(char *name, int a, int vol, int b);
void Sound_Request(int no, int a);
void Init_Result_Standard_Sprite(void);
void Init_Result_Parm(void);
void Init_DramRoll(void);
int Level_Calc(int money);
void Result_Skip(void);
void Result_Next_State(void);
void Result_Voice(void);
void Result_Sprite_Put(void);
void Result_Title_Put(void);
void Result_Face_Put(void);
void Result_Name_Put(void);
void Result_Customer_Count_Put(void);
void Result_Earned_Text_Put(void);
void Result_Class_Text_Put(void);
void Result_Ranking_Text_Put(void);
void Result_Score_Line_Put(void);
void Result_Money_Put(void);
void Result_Class_Line_Put(void);
void Result_Class_Put(void);
void Result_Ranking_Line_Put(void);
void Result_Rank_Put(void);
void Result_Drop_Lowest_Rank(void);
extern int D_0c12fb20[];
extern int D_0c12fafc[];
extern int D_0c12fb48[];
extern int D_0c12fb74[5];
extern int D_0c2a6d58[];
extern int D_0c12fb00[], D_0c12fb04[], D_0c12fb08[];
int Result_Check_Digit_Disp(int no);
void Result_Money_Digit_Put(void);
void nlObjPutSetFadeColor(float r, float g, float b);
extern int D_0c12fb88[], D_0c12fba4[], D_0c12fd04[], D_0c12fd18[];
extern int D_0c12fb0c[], D_0c2a6d80[], D_0c2a6d84[];
void ResetFadeColor(void);
void Result_Class_Shadow_Put(void);
void Result_Crazy_Put(void);
void Result_Awesome_Put(void);

void Init_Result(int no)
{
    int i;

    nlMatrixMode(3);
    nlUnitMatrix();
    nlPerspective(0x1d28, 4.0f / 3.0f, 0.3f, 300.0f);
    nlMatrixMode(1);
    if (D_0c1ebf30 == 2 || GetMenuMode(1) == 0) D_0c2a5248 = 1;
    else D_0c2a5248 = 0;
    for (i = 0; i < 10; i++) D_0c2a6d7c[i] = 0;
    D_0c2a6c18 = no % 4;
    Init_Result_Standard_Sprite();
    Init_Result_Parm();
    D_0c2a6cec = D_0c1ec060;
    Money_Array(D_0c2a6cdc, D_0c2a6cec, 3);
    if (D_0c2a6cec < 100 && D_0c17720c == 0 && D_0c2a5248) {
        Result_Drop_Lowest_Rank();
        Result_Insert_Rank();
    }
    D_0c2a6d68 = 0;
    D_0c2a6d6c = 0;
    D_0c2a6d70 = 0;
    D_0c2a6d74 = 0;
    D_0c2a6d78 = 0;
}

void Result_Drop_Lowest_Rank(void)
{
    int i, low = 0;

    for (i = 1; i < 80; i++)
        if ((unsigned int)D_0c2881f0.table[D_0c1ebf30].low[low].time > (unsigned int)D_0c2881f0.table[D_0c1ebf30].low[i].time) low = i;
    if (low != 79) {
        for (i = low; i < 79; i++) {
            D_0c2881f0.table[D_0c1ebf30].low[i].score = D_0c2881f0.table[D_0c1ebf30].low[i + 1].score;
            D_0c2881f0.table[D_0c1ebf30].low[i].time = D_0c2881f0.table[D_0c1ebf30].low[i + 1].time;
        }
    }
    D_0c2881f0.table[D_0c1ebf30].low[79].score = 0;
    D_0c2881f0.table[D_0c1ebf30].low[79].time = 0;
}

void Init_Result_Standard_Sprite(void)
{
    D_0c2a6c20.x = 320.0f;
    D_0c2a6c20.y = 240.0f;
    D_0c2a6c20.z = 0.2f;
    D_0c2a6c20.w = 1.0f;
    D_0c2a6c20.h = 1.0f;
    D_0c2a6c20.u0 = 0.0f;
    D_0c2a6c20.v0 = 0.0f;
    D_0c2a6c20.u1 = 1.0f;
    D_0c2a6c20.v1 = 1.0f;
    D_0c2a6c20.turn = 0;
    D_0c2a6c20.attr = 10;
    D_0c2a6c20.alpha = 1.0f;
    D_0c2a6c20.fade = 2;
}

void Init_Result_Parm(void)
{
    int i, class;

    D_0c2a6c9c = 0;
    for (i = 0; i < 8; i++) D_0c2a6cbc[i] = 0;
    Money_Array(D_0c2a6cbc, *D_0c2a5230, 8);
    if (D_0c177250 > 999) D_0c177250 = 999;
    D_0c2a6ce8 = Level_Calc(*D_0c2a5230);
    if (D_0c2a6ce8 <= 6) D_0c2a6cb8 = (6 - D_0c2a6ce8) * 10 + 265;
    else D_0c2a6cb8 = 325;
    Init_DramRoll();
    Init_RS_Light();
    Init_RS_Fog();
    D_0c2a6c1c = 0;
    D_0c2a6c98 = 0;
    D_0c2a6cf0 = 0;
    D_0c2a6cf4 = 0;
    for (i = 0; i < 6; i++) ;
    D_0c2a6cf8 = 0;
    D_0c2a6d60 = 0;
    D_0c2a6d64 = 0;
    D_0c2a6d5c = 0;
    D_0c2a6c58 = 0;
    D_0c2a6c68 = 0.0f;
    D_0c2a6c5c = 0.5f;
    D_0c2a6c60 = 0;
    D_0c2a6c64 = 0;
}

void Init_DramRoll(void)
{
    int i, turn, borrow = 0;

    if (D_0c2a6ce8 <= 5) turn = (5 - D_0c2a6ce8) * 3 + 20;
    else if (D_0c2a6ce8 == 999 || D_0c2a6ce8 == 99) turn = 40;
    else turn = 20;
    for (i = 0; i < 8; i++) {
        D_0c2a6cfc[i] = i + turn + 1;
        if (D_0c2a6cbc[i] - (i + turn + 1) % 10 < 0) {
            D_0c2a6cbc[i] += 10;
            borrow++;
        }
        D_0c2a6d1c[i] = (D_0c2a6cbc[i] - (i + turn + 1) % 10) % 10;
        if (borrow > 0) D_0c2a6cbc[i] -= 10;
        borrow = 0;
        D_0c2a6d3c[i] = 0;
    }
}

void Exec_Result(void)
{
    Result_Skip();
    Result_Next_State();
    Result_Voice();
    Result_Light();
    Result_SetFog();
    Result_SetBackColor();
    Result_Wobble();
    Result_Sprite_Put();
    D_0c2a6c1c++;
}

int Level_Calc(int money)
{
    if (money >= 2000000) money = 999;
    else if (money >= 1000000) money = 99;
    else if (money >= 500000) money = 0;
    else if (money >= 400000) money = 1;
    else if (money >= 300000) money = 2;
    else if (money >= 200000) money = 3;
    else if (money >= 100000) money = 4;
    else if (money >= 1) money = 5;
    else money = 6;
    return money;
}

void Result_Skip(void)
{
    int i;

    if (D_0c2a6c1c >= D_0c2a6cb8 + 120) return;
    if (D_0c1ebf6c[0].press & 8 && D_0c2a6cf0 == 0) {
        gdc_StopStreamVoice(0);
        if (D_0c2a6c1c < D_0c2a6cb8) D_0c2a6c1c = D_0c2a6cb8;
        else if (D_0c2a6c1c < D_0c2a6cb8 + 121) D_0c2a6c1c = D_0c2a6cb8 + 121;
        D_0c2a6cf0 = 1;
        for (i = 0; i < 8; i++) {
            D_0c2a6d3c[i] = 1;
            D_0c2a6d1c[i] = (D_0c2a6d1c[i] + D_0c2a6cfc[i]) % 10;
            D_0c2a6cfc[i] = 0;
        }
    }
}

void Result_Next_State(void)
{
    if ((D_0c2a6ce8 != 0 && D_0c2a6ce8 != 999 && D_0c2a6ce8 != 99 && D_0c2a6c1c >= D_0c2a6cb8 + 390)
        || ((D_0c2a6ce8 == 0 || D_0c2a6ce8 == 999 || D_0c2a6ce8 == 99) && D_0c2a6c1c >= D_0c2a6cb8 + 510)
        || (D_0c2a6cf0 == 1 && D_0c2a6cf4 >= 120)) {
        nlPrintColor(-1);
        if ((D_0c2a6ce8 == 0 || D_0c2a6ce8 >= 99) && D_0c1ebf30 != 2 && GetMenuMode(1) == 0) D_0c1ebf58 = 12;
        else D_0c1ebf58 = 2;
    }
}

void Result_Voice(void)
{
    int class;

    if (D_0c2a6c1c == 0) {
        Voice_ShutUp(0);
        Voice_Request(D_0c12fbd0, 0, 127, 0);
    }
    if (D_0c2a6c1c >= D_0c2a6cb8 && D_0c2a6cf8 == 0) {
        if (D_0c2a6d3c[0] == 1 && D_0c2a6d3c[1] == 1 && D_0c2a6d3c[2] == 1 && D_0c2a6d3c[3] == 1 && D_0c2a6d3c[4] == 1
            && D_0c2a6d3c[5] == 1 && D_0c2a6d3c[6] == 1 && D_0c2a6d3c[7] == 1) {
            Voice_ShutUp(0);
            if (D_0c2a6cf0 == 0) {
                if (D_0c2a6ce8 == 999) Voice_Request(D_0c12fbe8, 0, 127, 0);
                else if (D_0c2a6ce8 == 99) Voice_Request(D_0c12fc00, 0, 127, 0);
                else Voice_Request(D_0c12fcc0[D_0c2a6ce8], 0, 127, 0);
            }
            D_0c2a6cf8 = 1;
        }
    }
    if (D_0c2a6ce8 == 999) class = 7;
    else if (D_0c2a6ce8 == 99) class = 8;
    else class = D_0c2a6ce8;
    if (D_0c1ebf30 != 2 && GetMenuMode(1)) {
        if (D_0c2a6c1c == D_0c12fce0[class] + D_0c2a6cb8) gdc_StopStreamVoice(0);
        if (D_0c2a6c1c == D_0c12fce0[class] + D_0c2a6cb8 + 60) D_0c1ebf58 = 2;
    }
}

void Result_Sprite_Put(void)
{
    if (D_0c2a6c98 >= 0) {
        Result_Title_Put();
        Result_Earned_Text_Put();
        Result_Class_Text_Put();
        if (D_0c2a5248) Result_Ranking_Text_Put();
    }
    if (D_0c2a6c98 >= 1) {
        Result_Score_Line_Put();
        Result_Money_Put();
    }
    if (D_0c2a6c98 >= 2) {
        Result_Class_Line_Put();
        Result_Class_Put();
    }
    if (D_0c2a6c98 >= 3) {
        if (D_0c2a5248) {
            Result_Ranking_Line_Put();
            Result_Rank_Put();
        }
    }
}

void Result_Title_Put(void)
{
    int i;

    D_0c2a6c20.y = D_0c2a6c58 + 92;
    D_0c2a6c20.attr = 14;
    D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
    D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
    D_0c2a6c20.v0 = 0.0f;
    D_0c2a6c20.v1 = 1.0f;
    D_0c2a6c20.turn = 0;
    for (i = 0; i < 6; i++) {
        if (D_0c2a6c1c > i * 7) {
            if (D_0c2a6c1c <= 42 && D_0c2a6c1c % 7 == 0) {
                if (D_0c2a6c1c % 7 == 0 && i == 0) {
                    Sound_Request(0xa00a9, 0);
                    D_0c12faf8[0]++;
                }
            }
            D_0c2a6c20.x = i * 64 + 80;
            D_0c2a6c20.tex = D_0c0cfb90[i];
            D_0c07d018(&D_0c2a6c20);
        }
    }
    Result_Face_Put();
    Result_Name_Put();
    Result_Customer_Count_Put();
    D_0c2a6c98++;
}

void Result_Face_Put(void)
{
    if (D_0c2a6c1c > 42) {
        D_0c2a6c20.tex = D_0c0cfba8[D_0c2a6c18];
        D_0c2a6c20.attr = 10;
        D_0c2a6c20.x = 528.0f;
        D_0c2a6c20.y = D_0c2a6c58 + 190;
        D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.v0 = 0.0f;
        D_0c2a6c20.v1 = 1.0f;
        D_0c2a6c20.turn = 0;
        D_0c07d018(&D_0c2a6c20);
    }
}

void Result_Name_Put(void)
{
    if (D_0c2a6c1c > 42) {
        D_0c2a6c20.tex = D_0c0cfbb8[D_0c2a6c18];
        D_0c2a6c20.attr = 10;
        D_0c2a6c20.x = 528.0f;
        D_0c2a6c20.y = D_0c2a6c58 + 276;
        D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.v0 = 0.0f;
        D_0c2a6c20.v1 = 1.0f;
        D_0c2a6c20.turn = 0;
        D_0c07d018(&D_0c2a6c20);
    }
}

void Result_Customer_Count_Put(void)
{
    int h, t, o;

    if (D_0c2a6d60 != D_0c177250) D_0c2a6d64++;
    if (D_0c2a6c1c > 42) {
        if (D_0c2a6d60 != D_0c177250 && D_0c2a6cf0 == 0) {
            if (D_0c2a6d60 < 15) {
                if (D_0c2a6d64 >= 16 - D_0c2a6d60) {
                    D_0c2a6d60++;
                    D_0c2a6d64 = 0;
                }
            } else {
                if (D_0c2a6d64 >= 1) {
                    if (D_0c2a6d60 < 51) {
                        D_0c2a6d60++;
                    } else {
                        D_0c2a6d60 += 3;
                        if (D_0c2a6d60 > D_0c177250) D_0c2a6d60 = D_0c177250;
                    }
                    D_0c2a6d64 = 0;
                }
            }
            h = D_0c2a6d60 / 100;
            t = D_0c2a6d60 / 10 % 10;
            o = D_0c2a6d60 % 10;
        } else {
            h = D_0c177250 / 100;
            t = D_0c177250 / 10 % 10;
            o = D_0c177250 % 10;
        }
        D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.v0 = 0.0f;
        D_0c2a6c20.v1 = 1.0f;
        D_0c2a6c20.turn = 0;
        if (h) {
            D_0c2a6c20.tex = D_0c12fb20[h];
            D_0c2a6c20.x = 496.0f;
            D_0c2a6c20.y = D_0c2a6c58 + 54;
            D_0c07d018(&D_0c2a6c20);
            D_0c2a6c20.tex = D_0c12fb20[t];
            D_0c2a6c20.x = 528.0f;
            D_0c07d018(&D_0c2a6c20);
            D_0c2a6c20.tex = D_0c12fb20[o];
            D_0c2a6c20.x = 560.0f;
            D_0c07d018(&D_0c2a6c20);
        } else if (t) {
            D_0c2a6c20.tex = D_0c12fb20[t];
            if (h) D_0c2a6c20.x = 496.0f;
            else D_0c2a6c20.x = 512.0f;
            D_0c2a6c20.y = D_0c2a6c58 + 54;
            D_0c07d018(&D_0c2a6c20);
            D_0c2a6c20.tex = D_0c12fb20[o];
            if (h) D_0c2a6c20.x = 528.0f;
            else D_0c2a6c20.x = 544.0f;
            D_0c07d018(&D_0c2a6c20);
        } else {
            D_0c2a6c20.tex = D_0c12fb20[o];
            D_0c2a6c20.x = 528.0f;
            D_0c2a6c20.y = D_0c2a6c58 + 54;
            D_0c07d018(&D_0c2a6c20);
        }
        D_0c2a6c20.tex = 299;
        D_0c2a6c20.y = D_0c2a6c58 + 82;
        D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.turn = 0;
        D_0c2a6c20.v0 = 0.0f;
        D_0c2a6c20.v1 = 1.0f;
        if (D_0c2a6d60 >= 2) {
            D_0c2a6c20.x = 588.0f;
            D_0c2a6c20.u0 = 0.268f;
            D_0c2a6c20.u1 = 0.376f;
            D_0c2a6c20.w = D_0c2a6c68 + 0.104f;
            D_0c07d018(&D_0c2a6c20);
            D_0c2a6c20.u0 = 0.0f;
            D_0c2a6c20.u1 = 1.0f;
            D_0c2a6c20.x = 520.0f;
        } else {
            D_0c2a6c20.x = 528.0f;
        }
        D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
        D_0c07d018(&D_0c2a6c20);
    }
}

void DramRoll_Anime(void)
{
    D_0c2a6c20.attr = 14;
    D_0c2a6c20.h = D_0c2a6c68 - D_0c2a6c9c * 0.25f + 1.0f;
    D_0c2a6c20.v0 = D_0c2a6c9c * 0.25f;
    D_0c2a6c20.v1 = 1.0f;
    D_0c2a6c20.attr = 6;
    D_0c2a6c20.h = D_0c2a6c68 + D_0c2a6c9c * 0.25f;
    D_0c2a6c20.v0 = 0.0f;
    D_0c2a6c20.v1 = D_0c2a6c68 + D_0c2a6c9c * 0.25f;
}

void Result_Earned_Text_Put(void)
{
    int i, gap;

    gap = 0;
    D_0c2a6c20.y = D_0c2a6c58 + 154;
    D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
    D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
    D_0c2a6c20.v0 = 0.0f;
    D_0c2a6c20.v1 = 1.0f;
    D_0c2a6c20.attr = 10;
    D_0c2a6c20.turn = 0;
    for (i = 0; i < 11; i++) {
        if (D_0c2a6c1c > i * 3 + 52) {
            if (D_0c2a6c1c <= 88 && D_0c2a6c1c % 3 == 0) {
                if (D_0c2a6c1c % 3 == 0 && i == 0) {
                    Sound_Request(0x304A9, 0);
                    D_0c12fafc[0]++;
                }
            }
            if (i >= 5) gap = 16;
            D_0c2a6c20.x = i * 33 + gap + 64;
            D_0c2a6c20.tex = D_0c12fb48[i];
            D_0c07d018(&D_0c2a6c20);
        }
    }
}

void Result_Score_Line_Put(void)
{
    int i;

    if (D_0c2a6c1c > 88) {
        D_0c2a6c20.tex = 93;
        D_0c2a6c20.y = D_0c2a6c58 + 250;
        D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.v0 = 0.0f;
        D_0c2a6c20.v1 = 1.0f;
        D_0c2a6c20.attr = 10;
        D_0c2a6c20.turn = 0;
        for (i = 0; i < 21; i++) {
            D_0c2a6c20.x = i * 17 + 64;
            D_0c07d018(&D_0c2a6c20);
        }
    }
}

void Result_Money_Put(void)
{
    nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
    if (D_0c2a6c1c > 88) {
        if (D_0c2a6c1c == 89) {
            Sound_Request(0x104A9, 0);
            D_0c12fb00[0]++;
        }
        if (D_0c2a6d58[0] == 1 && D_0c2a6d68 == 0) {
            Sound_Request(0x204A9, 0);
            D_0c12fb04[0]++;
            D_0c2a6d68 = 1;
        }
        D_0c2a6c20.tex = 251;
        D_0c2a6c20.attr = 0x200a;
        D_0c2a6c20.x = 80.0f;
        D_0c2a6c20.y = D_0c2a6c58 + 216;
        D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.v0 = 0.0f;
        D_0c2a6c20.v1 = 1.0f;
        D_0c2a6c20.turn = 0;
        D_0c07d018(&D_0c2a6c20);
        Result_Money_Digit_Put();
        D_0c2a6c20.attr = 0x200a;
        if (D_0c2a6cbc[7] != 0 || D_0c2a6cbc[6] != 0 || D_0c2a6cbc[5] != 0) {
            D_0c2a6c20.tex = 250;
            D_0c2a6c20.x = 214.0f;
            D_0c2a6c20.y = D_0c2a6c58 + 234;
            D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
            D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
            D_0c2a6c20.v0 = 0.0f;
            D_0c2a6c20.v1 = 1.0f;
            D_0c2a6c20.turn = 0;
            D_0c07d018(&D_0c2a6c20);
        }
        D_0c2a6c20.tex = 252;
        D_0c2a6c20.x = 332.0f;
        D_0c2a6c20.y = D_0c2a6c58 + 234;
        D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.v0 = 0.0f;
        D_0c2a6c20.v1 = 1.0f;
        D_0c07d018(&D_0c2a6c20);
        D_0c2a6c98++;
    }
    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
}

void Result_Money_Digit_Put(void)
{
    int i, dx;

    D_0c2a6c9c = (D_0c2a6c9c + 1) % 4;
    if (D_0c2a6c9c == 0) {
        for (i = 0; i < 8; i++) {
            if (D_0c2a6cfc[i] > 0) {
                D_0c2a6cfc[i]--;
                D_0c2a6d1c[i] = (D_0c2a6d1c[i] + 1) % 10;
            } else if (D_0c2a6d3c[i] == 0) {
                Sound_Request(0x205A9, 0);
                D_0c12fb08[0]++;
                D_0c2a6d3c[i] = 1;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (i >= 5) dx = -4;
        if (i <= 4) dx = 16;
        if (i <= 1) dx = 32;
        if (Result_Check_Digit_Disp(i) == 1) {
            D_0c2a6c20.tex = D_0c12fb20[D_0c2a6d1c[i]];
            D_0c2a6c20.attr = 0x200e;
            D_0c2a6c20.v0 = 0.0f;
            if (D_0c2a6d3c[i] == 0) {
                D_0c2a6c20.v1 = 1.0f - D_0c2a6c9c * 0.25f;
                D_0c2a6c20.h = D_0c2a6c68 - D_0c2a6c9c * 0.25f + 1.0f;
            } else {
                D_0c2a6c20.v1 = 1.0f;
                D_0c2a6c20.h = 1.0f;
            }
            D_0c2a6c20.x = (7 - i) * 34 + dx + 122;
            D_0c2a6c20.y = D_0c2a6c58 + 248;
            D_0c2a6c20.turn = 0;
            D_0c07d018(&D_0c2a6c20);
            if (D_0c2a6d3c[i] == 0) {
                D_0c2a6c20.y -= D_0c2a6c58 + 64;
                D_0c2a6c20.tex = D_0c12fb20[(D_0c2a6d1c[i] + 1) % 10];
                D_0c2a6c20.attr = 0x2006;
                D_0c2a6c20.h = D_0c2a6c68 + D_0c2a6c9c * 0.25f;
                D_0c2a6c20.v0 = 1.0f - D_0c2a6c9c * 0.25f;
                D_0c2a6c20.v1 = 1.0f;
                D_0c07d018(&D_0c2a6c20);
            }
        }
    }
    if (D_0c2a6c1c < D_0c2a6cb8 && D_0c2a6d3c[D_0c2a6d5c] == 1) D_0c2a6d5c++;
}

int Result_Check_Digit_Disp(int no)
{
    if (D_0c2a6d3c[no] == 0) return 1;
    switch (no) {
    case 0:
        return 1;
    case 1:
        return 1;
    case 2:
        return 1;
    case 3:
        if (D_0c2a6cbc[3]) return 1;
    case 4:
        if (D_0c2a6cbc[4]) return 1;
    case 5:
        if (D_0c2a6cbc[5]) return 1;
    case 6:
        if (D_0c2a6cbc[6]) return 1;
    case 7:
        if (D_0c2a6cbc[7]) return 1;
        return 0;
    }
}

void Result_Class_Text_Put(void)
{
    int i;

    for (i = 0; i < 5; i++) {
        if (D_0c2a6c1c > i * 3 + 52) {
            D_0c2a6c20.tex = D_0c12fb74[i];
            D_0c2a6c20.x = i * 33 + 98;
            D_0c2a6c20.y = D_0c2a6c58 + 328;
            D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
            D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
            D_0c2a6c20.v0 = 0.0f;
            D_0c2a6c20.v1 = 1.0f;
            D_0c2a6c20.turn = 0;
            D_0c07d018(&D_0c2a6c20);
        }
    }
}

void Result_Class_Line_Put(void)
{
    int i;

    if (D_0c2a6c1c > 88) {
        D_0c2a6c20.tex = 93;
        D_0c2a6c20.y = D_0c2a6c58 + 444;
        D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.v0 = 0.0f;
        D_0c2a6c20.v1 = 1.0f;
        D_0c2a6c20.turn = 0;
        D_0c2a6c20.attr = 10;
        for (i = 0; i < 8; i++) {
            D_0c2a6c20.x = i * 17 + 104;
            D_0c07d018(&D_0c2a6c20);
        }
        D_0c2a6c20.tex = 326;
        D_0c2a6c20.x = 172.0f;
        D_0c2a6c20.y = D_0c2a6c58 + 396;
        D_0c2a6c20.z = 0.2f;
        D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.v0 = 0.0f;
        D_0c2a6c20.v1 = 1.0f;
        D_0c2a6c20.attr = 0x200a;
        nlObjPutSetFadeColor(0.7f, 0.7f, 0.7f);
        D_0c07d018(&D_0c2a6c20);
        D_0c2a6c20.z = 0.2f;
        D_0c2a6c20.attr = 10;
        D_0c2a6c20.tex = 302;
        D_0c2a6c20.x = 276.0f;
        D_0c2a6c20.y = D_0c2a6c58 + 436;
        D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
        D_0c2a6c20.v0 = 0.0f;
        D_0c2a6c20.v1 = 1.0f;
        D_0c07d018(&D_0c2a6c20);
        nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
    }
}

void Result_Class_Put(void)
{
    if (D_0c2a6c1c > D_0c2a6cb8) {
        if (D_0c2a6d3c[0] == 1 && D_0c2a6d3c[1] == 1 && D_0c2a6d3c[2] == 1 && D_0c2a6d3c[3] == 1 && D_0c2a6d3c[4] == 1
            && D_0c2a6d3c[5] == 1 && D_0c2a6d3c[6] == 1 && D_0c2a6d3c[7] == 1) {
            if (D_0c2a6cf0 == 1) D_0c2a6cf4++;
            if (D_0c2a6c1c == D_0c2a6cb8 + 1) {
                Sound_Request(0x405A9, 0);
                D_0c12fb0c[0]++;
                D_0c2a6c64 = 1;
            }
            if (D_0c2a6ce8 == 999) {
                nlObjPutSetFadeColor(0.75f, 0.0f, 0.0f);
                Result_Crazy_Put();
                ResetFadeColor();
            } else if (D_0c2a6ce8 == 99) {
                nlObjPutSetFadeColor(0.75f, 0.0f, 0.0f);
                Result_Awesome_Put();
                ResetFadeColor();
            } else {
                D_0c2a6c20.tex = D_0c12fb88[D_0c2a6ce8];
                D_0c2a6c20.x = 164.0f;
                D_0c2a6c20.y = D_0c2a6c58 + 396;
                D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
                D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
                D_0c2a6c20.v0 = 0.0f;
                D_0c2a6c20.v1 = 1.0f;
                D_0c2a6c20.turn = 0;
                D_0c07d018(&D_0c2a6c20);
            }
        } else {
            D_0c2a6c1c = D_0c2a6cb8;
        }
    }
}

void Result_Class_Shadow_Put(void)
{
    nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
    D_0c2a6c20.attr = 0x200a;
    D_0c2a6c20.tex = 318;
    D_0c2a6c20.x = 164.0f;
    D_0c2a6c20.y = D_0c2a6c58 + 396;
    D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
    D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
    D_0c2a6c20.v0 = 0.0f;
    D_0c2a6c20.v1 = 1.0f;
    D_0c2a6c20.turn = 0;
    D_0c07d018(&D_0c2a6c20);
}

void Result_Crazy_Put(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (D_0c2a6d74 > i * 7) {
            if (D_0c2a6d74 < 56 && D_0c2a6d74 % 7 == 0) {
                Sound_Request(0xA00A9, 0);
                D_0c2a6d80[0]++;
                D_0c2a6c64 = 1;
                D_0c2a6c60 = 0;
                D_0c2a6c5c = 0.5f;
                D_0c2a6c68 = 0.0f;
            }
            if (i < 5) {
                D_0c2a6c20.tex = D_0c12fd04[i];
                if (i > 2) D_0c2a6c20.x = (i - 2) * 32 - (i - 2) * 4 + i * 2 + 156;
                else D_0c2a6c20.x = (i - 2) * 32 + i * 2 + 156;
                D_0c2a6c20.attr = 0x200a;
                D_0c2a6c20.y = D_0c2a6c58 + 396;
                D_0c2a6c20.z = 0.15f;
                D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
                D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
                D_0c2a6c20.v0 = 0.0f;
                D_0c2a6c20.v1 = 1.0f;
                D_0c2a6c20.turn = 0;
                D_0c07d018(&D_0c2a6c20);
            } else {
                D_0c2a6c20.attr = 10;
                D_0c2a6c20.tex = 317;
                D_0c2a6c20.x = (i - 4) * 16 + 230;
                D_0c2a6c20.y = D_0c2a6c58 + 395;
                D_0c2a6c20.w = D_0c2a6c68 + 0.4f;
                D_0c2a6c20.h = D_0c2a6c68 + 1.5f;
                D_0c2a6c20.u0 = 0.6f;
                D_0c2a6c20.u1 = 1.0f;
                D_0c2a6c20.turn = 0;
                D_0c07d018(&D_0c2a6c20);
            }
            D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
            D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
            D_0c2a6c20.u0 = 0.0f;
        }
    }
    if (D_0c2a6d74 >= 61) {
        if (D_0c2a6d74 == 61) {
            D_0c2a6d84[0]++;
            Sound_Request(0xE00A9, 0);
            D_0c2a6c64 = 1;
            D_0c2a6c60 = 0;
            D_0c2a6c5c = 0.5f;
            D_0c2a6c68 = 0.0f;
        }
        Result_Class_Shadow_Put();
    }
    D_0c2a6d74++;
    D_0c2a6c20.z = 0.2f;
}

void Result_Awesome_Put(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (D_0c2a6d6c > i * 7) {
            if (D_0c2a6d6c < 49 && D_0c2a6d6c % 7 == 0) {
                Sound_Request(0xA00A9, 0);
                D_0c2a6d80[0]++;
                D_0c2a6c64 = 1;
                D_0c2a6c60 = 0;
                D_0c2a6c5c = 0.5f;
                D_0c2a6c68 = 0.0f;
            }
            D_0c2a6c20.tex = D_0c12fd18[i];
            if (i > 3) D_0c2a6c20.x = (i - 2) * 32 - (i - 3) * 3 + i * 2 + 142;
            else if (i == 3) D_0c2a6c20.x = (i - 2) * 32 + i * 2 + 146;
            else D_0c2a6c20.x = (i - 2) * 32 + i * 2 + 156;
            D_0c2a6c20.attr = 0x200a;
            D_0c2a6c20.y = D_0c2a6c58 + 396;
            D_0c2a6c20.z = 0.15f;
            D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
            D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
            D_0c2a6c20.v0 = 0.0f;
            D_0c2a6c20.v1 = 1.0f;
            D_0c2a6c20.turn = 0;
            D_0c07d018(&D_0c2a6c20);
        }
    }
    if (D_0c2a6d6c >= 49) {
        if (D_0c2a6d6c == 49) {
            D_0c2a6d84[0]++;
            Sound_Request(0xE00A9, 0);
            D_0c2a6c64 = 1;
            D_0c2a6c60 = 0;
            D_0c2a6c5c = 0.5f;
            D_0c2a6c68 = 0.0f;
        }
        Result_Class_Shadow_Put();
    }
    D_0c2a6c20.z = 0.2f;
    D_0c2a6d6c++;
}

void Result_Ranking_Text_Put(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (D_0c2a6c1c > i * 3 + 67) {
            D_0c2a6c20.tex = D_0c12fba4[i];
            D_0c2a6c20.x = i * 33 + 375;
            D_0c2a6c20.y = D_0c2a6c58 + 328;
            D_0c2a6c20.w = D_0c2a6c68 + 1.0f;
            D_0c2a6c20.h = D_0c2a6c68 + 1.0f;
            D_0c2a6c20.v0 = 0.0f;
            D_0c2a6c20.v1 = 1.0f;
            D_0c2a6c20.turn = 0;
            D_0c07d018(&D_0c2a6c20);
        }
    }
}
