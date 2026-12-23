/* @unit 0C058F78-0C05900C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C058F78-0C05900C: draw the dotted line under the score on the result screen
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern SPR D_0c2a6c20;
extern int D_0c2a6c1c, D_0c2a6c58;
extern float D_0c2a6c68;
void D_0c07d018(SPR *s);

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
