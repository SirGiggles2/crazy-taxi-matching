/* @unit 0C058B48-0C058E64 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C058B48-0C058E64: result screen: count the customers up, and the turning money digit
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern SPR D_0c2a6c20;
extern int D_0c2a6c1c, D_0c2a6c58, D_0c2a6c9c, D_0c2a6cf0, D_0c2a6d60, D_0c2a6d64, D_0c177250;
extern int D_0c12fb20[];
extern float D_0c2a6c68;
void D_0c07d018(SPR *s);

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
