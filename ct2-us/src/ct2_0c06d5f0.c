/* @unit 0C06D5F0-0C06DAF4 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C06D5F0-0C06DAF4: the camera scenes of a group of targets: watch the group from beside the player's car,
   follow it, wait, hold a fixed view until the group is gone, and the dispatcher that runs the current step. */

typedef struct { float x, y, z; } VEC;

typedef struct {                /* 4x4 matrix */
    VEC ax; float aw;           /* 00 */
    VEC ay; float ayw;          /* 10 */
    VEC az; float azw;          /* 20 */
    VEC pos; float w;           /* 30 */
} MATRIX;

#define POS(m) ((VEC *)(m) + 4)   /* the last row of a matrix, 4 * 12 bytes in */

typedef struct {                /* player car */
    char p0[0xB8];
    MATRIX m;                   /* B8 */
    char pF8[0x518];
} CAR;

typedef struct {
    char p0[0x70];
    VEC top;                    /* 70 */
    char p7c[4];
    int state;                  /* 80 */
    char p84[0x64];
    VEC pos;                    /* E8 */
    char pF4[12];
} TARGET;

typedef struct {
    TARGET *t;                  /* 00 */
    int n;                      /* 04 */
} GROUP;

typedef struct {                /* result of a collision test */
    VEC pos;                    /* 00 */
    char pC[0x10];
    int id;                     /* 1C: -1 nothing hit */
} HIT;

extern CAR D_0c1739b4[];
extern GROUP *D_0c13a428;
extern float D_0c175e3c;
extern VEC D_0c2b9610, D_0c2b961c;      /* fixed view: eye and target */
extern int D_0c2b9638;                  /* step of the scene */
extern int D_0c2b9640;                  /* time in the step */
extern int D_0c2b9644;                  /* 1 if the group is on the right */
extern void (*D_0c111d64[4])(void);
extern VEC D_0c111d74, D_0c10ccac;

void FUN_0c018b1c(int mode);
void FUN_0c018b22(VEC *v, int a);
void FUN_0c018c2a(float a, float b);
void FUN_0c018c8a(float a, float b);
void camSetTarget(VEC *v, int a);
int FUN_0c05d0d8(float f);
float _builtin_fabsf(float x);
float nlLength(VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlAddVector(VEC *a, VEC *b);
void FUN_0c073e10(VEC *v);
void FUN_0c073c40(VEC *out, VEC *in, float s);
float FUN_0c073b40(VEC *a, VEC *b);
HIT *FUN_0c029b12(VEC *v, float h);
HIT *FUN_0c0297f4(VEC *a, VEC *b, float r);
int FUN_0c0621e0(GROUP *g);
void FUN_0c06e626(void);
void nlPushMatrix(MATRIX *m);
void nlPopMatrix(int n);
void FUN_0c072230(VEC *in, VEC *out);

/* follow the first target from behind */
void FUN_0c06cef0(void)
{
    CAR *car = D_0c1739b4;
    VEC a, b, eye;
    VEC *v;
    float f, d;
    HIT *h;

    FUN_0c018b1c(1);
    a = D_0c13a428->t->top;
    a.y = 0.0f;
    b = D_0c13a428->t->pos;
    b.y = 0.0f;
    f = nlLength(&a, &b) * 30.0f / 80.0f;
    if (FUN_0c05d0d8(f) || f < 0.0f)
        f = 0.0f;
    f += 12.5f;
    nlSubVector3op(&a, POS(&car->m), &D_0c13a428->t->top);
    a.y = 0.0f;
    FUN_0c073e10(&a);
    FUN_0c073c40(&a, &a, 25.0f);
    v = (VEC *)&car->m;
    v += 4;
    nlAddVector(&a, v);
    h = FUN_0c029b12(&a, 10.0f);
    if (h->id != -1)
        d = _builtin_fabsf(D_0c175e3c - h->pos.y);
    else
        d = 3.402823466e+38f;
    if (d < 20.0f)
        a = h->pos;
    else
        a.y = car->m.pos.y + -3.0f;
    a.y += f;
    eye = a;
    a = D_0c13a428->t->top;
    f *= 0.4f;
    if (f < 10.0f)
        f = 10.0f;
    a.y += f;
    camSetTarget(&a, 2);
    FUN_0c018c8a(0.15f, 0.0f);
    nlSubVector3op(&b, &eye, &a);
    h = FUN_0c0297f4(&a, &b, 0.0f);
    if (h->id != -1)
        eye = h->pos;
    FUN_0c018b22(&eye, 2);
    FUN_0c018c2a(0.15f, 0.0f);
    if (D_0c13a428->t->state >= 2) {
        D_0c2b9640 = 0;
        D_0c2b9638++;
    }
}

/* wait 40 frames */
void FUN_0c06d104(void)
{
    D_0c2b9640++;
    if (D_0c2b9640 >= 40)
        D_0c2b9638++;
}

/* fixed view until the group is gone */
void FUN_0c06d154(void)
{
    FUN_0c018b1c(1);
    FUN_0c018b22(&D_0c2b9610, 2);
    FUN_0c018c2a(0.075f, 0.0f);
    camSetTarget(&D_0c2b961c, 2);
    FUN_0c018c8a(0.075f, 0.0f);
    if (FUN_0c0621e0(D_0c13a428)) {
        FUN_0c06e626();
        D_0c13a428 = 0;
    }
}

/* run the current step */
void FUN_0c06d1a6(void)
{
    int k = D_0c2b9638;

    if (k >= 0 && k < 4)
        D_0c111d64[k]();
}

/* look at the middle of the group from beside the car */
void FUN_0c06d1c4(void)
{
    VEC a, b, tmp;
    int i;
    HIT *h;

    if (D_0c13a428->t->state > 0) {
        FUN_0c018b1c(1);
        nlPushMatrix(&D_0c1739b4[0].m);
        nlSubVector3op(&a, &D_0c13a428->t->pos, POS(&D_0c1739b4[0].m));
        if (FUN_0c073b40(&a, &D_0c1739b4[0].m.ax) > 0.0f) {
            D_0c2b9644 = 1;
            a = D_0c111d74;
        } else {
            D_0c2b9644 = 0;
            a = D_0c111d74;
            a.x *= -1.0f;
        }
        FUN_0c072230(&a, &a);
        b = D_0c10ccac;
        for (i = 0; i < D_0c13a428->n; i++)
            nlAddVector(&b, &D_0c13a428->t[i].pos);
        FUN_0c073c40(&b, &b, 1.0f / D_0c13a428->n);
        b.y += 15.0f;
        camSetTarget(&b, 2);
        FUN_0c018c8a(0.075f, 0.0f);
        nlSubVector3op(&tmp, &a, &b);
        h = FUN_0c0297f4(&b, &tmp, 0.0f);
        if (h->id != -1)
            a = h->pos;
        FUN_0c018b22(&a, 2);
        FUN_0c018c2a(0.05f, 0.0f);
        nlPopMatrix(1);
        D_0c2b9638++;
    }
}

/* wait for state 4 of the first target */
void FUN_0c06d37e(void)
{
    if (D_0c13a428->t->state == 4) {
        D_0c2b9638++;
        D_0c2b9640 = 0;
    }
}
