/* @unit 0C0514E0-0C051B04 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0514E0-0C051B04: set up the screen display: rank list, clock, combo, money drum, fare drum and rank drum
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
typedef struct { int score, a, b, c; } BEST;                    /* 16 bytes */
typedef struct { int score; unsigned int order; } TOTAL;
typedef struct { BEST best[20]; TOTAL total[80]; } RANK;        /* 960 bytes */
typedef struct { char f0[0x1e30]; RANK rank[4]; } SAVE;

extern SAVE D_0c2881f0;
extern int D_0c1ebf30, D_0c1ec060;
extern int D_0c2a6560[100];         /* scores to beat, best first */
extern int D_0c2a66f0, D_0c2a66f8;
extern float D_0c2a66fc;
extern SPRITE D_0c2a586c, D_0c2a58a4, D_0c2a5f6c, D_0c2a58dc, D_0c2a594c, D_0c2a5984, D_0c2a59bc, D_0c2a5834, D_0c2a5f34;
extern float D_0c2a6214, D_0c2a5234, D_0c2a5238;
extern int D_0c2a6218, D_0c2a623c, D_0c2a6240, D_0c2a6234, D_0c2a6244;
extern int D_0c2a6304[8], D_0c2a6324[8], D_0c2a6344[8];
extern int D_0c2a62fc, D_0c2a6300, D_0c2a6364, D_0c2a6368, D_0c2a636c;
extern int D_0c2a637c, D_0c2a6380, D_0c2a6384, D_0c2a63b8;
extern int D_0c2a64fc, D_0c2a6500, D_0c2a6504[2], D_0c2a650c[2], D_0c2a6514, D_0c2a6518;
extern int D_0c2a63bc[7], D_0c2a63d8[7], D_0c2a63f4[7];
extern int D_0c2a6410, D_0c2a6414, D_0c2a6418, D_0c2a642c, D_0c2a6430, D_0c2a6434, D_0c2a6438, D_0c2a643c;
extern float D_0c2a6440;
extern int D_0c2a64e4, D_0c2a64e8, D_0c2a64ec, D_0c2a64f4, D_0c2a64f8;

void hudLoadRanking(void)
{
    int i, n;

    for (i = 0; i < 20; i++) D_0c2a6560[i] = D_0c2881f0.rank[D_0c1ebf30].best[i].score;
    n = 0;
    for (i = 1; i < 80; i++) {
        if (D_0c2881f0.rank[D_0c1ebf30].total[n].order > D_0c2881f0.rank[D_0c1ebf30].total[i].order) n = i;
    }
    for (i = 0; i <= n - 1; i++) D_0c2a6560[i + 20] = D_0c2881f0.rank[D_0c1ebf30].total[i].score;
    if (n != 79) {
        for (i = n; i < 79; i++) D_0c2a6560[i + 20] = D_0c2881f0.rank[D_0c1ebf30].total[i + 1].score;
    }
    D_0c2a6560[99] = 0;
    D_0c2a66f0 = 100;
    D_0c1ec060 = 100;
}

void Init_Standard(void)
{
    D_0c2a586c.x = 320.0f;
    D_0c2a586c.y = 240.0f;
    D_0c2a586c.z = 0.2f;
    D_0c2a586c.sx = 1.0f;
    D_0c2a586c.sy = 1.0f;
    D_0c2a586c.u1 = 1.0f;
    D_0c2a586c.v1 = 1.0f;
    D_0c2a586c.alpha = 1.0f;
    D_0c2a586c.u0 = 0.0f;
    D_0c2a586c.v0 = 0.0f;
    D_0c2a586c.turn = 0;
    D_0c2a586c.mode = 10;
    D_0c2a586c.fade = 2;
}

void Init_Time_Count(void)
{
    D_0c2a58a4.x = 0.0f;
    D_0c2a58a4.y = 0.0f;
    D_0c2a58a4.z = 0.2f;
    D_0c2a58a4.sx = 1.0f;
    D_0c2a58a4.sy = 1.0f;
    D_0c2a58a4.u0 = 0.0f;
    D_0c2a58a4.v0 = 0.0f;
    D_0c2a58a4.u1 = 1.0f;
    D_0c2a58a4.v1 = 1.0f;
    D_0c2a58a4.turn = 0;
    D_0c2a58a4.mode = 10;
    D_0c2a58a4.alpha = 1.0f;
    D_0c2a58a4.fade = 2;
}

void Init_sprCombo(void)
{
    D_0c2a5f6c.x = 320.0f;
    D_0c2a5f6c.y = 240.0f;
    D_0c2a5f6c.z = 0.2f;
    D_0c2a5f6c.sx = 1.0f;
    D_0c2a5f6c.sy = 1.0f;
    D_0c2a5f6c.u0 = 0.0f;
    D_0c2a5f6c.v0 = 0.0f;
    D_0c2a5f6c.u1 = 1.0f;
    D_0c2a5f6c.v1 = 1.0f;
    D_0c2a5f6c.turn = 0;
    D_0c2a5f6c.mode = 0x200a;
    D_0c2a5f6c.alpha = 1.0f;
    D_0c2a5f6c.fade = 2;
}

void Init_Remain_Time(void)
{
    D_0c2a6214 = -2.0f;
    D_0c2a6218 = 0;
    D_0c2a623c = 0;
    D_0c2a6240 = 0;
    D_0c2a58dc.x = 32.0f;
    D_0c2a58dc.y = 84.0f;
    D_0c2a58dc.z = 0.05f;
    D_0c2a58dc.sx = 1.0f;
    D_0c2a58dc.sy = 1.0f;
    D_0c2a58dc.u0 = 0.0f;
    D_0c2a58dc.v0 = 0.0f;
    D_0c2a58dc.u1 = 1.0f;
    D_0c2a58dc.v1 = 1.0f;
    D_0c2a58dc.turn = 0;
    D_0c2a58dc.mode = 0x200a;
    D_0c2a58dc.alpha = 1.0f;
    D_0c2a58dc.fade = 2;
    D_0c2a6234 = 0;
}

void Init_TotalDrum(void)
{
    int i;

    D_0c2a594c.x = 0.0f;
    D_0c2a594c.y = 0.0f;
    D_0c2a594c.z = 0.2f;
    D_0c2a594c.sx = 1.0f;
    D_0c2a594c.sy = 1.0f;
    D_0c2a594c.u0 = 0.0f;
    D_0c2a594c.v0 = 0.0f;
    D_0c2a594c.u1 = 1.0f;
    D_0c2a594c.v1 = 1.0f;
    D_0c2a594c.turn = 0;
    D_0c2a594c.mode = 0x200a;
    D_0c2a594c.alpha = 1.0f;
    D_0c2a594c.fade = 2;
    for (i = 0; i < 8; i++) {
        D_0c2a6304[i] = 0;
        if (i >= 3) D_0c2a6324[i] = 10;
        else D_0c2a6324[i] = 0;
        D_0c2a6344[i] = 1;
    }
    D_0c2a636c = 2;
    D_0c2a6364 = 8;
    D_0c2a6368 = 3;
    D_0c2a6244 = 0;
    D_0c2a62fc = -6;
    D_0c2a6300 = 9;
}

void Init_Pass_Time(void)
{
    D_0c2a5984.x = D_0c2a5234;
    D_0c2a5984.y = D_0c2a5238;
    D_0c2a5984.z = 0.1f;
    D_0c2a5984.sx = 0.5f;
    D_0c2a5984.sy = 0.5f;
    D_0c2a5984.u0 = 0.0f;
    D_0c2a5984.v0 = 0.0f;
    D_0c2a5984.u1 = 1.0f;
    D_0c2a5984.v1 = 1.0f;
    D_0c2a5984.turn = 0;
    D_0c2a5984.mode = 0x300a;
    D_0c2a5984.alpha = 1.0f;
    D_0c2a5984.fade = 2;
    D_0c2a637c = 0;
    D_0c2a6380 = 0;
    D_0c2a6384 = 0;
    D_0c2a63b8 = 0;
}

void Init_RankDrum(void)
{
    int n, a, b;

    D_0c2a59bc.x = 0.0f;
    D_0c2a59bc.y = 0.0f;
    D_0c2a59bc.z = 0.2f;
    D_0c2a59bc.sx = 1.0f;
    D_0c2a59bc.sy = 2.0f;
    D_0c2a59bc.u0 = 0.0f;
    D_0c2a59bc.v0 = 0.0f;
    D_0c2a59bc.u1 = 1.0f;
    D_0c2a59bc.v1 = 1.0f;
    D_0c2a59bc.turn = 0;
    D_0c2a59bc.mode = 10;
    D_0c2a59bc.alpha = 1.0f;
    D_0c2a59bc.fade = 2;
    D_0c2a64fc = 0;
    D_0c2a650c[0] = 1;
    D_0c2a6500 = 0;
    D_0c2a650c[1] = 1;
    D_0c2a6514 = 2;
    D_0c2a6518 = 0;
    D_0c2a66f8 = 0;
    D_0c2a66fc = 0.0f;
    if (D_0c2a66f0 == 100) {
        D_0c2a6504[1] = 0;
        D_0c2a6504[0] = 0;
    } else {
        a = D_0c2a66f0 / 10;
        b = D_0c2a66f0 % 10;
        D_0c2a6504[1] = 9 - a;
        D_0c2a6504[0] = 9 - b;
    }
}

void Init_Drum_Fare(void)
{
    int i;

    D_0c2a642c = 0;
    D_0c2a6430 = 0;
    D_0c2a6434 = 0;
    D_0c2a643c = 0;
    D_0c2a6440 = 36.0f;
    D_0c2a64f4 = 0;
    D_0c2a64f8 = 0;
    D_0c2a6438 = 1;
    D_0c2a64e4 = 0;
    D_0c2a64e8 = 0;
    D_0c2a64ec = 0;
    D_0c2a5834.turn = 0;
    D_0c2a5834.u0 = 0.0f;
    D_0c2a5834.v0 = 0.0f;
    D_0c2a5834.u1 = 1.0f;
    D_0c2a5834.alpha = 0.3f;
    D_0c2a5834.v1 = 1.0f;
    D_0c2a5834.mode = 0x2006;
    D_0c2a5834.x = 0.0f;
    D_0c2a5834.y = 0.0f;
    D_0c2a5834.z = 0.25f;
    D_0c2a5834.sx = 1.0f;
    D_0c2a5834.sy = 1.0f;
    D_0c2a5834.fade = 2;
    D_0c2a5f34.x = 0.0f;
    D_0c2a5f34.y = 0.0f;
    D_0c2a5f34.z = 0.28f;
    D_0c2a5f34.sx = 1.0f;
    D_0c2a5f34.sy = 1.0f;
    D_0c2a5f34.u0 = 0.0f;
    D_0c2a5f34.v0 = 0.0f;
    D_0c2a5f34.u1 = 1.0f;
    D_0c2a5f34.v1 = 1.0f;
    D_0c2a5f34.turn = 0;
    D_0c2a5f34.mode = 10;
    D_0c2a5f34.alpha = 1.0f;
    D_0c2a5f34.fade = 2;
    for (i = 0; i < 7; i++) {
        D_0c2a63bc[i] = 0;
        if (i >= 3) D_0c2a63d8[i] = 10;
        else D_0c2a63d8[i] = 0;
        D_0c2a63f4[i] = 1;
    }
    D_0c2a6418 = 2;
    D_0c2a6410 = 7;
    D_0c2a6414 = 3;
}
