/* @unit 0C059418-0C0596A8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C059418-0C0596A8: result screen: is this digit shown yet, and draw CLASS and its line
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern SPR D_0c2a6c20;
extern int D_0c2a6c1c, D_0c2a6c58;
extern float D_0c2a6c68;
void D_0c07d018(SPR *s);
extern int D_0c2a6cbc[], D_0c2a6d3c[];
extern int D_0c12fb74[5];
void nlObjPutSetFadeColor(float r, float g, float b);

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
