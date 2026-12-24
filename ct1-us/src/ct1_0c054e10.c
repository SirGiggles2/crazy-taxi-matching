/* @unit 0C054E10-0C054F94 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C054E10-0C054F94: open and close the rank panel on the screen
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern SPR D_0c2a59bc;
extern float D_0c2a66fc;            /* how far open, 0 to 2 */
extern int D_0c2a6700;              /* step */
void D_0c07d018(SPR *s);

void hudScaleRankPanel(void)
{
    if (D_0c2a6700 == 1) {
        D_0c2a66fc += 0.2f;
        D_0c2a59bc.v0 = 1.0f - D_0c2a66fc * 0.5f;
        D_0c2a59bc.v1 = 1.0f;
        if (D_0c2a66fc > 2.0f) {
            D_0c2a6700 = 2;
            D_0c2a66fc = 2.0f;
        }
    } else if (D_0c2a6700 == 5) {
        D_0c2a66fc -= 0.2f;
        D_0c2a59bc.v0 = 1.0f - D_0c2a66fc * 0.5f;
        D_0c2a59bc.v1 = 1.0f;
        if (D_0c2a66fc <= 0.0f) {
            D_0c2a6700 = 6;
            D_0c2a66fc = 0.0f;
        }
    } else if (D_0c2a6700 == 0 || D_0c2a6700 == 6) {
        D_0c2a59bc.v0 = 0.0f;
        D_0c2a59bc.v1 = 0.0f;
    } else {
        D_0c2a59bc.v0 = 0.0f;
        D_0c2a59bc.v1 = 1.0f;
    }
    D_0c2a59bc.attr = 6;
    D_0c2a59bc.tex = 258;
    D_0c2a59bc.u0 = 0.0f;
    D_0c2a59bc.u1 = 1.0f;
    D_0c2a59bc.x = 482.0f;
    D_0c2a59bc.y = 200.0f;
    D_0c2a59bc.z = 0.29f;
    D_0c2a59bc.w = 1.0f;
    D_0c2a59bc.h = D_0c2a66fc;
    D_0c07d018(&D_0c2a59bc);
    D_0c2a59bc.tex = 258;
    D_0c2a59bc.attr = 14;
    D_0c2a59bc.x = 582.0f;
    D_0c2a59bc.turn = 0x8000;
    D_0c07d018(&D_0c2a59bc);
    D_0c2a59bc.attr = 6;
    D_0c2a59bc.turn = 0;
    D_0c2a59bc.tex = 418;
    D_0c2a59bc.x = 532.0f;
    D_0c2a59bc.y = 184.0f + 40.0f * D_0c2a66fc;
    D_0c2a59bc.z = 0.1f;
    D_0c2a59bc.w = 0.7f;
    D_0c2a59bc.h = 1.0f;
    D_0c07d018(&D_0c2a59bc);
    D_0c2a59bc.w = 1.0f;
    D_0c2a59bc.z = 0.29f;
}
