/* @unit 0C06008C-0C061934 -macsave=1 +res00 +asmfunc=FUN_0c05fdfc:0C06065C */
/* FUN_0c05fdfc is not solved yet (4 instructions off, at the start of its loop over the wheels): the build keeps Sega's instructions. */
/* The cab driver: how he is drawn, how he sways with the cab, what he looks at, the calls that give him his next act, and his
   motion while idle, at the wheel, and while customers board: he turns his head to them and follows them. */

typedef struct { float x, y, z; } VEC3;
typedef struct { float m[16]; } MTX;

struct PARTY;

/* the part that every person has: the motion that plays */
typedef struct {
    int    *motion;         /* 0x00 its first word is the number of frames */
    float   frame;          /* 0x04 */
    float   speed;          /* 0x08 */
    int     loop;           /* 0x0c */
    int     id;             /* 0x10 */
    int    *prev;           /* 0x14 the motion before this one */
    float   last;           /* 0x18 */
    int     w1c[5];
    void  (*func)(void);    /* 0x30 */
    void  (*hook)(void);    /* 0x34 called while the joints are set */
    int     w38;
    unsigned int a0:1, a1:1, a2:1, end:1, a4:28;        /* 0x3c */
} PLAY;

/* a customer (0x100 bytes) */
typedef struct {
    PLAY    play;
    MTX     mat;            /* 0x40, row 3 (0x70) is the position */
    int     state;          /* 0x80 */
    int     w84[30];
    unsigned int b0:1, b1:1, look:1, b3:1, b4:1, b5:1, b6:1, b7:1;      /* 0xfc */
    unsigned int mo_on:1, b9:1, b10:1, b11:1, b12:1, b13:1, right:1, b15:1;
    unsigned int mo_ent:1, b17:15;
} MAN;

/* a group of customers */
typedef struct PARTY {
    MAN    *man;
    int     num;            /* 0x04 */
    int     n08;
    int     step;           /* 0x0c */
    int     result;         /* 0x10 */
    int     mood;           /* 0x14 */
    int     w18[18];
    unsigned int f0:1, f1:1, f2:1, f3:1, f4:28;         /* 0x60 */
} PARTY;

/* the driver */
typedef struct {
    PLAY    play;
    MTX     mat;            /* 0x40 */
    int     act;            /* 0x80 what he does */
    int     state;          /* 0x84 */
    PARTY  *party;          /* 0x88 the customers */
    int     talk;           /* 0x8c how hard the cab shakes him, -1 not at all */
    int     count;          /* 0x90 frames the cab has been fast or slow enough for another motion */
    union {
        int  no;            /* which customer or motion */
        int *motion;
    } sel;                  /* 0x94 */
    int    *next;           /* 0x98 the motion that follows */
    int     mood;           /* 0x9c */
} DRIVER;

typedef struct { int w00[23]; VEC3 acc; int w68[7]; } WHEEL;

typedef struct {
    int     w00[8];
    int     flags;          /* 0x20 what the cab does now */
    int     w24[21];
    int   **model;          /* 0x78 */
    VEC3    pos;            /* 0x7c */
    int     w88[12];
    MTX     mat;            /* 0xb8 */
    int     wf8[8];
    short   steer;          /* 0x118 */
    short   s11a;
    int     w11c[2];
    int     back;           /* 0x124 */
    int     w128[14];
    float   speed;          /* 0x160 */
    int     w164[16];
    WHEEL   wheel[4];       /* 0x1a4 */
} CAR;

/* the joints of the person who is drawn now */
typedef struct { MTX root, joint; } BODY;

/* result of the ground check */
typedef struct {
    VEC3    pos;
    VEC3    normal;         /* 0x0c */
    int     n18;
    int     n1c;            /* 0x1c -1: no ground here */
} GROUND;

/* the driver's body on a spring */
typedef struct {
    VEC3    push[3];        /* 0x00 how the wheels move now and in the two frames before */
    VEC3    lean[2];        /* 0x24 follows the change of push */
    VEC3    step;           /* 0x3c */
} SWAY;

typedef struct { VEC3 v[24]; } SEATS;
typedef struct { void (*f[15])(void); } ACTS;
typedef struct { void (*f[2])(void); } RIDES;

#define VMAT(mtx, r)  ((VEC3 *)((mtx).m + (r) * 4))

extern CAR    D_0c1739b4[];
extern DRIVER D_0c2b7e7c;
extern VEC3   D_0c2b7f1c;
extern VEC3   D_0c2b7f28;
extern float  D_0c2b7f34;
extern float  D_0c2b7f38;
extern SWAY   D_0c2b7f3c;
extern VEC3   D_0c2b7f84[35];
extern int    D_0c1390c0;
extern int    D_0c1390c4;
extern int    D_0c1390c8;
extern int    D_0c173d80;
extern int    D_0c2aa3f4;
extern int    D_0c1ea820;
extern int    D_0c1eadb0;
extern VEC3   D_0c10ccac;
extern VEC3   D_0c10ccd0;
extern VEC3   D_0c10cce8;
extern int    D_0c10d99c[];
extern SEATS  D_0c10d9fc;
extern ACTS   D_0c10db1c;
extern RIDES  D_0c10db58;
extern int    D_0c4f4988[];

#define DRIVER_PLAY ((PLAY *)&D_0c2b7e7c)

extern float _builtin_fabsf(float);
extern void  FUN_0c026bd6(VEC3 *);
extern GROUND *FUN_0c029b12(VEC3 *, float);
extern void  FUN_0c040bec(int, int);
extern void  FUN_0c05b3d4(void *, int);
extern void  FUN_0c05b596(VEC3 *, VEC3 *, VEC3 *);
extern void  FUN_0c05b77e(VEC3 *, VEC3 *, float, VEC3 *);
extern BODY *FUN_0c05f42e(void);
extern void  FUN_0c05f44c(PLAY *, int);
extern void  FUN_0c05f4c8(PLAY *);
extern int   FUN_0c061bae(void);
extern void  FUN_0c069e78(int);
extern void  FUN_0c06e700(VEC3 *, VEC3 *, float);
extern int   FUN_0c070730(float);
extern void  FUN_0c072230(VEC3 *, VEC3 *);
extern void  FUN_0c072600(VEC3 *);
extern void  FUN_0c073360(void);
extern void  FUN_0c073a30(float, float, float);
extern void  FUN_0c073a40(VEC3 *);
extern void  FUN_0c073a60(VEC3 *);
extern float FUN_0c073b40(VEC3 *, VEC3 *);
extern void  FUN_0c073c40(VEC3 *, VEC3 *, float);
extern float FUN_0c073c60(VEC3 *);
extern void  FUN_0c073e10(VEC3 *);
extern void  nlAddVector(VEC3 *, VEC3 *);
extern void  nlAddVector3op(VEC3 *, VEC3 *, VEC3 *);
extern void  nlSubVector3op(VEC3 *, VEC3 *, VEC3 *);
extern float nlUnitVectorsd(VEC3 *, VEC3 *);
extern void  nlRotateV(VEC3 *, VEC3 *);
extern void  nlPushMatrix(MTX *);
extern void  nlPopMatrix(int);
extern void  nlMultiMatrix(MTX *);
extern void  nlGetMatrix(MTX *);
extern void  nlQuickInvertMatrix(void);
extern void  nlRotateAX(int);
extern void  nlRotateAY(int);
extern void  nlObjPutUseViewMatrix(int *);

void FUN_0c05fc5c(void);

typedef struct { int *m[2]; } MOTION2;

extern int    D_0c1eae10;
extern int    D_0c2b8128[];
extern VEC3   D_0c175e38;
extern int    D_0c10d97c[], D_0c10d98c[];
extern int    D_0c10db60[];
extern MOTION2 D_0c10db70;
extern int   *D_0c10db78[];
extern void (*D_0c10db98[])(PARTY *);
extern int   *D_0c10dbc4[];
extern void (*D_0c10dc04[])(void);
extern void (*D_0c10dc10[])(void);
extern void (*D_0c10dc18[])(void);
extern int   *D_0c10dc20[];
extern int  **D_0c1390cc[];
extern float  D_0c1390d4;
extern int D_0c880000[], D_0c880818[], D_0c8819d4[], D_0c8847d8[], D_0c8c0734[], D_0c8c0e98[];
extern int D_0c8c15d4[], D_0c8c1e8c[], D_0c8c271c[], D_0c8c3240[], D_0c8ca2ec[], D_0c8cacf8[], D_0c93ed88[];
extern void *set_event(int, void (*)(int));
extern void  nlCloseEvent(int);
extern float nlLength(VEC3 *, VEC3 *);
extern void  FUN_0c05f470(PLAY *, int *, float, float);
extern void  FUN_0c05f6f8(PLAY *, int *, int *);
extern void  FUN_0c05f6fe(PLAY *);
extern int   FUN_0c062258(PARTY *);
extern void  FUN_0c06a0c0(void);
extern void  FUN_0c06a14e(void);
extern void  FUN_0c06aae4(int, int, int);
extern void  FUN_0c06ccdc(void);
extern int  *FUN_0c06cd00(void);
void  FUN_0c05f98c(void);
float FUN_0c05fcf2(void);
float FUN_0c05fd2a(void);
int   FUN_0c05ff5c(VEC3 *pos);
int   FUN_0c060006(VEC3 *pos);
void  FUN_0c06017e(void);
void  FUN_0c060564(void);
void  FUN_0c0605e2(void);
void  FUN_0c0605f2(int ev);

void FUN_0c05f98c(void)
{
    nlPushMatrix(&D_0c1739b4->mat);
    nlMultiMatrix(&D_0c2b7e7c.mat);
    FUN_0c05f4c8(DRIVER_PLAY);
    nlPopMatrix(1);
}

void FUN_0c05f9b0(float frame)
{
    CAR *car = D_0c1739b4;
    int ang = (int)(frame * 360.0f / 60.0f * 65536.0f / 360.0f + 0.5f) & 0xffff;

    nlPushMatrix(&car->mat);
    FUN_0c073a30(0.0f, 2.8276f, 6.0833f);
    nlRotateAX(ang);
    nlObjPutUseViewMatrix(car->model[8]);
    FUN_0c073a30(2.3f, 1.43f, 0.0f);
    nlPushMatrix(0);
    nlRotateAX(-ang);
    nlObjPutUseViewMatrix(car->model[9]);
    nlPopMatrix(1);
    FUN_0c073a30(-4.6f, -2.86f, 0.0f);
    nlRotateAX(-ang);
    nlObjPutUseViewMatrix(car->model[10]);
    nlPopMatrix(1);
}

void FUN_0c05fab8(float back, float front)
{
    CAR *car = D_0c1739b4;
    MTX mat;
    VEC3 pos, d, dir;
    GROUND *g;
    float len;

    nlPushMatrix(&car->mat);
    nlMultiMatrix(&D_0c2b7e7c.mat);
    nlPushMatrix(0);
    FUN_0c073a30(0.0f, 7.8f, -2.8562f);
    FUN_0c072600(&D_0c2b7f28);
    nlPopMatrix(1);
    nlGetMatrix(&mat);
    pos = *VMAT(mat, 3);
    g = FUN_0c029b12(&pos, 5.0f);
    if (g->n1c != -1) pos = g->pos;
    nlSubVector3op(&d, VMAT(mat, 3), &pos);
    len = nlUnitVectorsd(&d, &dir);
    if (len > 8.0f) FUN_0c073c40(&d, &dir, 8.0f);
    FUN_0c073a40(&d);
    DRIVER_PLAY->hook = FUN_0c05fc5c;
    D_0c2b7f34 = back;
    D_0c2b7f38 = front;
    FUN_0c05f4c8(DRIVER_PLAY);
    if (g->n1c != -1) {
        FUN_0c026bd6(&dir);
        FUN_0c073360();
        FUN_0c073a60(&g->pos);
        nlRotateV(&D_0c10ccd0, &g->normal);
        FUN_0c05b596(&dir, &g->pos, &g->normal);
        nlObjPutUseViewMatrix(D_0c4f4988);
        nlPopMatrix(1);
    }
    nlPopMatrix(1);
}

void FUN_0c05fc5c(void)
{
    VEC3 v;
    float t;
    BODY *m = FUN_0c05f42e();

    nlPushMatrix(0);
    nlQuickInvertMatrix();
    FUN_0c072230(&D_0c2b7f28, &v);
    FUN_0c06e700(&v, &D_0c10cce8, 0.7f);
    t = 1.0f - D_0c2b7f34;
    m->joint.m[0] = v.y * D_0c2b7f34 + m->joint.m[0] * t;
    m->joint.m[1] = v.z * D_0c2b7f34 + m->joint.m[1] * t;
    t = 1.0f - D_0c2b7f38;
    m->joint.m[9] = v.y * D_0c2b7f38 + m->joint.m[9] * t;
    m->joint.m[10] = v.z * D_0c2b7f38 + m->joint.m[10] * t;
    nlPopMatrix(1);
}

float FUN_0c05fcf2(void)
{
    float f = 20.0f;

    f = -(D_0c1739b4->steer * f / 4352.0f) + f;
    if (f > 38.9f) {
        f = 38.9f;
    } else if (f < 0.1f) {
        f = 0.1f;
    }
    return f;
}

float FUN_0c05fd2a(void)
{
    float f = 30.0f;

    f = -(D_0c1739b4->steer * f / 4352.0f) + f;
    if (f > 58.9f) {
        f = 58.9f;
    } else if (f < 0.1f) {
        f = 0.1f;
    }
    return f;
}

void FUN_0c05fdac(void)
{
    FUN_0c05b3d4(&D_0c2b7f3c, sizeof(SWAY));
    FUN_0c05b3d4(D_0c2b7f84, sizeof(D_0c2b7f84));
    D_0c2b7f1c = D_0c10ccac;
    D_0c1390c0 = 0;
    D_0c1390c4 = 0;
}

void FUN_0c05fdfc(void)
{
    SWAY *s = &D_0c2b7f3c;
    VEC3 *push = s->push;
    VEC3 *lean = s->lean;
    VEC3 *step = &s->step;
    CAR *car;
    VEC3 v, d;
    VEC3 *p;
    int i;

    if (D_0c1390c0 == 0) {
        D_0c1390c4++;
        if (D_0c1390c4 > 16) D_0c1390c0 = 1;
    }
    push[2] = push[1];
    push[1] = push[0];
    push[0] = D_0c1739b4->wheel[0].acc;
    car = D_0c1739b4;
    for (i = 1; i < 4; i++) {
        VEC3 *a = &car->wheel[i].acc;
        nlAddVector(push, a);
    }
    FUN_0c073c40(push, push, 0.25f);
    lean[1] = lean[0];
    nlSubVector3op(&d, push, &push[1]);
    FUN_0c05b77e(lean, &d, 0.1f, lean);
    nlSubVector3op(step, lean, &lean[1]);
    p = D_0c2b7f84;
    *p = *push;
    p++;
    v = *lean;
    for (i = 0; i < 34; i++) {
        nlAddVector3op(p, p - 1, &v);
        nlAddVector(&v, step);
        p++;
    }
    D_0c2b7f1c = *step;
}

int FUN_0c05ff5c(VEC3 *target)
{
    CAR *car;
    VEC3 d, dir;
    float len;
    int ang;

    dir = *VMAT((car = D_0c1739b4)->mat, 2);
    dir.y = 0.0f;
    FUN_0c073e10(&dir);
    nlSubVector3op(&d, target, VMAT(car->mat, 3));
    d.y = 0.0f;
    len = FUN_0c073c60(&d);
    if (len < 0.001f) {
        d = dir;
    } else {
        FUN_0c073c40(&d, &d, 1.0f / len);
    }
    ang = FUN_0c070730(FUN_0c073b40(&d, &dir));
    if (FUN_0c073b40(&d, VMAT(D_0c1739b4->mat, 0)) < 0.0f) ang = -ang;
    return ang;
}

int FUN_0c060006(VEC3 *target)
{
    return (unsigned short)(FUN_0c05ff5c(target) + 0x1000) / 0x2000;
}

void FUN_0c060022(void)
{
    D_0c1390c8 = 0;
}

int FUN_0c06002a(void)
{
    int r = -1;
    float f;

    if (D_0c1390c8) {
        int v, kind;

        f = _builtin_fabsf(FUN_0c073b40(VMAT(D_0c1739b4->mat, 2), &D_0c2b7f1c));
        if ((v = D_0c1390c8, D_0c1390c8) & 0x800ffffe) {
            if (f > 0.75f) {
                r = 2;
            } else if (f > 0.5f) {
                r = 1;
            } else if (f > 0.2f) {
                r = 0;
            }
            if (v & 0xffffe) {
                kind = 8;
            } else {
                kind = 9;
            }
            FUN_0c040bec(kind, r);
        } else if (v & 0x3e00000) {
            if (v & 0x800000) {
                r = 1;
                FUN_0c040bec(10, 0);
            } else {
                r = 0;
                FUN_0c040bec(7, r);
            }
        }
    }
    D_0c1390c8 = D_0c1739b4->flags;
    return r;
}

void FUN_0c060104(void)
{
    SEATS seats;

    seats = D_0c10d9fc;
    FUN_0c05b3d4(&D_0c2b7e7c, sizeof(DRIVER));
    FUN_0c05f44c(DRIVER_PLAY, D_0c10d99c[D_0c173d80]);
    FUN_0c073360();
    FUN_0c073a60(&seats.v[D_0c173d80]);
    nlRotateAY(0x8000);
    nlGetMatrix(&D_0c2b7e7c.mat);
    nlPopMatrix(1);
    FUN_0c05fdac();
    FUN_0c060022();
}

/* 0C060870, 14 bytes: not in functions.txt */
#pragma inline(FUN_0c060170)
void FUN_0c060170(int act)
{
    D_0c2b7e7c.act = act;
    D_0c2b7e7c.state = 0;
}

void FUN_0c06017e(void)
{
    if (D_0c173d80 < 8) {
        FUN_0c060170(1);
    } else if (D_0c173d80 < 16) {
        FUN_0c060170(9);
    } else {
        FUN_0c060170(12);
    }
}

void FUN_0c060210(struct PARTY *g)
{
    if (g == 0 && D_0c2aa3f4 == 0) return;
    if (D_0c2aa3f4 && (D_0c2b7e7c.act == 4 || D_0c2b7e7c.act == 11 || D_0c2b7e7c.act == 14)) return;
    D_0c2b7e7c.party = g;
    if (D_0c173d80 < 8) {
        FUN_0c060170(4);
    } else if (D_0c173d80 < 16) {
        FUN_0c060170(11);
    } else {
        FUN_0c060170(14);
    }
}

void FUN_0c06027a(void)
{
    if (D_0c173d80 < 8) FUN_0c060170(5);
}

void FUN_0c060298(int voice, int motion, int mood)
{
    if (D_0c173d80 < 8) {
        FUN_0c060170(6);
        D_0c2b7e7c.sel.no = voice;
        D_0c2b7e7c.next = (int *)motion;
        D_0c2b7e7c.mood = mood;
    } else if (D_0c173d80 < 16) {
        FUN_0c060170(11);
    } else {
        FUN_0c060170(14);
    }
}

void FUN_0c0602f8(struct PARTY *g)
{
    if (D_0c2b7e7c.party == g) D_0c2b7e7c.party = 0;
}

void FUN_0c06030a(void)
{
    if (D_0c173d80 < 8) {
        FUN_0c060170(7);
    } else {
        D_0c2b7e7c.party = 0;
    }
}

void FUN_0c06032a(int kind)
{
    if (D_0c2aa3f4) return;
    if (D_0c173d80 < 8) {
        FUN_0c060170(3);
        D_0c2b7e7c.sel.no = kind;
    }
}

void FUN_0c060354(int kind)
{
    if (D_0c173d80 < 8) {
        FUN_0c060170(8);
        D_0c2b7e7c.sel.no = kind;
    }
}

void FUN_0c060384(void)
{
    void (*acts[15])(void);

    *(ACTS *)acts = D_0c10db1c;
    if (D_0c2b7e7c.act >= 0 && D_0c2b7e7c.act < 15) acts[D_0c2b7e7c.act]();
    FUN_0c05fdfc();
    D_0c2b7e7c.talk = FUN_0c06002a();
    if (D_0c2b7e7c.talk >= 0) FUN_0c069e78(D_0c2b7e7c.talk);
    if (D_0c1ea820 != 2 && (D_0c1eadb0 == 600 || D_0c1eadb0 == 300) && !FUN_0c061bae()) FUN_0c06032a(1);
    FUN_0c040bec(1, 0);
}

void FUN_0c06040a(void)
{
    void (*rides[2])(void);
    float t, x;

    *(RIDES *)rides = D_0c10db58;
    rides[D_0c2b7e7c.state]();
    if (D_0c173d80 < 8) {
        FUN_0c05f98c();
    } else if (D_0c173d80 < 16) {
        FUN_0c05f98c();
        FUN_0c05f9b0(0.0f);
    } else {
        x = DRIVER_PLAY->frame - *DRIVER_PLAY->motion + 45.0f;
        if (x > 0.0f) {
            t = x / 45.0f;
            if (t < 0.0f) {
                t = 0.0f;
            } else if (t > 1.0f) {
                t = 1.0f;
            }
        } else {
            t = 0.0f;
        }
        FUN_0c05fab8(t, t);
    }
}

void FUN_0c0604d0(void)
{
    FUN_0c05f6fe(DRIVER_PLAY);
    FUN_0c05f470(DRIVER_PLAY, FUN_0c06cd00(), 0.0f, 0.0f);
    DRIVER_PLAY->speed = 0.0f;
    DRIVER_PLAY->loop = 0;
    if (D_0c173d80 >= 0 && D_0c173d80 <= 3) {
        D_0c2b7e7c.count = D_0c10db60[D_0c173d80];
    } else {
        D_0c2b7e7c.count = D_0c1eae10 - *FUN_0c06cd00() - 90;
    }
    FUN_0c0605e2();
    D_0c2b7e7c.state++;
}

void FUN_0c060542(void)
{
    D_0c2b7e7c.count--;
    if (D_0c2b7e7c.count <= 0) {
        DRIVER_PLAY->speed = 1.0f;
        DRIVER_PLAY->func = FUN_0c060564;
    }
}

void FUN_0c060564(void)
{
    if (D_0c173d80 < 8) {
        FUN_0c05f470(DRIVER_PLAY, D_0c880000, 20.0f, 15.0f);
        FUN_0c06017e();
    } else if (D_0c173d80 < 16) {
        FUN_0c05f470(DRIVER_PLAY, D_0c8819d4, 0.0f, 0.0f);
        FUN_0c06017e();
    } else {
        FUN_0c05f470(DRIVER_PLAY, D_0c8847d8, 0.0f, 0.0f);
        FUN_0c06017e();
    }
}

void FUN_0c0605e2(void)
{
    void *e = set_event(20, FUN_0c0605f2);
}

void FUN_0c0605f2(int ev)
{
    if (!DRIVER_PLAY->a2 && (D_0c2b7e7c.act == 1 || D_0c2b7e7c.act == 9 || D_0c2b7e7c.act == 12)) {
        FUN_0c06ccdc();
        nlCloseEvent(ev);
    }
}

void FUN_0c060654(void)
{
    if (D_0c2b7e7c.state == 0) {
        FUN_0c05f6f8(DRIVER_PLAY, D_0c10d97c, D_0c10d98c);
        FUN_0c05f470(DRIVER_PLAY, D_0c880000, FUN_0c05fcf2(), 15.0f);
        DRIVER_PLAY->speed = 0.0f;
        D_0c2b7e7c.state++;
    }
    if (!DRIVER_PLAY->a2) {
        DRIVER_PLAY->frame = DRIVER_PLAY->frame + (FUN_0c05fcf2() - DRIVER_PLAY->frame) * 0.075f;
    }
    if (D_0c1739b4->back == 0 && D_0c1739b4->speed < 0.1f && !DRIVER_PLAY->a2) {
        FUN_0c060170(2);
    }
    FUN_0c05f98c();
}

void FUN_0c060728(void)
{
    if (D_0c2b7e7c.state == 0) {
        FUN_0c05f6f8(DRIVER_PLAY, D_0c10d97c, D_0c10d98c);
        FUN_0c05f470(DRIVER_PLAY, D_0c880818, FUN_0c05fd2a(), 15.0f);
        DRIVER_PLAY->speed = 0.0f;
        D_0c2b7e7c.state++;
    }
    if (!DRIVER_PLAY->a2) {
        DRIVER_PLAY->frame = DRIVER_PLAY->frame + (FUN_0c05fd2a() - DRIVER_PLAY->frame) * 0.075f;
    }
    if (D_0c1739b4->back && !DRIVER_PLAY->a2) {
        FUN_0c06017e();
    }
    FUN_0c05f98c();
}

void FUN_0c0607b2(void)
{
    MOTION2 motions;

    motions = D_0c10db70;
    if (D_0c2b7e7c.state == 0) {
        FUN_0c05f6fe(DRIVER_PLAY);
        FUN_0c05f470(DRIVER_PLAY, motions.m[D_0c2b7e7c.sel.no], 0.0f, 5.0f);
        DRIVER_PLAY->speed = 1.0f;
        DRIVER_PLAY->loop = 0;
        FUN_0c06a14e();
        D_0c2b7e7c.state++;
    }
    if (DRIVER_PLAY->end) {
        FUN_0c06017e();
    }
    FUN_0c05f98c();
}

void FUN_0c060868(void)
{
    if (D_0c2b7e7c.state >= 0 && D_0c2b7e7c.state < 11) {
        D_0c10db98[D_0c2b7e7c.state](D_0c2b7e7c.party);
    }
    FUN_0c05f98c();
}

void FUN_0c06088e(PARTY *g)
{
    if (g) {
        if (g->step == 3) {
            FUN_0c05f6f8(DRIVER_PLAY, D_0c10d97c, D_0c10d97c);
            if (FUN_0c062258(g)) {
                D_0c2b7e7c.state = 1;
            } else {
                D_0c2b7e7c.state = 7;
            }
            FUN_0c06aae4(g->man->play.id, g->f2 ? 2 : g->mood, g->num);
        }
    } else {
        FUN_0c05f6f8(DRIVER_PLAY, D_0c10d97c, D_0c10d97c);
        D_0c2b7e7c.state = 7;
    }
}

void FUN_0c060908(PARTY *g)
{
    int i;

    for (i = 0; i < 8; i++) {
        D_0c2b8128[i] = 0;
    }
    for (i = 0; i < g->num; i++) {
        D_0c2b8128[FUN_0c060006(VMAT(g->man[i].mat, 3))]++;
    }
    D_0c2b7e7c.count = 0;
    D_0c2b7e7c.sel.no = 0;
    D_0c2b7e7c.state++;
}

void FUN_0c060990(void)
{
    int k;

    do {
        k = (12 - D_0c2b7e7c.count) % 8;
        D_0c2b7e7c.count++;
        if (D_0c2b7e7c.count >= 8) break;
    } while (D_0c2b8128[k] == 0);
    if (D_0c2b7e7c.count <= 8 && D_0c2b8128[k] > 0) {
        if (D_0c2b7e7c.sel.no == 0) {
            FUN_0c05f470(DRIVER_PLAY, D_0c10db78[k], 0.0f, 0.0f);
            D_0c2b7e7c.sel.no++;
        } else {
            FUN_0c05f470(DRIVER_PLAY, D_0c10db78[k], 45.0f, 8.0f);
        }
        DRIVER_PLAY->speed = 1.25f;
        DRIVER_PLAY->loop = 0;
        D_0c2b7e7c.state++;
    } else {
        D_0c2b7e7c.state = 4;
    }
}

void FUN_0c060a4c(void)
{
    if (!DRIVER_PLAY->a2 && DRIVER_PLAY->frame >= 55.0f) {
        D_0c2b7e7c.state--;
    }
}

void FUN_0c060a74(void)
{
    if (DRIVER_PLAY->end) {
        D_0c2b7e7c.state++;
    }
}

void FUN_0c060ab8(PARTY *g)
{
    float d, max = 0.0f;
    int i, a, best = -1;

    for (i = 0; i < g->num; i++) {
        d = nlLength(&D_0c1739b4[0].pos, VMAT(g->man[i].mat, 3));
        if (d > max) {
            max = d;
            best = i;
        }
    }
    if (best >= 0) {
        a = FUN_0c05ff5c(VMAT(g->man[best].mat, 3));
        if (a > 0) {
            d = (float)(24912 - a) * 30.0f / 24912.0f;
            if (d < 0.0f) {
                d = 0.0f;
            }
        } else {
            d = (float)a * 30.0f / -21269.0f + 30.0f;
            if (d < 30.0f) {
                d = 30.0f;
            } else if (d >= 59.0f) {
                d = 59.0f;
            }
        }
        FUN_0c05f470(DRIVER_PLAY, D_0c93ed88, d, 10.0f);
        DRIVER_PLAY->speed = 0.0f;
        DRIVER_PLAY->loop = 0;
        D_0c2b7e7c.sel.no = best;
        D_0c2b7e7c.state++;
    } else {
        FUN_0c06017e();
    }
}

void FUN_0c060bcc(PARTY *g)
{
    int a;
    float f, x;
    int *m;

    if (!DRIVER_PLAY->a2) {
        a = FUN_0c05ff5c(VMAT(g->man[D_0c2b7e7c.sel.no].mat, 3));
        if (a > 0) {
            f = (float)(24912 - a) * 30.0f / 24912.0f;
            if (f < 0.0f) {
                f = 0.0f;
            }
        } else {
            f = (float)a * 30.0f / -21269.0f + 30.0f;
            if (f < 30.0f) {
                f = 30.0f;
            } else if (f >= 59.0f) {
                f = 59.0f;
            }
        }
        x = DRIVER_PLAY->frame + (f - DRIVER_PLAY->frame) * 0.1f;
        FUN_0c05f470(DRIVER_PLAY, D_0c93ed88, x, 5.0f);
        DRIVER_PLAY->speed = 0.0f;
        DRIVER_PLAY->loop = 0;
    }
    if ((g->step == 3 && g->man[D_0c2b7e7c.sel.no].state >= 4) || g->step > 3) {
        if (x < 30.0f) {
            m = D_0c8c15d4;
        } else {
            m = D_0c8c1e8c;
        }
        FUN_0c05f470(DRIVER_PLAY, m, 0.0f, 10.0f);
        DRIVER_PLAY->speed = 1.0f;
        DRIVER_PLAY->loop = 0;
        D_0c2b7e7c.state = 10;
    }
}

void FUN_0c060d00(PARTY *g)
{
    if (g) {
        FUN_0c05f470(DRIVER_PLAY, D_0c1390cc[g->mood][FUN_0c060006(VMAT(g->man->mat, 3))], 0.0f, 10.0f);
        DRIVER_PLAY->speed = 1.25f;
        DRIVER_PLAY->loop = 0;
        D_0c2b7e7c.state++;
    } else {
        FUN_0c05f470(DRIVER_PLAY, D_0c10dbc4[FUN_0c060006(&D_0c175e38)], 0.0f, 10.0f);
        DRIVER_PLAY->speed = 1.25f;
        DRIVER_PLAY->loop = 0;
        D_0c2b7e7c.state = 10;
    }
}

void FUN_0c060d86(PARTY *g)
{
    int a;
    int *m;
    float f;

    if (DRIVER_PLAY->end) {
        if (g) {
            if (g->step == 3 && g->man->state >= 3 && g->man->right) {
            }
            a = FUN_0c05ff5c(VMAT(g->man->mat, 3));
            if (a > 0) {
                m = D_0c8c0734;
                f = (float)(*D_0c8c0734 * a) / 15045.0f;
            } else {
                m = D_0c8c0e98;
                f = (float)-(*D_0c8c0e98 * a) / 11686.0f;
            }
            if (f < 0.0f) {
                f = 0.0f;
            } else if (f >= *m) {
                f = *m + -1.0f;
            }
            FUN_0c05f470(DRIVER_PLAY, m, f, 10.0f);
            DRIVER_PLAY->speed = 0.0f;
            DRIVER_PLAY->loop = 0;
            D_0c2b7e7c.state++;
        } else {
            FUN_0c06017e();
        }
    }
}

void FUN_0c060e82(PARTY *g)
{
    int a;
    int *m;
    float f, len;

    if (!DRIVER_PLAY->a2) {
        a = FUN_0c05ff5c(VMAT(g->man->mat, 3));
        if (DRIVER_PLAY->motion == D_0c8c0734) {
            len = 15045.0f;
        } else {
            len = 11686.0f;
        }
        f = (float)(*DRIVER_PLAY->motion * a) / len;
        if (f < 0.0f) {
            f = 0.0f;
        } else if (f >= *m) {       /* m is not set yet: the result is never used, the compare is in the original */
            f = *m + -1.0f;
        }
    }
    if ((g->step == 3 && g->man->state >= 4) || g->step > 3) {
        if (DRIVER_PLAY->motion == D_0c8c0734 || DRIVER_PLAY->prev == D_0c8c0734) {
            m = D_0c8c15d4;
        } else {
            m = D_0c8c1e8c;
        }
        FUN_0c05f470(DRIVER_PLAY, m, 0.0f, 0.0f);
        DRIVER_PLAY->speed = 1.0f;
        DRIVER_PLAY->loop = 0;
        D_0c2b7e7c.state++;
    }
}

void FUN_0c060f3a(void)
{
    if (DRIVER_PLAY->end) {
        FUN_0c06017e();
    }
}

void FUN_0c060f4e(void)
{
    if (D_0c2b7e7c.state == 0) {
        FUN_0c05f6f8(DRIVER_PLAY, D_0c10d98c, D_0c10d97c);
        FUN_0c05f470(DRIVER_PLAY, D_0c8c271c, 0.0f, 0.0f);
        DRIVER_PLAY->speed = 1.0f;
        DRIVER_PLAY->loop = 0;
        D_0c2b7e7c.state++;
    }
    if (DRIVER_PLAY->end) {
        FUN_0c06017e();
    }
    FUN_0c05f98c();
}

void FUN_0c060fa2(void)
{
    if (D_0c2b7e7c.state >= 0 && D_0c2b7e7c.state < 3) {
        D_0c10dc04[D_0c2b7e7c.state]();
    }
    FUN_0c05f98c();
}

void FUN_0c061004(void)
{
    FUN_0c05f6f8(DRIVER_PLAY, D_0c10d97c, D_0c10d97c);
    FUN_0c05f470(DRIVER_PLAY, D_0c2b7e7c.sel.motion, 0.0f, 15.0f);
    if (D_0c2b7e7c.sel.motion == D_0c8ca2ec || D_0c2b7e7c.sel.motion == D_0c8cacf8) {
        DRIVER_PLAY->speed = 1.8f;
    } else {
        DRIVER_PLAY->speed = D_0c1390d4;
    }
    DRIVER_PLAY->loop = 0;
    D_0c2b7e7c.state++;
}

void FUN_0c06105a(void)
{
    if (DRIVER_PLAY->end) {
        if (D_0c2b7e7c.next) {
            FUN_0c05f470(DRIVER_PLAY, D_0c2b7e7c.next, 15.0f, 15.0f);
            DRIVER_PLAY->speed = 1.0f;
            D_0c2b7e7c.state++;
        } else {
            FUN_0c06017e();
        }
    }
}

void FUN_0c0610a0(void)
{
    if (DRIVER_PLAY->end) {
        FUN_0c06017e();
    }
}

void FUN_0c0610b4(void)
{
    if (D_0c2b7e7c.state >= 0 && D_0c2b7e7c.state < 2) {
        D_0c10dc10[D_0c2b7e7c.state]();
    }
    FUN_0c05f98c();
}

void FUN_0c061110(void)
{
    FUN_0c05f6f8(DRIVER_PLAY, D_0c10d97c, D_0c10d97c);
    FUN_0c05f470(DRIVER_PLAY, D_0c8c3240, 0.0f, 10.0f);
    DRIVER_PLAY->speed = 1.5f;
    DRIVER_PLAY->loop = 0;
    FUN_0c06a0c0();
    D_0c2b7e7c.state++;
}

void FUN_0c06114c(void)
{
    if (DRIVER_PLAY->end) {
        D_0c2b7e7c.party = 0;
        FUN_0c06017e();
    }
}

void FUN_0c061164(void)
{
    if (D_0c2b7e7c.state >= 0 && D_0c2b7e7c.state < 2) {
        D_0c10dc18[D_0c2b7e7c.state]();
    }
    FUN_0c05f98c();
}

void FUN_0c06118a(void)
{
    if (D_0c2b7e7c.sel.no >= 0 && D_0c2b7e7c.sel.no < 2) {
        FUN_0c05f6f8(DRIVER_PLAY, D_0c10d97c, D_0c10d97c);
        FUN_0c05f470(DRIVER_PLAY, D_0c10dc20[D_0c2b7e7c.sel.no], 20.0f, 20.0f);
        DRIVER_PLAY->speed = 1.0f;
        DRIVER_PLAY->loop = 0;
        D_0c2b7e7c.state++;
    }
}

void FUN_0c0611e0(void)
{
    if (DRIVER_PLAY->end) {
        FUN_0c06017e();
    }
}
