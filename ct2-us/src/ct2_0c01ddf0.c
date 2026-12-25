/* @unit 0C01DDF0-0C01E3E0 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C01DDF0-0C01E3E0: the taxi game itself: time over, a customer gets in or out, pay, and the start of a game.
 * From ct1_0c02c810.c (Crazy Taxi 1), whose first draft came from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { char c00[84]; int i54; char c58[204]; int i124; } CAR;
typedef struct {
    int mode, ride, frames, time, bonus, i14, i18;
    float rate;                                     /* 1c */
    int i20, i24, i28, i2c, i30;
    float trip, combo;                              /* 34, 38 */
    int count, i40, limit, good, normal, bad;       /* 3c, 40, 44, 48, 4c, 50 */
    int in, i58, total, nag;                        /* 54, 58, 5c, 60 */
} GS;
typedef struct { int i0; VEC pos; } STOP;
typedef struct { char c00[8]; float len[1]; } FARE;
typedef struct { char c00[20]; FARE *fare; VEC *pos; char c1c[108]; int i88; char c8c[12]; int i98; char c9c[28]; STOP *stop[1]; } KYAKU;
typedef struct { int i0; int *p4; int i8; } CITY;
typedef struct { int time, i4, i8; } MINI;

extern int D_0c1ea820, D_0c1ea824, D_0c1ea840, D_0c1ea844;      /* kind of game, mini game, ... */
extern GS D_0c1eada4;
extern int D_0c1eadc4, D_0c1eae08, D_0c1eae0c, D_0c1eae10, D_0c1eae14;
extern float D_0c1eae18;                /* way driven with this customer */
extern VEC D_0c1eae1c;                  /* the last place it was measured from */
extern int D_0c1eae28;                  /* time limit at the start */
extern int D_0c2a2760, D_0c2aa3f0, D_0c11c39c, D_0c2a3acc, D_0c2a3ad0;
extern CAR D_0c1739b4[];
extern int D_0c097d74[12], D_0c097da4[12], D_0c097dd4[12], D_0c097e34[4];
extern float D_0c097e04[];
extern int D_0c096c14[], D_0c0f1598[];
extern MINI D_0c09cffc[];
extern void (*D_0c097e54[3])(void);
extern CITY *D_0c2abb7c;

float FUN_0c021040(VEC *a, VEC *b);
void FUN_0c02897a(int n);
int FUN_0c03b318(int n);
int FUN_0c03f154(int n);
void FUN_0c050386(int *time, int *bonus, int *i20, int *i24, int *i124);
void FUN_0c050408(void);
void FUN_0c05063e(void);
void FUN_0c0506c2(void);
void FUN_0c050740(void);
void Start_Pass_Judgement(int n);

void FUN_0c01dd88(void)
{
    (*D_0c1739b4).i54 = 0;
    FUN_0c02897a(4);
    D_0c2a2760 = D_0c1eadc4;
    D_0c1eae10--;
    if (D_0c1eae10 < 0) {
        if (D_0c1ea820 != 2) D_0c1ea844 = 8;
        if (D_0c2aa3f0 == 1) FUN_0c050740();
        else FUN_0c0506c2();
    }
}

void FUN_0c01ddd6(float len)
{
    GS *g = &D_0c1eada4;
    VEC v;                                          /* never used */
    int n, *good, *normal;

    g->ride = 1;
    g->rate = len;
    len = len * 0.11f;
    len += D_0c097e34[3] + 240.0f;
    n = g->frames / 3600;
    if (n < 10) len *= D_0c097e04[n];
    else len *= D_0c097e04[10];
    if (len < 300.0f) len = 300.0f;
    normal = D_0c097da4;
    good = D_0c097d74;
    n = g->count;
    if (n < 10) {
        g->good = good[n];
        g->normal = normal[g->count];
        g->bad = D_0c097dd4[g->count];
    } else {
        g->good = good[10];
        g->normal = normal[10];
        g->bad = D_0c097dd4[10];
    }
    n = g->time + g->bonus;
    if (g->good > n) g->good = n;
    n = len;
    g->limit = g->good + n;
    g->bonus += n;
    if (D_0c1eae0c) {
        if (D_0c1ea820 == 2) g->limit = g->time;
        g->bonus = 0;
    }
    g->i2c += (int)(g->rate * 2.5f);
    if (D_0c1ea820 != 2) FUN_0c05063e();
    D_0c11c39c = 1;
    g->total++;
}

int GS_GuestResult(void)
{
    int n = D_0c1eada4.limit;
    GS *g = &D_0c1eada4;

    if (n <= D_0c1eada4.normal) return 0;
    else
    if (n < D_0c1eada4.bad) return 1;
    return 2;
}

int FUN_0c01df4a(void)
{
    GS *g = &D_0c1eada4;
    int r = 1, n;

    if (D_0c1ea820 != 2) {
        n = g->limit;
        if (n <= g->normal) {
            r = 0;
        } else if (n < g->bad) {
            r = 1;
            if (D_0c1eae0c == 0) g->bonus += 120;
        } else {
            r = 2;
            if (D_0c1eae0c == 0) g->bonus += 300;
        }
    }
    g->ride = 0;
    g->i14 += 1;
    g->in = 1;
    g->i58 += 1;
    g->i28 = g->limit * 10;
    g->limit = g->i18 = 0;
    FUN_0c050408();
    Start_Pass_Judgement(r);
    g->nag = 900;
    D_0c1eae14 = 0;
    return r;
}

void FUN_0c01e000(KYAKU *k)
{
    D_0c1eae18 = 0.0f;
    D_0c1eae1c = *k->pos;
    D_0c1eae28 = D_0c1eada4.limit;
}

/* The result if the customer got out here: the time limit is cut to the part of the way that was driven. */
int FUN_0c01e01e(KYAKU *k)
{
    GS *g;
    float f;
    int n, r;

    D_0c1eae18 += FUN_0c021040(&D_0c1eae1c, &k->stop[k->i98]->pos);
    D_0c1eae1c = k->stop[k->i98]->pos;
    f = D_0c1eae18 / k->fare->len[k->i88];
    if (f > 1.0f) f = 1.0f;
    g = &D_0c1eada4;
    n = (float)g->limit - (float)D_0c1eae28 + (float)D_0c1eae28 * f;
    if (D_0c1ea820 != 2) {
        if (n <= g->normal) r = 0;
        else if (n < g->bad) r = 1;
        else r = 2;
    }
    return r;
}

void GS_GuestEject(void)
{
    GS *g = &D_0c1eada4;

    g->i18 = 0;
    g->limit = 0;
    g->ride = 0;
    if (g->in != 0 && g->i58 > 0) {
        g->i58--;
        g->in = 0;
    }
    if (g->i40 != 0 && g->count > 0) {
        g->count--;
        g->i40 = 0;
    }
}

void FUN_0c01e13c(float len)
{
    D_0c1eada4.trip += len * 0.1f;
    D_0c1eada4.combo += len * 0.1f;
}

void FUN_0c01e15a(int n)          /* n is not used */
{
    GS *g;

    D_0c1eae08 = 0;
    if (D_0c1ea820 != 2) D_0c1eae10 = 366;
    else D_0c1eae10 = 190;
    g = &D_0c1eada4;
    g->mode = 0;
    g->ride = 0;
    g->frames = 0;
    D_0c11c39c = 1;
    FUN_0c03b318(1);
    if (D_0c1ea820 != 2) {
        if (D_0c1ea840 == 1) {
            if (FUN_0c03f154(0) != 3) {
                switch (FUN_0c03f154(1)) {
                default:
                case 4:
                case 0:
                    D_0c1eae0c = 0;
                    g->time = D_0c096c14[4] * 60;
                    break;
                case 1:
                    D_0c1eae0c = 1;
                    g->time = 10800;
                    break;
                case 2:
                    D_0c1eae0c = 2;
                    g->time = 18000;
                    break;
                case 3:
                    D_0c1eae0c = 3;
                    g->time = 36000;
                    break;
                }
            } else {
                D_0c1eae0c = 4;
                g->time = 4800;
            }
        } else {
            D_0c1eae0c = 0;
            g->time = D_0c096c14[3] * 60;
        }
    } else {
        D_0c1eae0c = 5;
        g->time = D_0c09cffc[D_0c1ea824].time * 60;
    }
    g->bonus = 0;
    g->i14 = 0;
    g->i18 = 0;
    g->rate = 0.0f;
    g->i24 = 0;
    g->i20 = 0;
    g->i2c = 0;
    g->i28 = 0;
    g->i30 = 0;
    g->trip = 0.0f;
    g->combo = 0.0f;
    g->count = 0;
    g->i40 = 1;
    g->limit = 0;
    g->good = D_0c097d74[0];
    g->normal = D_0c097da4[0];
    g->in = 1;
    g->i58 = 0;
    g->total = 0;
    g->nag = 900;
    D_0c1eae14 = 0;
    FUN_0c050386(&g->time, &g->bonus, &g->i20, &g->i24, &(*D_0c1739b4).i124);
    D_0c2a3acc = D_0c2abb7c[D_0c0f1598[D_0c1ea820 + D_0c1ea824]].i0;
    D_0c2a3ad0 = *D_0c2abb7c[D_0c0f1598[D_0c1ea820 + D_0c1ea824]].p4;
}

void exec_GameSystem(void)
{
    void (*f)(void) = D_0c097e54[D_0c1eae08 % 3];

    if (f) f();
}
