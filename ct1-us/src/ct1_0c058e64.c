/* @unit 0C058E64-0C058F78 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C058E64-0C058F78: write "TOTAL EARNED" letter by letter on the result screen
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern SPR D_0c2a6c20;
extern int D_0c2a6c1c, D_0c2a6c58;
extern int D_0c12fafc[];
extern int D_0c12fb48[];
extern float D_0c2a6c68;
void D_0c07d018(SPR *s);
void Sound_Request(int no, int a);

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
