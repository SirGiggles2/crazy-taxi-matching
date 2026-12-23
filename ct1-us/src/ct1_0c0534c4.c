/* @unit 0C0534C4-0C053570 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0534C4-0C053570: draw the frame of the time gauge, and put added seconds on the clock
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern SPR D_0c2a58dc;
extern int *D_0c2a61dc, *D_0c2a61e0;
void D_0c07d018(SPR *s);

void Put_Remain_Time_Frame(void)
{
    D_0c2a58dc.x = 158.0f;
    D_0c2a58dc.y = 96.0f;
    D_0c2a58dc.attr = 0x200b;
    D_0c2a58dc.tex = 15;
    D_0c2a58dc.u0 = 0.0f;
    D_0c2a58dc.u1 = 1.0f;
    D_0c2a58dc.v0 = 0.0f;
    D_0c2a58dc.v1 = 1.0f;
    D_0c2a58dc.w = 1.0f;
    D_0c2a58dc.h = 1.0f;
    D_0c2a58dc.turn = 0;
    D_0c07d018(&D_0c2a58dc);
    D_0c2a58dc.w = 1.0f;
    D_0c2a58dc.h = 1.0f;
}

void Put_Remain_Time_Add(void)
{
    if (*D_0c2a61e0 > 0) {
        if (*D_0c2a61e0 < 60) {
            *D_0c2a61dc += *D_0c2a61e0;
            *D_0c2a61e0 = 0;
        } else {
            *D_0c2a61dc += 60;
            *D_0c2a61e0 -= 60;
        }
    }
}
