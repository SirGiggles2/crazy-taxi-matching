/* @unit 0C051D84-0C051EE4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C051D84-0C051EE4: set up the gear sign, the TIME UP sign and the eight letters of GAME OVER
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct {
    int tex;
    float x, y, z;
    float sx, sy;                   /* 10 */
    float u0, v0, u1, v1;           /* 18 */
    int turn;                       /* 28 */
    float alpha;                    /* 2C */
    int fade;                       /* 30 */
    int mode;                       /* 34 */
} SPRITE;
extern SPRITE D_0c2a5fa4, D_0c2a5fdc, D_0c2a6014[8];
extern int D_0c0cf6b8[8];
extern int D_0c2a6370;
extern float D_0c2a6374;
extern short D_0c2a6378;
extern int D_0c2a6548, D_0c2a654c, D_0c2a6550;
extern int D_0c2a6554, D_0c2a6558, D_0c2a655c;

void Init_Shift(void)
{
    D_0c2a5fa4.x = 582.0f;
    D_0c2a5fa4.y = 420.0f;
    D_0c2a5fa4.z = 0.2f;
    D_0c2a5fa4.sx = 1.0f;
    D_0c2a5fa4.sy = 1.0f;
    D_0c2a5fa4.u0 = 0.0f;
    D_0c2a5fa4.v0 = 0.0f;
    D_0c2a5fa4.u1 = 1.0f;
    D_0c2a5fa4.v1 = 1.0f;
    D_0c2a5fa4.turn = 0;
    D_0c2a5fa4.mode = 10;
    D_0c2a5fa4.alpha = 1.0f;
    D_0c2a5fa4.fade = 2;
    D_0c2a6370 = 0;
    D_0c2a6374 = 0.0f;
    D_0c2a6378 = 0;
}

void Init_TimeUp(void)
{
    D_0c2a5fdc.x = 320.0f;
    D_0c2a5fdc.y = 240.0f;
    D_0c2a5fdc.z = 0.2f;
    D_0c2a5fdc.sx = 1.0f;
    D_0c2a5fdc.sy = 1.0f;
    D_0c2a5fdc.u0 = 0.0f;
    D_0c2a5fdc.v0 = 0.0f;
    D_0c2a5fdc.u1 = 1.0f;
    D_0c2a5fdc.v1 = 1.0f;
    D_0c2a5fdc.turn = 0;
    D_0c2a5fdc.mode = 0x200a;
    D_0c2a5fdc.fade = 2;
    D_0c2a6548 = -480;
    D_0c2a654c = 0;
    D_0c2a5fdc.alpha = 1.0f;
    D_0c2a6550 = 0;
}

void Init_GameOver(void)
{
    SPRITE *s = D_0c2a6014;
    int i;

    for (i = 0; i < 8; i++) {
        s->tex = D_0c0cf6b8[i];
        s->x = 320.0f;
        s->y = 240.0f;
        s->z = 2.0f;
        s->sx = 0.0f;
        s->sy = 0.0f;
        s->u0 = 0.0f;
        s->v0 = 0.0f;
        s->u1 = 1.0f;
        s->v1 = 1.0f;
        s->mode = 0x200a;
        s->alpha = 0.0f;
        s->turn = 0;
        s->fade = 2;
        s++;
    }
    D_0c2a6554 = 0;
    D_0c2a6558 = 0;
    D_0c2a655c = 0;
}
