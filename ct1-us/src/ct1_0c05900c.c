/* @unit 0C05900C-0C0596A8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05900C-0C0596A8: result screen: draw the money, roll its digits, is this digit shown yet, and draw CLASS and its line
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern SPR D_0c2a6c20;
extern int D_0c2a6c1c, D_0c2a6c58;
extern float D_0c2a6c68;
void D_0c07d018(SPR *s);
extern int D_0c2a6cbc[], D_0c2a6d3c[];
extern int D_0c12fb74[5], D_0c12fb20[], D_0c2a6cfc[], D_0c2a6d1c[];
extern int D_0c2a6d58[];
extern int D_0c12fb00[], D_0c12fb04[], D_0c12fb08[];
extern int D_0c2a6c98, D_0c2a6c9c, D_0c2a6cb8, D_0c2a6d5c, D_0c2a6d68;
void Sound_Request(int no, int a);
int Result_Check_Digit_Disp(int no);
void Result_Money_Digit_Put(void);
void nlObjPutSetFadeColor(float r, float g, float b);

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
