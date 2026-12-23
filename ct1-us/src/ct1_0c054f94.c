/* @unit 0C054F94-0C055528 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C054F94-0C055528: roll and draw the rank drum on the screen, and put up a combo line
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { char pad[20]; float x; int kind, num, time; } COMBO;
extern SPR D_0c2a59bc;
extern float D_0c2a66fc;            /* how far open, 0 to 2 */
extern int D_0c2a6700;              /* step */
extern int D_0c2a64fc[2], D_0c2a6504[2], D_0c2a650c[2];
extern int D_0c2a6514, D_0c2a6518, D_0c2a66f4, D_0c2a6710, D_0c2a674c, D_0c29eeb8;
extern int D_0c12f9b8[10], D_0c12f9e0[10], D_0c12fa08[10];
extern int D_0c2a673c, D_0c2a6740;
extern COMBO *D_0c2a6754;
void D_0c07d018(SPR *s);
void Sound_Request(int no, int a);
void nlCloseEvent(COMBO *p);
COMBO *set_event(int size, void (*func)(COMBO *p));
void Exec_Combo_Entry(COMBO *p);
void Init_Combo_Entry(COMBO *p, int kind, int num);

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
