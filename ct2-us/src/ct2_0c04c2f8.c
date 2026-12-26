/* @unit 0C04C2F8-0C04D1FC -macsave=1 +res00 +asmfunc=FUN_0c04c5da,FUN_0c04ca94,FUN_0c04ce28 */
/* Not solved: FUN_0c04c5da (13 instructions off), FUN_0c04ca94 (5 off) and FUN_0c04ce28 (2 off): the build keeps Sega's instructions. */
/* Crazy Taxi 2 US 0C04C2F8-0C04D1FC: things that move in the city: an object on a timed course with a collision body, swinging and animated models, a rocket that takes off and falls back, and the two hands of a clock. */

typedef struct { float x, y, z; } VEC;
typedef struct { int x, y, z; } ANG;
typedef struct { char c[124]; VEC pos; } CAR;
typedef struct {                /* the object on the timed course */
    VEC pos;                    /* 00 */
    ANG ang;                    /* 0C */
    VEC vel;                    /* 18 */
    float turn;                 /* 24: added to ang[1] */
    float speed;                /* 28 */
    int time;                   /* 2C: frames */
} MOVER;
typedef struct {
    VEC pos;                    /* 00 */
    VEC vec;                    /* 0C */
    char pad18[4];              /* 18 */
    float speed;                /* 1C */
    int flag;                   /* 20 */
    char pad24[4];              /* 24 */
    VEC *axis;                  /* 28 */
    int i2c;                    /* 2C */
} COLLI;
typedef struct {                /* a model that swings */
    int model;                  /* -1 ends the list */
    int time;
    int ang;
    VEC pos;
} SWING;
typedef struct {                /* rocket */
    VEC pos;                    /* 00 */
    int ang[3];                 /* 0C */
    float power;                /* 18 */
    VEC vel;                    /* 1C */
    VEC acc;                    /* 28 */
    int turn[3];                /* 34: added to ang */
    int roll;                   /* 40 */
} ROCKET;

#define SET3(v, x, y, z) do { (v)[0] = x; (v)[1] = y; (v)[2] = z; } while (0)

extern CAR D_0c1739b4[];
extern VEC D_0c175e38;              /* camera */
extern int D_0c175e5c[];
extern int D_0c173d84;
extern int D_0c2abfb4;              /* frames */
extern int D_0c2abfc0;
extern int D_0c2abfc4;              /* area the car is in */
extern MOVER D_0c2ac0b8;
extern int D_0c2ac0e8;              /* collision body is set */
extern COLLI D_0c2ac0ec;
extern VEC D_0c2ac11c;              /* its axes */
extern VEC D_0c2ac134;
extern ROCKET D_0c2ac140[2];        /* only the second one flies */
extern int D_0c12f334;              /* sound is on */
extern int D_0c12f338;              /* frames of the flight, -1: set up */
extern int D_0c12f33c;              /* sound of the rocket is on */
extern int *D_0c12f23c[];
extern int *D_0c12f244[30];
extern int *D_0c12f2bc[30];
extern SWING D_0c10a6c4[];
extern VEC D_0c10a79c[];            /* where the first model stands, and how many */
extern int D_0c10a7b4;
extern VEC D_0c10a7b8[];            /* where the second model stands, and how many */
extern int D_0c10a7d0;
extern VEC D_0c10a7d4;            /* start of the course */
extern int D_0c10a7e0;
extern VEC D_0c10a7e4;
extern VEC D_0c10a7f0[2];
extern VEC D_0c10a808;
extern VEC D_0c10a814;
extern VEC D_0c10a820;
extern VEC D_0c10a82c;
extern int D_0c3a3510[];
extern int D_0c3bc9f0[];
extern int D_0c5c0868[];
extern int D_0c625cd0[];
extern int D_0c62b678[];
extern int D_0c62bb80[];
extern int D_0c632008[];
extern int D_0c633798[];

void GetRotVec4Ang(VEC *v, int x, int y, int z);
void SetColliObj(COLLI *c, int kind);
void FUN_0c026bd6(VEC *v);
void FUN_0c058ca6(int no, int a);           /* Sound_Request */
void FUN_0c05a356(int *obj);
float FUN_0c072140(int ang);                /* sine */
float FUN_0c072148(int ang);                /* cosine */
void FUN_0c072230(VEC *in, VEC *out);       /* nlCalcPoint */
void FUN_0c072290(VEC *in, VEC *out);       /* nlCalcVector */
void FUN_0c072b60(int *m);
void FUN_0c073360(void);                    /* nlPushUnitMatrix */
void FUN_0c073a30(float x, float y, float z);   /* nlTranslate */
void FUN_0c073a60(VEC *v);                  /* nlTranslateV */
void FUN_0c073c40(VEC *out, VEC *in, float s);  /* nlScaleVector */
float FUN_0c073c60(VEC *v);                 /* nlScalor */
float FUN_0c073c80(VEC *v);                 /* nlScalor2 */
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlAddVector(VEC *a, VEC *b);
void nlPushMatrix(int a);
void nlPopMatrix(int n);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlObjPut(int *obj);
void nlObjPutUseViewMatrix(int *obj);
void nlObjPutCheapEnvMap(int *obj);
void nlObjPutSetLightDirectionV(VEC *v);

void FUN_0c04c5da(void);
void FUN_0c04ca94(void);
void FUN_0c04cba6(void);
void FUN_0c04cbf8(void);
void FUN_0c04cde4(void);
void FUN_0c04ce28(void);
void FUN_0c04d28a(void);

/* A model at a fixed place, drawn when the car is within 2500 */
void FUN_0c04c544(void)
{
    CAR *car = D_0c1739b4;
    VEC pos, v;

    pos.x = -5304.0f;
    pos.y = 30.0f;
    pos.z = -1482.0f;
    nlSubVector3op(&v, &pos, &car->pos);
    if (FUN_0c073c80(&v) < 6250000.0f) {
        nlPushMatrix(0);
        FUN_0c073a60(&pos);
        nlRotateAY(0x1000);
        nlObjPutUseViewMatrix(D_0c3bc9f0);
        nlPopMatrix(1);
    }
}

void FUN_0c04c5b0(void)
{
    D_0c2ac0e8 = 0;
    D_0c12f334 = 0;
}

/* Every frame */
void FUN_0c04c5bc(void)
{
    FUN_0c04c5da();
    FUN_0c04ca94();
    FUN_0c04cba6();
    FUN_0c04cbf8();
    FUN_0c04cde4();
    FUN_0c04ce28();
    FUN_0c04d28a();
}

/* The object on the timed course: starts again when it is over and nobody is near */
void FUN_0c04c5da(void)
{
    MOVER *p = &D_0c2ac0b8;
    VEC v;
    int near;
    VEC *pos;
    ANG *a, *b;
    int *turn;
    int area;

    nlSubVector3op(&v, &D_0c1739b4[0].pos, &p->pos);
    v.y = 0.0f;
    if (FUN_0c073c80(&v) > 36000000.0f) {
        near = 0;
    } else if (FUN_0c073c80(&v) > 16000000.0f) {
        near = 1;
    } else {
        near = 2;
    }
    pos = &D_0c10a7d4;
    turn = &D_0c10a7e0;
    if (near == 0 && D_0c2ac0b8.time > 10800) {
        nlSubVector3op(&v, &D_0c1739b4[0].pos, &D_0c10a7d4);
        v.y = 0.0f;
        if (FUN_0c073c80(&v) > 36000000.0f) {
            p->pos = *pos;
            p->ang.x = 0;
            p->ang.y = *turn;
            p->ang.z = 0;
            p->vel = D_0c10a7e4;
            p->turn = 0.0f;
            p->speed = 0.0f;
            p->time = 0;
        }
    }
    if (p->time > 3600 && p->time < 3900) {
        p->vel.x -= 0.002f;
    }
    if (p->time > 3660 && p->time < 4200) {
        p->vel.z += 0.001f;
    }
    if (p->time > 3720 && p->time < 3840) {
        p->turn -= 0.08f;
    }
    if (p->time > 3840 && p->time < 4500) {
        p->turn -= 0.13f;
    }
    if (p->time > 4500 && p->time < 4800) {
        p->vel.z += 0.004f;
    }
    if (p->time > 4800) {
        p->vel.z += 0.009f;
    }
    if (p->time > 6300 && p->time < 7200) {
        p->turn += 0.13f;
    }
    if (p->time > 7680 && p->time < 8700) {
        p->turn -= 0.13f;
    }
    p->turn *= 0.99f;
    FUN_0c073c40(&p->vel, &p->vel, 0.99f);
    p->speed = FUN_0c073c60(&p->vel);
    p->ang.y += p->turn;
    FUN_0c073360();
    nlRotateAY(p->ang.y);
    FUN_0c072230(&p->vel, &v);
    nlAddVector(&p->pos, &v);
    nlPopMatrix(1);
    p->ang.x = FUN_0c072140(D_0c2abfb4 % 500 / 500.0f * 65535.0f) * 32.0f;
    p->ang.z = FUN_0c072140((D_0c2abfb4 + 87) % 520 / 520.0f * 65535.0f) * 96.0f;
    p->pos.y = FUN_0c072140((D_0c2abfb4 + 54) % 510 / 510.0f * 65535.0f) * 1.0f + -40.0f;
    p->time++;
    if (near > 0) {
        area = D_0c2abfc4;
        if ((area >= 79 && area <= 99) || (area >= 208 && area <= 214)) {
            nlPushMatrix(0);
            FUN_0c073a60(&p->pos);
            nlRotateAY(p->ang.y);
            nlRotateAX(p->ang.x);
            nlRotateAZ(p->ang.z);
            nlObjPutUseViewMatrix(D_0c3a3510);
            nlPopMatrix(1);
            if (p->time > 1800 && p->time % 1000 == 0) {
                FUN_0c058ca6(0x508a9, 0);
            }
        }
    }
    if (D_0c2ac0e8 == 0) {
        p->pos = *pos;
        p->ang.x = 0;
        p->ang.y = *turn;
        p->ang.z = 0;
        p->vel = D_0c10a7e4;
        p->turn = 0.0f;
        p->speed = 0.0f;
        p->time = 0;
        D_0c2ac0ec.pos = p->pos;
        D_0c2ac0ec.axis = &D_0c2ac11c;
        D_0c2ac0ec.vec = D_0c10a7e4;
        a = &p->ang;
        GetRotVec4Ang(&D_0c2ac11c, a->x, a->y, a->z);
        D_0c2ac0ec.i2c = 0;
        SetColliObj(&D_0c2ac0ec, 19);
        D_0c2ac0e8 = 1;
    }
    D_0c2ac0ec.pos = p->pos;
    D_0c2ac0ec.axis = &D_0c2ac11c;
    D_0c2ac0ec.vec = D_0c10a7e4;
    D_0c2ac134 = D_0c10a7e4;
    b = &p->ang;
    GetRotVec4Ang(&D_0c2ac11c, b->x, b->y, b->z);
}

/* Models that swing up and down */
void FUN_0c04ca94(void)
{
    VEC v;
    int i;
    float s;

    nlSubVector3op(&v, &D_0c175e38, &D_0c10a814);
    v.y = 0.0f;
    if (FUN_0c073c80(&v) > 12960000.0f) return;
    for (i = 0; D_0c10a6c4[i].model != -1; i++) {
        nlPushMatrix(0);
        FUN_0c073a60(&D_0c10a6c4[i].pos);
        nlRotateAY(D_0c10a6c4[i].ang);
        s = FUN_0c072140((D_0c2abfb4 + D_0c10a6c4[i].time) % 70 / 70.0f * 65535.0f);
        FUN_0c072148((D_0c2abfb4 + D_0c10a6c4[i].time) % 70 / 70.0f * 65535.0f);
        FUN_0c073a30(0.0f, s * 0.5f, 0.0f);
        nlRotateAX(s * 128.0f);
        nlRotateAZ(s * 208.0f);
        nlObjPutUseViewMatrix(D_0c12f23c[D_0c10a6c4[i].model]);
        nlPopMatrix(1);
    }
}

/* A model that turns */
void FUN_0c04cba6(void)
{
    VEC v;

    nlSubVector3op(&v, &D_0c175e38, &D_0c10a820);
    v.y = 0.0f;
    if (FUN_0c073c80(&v) > 25000000.0f) return;
    nlPushMatrix(0);
    FUN_0c073a60(&D_0c10a820);
    nlRotateAY((unsigned short)(D_0c2abfb4 * 2));
    FUN_0c05a356(D_0c5c0868);
    nlPopMatrix(1);
}

/* Two animated models of 30 pictures; the first has a sound */
void FUN_0c04cbf8(void)
{
    int i;
    int near = 0;
    VEC v;

    for (i = 0; i < D_0c10a7b4; i++) {
        nlSubVector3op(&v, &D_0c175e38, &D_0c10a79c[i]);
        v.y = 0.0f;
        if (FUN_0c073c80(&v) < 1000000.0f && D_0c2abfc0 == 0) {
            near = 1;
            if (D_0c12f334 == 0) {
                FUN_0c058ca6(0x506a9, 0);
                D_0c12f334 = 1;
            }
        }
        if (FUN_0c073c80(&v) < 9000000.0f && D_0c2abfc0 == 0) {
            nlPushMatrix(0);
            FUN_0c073a60(&D_0c10a79c[i]);
            nlObjPutUseViewMatrix(D_0c12f244[(D_0c2abfb4 >> 1) % 30]);
            nlPopMatrix(1);
        }
    }
    for (i = 0; i < D_0c10a7d0; i++) {
        nlSubVector3op(&v, &D_0c175e38, &D_0c10a7b8[i]);
        v.y = 0.0f;
        if (FUN_0c073c80(&v) < 9000000.0f && D_0c2abfc0 == 0) {
            nlPushMatrix(0);
            FUN_0c073a60(&D_0c10a7b8[i]);
            nlObjPutUseViewMatrix(D_0c12f2bc[(D_0c2abfb4 >> 1) % 30]);
            nlPopMatrix(1);
        }
    }
    if (near == 0 && D_0c12f334 == 1) {
        FUN_0c058ca6(0x606a9, 0);
        D_0c12f334 = 0;
    }
}

/* A model with a reflection */
void FUN_0c04cde4(void)
{
    VEC v;

    FUN_0c073360();
    FUN_0c072b60(D_0c175e5c);
    FUN_0c026bd6(&v);
    FUN_0c072290(&v, &v);
    nlObjPutSetLightDirectionV(&v);
    nlObjPutCheapEnvMap(D_0c625cd0);
    nlObjPut(D_0c625cd0);
    nlPopMatrix(1);
}

/* The rocket: thrust, course by frame number, fall, bounce at the ground */
void FUN_0c04ce28(void)
{
    VEC v;
    ROCKET *p, *r;
    VEC *start;

    nlSubVector3op(&v, &D_0c175e38, &D_0c10a808);
    v.y = 0.0f;
    if (FUN_0c073c80(&v) > 16000000.0f || D_0c2abfc0 != 0) {
        D_0c12f338 = -1;
        if (D_0c12f33c != 0) {
            FUN_0c058ca6(0x108a9, 0);
        }
        D_0c12f33c = 0;
        return;
    }
    if (D_0c12f338 == -1) {
        start = D_0c10a7f0;
        for (p = D_0c2ac140; p < &D_0c2ac140[2]; p++) {
            p->pos = *start++;
            SET3(p->ang, 0, 0x4000, 0);
            p->power = 0.0f;
            p->acc.x = 0.0f;
            p->vel.x = 0.0f;
            p->vel.y = 0.0f;
            p->vel.z = 0.0f;
            p->acc.y = 0.0f;
            p->acc.z = 0.0f;
            p->turn[0] = 0;
            p->turn[1] = 0;
            p->turn[2] = 0;
            p->roll = 0x2000;
        }
    }
    nlSubVector3op(&v, &D_0c175e38, &D_0c2ac140[1].pos);
    if (FUN_0c073c80(&v) > 7840000.0f || D_0c2abfc0 != 0) {
        if (D_0c12f33c != 0) {
            FUN_0c058ca6(0x108a9, 0);
        }
        D_0c12f33c = 0;
    } else {
        if (D_0c12f33c == 0) {
            FUN_0c058ca6(0x8a9, 0);
        }
        D_0c12f33c = 1;
    }
    if (D_0c12f338 < 500) {
        D_0c2ac140[1].power += 0.00022222222f;
        if (D_0c2ac140[1].power > 0.05f) D_0c2ac140[1].power = 0.05f;
    }
    if (D_0c12f338 > 500 && D_0c12f338 < 560) {
        D_0c2ac140[1].turn[0] += 2;
    }
    if (D_0c12f338 > 560 && D_0c12f338 < 620) {
        D_0c2ac140[1].turn[0] -= 2;
    }
    if (D_0c12f338 > 600 && D_0c12f338 < 680) {
        D_0c2ac140[1].turn[1] -= 3;
    }
    if (D_0c12f338 > 740 && D_0c12f338 < 820) {
        D_0c2ac140[1].turn[1] += 3;
    }
    if (D_0c12f338 > 1000) {
        D_0c2ac140[1].power += 0.00022222222f;
    }
    if (D_0c12f338 > 1100 && D_0c12f338 < 1160) {
        D_0c2ac140[1].turn[1] -= 2;
    }
    if (D_0c12f338 > 1160 && D_0c12f338 < 1220) {
        D_0c2ac140[1].turn[1] += 2;
    }
    if (D_0c12f338 > 1000 && D_0c12f338 < 1030) {
        D_0c2ac140[1].turn[0] -= 2;
    }
    if (D_0c12f338 > 1030 && D_0c12f338 < 1060) {
        D_0c2ac140[1].turn[0] += 2;
    }
    r = &D_0c2ac140[1];
    FUN_0c073360();
    v = D_0c10a82c;
    v.y = r->power;
    nlRotateAY(r->ang[1]);
    nlRotateAX(r->ang[0]);
    nlRotateAZ(r->ang[2]);
    FUN_0c072290(&v, &r->acc);
    nlPopMatrix(1);
    if (r->pos.y < 500.0f) {
        D_0c2ac140[1].acc.y *= (500.0f - D_0c2ac140[1].pos.y) / 500.0f;
    } else {
        D_0c2ac140[1].acc.y = 0.0f;
    }
    nlAddVector(&D_0c2ac140[1].vel, &D_0c2ac140[1].acc);
    D_0c2ac140[1].vel.y -= 0.027222222f;
    FUN_0c073c40(&D_0c2ac140[1].vel, &D_0c2ac140[1].vel, 0.99f);
    nlAddVector(&D_0c2ac140[1].pos, &D_0c2ac140[1].vel);
    if (D_0c2ac140[1].pos.y < 18.0f) {
        D_0c2ac140[1].pos.y = 36.0f - D_0c2ac140[1].pos.y;
        D_0c2ac140[1].acc.y *= -0.6f;
    }
    D_0c2ac140[1].ang[0] += D_0c2ac140[1].turn[0];
    D_0c2ac140[1].ang[1] += D_0c2ac140[1].turn[1];
    D_0c2ac140[1].ang[2] += D_0c2ac140[1].turn[2];
    if (D_0c2ac140[1].power * 57344.0f > 7680.0f) {
        r->roll += 7424;
    } else {
        r->roll += r->power * 57344.0f;
    }
    nlPushMatrix(0);
    FUN_0c073a60(&r->pos);
    FUN_0c073a30(0.0f, 10.0f, 0.0f);
    nlRotateAY(r->ang[1]);
    nlRotateAX(D_0c2ac140[1].ang[0]);
    nlRotateAZ(D_0c2ac140[1].ang[2]);
    nlObjPutUseViewMatrix(D_0c632008);
    nlRotateAY(D_0c2ac140[1].roll);
    nlObjPutUseViewMatrix(D_0c633798);
    nlPopMatrix(1);
    D_0c12f338++;
}

/* The hands of a clock: hours, then minutes */
void FUN_0c04d28a(void)
{
    int start;
    float t;

    if (D_0c173d84 == 1) {
        start = 0x13c680;
    } else {
        start = 0x4f1a0;
    }
    nlPushMatrix(0);
    FUN_0c073a30(-1381.28f, 86.0f, 28.7124f);
    nlRotateAY(0x2000);
    t = (unsigned int)(D_0c2abfb4 + start) % 2592000;
    t /= 2592000.0f;
    nlRotateAZ((unsigned int)((1.0f - t) * 65535.0f));
    nlObjPutUseViewMatrix(D_0c62bb80);
    nlPopMatrix(1);
    nlPushMatrix(0);
    FUN_0c073a30(-1381.53f, 86.0f, 28.4648f);
    nlRotateAY(0x2000);
    t = (unsigned int)(D_0c2abfb4 + start) % 216000;
    t /= 216000.0f;
    nlRotateAZ((unsigned int)((1.0f - t) * 65535.0f));
    nlObjPutUseViewMatrix(D_0c62b678);
    nlPopMatrix(1);
}

void FUN_0c04d3f8(void)
{
}
