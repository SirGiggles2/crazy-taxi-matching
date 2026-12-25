/* @unit 0C018E14-0C0199D8 -macsave=1 +res00 +asmfunc=FUN_0c019898,FUN_0c019916 */
/* Crazy Taxi 2 US 0C018E14-0C0199D8: the camera while the game plays by itself: behind the car, chase, thrown, fixed, and the
 * flight around the taxi before the start. From ct1_0c028960.c and ct1_0c029120.c (Crazy Taxi 1), whose first drafts came from
 * consolesplayingconsoles/crazy-taxi-decomp (European release).
 * FUN_0c019898 stays Sega's bytes: the C puts one address in another register. FUN_0c019916 stays too, because the other's constants lie behind it.
 * FUN_0c019084 reaches the height of the thrown camera (0C175F88) by fixed numbers through structs that are not real.
 * This is a workaround for the compiler, not Sega's likely source: no simpler form tried loads the address anew each time. */

typedef struct { float x, y, z; } VEC;
typedef struct { int x, y, z; } ANG;
typedef struct {
    int i0[12];
    VEC rot[4];                     /* 30 */
    int i60[7];
    VEC pos;                        /* 7C */
    unsigned short ax, ay, az, aa;  /* 88 */
    int i90[10];
    float mat[16];                  /* B8 */
    int if8[2];
    VEC speed;                      /* 100 */
} CAR;
typedef struct { VEC pos, n; float h; int kind; } RESULT;       /* the ground found */
typedef struct { VEC a, b; } TWO;
extern CAR D_0c1739b4[4];
extern int D_0c1ea81c, D_0c2aa3f4;
extern int D_0c11c288;              /* which camera, 1 to 4 */
extern float D_0c175e9c;            /* angle of view */
extern VEC D_0c175f74;              /* place of the fixed camera */
extern int D_0c175f80;              /* 1: start again */
extern float D_0c175f84, D_0c175f88, D_0c175f8c;    /* place of the thrown camera */
extern float D_0c175f90, D_0c175f94, D_0c175f98;    /* its speed */
extern int D_0c175f9c, D_0c175fa0, D_0c175fa4;      /* roll, roll speed, random choice */
extern int D_0c175fac, D_0c175fa8;  /* start flight: step, frames left in it */
extern VEC D_0c175fb0, D_0c175fbc, D_0c175fc8;      /* eye, target, speed of the eye */
extern VEC D_0c0a33cc;              /* zero */
void FUN_0c02f698(void);
void FUN_0c073360(void);
void nlPopMatrix(int n);
void FUN_0c073a60(VEC *v);
void nlRotateAX(int a);
void nlRotateAY(int a);
void MultiRot4Vec(VEC *rot);
void GetAng4Mat(ANG *a);
void nlAddVector(VEC *a, VEC *b);
void FUN_0c073c40(VEC *out, VEC *in, float s);
void FUN_0c072230(VEC *in, VEC *out);
void FUN_0c072290(VEC *in, VEC *out);
float FUN_0c070e80(void);
int FUN_0c070e60(void);
RESULT *FUN_0c0295c0(VEC *pos, VEC *vel, float rest, float radius);
RESULT *FUN_0c029b12(VEC *pos, float tol);
void FUN_0c02be68(VEC *pos, float radius);
void FUN_0c018b00(int mode);
void FUN_0c018b22(VEC *v, int a);
void camSetTarget(VEC *v, int a);
void FUN_0c018c96(int x, int y, int z, int a);
void FUN_0c018b1c(int mode);
void FUN_0c018cec(float d, int a);
float FUN_0c018cfc(void);
void FUN_0c018c2a(float a, float b);
void FUN_0c018c18(VEC *v);
void FUN_0c018c8a(float a, float b);
void FUN_0c018cd6(int x, int y, int z);
void FUN_0c018ce0(float a, float b);
void US_0c018e52(void);
void US_0c018f6e(void);
void FUN_0c019084(void);
void FUN_0c019384(void);

void nlPushMatrix(float *m);
VEC *FUN_0c05d1b4(float t, void *p, int a);
extern int D_0c173d80;
extern void (*D_0c097810[])(void);
extern void (*D_0c097830[])(void);
extern VEC D_0c097850, D_0c09785c;  /* where the flight ends: eye, target */
extern int D_0cb1b954[];             /* steps of the recorded flight, its curves behind */
void FUN_0c019916(void);

void FUN_0c018de0(void)
{
    FUN_0c018b00(8);
    D_0c175f80 = 1;
}

void FUN_0c018df2(void)
{
    switch (D_0c11c288) {
    case 1:
        US_0c018e52();
        break;
    case 2:
        US_0c018f6e();
        break;
    case 3:
        FUN_0c019084();
        break;
    case 4:
        FUN_0c019384();
        break;
    }
}

void US_0c018e52(void)
{
    VEC p;

    p = D_0c1739b4->pos;
    p.y += 5.0f;
    if (D_0c175f80) {
        FUN_0c018cec(60.0f, 0);
        camSetTarget(&p, 0);
        FUN_0c018c8a(0.3f, 0.3f);
        if (D_0c2aa3f4 == 1 && D_0c1ea81c == 1) {
            FUN_0c018c96(0, D_0c1739b4->ay - 0x6000, 0, 0);
            FUN_0c018c96(-0x4000, D_0c1739b4->ay - 0x6000, -0x3000, 1);
        } else {
            FUN_0c018c96(0, D_0c1739b4->ay, 0, 0);
            FUN_0c018c96(-0x4000, D_0c1739b4->ay, -0x3000, 1);
        }
        FUN_0c018ce0(0.00001f, 1.0f);
        FUN_0c018cd6(8, 144, 16);
        FUN_0c018b1c(2);
        FUN_0c02f698();
        D_0c175f80 = 0;
    }
    camSetTarget(&p, 2);
}

void US_0c018f6e(void)
{
    ANG a;
    VEC p;

    p.x = 0.0f;
    p.z = 10.0f;
    p.y = 5.0f;
    FUN_0c073360();
    MultiRot4Vec(&D_0c1739b4->rot[0]);
    FUN_0c072230(&p, &p);
    nlRotateAY(0x1800);
    nlRotateAX(0xfc00);
    GetAng4Mat(&a);
    nlPopMatrix(1);
    nlAddVector(&p, &D_0c1739b4->pos);
    if (D_0c175f80) {
        FUN_0c018cec(35.0f, 0);
        camSetTarget(&p, 0);
        FUN_0c018c8a(0.8f, 0.3f);
        FUN_0c018b1c(2);
        FUN_0c02f698();
        D_0c175f80 = 0;
    }
    camSetTarget(&p, 2);
    FUN_0c018c96(a.x, a.y, a.z, 0);
}

void FUN_0c019084(void)
{
    float dist;
    RESULT *r;
    VEC p;

    FUN_0c073360();
    FUN_0c073a60(&D_0c1739b4->pos);
    MultiRot4Vec(&D_0c1739b4->rot[0]);
    dist = FUN_0c018cfc();
    if (dist > 500.0f) D_0c175f80 = 1;
    if (D_0c175f80) {
        D_0c175f84 = D_0c175f8c = 0.0f;
        D_0c175f88 = 5.0f;
        FUN_0c072230((VEC *)&D_0c175f84, (VEC *)&D_0c175f84);
        D_0c175f90 = (FUN_0c070e80() - 0.5f) * 68.0f;
        D_0c175f94 = (FUN_0c070e80() - 0.5f) * 16.0f;
        D_0c175f98 = 27.0f + FUN_0c070e80() * 27.0f;
        FUN_0c072290((VEC *)&D_0c175f90, (VEC *)&D_0c175f90);
        FUN_0c0295c0((VEC *)&D_0c175f84, (VEC *)&D_0c175f90, 1.0f, 5.0f);
        FUN_0c073c40((VEC *)&D_0c175f90, &D_0c1739b4->speed, FUN_0c070e80() + 2.0f);
        FUN_0c018b22((VEC *)&D_0c175f84, 0);
        FUN_0c018c18((VEC *)&D_0c175f90);
        FUN_0c018c2a(0.9f, 0.2f);
        D_0c175f9c = FUN_0c070e60() << 17 >> 19;
        D_0c175fa0 = FUN_0c070e60() << 17 >> 25;
        D_0c175fa4 = FUN_0c070e60() & 3;
        FUN_0c018b1c(1);
        FUN_0c02f698();
        D_0c175f80 = 0;
    }
    FUN_0c073c40((VEC *)&D_0c175f90, (VEC *)&D_0c175f90, 0.98f);
    FUN_0c0295c0((VEC *)&D_0c175f84, (VEC *)&D_0c175f90, 0.0f, 5.0f);
    FUN_0c02be68((VEC *)&D_0c175f84, 5.0f);
    r = FUN_0c029b12((VEC *)&D_0c175f84, 5.0f);
    if (r->kind != -1) {
        if (r->h > *(float *)0x0c175f88 - 5.0f) ((VEC *)0x0c175f84)->y = r->h + 5.0f;
        if (r->h < ((VEC *)0x0c175f80)->z - 100.0f) ((TWO *)0x0c175f7c)->b.x = r->h + 100.0f;
    } else D_0c175f80 = 1;
    FUN_0c018b22((VEC *)&D_0c175f84, 2);
    p = D_0c0a33cc;
    p.y += 5.0f;
    if (D_0c175fa4 & 2) p.z += 50.0f;
    FUN_0c072230(&p, &p);
    camSetTarget(&p, 2);
    nlPopMatrix(1);
    D_0c175f9c += D_0c175fa0;
    if (D_0c175f9c < -0x1800 || D_0c175f9c > 0x1800) {
        if (D_0c175fa0 < 0) D_0c175fa0++;
        else if (D_0c175fa0 > 0) D_0c175fa0--;
    }
    FUN_0c018c96(0, 0, D_0c175f9c, 0);
    if (D_0c175fa4 & 1) {
        dist = (400.0f - dist) / 800.0f;
        if (dist < 0.0f) dist = 0.0f;
        D_0c175e9c = 27.0f + dist * 28.0f;
    } else D_0c175e9c = 43.0f;
}

void FUN_0c019384(void)
{
    VEC p;
    float t;

    p = D_0c1739b4->pos;
    p.y += 5.0f;
    if (D_0c175f80) {
        FUN_0c018b22(&D_0c175f74, 0);
        FUN_0c018c8a(0.3f, 0.3f);
        FUN_0c018b1c(1);
        FUN_0c02f698();
        D_0c175f80 = 0;
    }
    camSetTarget(&p, 2);
    t = (400.0f - FUN_0c018cfc()) / 800.0f;
    if (t < 0.0f) t = 0.0f;
    D_0c175e9c = 30.0f + t * 30.0f;
}

void SetAdvCamera(VEC *pos, int kind)
{
    if (kind < 0 || kind > 4) kind = 3;
    D_0c11c288 = kind;
    D_0c175f74 = *pos;
    FUN_0c018c96(0, 0, 0, 0);
    FUN_0c018b00(8);
    D_0c175f80 = 1;
}

void FUN_0c019446(void)
{
    D_0c097810[D_0c173d80 % 8]();
}

void FUN_0c019466(void)
{
    D_0c097830[D_0c173d80 % 8]();
}

void FUN_0c019486(void)
{
    VEC p, v;

    D_0c175fa8 = -1;
    D_0c175fac = 0;
    D_0c175fb0.x = -16.0f;
    D_0c175fb0.y = 1.0f;
    D_0c175fb0.z = 30.0f;
    D_0c175fc8.x = 0.2f;
    D_0c175fc8.y = -0.01f;
    D_0c175fc8.z = 0.0f;
    FUN_0c073360();
    FUN_0c073a60(&D_0c1739b4->pos);
    MultiRot4Vec(&D_0c1739b4->rot[0]);
    FUN_0c072230(&D_0c175fb0, &p);
    FUN_0c072290(&D_0c175fc8, &v);
    FUN_0c018b22(&p, 0);
    FUN_0c018c2a(0.0f, 1.0f);
    FUN_0c018c18(&v);
    D_0c175fbc.x = 0.0f;
    D_0c175fbc.y = 5.0f;
    D_0c175fbc.z = 0.0f;
    FUN_0c072230(&D_0c175fbc, &D_0c175fbc);
    camSetTarget(&D_0c175fbc, 0);
    FUN_0c018b1c(1);
    FUN_0c018b00(8);
    D_0c175e9c = 60.0f;
    nlPopMatrix(1);
}

void FUN_0c0195ec(void)
{
    VEC p, v;

    if (D_0c175fa8 == 4) return;
    FUN_0c073360();
    FUN_0c073a60(&D_0c1739b4->pos);
    MultiRot4Vec(D_0c1739b4->rot);
    if (D_0c175fa8 == 0) {
        nlAddVector(&D_0c175fb0, &D_0c175fc8);
        FUN_0c072230(&D_0c175fb0, &p);
        FUN_0c018b22(&p, 0);
        camSetTarget(&D_0c175fbc, 0);
    }
    if (--D_0c175fac < 0) {
        D_0c175fa8++;
        switch (D_0c175fa8) {
        case 0:
            D_0c175fac = 120;
            break;
        case 1:
            p.x = 0.0f;
            p.y = 15.0f;
            p.z = 10.0f;
            v.x = 0.5f;
            v.y = 0.3f;
            v.z = 0.3f;
            D_0c175fac = 40;
            break;
        case 2:
            p.x = -20.0f;
            p.y = 10.0f;
            p.z = 10.0f;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -0.4f;
            FUN_0c018c96(0xf800, D_0c1739b4->ay + 0xc000, 0, 0);
            FUN_0c018cd6(0, -21, 0);
            FUN_0c018ce0(0.0f, 1.05f);
            FUN_0c018b1c(0);
            D_0c175e9c = 70.0f;
            D_0c175fac = 70;
            break;
        case 3:
            p.x = 0.0f;
            p.y = 2.0f;
            p.z = -20.0f;
            v = D_0c0a33cc;
            FUN_0c018b00(0);
            FUN_0c072230(&p, &p);
            FUN_0c018b22(&p, 0);
            D_0c175fac = 10000;
            nlPopMatrix(1);
            D_0c175fa8++;
            return;
        }
        FUN_0c072230(&p, &p);
        FUN_0c072290(&v, &v);
        FUN_0c018b22(&p, 0);
        FUN_0c018c2a(0.0f, 1.0f);
        FUN_0c018c18(&v);
    }
    p.x = 0.0f;
    p.y = 5.0f;
    p.z = 0.0f;
    FUN_0c072230(&p, &p);
    camSetTarget(&p, 0);
    nlPopMatrix(1);
}

void FUN_0c0197f6(void)
{
    D_0c175fa8 = -1;
    D_0c175fac = 0;
    FUN_0c019916();
    FUN_0c018b00(8);
    FUN_0c018b1c(1);
    FUN_0c018b22(&D_0c175fb0, 0);
    camSetTarget(&D_0c175fbc, 0);
    D_0c175e9c = 60.0f;
}

void FUN_0c019898(void)
{
    int n;

    n = ++D_0c175fac;
    if (n < D_0cb1b954[0]) {
        FUN_0c019916();
        FUN_0c018b1c(1);
        FUN_0c018b22(&D_0c175fb0, 0);
        camSetTarget(&D_0c175fbc, 0);
    } else if (n == D_0cb1b954[0]) {
        FUN_0c018b1c(1);
        nlPushMatrix(D_0c1739b4->mat);
        FUN_0c072230(&D_0c097850, &D_0c175fb0);
        FUN_0c072230(&D_0c09785c, &D_0c175fbc);
        nlPopMatrix(1);
        FUN_0c018b22(&D_0c175fb0, 0);
        camSetTarget(&D_0c175fbc, 0);
        FUN_0c018b00(0);
    }
}

void FUN_0c019916(void)
{
    VEC *p;

    p = FUN_0c05d1b4(D_0c175fac, D_0cb1b954, 0);
    nlPushMatrix(D_0c1739b4->mat);
    nlRotateAY(0x8000);
    FUN_0c072230(p, &D_0c175fbc);
    p++;
    FUN_0c072230(p, &D_0c175fb0);
    nlPopMatrix(1);
}
