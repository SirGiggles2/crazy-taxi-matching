/* @unit 0C03A87C-0C03A938 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C03A87C-0C03A938: set how dark the screen behind the menus is
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern SPR D_0c29f6ec;
extern float D_0c29f7a4;
void pfSetZ(float z);

void SetScreen(int mode)
{
    switch (mode) {
    case 0:
        D_0c29f6ec.tex = 98;
        D_0c29f6ec.x = 0.0f;
        D_0c29f6ec.y = 0.0f;
        D_0c29f6ec.z = 0.4f;
        D_0c29f6ec.w = 40.0f;
        D_0c29f6ec.h = 30.0f;
        D_0c29f6ec.u0 = 0.0f;
        D_0c29f6ec.v0 = 0.0f;
        D_0c29f6ec.u1 = 1.0f;
        D_0c29f6ec.v1 = 1.0f;
        D_0c29f6ec.turn = 0;
        D_0c29f6ec.attr = 0x3005;
        D_0c29f6ec.fade = 2;
        D_0c29f6ec.alpha = 0.0f;
        D_0c29f7a4 = 0.0f;
        pfSetZ(0.1f);
        break;
    case 1:
        D_0c29f6ec.alpha = 0.0f;
    case 4:
        D_0c29f7a4 = 0.0f;
        break;
    case 2:
        D_0c29f6ec.alpha = 1.0f;
    case 5:
        D_0c29f7a4 = 1.0f;
        break;
    case 3:
        D_0c29f6ec.alpha = 0.75f;
    case 6:
        D_0c29f7a4 = 0.75f;
        break;
    }
}
