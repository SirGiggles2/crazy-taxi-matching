/* @unit 0C05A870-0C05A9D8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05A870-0C05A9D8: set up the Crazy Box signs, windows and the start position of the taxi
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { float x, y, z; } VEC;
typedef struct { short x, y, z; } ANG;
typedef struct { int i0[30]; VEC pos; ANG ang; char c8a[2]; VEC old; } CAR;
typedef struct { VEC pos; short ang, pad; } START;

extern SPR D_0c2a6da8, D_0c2a6f64[3];
extern int D_0c2a700c[3];
extern float D_0c2a7018[3], D_0c2a7024[3];
extern CAR D_0c176e4c;
extern START D_0c0cfc70[];
extern VEC D_0c2a7030;
extern int MiniGame_No;

void Init_DCmini_Standard_Sprite(void)
{
    D_0c2a6da8.x = 320.0f;
    D_0c2a6da8.y = 240.0f;
    D_0c2a6da8.z = 0.2f;
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
    D_0c2a6da8.u0 = 0.0f;
    D_0c2a6da8.v0 = 0.0f;
    D_0c2a6da8.u1 = 1.0f;
    D_0c2a6da8.v1 = 1.0f;
    D_0c2a6da8.turn = 0;
    D_0c2a6da8.attr = 0x200a;
    D_0c2a6da8.alpha = 1.0f;
    D_0c2a6da8.fade = 2;
}

void Init_Window_Sprite(int no)
{
    int i, end;
    SPR *s;

    if (no == 4) {
        i = 0;
        end = 3;
    } else {
        { int zz; zz = no - 1; i = zz; }
        end = no;
    }
    for (; i < end; i++) {
        s = &D_0c2a6f64[i];
        s->x = 320.0f;
        s->y = 240.0f;
        s->z = 0.2f;
        s->w = 1.0f;
        s->h = 1.0f;
        s->u0 = 0.0f;
        s->v0 = 0.0f;
        s->u1 = 1.0f;
        s->v1 = 1.0f;
        s->turn = 0;
        s->attr = 10;
        s->alpha = 1.0f;
        s->fade = 2;
        D_0c2a700c[i] = 0;
        D_0c2a7018[i] = 0.0f;
        D_0c2a7024[i] = 0.0f;
    }
}

void Init_DCmini_CarPos(void)
{
    CAR *car = &D_0c176e4c;

    car->pos = D_0c0cfc70[MiniGame_No].pos;
    car->ang.y = D_0c0cfc70[MiniGame_No].ang;
    car->old = car->pos;
    D_0c2a7030 = D_0c0cfc70[MiniGame_No].pos;
}
