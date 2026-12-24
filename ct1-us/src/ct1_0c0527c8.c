/* @unit 0C0527C8-0C05296C @data 0C0CF70C-0C0CF714 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0527C8-0C05296C: draw the last seconds of the time as big numbers that breathe
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern SPR D_0c2a58a4;
extern int *D_0c2a61d4;
extern int D_0c0cfa40[10];
extern char *D_0c08cbe8;
void Money_Array(int *digit, int money, int n);
void pfCleanString(void);
void pfSetFont(int no);
void pfColor(int a, int b, int c, int d);
void pfSize(float w, float h);
void pfAddNumber(int n, int keta);
void pfLocate(float x, float y);
void pfPuts(char *s);
void D_0c07d018(SPR *s);
#define fabsf(x) _builtin_fabsf(x)
extern float _builtin_fabsf(float);

void Put_Time_Count(int big)
{
    int dig[2] = { 0, 0 };
    int frame;
    float f;

    Money_Array(dig, *D_0c2a61d4 / 60, 2);
    frame = *D_0c2a61d4 % 60;
    D_0c2a58a4.x = 590.0f;
    D_0c2a58a4.y = 430.0f;
    if (*D_0c2a61d4 < 60 || big == 0) {
        pfCleanString();
        pfSetFont(1);
        pfColor(-1, -1, -1, -1);
        pfSize(1.0f, 1.0f);
        pfAddNumber(*D_0c2a61d4 / 60, 1);
        pfLocate(574.0f, 414.0f);
        pfPuts(D_0c08cbe8);
    } else {
        if (frame >= 30) {
            D_0c2a58a4.w = 1.0f;
            D_0c2a58a4.tex = D_0c0cfa40[dig[0]];
        } else {
            f = *D_0c2a61d4 % 30;
            D_0c2a58a4.w = fabsf((int)f - 15) / 15.0f;
            if (f < 15.0f) {
                if (dig[0] > 0) D_0c2a58a4.tex = D_0c0cfa40[(dig[0] - 1) % 10];
                else D_0c2a58a4.tex = D_0c0cfa40[0];
            } else {
                if (dig[0] > 0) D_0c2a58a4.tex = D_0c0cfa40[dig[0] % 10];
                else D_0c2a58a4.tex = D_0c0cfa40[0];
            }
        }
        D_0c2a58a4.turn = 0;
        D_0c07d018(&D_0c2a58a4);
    }
}
