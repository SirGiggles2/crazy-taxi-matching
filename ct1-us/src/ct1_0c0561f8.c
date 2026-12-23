/* @unit 0C0561F8-0C0568A4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0561F8-0C0568A4: sparks at the clock, warning signs, TIME UP, GAME OVER, draw one sprite
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { float x, y, z; } VEC;
typedef struct { short x, y, z; } ANG;
typedef struct {
    int i00[5];
    int kind;                       /* 14 */
    VEC pos;                        /* 18 */
    VEC move;                       /* 24 */
    ANG ang;                        /* 30 */
    short spin;                     /* 36 */
    float f38, size;                /* 38 */
} SPARK;

extern SPR D_0c2a586c, D_0c2a5fdc;
extern SPR D_0c2a6014[8];
extern int D_0c2a637c, D_0c2a6380;  /* where the car is on the screen */
extern int D_0c2a6538, D_0c2a653c, D_0c2a6540, D_0c2a6544;
extern int D_0c2a654c, D_0c2a6550, D_0c2a6554, D_0c2a6558, D_0c2a655c;
extern int D_0c12f898[], D_0c12f8b0[];
extern int D_0c0e9a10[];
void nlObjPutSetFadeColor(float r, float g, float b);
void ResetFadeColor(void);
void D_0c07d018(SPR *s);
void nlSetBackColor(unsigned int a, unsigned int b, unsigned int c);
void Voice_ShutUp(int a);
void Voice_Request(int *no, int a, int vol, int b);
double nlPow(float a, float b);
int nlRand(void);
void nlSubVector(VEC *d, VEC *a);
void nlAddVector(VEC *d, VEC *a);
void nlScaleUnitVector(VEC *d, VEC *a, float r);
void Sound_Request(int no, int a);
void nlPushMatrix(int a);
void nlPopMatrix(int a);
void Model_Put_Sprite3D(int x, int y, float size, int *model, ANG ang);
void nlCloseEvent(SPARK *s);
void hudHidePickUpNag(void);
void Drv_PickSomeoneUp(void);
void Put_Time_Spark(SPARK *s);
void thunk_nlCloseEvent(SPARK *s);
void nd_SprPut(SPR *s, int tex, float x, float y);

void Init_Time_Spark(SPARK *s, int kind)
{
    VEC to;

    s->kind = kind;
    s->pos.x = D_0c2a637c;
    s->pos.y = D_0c2a6380;
    s->pos.z = 0.2f;
    s->ang.x = 0;
    s->ang.y = 0;
    s->ang.z = 0;
    s->f38 = 0.0f;
    s->size = nlRand() % 20 / 20.0f + 1.5f;
    to.x = nlRand() % 128 + 450;
    to.y = 120.0f;
    to.z = 0.2f;
    nlSubVector(&to, &s->pos);
    nlScaleUnitVector(&s->move, &to, 20.0f);
    s->spin = nlRand() % 4 << 10;
}

void Exec_Time_Spark(SPARK *s)
{
    Put_Time_Spark(s);
    if (s->pos.y < 120.0f) {
        Sound_Request(1449, 0);
        thunk_nlCloseEvent(s);
    }
}

void Put_Time_Spark(SPARK *s)
{
    ANG ang;

    nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
    nlPushMatrix(0);
    Model_Put_Sprite3D(s->pos.x, s->pos.y, 1.2f, D_0c0e9a10, s->ang);
    ang = s->ang;
    ang.y += 0x8000;
    nlPopMatrix(1);
    nlAddVector(&s->pos, &s->move);
    s->ang.y += s->spin;
    ResetFadeColor();
}

void thunk_nlCloseEvent(SPARK *s)
{
    nlCloseEvent(s);
}

void Put_ReverseDriving(void)
{
    D_0c2a586c.w = 1.0f;
    D_0c2a586c.h = 1.0f;
    D_0c2a586c.attr = 10;
    D_0c2a586c.turn = 0;
    D_0c2a6538 = (D_0c2a6538 + 1) % 120;
    if (D_0c2a6538 < 60) {
        if (D_0c2a6544 == 0) nd_SprPut(&D_0c2a586c, 510, 320.0f, 180.0f);
        else nd_SprPut(&D_0c2a586c, 521, 320.0f, 180.0f);
    }
}

void Put_PickUp_Nag(void)
{
    D_0c2a653c++;
    D_0c2a586c.w = 1.0f;
    D_0c2a586c.h = 1.0f;
    D_0c2a586c.attr = 10;
    D_0c2a586c.turn = 0;
    if (D_0c2a653c % 61 < 50) {
        if (D_0c2a6544 == 0) {
            nd_SprPut(&D_0c2a586c, 512, 280.0f, 240.0f);
            nd_SprPut(&D_0c2a586c, 513, 440.0f, 240.0f);
            nd_SprPut(&D_0c2a586c, 514, 480.0f, 240.0f);
        } else {
            nd_SprPut(&D_0c2a586c, 520, 320.0f, 240.0f);
        }
    }
    if (D_0c2a653c > 180) {
        D_0c2a653c = 0;
        hudHidePickUpNag();
    }
    if (D_0c2a653c == 105) Drv_PickSomeoneUp();
}

void Put_OverArea(void)
{
    D_0c2a586c.w = 1.0f;
    D_0c2a586c.h = 1.0f;
    D_0c2a586c.attr = 10;
    D_0c2a586c.turn = 0;
    D_0c2a6540 = (D_0c2a6540 + 1) % 120;
    if (D_0c2a6540 < 60) {
        if (D_0c2a6544 == 0) nd_SprPut(&D_0c2a586c, 511, 320.0f, 180.0f);
        else nd_SprPut(&D_0c2a586c, 521, 320.0f, 180.0f);
    }
}

void Put_Stop_and_Brake(int brake, int on)
{
    nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
    D_0c2a586c.w = 1.0f;
    D_0c2a586c.h = 1.0f;
    D_0c2a586c.alpha = 1.0f;
    D_0c2a586c.attr = 0x200a;
    D_0c2a586c.turn = 0;
    if (brake == 0) {
        if (on == 0) nd_SprPut(&D_0c2a586c, 516, 320.0f, 70.0f);
        else nd_SprPut(&D_0c2a586c, 523, 320.0f, 70.0f);
    } else {
        if (on == 0) nd_SprPut(&D_0c2a586c, 515, 320.0f, 70.0f);
        else nd_SprPut(&D_0c2a586c, 522, 320.0f, 70.0f);
    }
    ResetFadeColor();
    D_0c2a586c.attr = 10;
}

void Put_TimeUp(void)
{
    if (D_0c2a654c < 10) D_0c2a654c++;
    else D_0c2a654c = 10;
    D_0c2a5fdc.h = D_0c2a5fdc.w = D_0c2a654c / 10.0f;
    nlObjPutSetFadeColor(1.0f, 1.0f, 0.7f);
    D_0c2a5fdc.tex = 419;
    D_0c2a5fdc.x = 320.0f - D_0c2a5fdc.w * 32.0f;
    D_0c2a5fdc.turn = 0;
    D_0c07d018(&D_0c2a5fdc);
    D_0c2a5fdc.tex = 420;
    D_0c2a5fdc.x = 320.0f + D_0c2a5fdc.w * 128.0f;
    D_0c07d018(&D_0c2a5fdc);
    ResetFadeColor();
    if (D_0c2a654c == 10 && D_0c2a6550 == 0) {
        Voice_ShutUp(0);
        Voice_Request(D_0c12f898, 0, 127, 0);
        D_0c2a6550 = 1;
    }
}

void Put_GameOver2(void)
{
    int i;
    SPR *s;
    float d;

    nlSetBackColor(0xff000000, 0xff000000, 0xff000000);
    if (D_0c2a655c == 0) {
        Voice_ShutUp(0);
        Voice_Request(D_0c12f8b0, 0, 127, 0);
        D_0c2a655c = 1;
    }
    s = D_0c2a6014;
    for (i = 0; i < 8; i++) {
        s->turn = 0;
        D_0c07d018(s);
        s++;
    }
    if (D_0c2a6554 < 8) {
        d = 1.0f / 6.0f;
        s = D_0c2a6014;
        for (i = 0; i < 8; i++, s++) {
            if (D_0c2a6554 == i) {
                s->x += (i - 3.5f) * 64.0f / 6.0f;
                s->w += d;
                s->h += d;
                s->z -= d;
                s->alpha += d;
                if (++D_0c2a6558 == 6) {
                    D_0c2a6554++;
                    D_0c2a6558 = 0;
                }
            }
        }
    }
}

void Money_Array(int *digit, int money, int n)
{
    int i, unit;

    for (i = n - 1; i >= 0; i--) {
        unit = nlPow(10.0f, i);
        digit[i] = money / unit;
        money -= digit[i] * unit;
    }
}

void nd_SprPut(SPR *s, int tex, float x, float y)
{
    s->tex = tex;
    s->x = x;
    s->y = y;
    D_0c07d018(s);
}
