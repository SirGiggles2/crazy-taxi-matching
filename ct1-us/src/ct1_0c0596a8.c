/* @unit 0C0596A8-0C059D14 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0596A8-0C059D14: result screen: the class letter and its shadow, CRAZY, AWESOME and the word RANKING
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern SPR D_0c2a6c20;
extern int D_0c2a6c1c, D_0c2a6c58, D_0c2a6c64, D_0c2a6cb8, D_0c2a6ce8, D_0c2a6cf0, D_0c2a6cf4;
extern int D_0c2a6d6c, D_0c2a6d74;
extern int D_0c2a6d3c[], D_0c12fb88[], D_0c12fba4[], D_0c12fd04[], D_0c12fd18[];
extern int D_0c12fb0c[], D_0c2a6d80[], D_0c2a6d84[];
extern short D_0c2a6c60;
extern float D_0c2a6c5c, D_0c2a6c68;
void D_0c07d018(SPR *s);
void nlObjPutSetFadeColor(float r, float g, float b);
void ResetFadeColor(void);
void Sound_Request(int no, int a);
void Result_Class_Shadow_Put(void);
void Result_Crazy_Put(void);
void Result_Awesome_Put(void);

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
