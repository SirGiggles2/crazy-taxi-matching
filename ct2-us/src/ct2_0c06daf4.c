/* @unit 0C06DAF4-0C06EDC4 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C06DAF4-0C06EDC4: the camera scenes while customers board and leave: swing round to the customers, look for a
   free view beside the car, go close to one of them, hold a fixed view until the group is gone, and give the camera back. */

typedef struct { float x, y, z; } VEC;

typedef struct { float m[16]; } MTX;

#define ROW(mtx, r) ((VEC *)((mtx).m + (r) * 4))  /* a row of a matrix: 0 side, 1 up, 2 back, 3 place */

typedef struct {                /* player car */
    char p0[0xB8];
    MTX mat;                    /* B8 */
    char pF8[0x518];
} CAR;

/* one person of a group (0x100 bytes) */
typedef struct {
    int    *motion;             /* 00 the motion that plays */
    int     w04[4];
    int    *motion3;            /* 14 */
    int     w18[9];
    unsigned int a0:1, a1:31;   /* 3C */
    MTX     mat;                /* 40, row 3 (70) is the position */
    int     state;              /* 80 */
    int     no;                 /* 84 */
    int     seat;               /* 88 */
    int     face;               /* 8C */
    VEC     scale;              /* 90 */
    int     w9c[4];
    struct PARTY *party;        /* AC */
    int     wb0[14];
    VEC     target;             /* E8 */
    int     angle;              /* F4 */
    int     delay;              /* F8 */
    unsigned int b0:1, b1:1, look:1, b3:1, b4:1, b5:1, b6:1, b7:1;      /* FC */
    unsigned int mo_on:1, b9:1, b10:1, b11:1, b12:1, b13:1, right:1, b15:1;
    unsigned int mo_ent:1, b17:15;
} MAN;

/* a group */
typedef struct PARTY {
    MAN    *man;                /* 00 */
    int     num;                /* 04 */
    int     n08;
    int     step;               /* 0C */
    int     result;             /* 10 */
    int     mood;               /* 14 */
    int     w18[16];
    int     timer;              /* 58 */
} PARTY;

typedef struct {                /* result of a collision test */
    VEC pos;                    /* 00 */
    char pC[0x10];
    int id;                     /* 1C: -1 nothing hit */
} HIT;

typedef struct { unsigned short x, y, z; } ANG;

extern CAR D_0c1739b4[];
extern PARTY *D_0c13a428;               /* the group that is watched */
extern VEC D_0c175e38, D_0c175e44;      /* camera: eye and target */
extern ANG D_0c175e50;                  /* camera: angles */
extern int D_0c175e58;                  /* camera: mode */
extern float D_0c175e9c;                /* angle of view */
extern int D_0c2b960c;                  /* the camera kept for later: mode, eye, target, angles, angle of view */
extern VEC D_0c2b9610, D_0c2b961c;
extern ANG D_0c2b9628;
extern float D_0c2b9630;
extern int D_0c2b9634;                  /* which scene */
extern int D_0c2b9638;                  /* step of the scene */
extern int D_0c2b963c;                  /* which person is watched */
extern int D_0c2b9640;                  /* time in the step */
extern int D_0cac1c60[];                /* a motion */
extern VEC D_0c10ccd0;                  /* 0, 1, 0 */

extern void (*D_0c111d80[5])(void);
extern VEC D_0c111d94[4];
extern int D_0c111dc4;
extern VEC D_0c111dc8;
extern void (*D_0c111dd4[5])(void);
extern void (*D_0c111de8[3])(MAN *);
extern VEC D_0c111df4[2], D_0c111e0c;
extern void (*D_0c111e18[3])(MAN *);
extern VEC D_0c111e24, D_0c111e30;
extern void (*D_0c111e3c[3])(MAN *);
extern VEC D_0c111e48, D_0c111e54;
extern void (*D_0c111e60[3])(MAN *);
extern VEC D_0c111e6c, D_0c111e78;
extern void (*D_0c111e84[1])(void);
extern void (*D_0c111e88[2])(void);
extern VEC D_0c111e90[6];             /* eye and target of each */
extern int D_0c111ed8;

void FUN_0c018b00(int mode);
void FUN_0c018b1c(int mode);
void FUN_0c018b22(VEC *v, int a);
void FUN_0c018c18(VEC *v);
void FUN_0c018c2a(float a, float b);
void FUN_0c018c8a(float a, float b);
void FUN_0c018c96(int x, int y, int z, int a);
float FUN_0c018cfc(void);
void camSetTarget(VEC *v, int a);
HIT *FUN_0c0297f4(VEC *a, VEC *b, float r);
HIT *FUN_0c029b12(VEC *v, float h);
int FUN_0c0464ae(void);
int FUN_0c0621e0(PARTY *g);
void FUN_0c06e626(void);
int FUN_0c06e700(VEC *out, VEC *in, float s);
int FUN_0c070730(float x);
void FUN_0c072230(VEC *in, VEC *out);
void FUN_0c072290(VEC *in, VEC *out);
void FUN_0c073360(void);                /* nlPushUnitMatrix */
void nlRotateAxe(VEC *axis, int ang);
void nlPushMatrix(MTX *m);
void nlPopMatrix(int n);
float FUN_0c073b40(VEC *a, VEC *b);
void FUN_0c073c40(VEC *out, VEC *in, float s);
float FUN_0c073c60(VEC *v);
float FUN_0c073e10(VEC *v);
float nlLength(VEC *a, VEC *b);
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
void nlAddVector(VEC *a, VEC *b);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
void nlSubVector(VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);

/* swing the camera back to the kept view in 40 frames */
void FUN_0c06d3f4(void)
{
    VEC a, b, axis, c;
    float f;
    int ang;
    HIT *h;

    nlSubVector3op(&a, &D_0c175e38, &D_0c175e44);
    nlSubVector3op(&b, &D_0c2b9610, &D_0c175e44);
    nlOuterProduct(&a, &b, &axis);
    f = FUN_0c073c60(&axis);
    if (f < 0.001f)
        axis = D_0c10ccd0;
    else
        FUN_0c073c40(&axis, &axis, 1.0f / f);
    FUN_0c073e10(&a);
    f = FUN_0c073e10(&b);
    ang = FUN_0c070730(FUN_0c073b40(&a, &b));
    nlOuterProduct(&b, &axis, &c);
    if (FUN_0c073b40(&a, &c) < 0.0f)
        ang = -ang;
    ang /= 40 - D_0c2b9640;
    f = (f - FUN_0c018cfc()) / (40 - D_0c2b9640);
    FUN_0c073360();
    nlRotateAxe(&axis, ang);
    FUN_0c072290(&a, &a);
    FUN_0c073c40(&a, &a, FUN_0c018cfc() + f);
    nlAddVector3op(&b, &a, &D_0c175e44);
    h = FUN_0c0297f4(&D_0c175e44, &a, 0.0f);
    if (h->id != -1)
        a = h->pos;
    else
        a = b;
    FUN_0c018b1c(1);
    FUN_0c018b22(&a, 2);
    FUN_0c018c2a(0.8f, 0.0f);
    nlPopMatrix(1);
    nlSubVector3op(&a, &D_0c2b961c, &D_0c175e44);
    FUN_0c073c40(&a, &a, 1.0f / (40 - D_0c2b9640));
    nlAddVector(&a, &D_0c175e44);
    camSetTarget(&a, 2);
    FUN_0c018c8a(0.8f, 0.0f);
    if (D_0c13a428->man->state == 4) {
        D_0c2b9640++;
        if (D_0c2b9640 >= 40)
            D_0c2b9638++;
    }
}

/* fixed view until the group is gone */
void FUN_0c06d62a(void)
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
void FUN_0c06d67a(void)
{
    int k = D_0c2b9638;

    if (k >= 0 && k < 5)
        D_0c111d80[k]();
}

/* find a place beside the car from which nothing hides it */
void FUN_0c06d6e0(void)
{
    CAR *car = D_0c1739b4;
    VEC eye, at, dir;
    int found = 0;
    int i, k, start;
    HIT *h;

    at = *ROW(car->mat, 3);
    FUN_0c06e700(&at, ROW(car->mat, 0), D_0c111dc8.x);
    FUN_0c06e700(&at, ROW(car->mat, 1), D_0c111dc8.y);
    FUN_0c06e700(&at, ROW(car->mat, 2), D_0c111dc8.z);
    camSetTarget(&at, 0);
    start = FUN_0c0464ae() % D_0c111dc4;
    for (i = 0; i < D_0c111dc4; i++) {
        k = (D_0c111dc4 + i + start) % D_0c111dc4;
        eye = *ROW(car->mat, 3);
        FUN_0c06e700(&eye, ROW(car->mat, 0), D_0c111d94[k].x);
        FUN_0c06e700(&eye, ROW(car->mat, 1), D_0c111d94[k].y);
        FUN_0c06e700(&eye, ROW(car->mat, 2), D_0c111d94[k].z);
        nlSubVector3op(&dir, &eye, &at);
        h = FUN_0c0297f4(&at, &dir, 0.0f);
        if (h->id == -1) {
            FUN_0c018b22(&eye, 0);
            FUN_0c073c40(&dir, &D_0c10ccd0, 0.25f);
            FUN_0c018c18(&dir);
            FUN_0c018c2a(0.0f, 1.0f);
            found = 1;
            break;
        }
    }
    if (found)
        D_0c2b9638++;
    else
        D_0c2b9638 = 4;
}

/* wait until one of them is in the car */
void FUN_0c06d888(void)
{
    PARTY *g = D_0c13a428;
    int done = 0;
    int i;

    if (g->step >= 2) {
        if (g->step <= 3) {
            for (i = 0; i < g->num; i++)
                if (g->man[i].state >= 4) {
                    done = 1;
                    break;
                }
        } else
            done = 1;
    }
    if (done || FUN_0c0621e0(D_0c13a428))
        D_0c2b9638++;
}

/* look at the car from behind the person who is farthest from it */
void FUN_0c06d8e6(void)
{
    CAR *car = D_0c1739b4;
    VEC eye, at, dir;
    float d, max;
    int i, best;
    HIT *h;

    if (D_0c13a428->step > 3) {
        D_0c2b9638 = 4;
        return;
    }
    max = 0.0f;
    for (i = 0; i < D_0c13a428->num; i++) {
        if (D_0c13a428->man[i].state < 4)
            d = nlLength(ROW(car->mat, 3), ROW(D_0c13a428->man[i].mat, 3));
        else
            d = 0.0f;
        if (d > max) {
            max = d;
            best = i;
        }
    }
    if (max < 20.0f) {
        D_0c2b9638 = 4;
        return;
    }
    if (D_0c13a428->man[best].state >= 4) {
        D_0c2b9638 = 4;
        return;
    }
    nlSubVector3op(&dir, ROW(D_0c13a428->man[best].mat, 3), ROW(car->mat, 3));
    dir.y = 0.0f;
    d = FUN_0c073e10(&dir);
    FUN_0c073c40(&dir, &dir, d + 15.0f);
    nlAddVector3op(&eye, &dir, ROW(car->mat, 3));
    h = FUN_0c029b12(&eye, 10.0f);
    if (h->id != -1)
        eye = h->pos;
    eye.y += 10.0f;
    FUN_0c018b22(&eye, 0);
    at = *ROW(car->mat, 3);
    FUN_0c06e700(&at, ROW(car->mat, 1), 15.0f);
    camSetTarget(&at, 0);
    D_0c2b9638++;
}

/* wait until all of them are in the car */
void FUN_0c06da42(void)
{
    int done = 1;
    int i;

    if (D_0c13a428->step > 3) {
        D_0c2b9638 = 4;
        return;
    }
    for (i = 0; i < D_0c13a428->num; i++)
        if (D_0c13a428->man[i].state < 4) {
            done = 0;
            break;
        }
    if (done || FUN_0c0621e0(D_0c13a428))
        D_0c2b9638++;
}

/* fixed view until the group is gone */
void FUN_0c06dade(void)
{
    FUN_0c018b1c(1);
    FUN_0c018b22(&D_0c2b9610, 2);
    FUN_0c018c2a(0.15f, 0.0f);
    camSetTarget(&D_0c2b961c, 2);
    FUN_0c018c8a(0.15f, 0.0f);
    if (FUN_0c0621e0(D_0c13a428)) {
        FUN_0c06e626();
        D_0c13a428 = 0;
    }
}

/* run the scene that was chosen */
void FUN_0c06db2e(void)
{
    int k = D_0c2b9634;

    if (k >= 0 && k < 5)
        D_0c111dd4[k]();
}

/* choose the scene for the group that has got off */
void FUN_0c06db4c(void)
{
    MAN *p;
    PARTY *g;
    int i;

    if (D_0c13a428->step == 9) {
        D_0c2b963c = -1;
        for (i = 0; i < D_0c13a428->num; i++)
            if (D_0c13a428->man[i].mo_on) {
                D_0c2b963c = i;
                p = &D_0c13a428->man[D_0c2b963c];
                break;
            }
        switch ((g = D_0c13a428)->mood) {
        case 0:
            if (g->num > 1) {
                if (p->motion == D_0cac1c60 || p->motion3 == D_0cac1c60)
                    D_0c2b9634 = 4;
                else
                    D_0c2b9634 = 1;
            } else {
                if (p->mo_ent)
                    D_0c2b9634 = 1;
                else
                    D_0c2b9634 = 2;
            }
            break;
        case 1:
            if (g->num > 1)
                D_0c2b9634 = 2;
            else
                D_0c2b9634 = 2;
            break;
        case 2:
            if (g->num > 1 || p->mo_ent)
                D_0c2b9634 = 3;
            else
                D_0c2b9634 = 2;
            break;
        }
    }
}

/* scene 1: run the current step for the person who is watched */
void FUN_0c06dc22(void)
{
    int k = D_0c2b9638;

    if (k >= 0 && k < 3)
        D_0c111de8[k](&D_0c13a428->man[D_0c2b963c]);
}

/* pass by the car in 120 frames */
void FUN_0c06dc4e(MAN *p)
{
    CAR *car = D_0c1739b4;
    VEC a, b;

    a = *ROW(car->mat, 3);
    FUN_0c06e700(&a, ROW(car->mat, 0), p->right ? D_0c111df4[0].x : -D_0c111df4[0].x);
    FUN_0c06e700(&a, ROW(car->mat, 1), D_0c111df4[0].y);
    FUN_0c06e700(&a, ROW(car->mat, 2), D_0c111df4[0].z);
    FUN_0c018b22(&a, 0);
    b = *ROW(car->mat, 3);
    FUN_0c06e700(&b, ROW(car->mat, 0), p->right ? D_0c111df4[1].x : -D_0c111df4[1].x);
    FUN_0c06e700(&b, ROW(car->mat, 1), D_0c111df4[1].y);
    FUN_0c06e700(&b, ROW(car->mat, 2), D_0c111df4[1].z);
    nlSubVector(&b, &a);
    FUN_0c073c40(&b, &b, 1.0f / 120.0f);
    FUN_0c018c18(&b);
    FUN_0c018c2a(0.0f, 1.0f);
    a = *ROW(car->mat, 3);
    FUN_0c06e700(&a, ROW(car->mat, 0), p->right ? D_0c111e0c.x : -D_0c111e0c.x);
    FUN_0c06e700(&a, ROW(car->mat, 1), D_0c111e0c.y);
    FUN_0c06e700(&a, ROW(car->mat, 2), D_0c111e0c.z);
    camSetTarget(&a, 0);
    D_0c2b9638++;
}

/* wait for the last half second */
void FUN_0c06de14(MAN *p)
{
    if (D_0c13a428->timer < 30 || FUN_0c0621e0(D_0c13a428))
        D_0c2b9638++;
}

/* fixed view until the group is gone */
void FUN_0c06de3c(MAN *p)
{
    FUN_0c018b1c(1);
    FUN_0c018b22(&D_0c2b9610, 2);
    FUN_0c018c2a(0.15f, 0.0f);
    camSetTarget(&D_0c2b961c, 2);
    FUN_0c018c8a(0.15f, 0.0f);
    if (FUN_0c0621e0(D_0c13a428)) {
        FUN_0c06e626();
        D_0c13a428 = 0;
    }
}

/* scene 2: run the current step for the person who is watched */
void FUN_0c06de8c(void)
{
    int k = D_0c2b9638;

    if (k >= 0 && k < 3)
        D_0c111e18[k](&D_0c13a428->man[D_0c2b963c]);
}

/* glide to a view from high behind the car */
void FUN_0c06deb8(MAN *p)
{
    CAR *car = D_0c1739b4;
    VEC a;

    a = *ROW(car->mat, 3);
    FUN_0c06e700(&a, ROW(car->mat, 0), p->right ? D_0c111e24.x : -D_0c111e24.x);
    FUN_0c06e700(&a, ROW(car->mat, 1), D_0c111e24.y);
    FUN_0c06e700(&a, ROW(car->mat, 2), D_0c111e24.z);
    FUN_0c018b22(&a, 2);
    FUN_0c018c2a(0.1f, 0.4f);
    a = *ROW(car->mat, 3);
    FUN_0c06e700(&a, ROW(car->mat, 0), p->right ? D_0c111e30.x : -D_0c111e30.x);
    FUN_0c06e700(&a, ROW(car->mat, 1), D_0c111e30.y);
    FUN_0c06e700(&a, ROW(car->mat, 2), D_0c111e30.z);
    camSetTarget(&a, 2);
    FUN_0c018c8a(0.1f, 0.4f);
    D_0c2b9638++;
}

/* wait for the last half second */
void FUN_0c06dff0(MAN *p)
{
    if (D_0c13a428->timer < 30 || FUN_0c0621e0(D_0c13a428))
        D_0c2b9638++;
}

/* fixed view until the group is gone */
void FUN_0c06e060(MAN *p)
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

/* scene 3: run the current step for the person who is watched */
void FUN_0c06e0b0(void)
{
    int k = D_0c2b9638;

    if (k >= 0 && k < 3)
        D_0c111e3c[k](&D_0c13a428->man[D_0c2b963c]);
}

/* glide to a view of the car door */
void FUN_0c06e0dc(MAN *p)
{
    CAR *car = D_0c1739b4;
    VEC eye, at;

    at = *ROW(car->mat, 3);
    FUN_0c06e700(&at, ROW(car->mat, 0), p->right ? D_0c111e54.x : -D_0c111e54.x);
    FUN_0c06e700(&at, ROW(car->mat, 1), D_0c111e54.y);
    FUN_0c06e700(&at, ROW(car->mat, 2), D_0c111e54.z);
    camSetTarget(&at, 2);
    FUN_0c018c8a(0.1f, 0.4f);
    eye = *ROW(car->mat, 3);
    FUN_0c06e700(&eye, ROW(car->mat, 0), p->right ? D_0c111e48.x : -D_0c111e48.x);
    FUN_0c06e700(&eye, ROW(car->mat, 1), D_0c111e48.y);
    FUN_0c06e700(&eye, ROW(car->mat, 2), D_0c111e48.z);
    FUN_0c018b22(&eye, 2);
    FUN_0c018c2a(0.1f, 0.4f);
    D_0c2b9638++;
}

/* wait for the last 40 frames */
void FUN_0c06e214(MAN *p)
{
    if (D_0c13a428->timer < 40 || FUN_0c0621e0(D_0c13a428))
        D_0c2b9638++;
}

/* fixed view until the group is gone */
void FUN_0c06e284(MAN *p)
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

/* scene 4: run the current step for the person who is watched */
void FUN_0c06e2d4(void)
{
    int k = D_0c2b9638;

    if (k >= 0 && k < 3)
        D_0c111e60[k](&D_0c13a428->man[D_0c2b963c]);
}

/* cut to a view from the right of the car */
void FUN_0c06e300(MAN *p)
{
    CAR *car = D_0c1739b4;
    VEC a;

    a = *ROW(car->mat, 3);
    FUN_0c06e700(&a, ROW(car->mat, 0), D_0c111e6c.x);
    FUN_0c06e700(&a, ROW(car->mat, 1), D_0c111e6c.y);
    FUN_0c06e700(&a, ROW(car->mat, 2), D_0c111e6c.z);
    FUN_0c018b22(&a, 0);
    a = *ROW(car->mat, 3);
    FUN_0c06e700(&a, ROW(car->mat, 0), D_0c111e78.x);
    FUN_0c06e700(&a, ROW(car->mat, 1), D_0c111e78.y);
    FUN_0c06e700(&a, ROW(car->mat, 2), D_0c111e78.z);
    camSetTarget(&a, 0);
    D_0c2b9638++;
}

/* wait for the last half second */
void FUN_0c06e3e8(MAN *p)
{
    if (D_0c13a428->timer < 30 || FUN_0c0621e0(D_0c13a428))
        D_0c2b9638++;
}

/* fixed view until the group is gone */
void FUN_0c06e410(MAN *p)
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

/* run the only scene of the last kind */
void FUN_0c06e460(void)
{
    int k = D_0c2b9634;

    if (k >= 0 && k < 1)
        D_0c111e84[k]();
}

/* run the current step of it */
void FUN_0c06e47e(void)
{
    int k = D_0c2b9638;

    if (k >= 0 && k < 2)
        D_0c111e88[k]();
}

/* cut to the first of three views that nothing hides, for 40 frames */
void FUN_0c06e49c(void)
{
    VEC eye, at, dir;
    int start, i, j, k;
    HIT *h;

    start = FUN_0c0464ae() % D_0c111ed8;
    nlPushMatrix(&D_0c1739b4[0].mat);
    for (i = 0, k = start; i < D_0c111ed8; i++, k = k + 1) {
        j = k % D_0c111ed8;
        FUN_0c072230(&D_0c111e90[j * 2], &eye);
        FUN_0c072230(&D_0c111e90[j * 2] + 1, &at);
        nlSubVector3op(&dir, &eye, &at);
        h = FUN_0c0297f4(&at, &dir, 5.0f);
        if (h->id == -1)
            break;
    }
    nlPopMatrix(1);
    FUN_0c018b1c(1);
    FUN_0c018b22(&eye, 0);
    camSetTarget(&at, 0);
    D_0c2b9640 = 40;
    D_0c2b9638++;
}

/* count the frames down, then give the camera back */
void FUN_0c06e5d2(void)
{
    D_0c2b9640--;
    if (D_0c2b9640 <= 0) {
        FUN_0c06e626();
        D_0c13a428 = 0;
    }
}

/* keep the camera */
void FUN_0c06e5f2(void)
{
    D_0c2b960c = D_0c175e58;
    D_0c2b9610 = D_0c175e38;
    D_0c2b961c = D_0c175e44;
    D_0c2b9628 = D_0c175e50;
    D_0c2b9630 = D_0c175e9c;
}

/* give the kept camera back */
void FUN_0c06e626(void)
{
    FUN_0c018b00(D_0c2b960c);
    FUN_0c018b22(&D_0c2b9610, 0);
    camSetTarget(&D_0c2b961c, 0);
    FUN_0c018c96(D_0c2b9628.x, D_0c2b9628.y, D_0c2b9628.z, 0);
    D_0c175e9c = D_0c2b9630;
}
