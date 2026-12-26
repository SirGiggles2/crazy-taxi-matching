/* @unit 0C06CB1C-0C06D1F0 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C06CB1C-0C06D1F0: an animated creature that swims to and fro along a path of four curves: it starts at the
   end nearer to the player, turns towards the path a little each frame, and throws up drops of spray during part of its
   movement; each drop is an event that grows, fades and dies after 90 frames. */

typedef struct { float x, y, z; } VEC;

typedef struct {                /* 4x4 matrix */
    VEC ax; float aw;           /* 00 */
    VEC ay; float ayw;          /* 10 */
    VEC az; float azw;          /* 20 */
    VEC pos; float w;           /* 30 */
} MATRIX;

typedef struct {
    int time;                   /* 00 */
    MATRIX m;                   /* 04 */
    float frame;                /* 44: frame of the animation */
    float step;                 /* 48 */
    float t;                    /* 4C: place on the path, 0 to 4 */
    float dt;                   /* 50 */
    int dir;                    /* 54: 1 forwards, 0 backwards */
} SWIMMER;

typedef struct { int head[2]; SWIMMER s; } SWIMEVENT;

typedef struct {                /* model */
    char p0[0x44];
    float col[4];               /* 44: alpha, red, green, blue */
} OBJ;

/* colour of a model: 0 alpha, 1 red, 2 green, 3 blue; a plain field gives other code */
#define COL(o, n) (*(float *)((char *)(o) + 0x44 + (n) * 4))

typedef struct {                /* event of a drop */
    char p0[0x14];
    VEC pos;                    /* 14 */
    VEC vel;                    /* 20 */
    float scale;                /* 2C */
    OBJ *obj;                   /* 30 */
    int time;                   /* 34 */
} DROP;

typedef struct {                /* player car */
    char p0[0x7C];
    VEC pos;                    /* 7C */
    char p88[0x588];
} CAR;

extern MATRIX D_0c145468;
extern CAR D_0c1739b4[];
extern VEC *D_0c13a3c4[4];      /* the four curves, four points each */
extern int D_0cb1c150;          /* animation: number of frames first */
extern OBJ D_0c3bf138;
extern VEC D_0c10ccd0;
extern int D_0c1ea93c;          /* frame counter */
extern VEC D_0c111c68[];        /* where drops start */
extern int D_0c111c8c;          /* number of drops */
extern VEC D_0c111c90[];        /* speed of the drops */
extern int D_0c111cb4[];        /* part of the body */
extern int D_0c111cc0;          /* number of models */
extern OBJ *D_0c13a3d4[];
extern MATRIX D_0c136778[];     /* matrices of the parts */

float nlLength(VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
float FUN_0c073c60(VEC *v);
void FUN_0c073c40(VEC *out, VEC *in, float s);
float FUN_0c073b40(VEC *a, VEC *b);
int FUN_0c070730(float x);
void FUN_0c073360(void);
void nlRotateAY(int ang);
void nlMultiMatrix(MATRIX *m);
void nlGetMatrix33on44(MATRIX *m);
void nlPopMatrix(int n);
void nlPushMatrix(MATRIX *m);
int FUN_0c06e700(VEC *a, VEC *b, float s);
int FUN_0c05d1b4(int *anim, float frame, int a);
int FUN_0c05edbe(int n);
void FUN_0c05c00c(VEC *ctl, VEC *out, float t);
void FUN_0c073a60(VEC *v);
void FUN_0c072ff0(void);
void FUN_0c073ab0(void);
void nlScale(float x, float y, float z);
void FUN_0c074f20(float s);
void nlObjPut(OBJ *obj);
void nlUnitMatrix(void);
int FUN_0c070e60(void);
void FUN_0c05b56c(int x, int y, int z);
void FUN_0c072230(VEC *in, VEC *out);
void FUN_0c072290(VEC *in, VEC *out);
void nlAddVector(VEC *a, VEC *b);
void nlCloseEvent(DROP *e);
DROP *set_event(int size, void (*func)());

extern void (*D_0c111c60[2])(SWIMMER *p);    /* what it does, per state */
void FUN_0c05b3d4(void *p, int size);   /* clear */

void FUN_0c06c71e(float t, VEC *out);
void FUN_0c06c8ea(SWIMMER *p);

/* clear the creature's data, behind the head of its event */
void FUN_0c06c41c(SWIMEVENT *e)
{
    FUN_0c05b3d4(&e->s, sizeof(SWIMMER));
}

void FUN_0c06c428(SWIMMER *p)
{
    if (p->time >= 0 && p->time < 2) D_0c111c60[p->time](p);
}

/* start at the end of the path that is nearer to the player */
void FUN_0c06c44a(SWIMMER *p)
{
    float d;

    p->time++;
    p->m = D_0c145468;
    d = nlLength(&D_0c1739b4[0].pos, D_0c13a3c4[0]);
    if (d > nlLength(&D_0c1739b4[0].pos, &D_0c13a3c4[3][3])) {
        p->m.pos = D_0c13a3c4[0][0];
        p->t = 0.1f;
        p->dt = 0.0003f;
        p->dir = 1;
    } else {
        p->m.pos = D_0c13a3c4[3][3];
        p->t = 3.9f;
        p->dt = -0.0003f;
        p->dir = 0;
    }
    p->frame = 0.0f;
    p->step = 0.2f;
}

/* move and draw */
void FUN_0c06c4e6(SWIMMER *p)
{
    VEC pos, d;
    float len;
    int ang;
    int splash = 0;

    if (p->frame < 27.0f) {
        p->dt *= 0.975f;
    } else if (p->frame < 45.0f) {
        if (p->dir)
            p->dt += 0.000003f;
        else
            p->dt -= 0.000003f;
        splash = 1;
    } else if (p->frame < 80.0f) {
        p->dt *= 0.9975f;
    } else if (p->frame < 98.0f) {
        if (p->dir)
            p->dt += 0.000003f;
        else
            p->dt -= 0.000003f;
        splash = 1;
    } else {
        p->dt *= 0.9975f;
    }
    if (p->dt > 0.0003f)
        p->dt = 0.0003f;
    else if (p->dt < -0.0003f)
        p->dt = -0.0003f;
    FUN_0c06c71e(p->t, &pos);
    p->t += p->dt;
    if (p->t >= 4.0f)
        p->dir = 0;
    else if (p->t <= 0.0f)
        p->dir = 1;
    nlSubVector3op(&d, &pos, &p->m.pos);
    len = FUN_0c073c60(&d);
    if (len > 0.1f) {
        FUN_0c073c40(&d, &d, 1.0f / len);
        ang = FUN_0c070730(FUN_0c073b40(&d, &p->m.az)) / 10;
        if (ang > 64)
            ang = 64;
        if (FUN_0c073b40(&d, &p->m.ax) < 0.0f)
            ang = -ang;
        FUN_0c073360();
        nlRotateAY(ang);
        nlMultiMatrix(&p->m);
        nlGetMatrix33on44(&p->m);
        nlPopMatrix(1);
        nlSubVector3op(&d, &pos, &p->m.pos);
        FUN_0c06e700(&p->m.pos, &d, 0.6f);
    }
    nlPushMatrix(&p->m);
    FUN_0c05d1b4(&D_0cb1c150, p->frame, 0);
    FUN_0c05edbe(4);
    if (splash)
        FUN_0c06c8ea(p);
    p->frame += p->step;
    if (p->frame >= D_0cb1c150 - 1)
        p->frame = 0.0f;
    nlPopMatrix(1);
}

/* point of the path at t */
void FUN_0c06c71e(float t, VEC *out)
{
    int k = (int)t;

    if (k < 0)
        k = 0;
    else if (k > 3)
        k = 3;
    t -= k;
    if (t < 0.0f)
        t = 0.0f;
    else if (t > 1.0f)
        t = 1.0f;
    FUN_0c05c00c(D_0c13a3c4[k], out, t);
}

/* one drop of spray */
void FUN_0c06c760(DROP *p)
{
    VEC v;
    float s;

    if (p->obj == &D_0c3bf138) {
        COL(p->obj, 0) = 1.0f;
        s = p->scale;
    } else if (p->time < 45) {
        s = p->time / 45.0f;
        COL(p->obj, 0) = s;
        s *= p->scale;
    } else {
        COL(p->obj, 0) = (90 - p->time) / 45.0f;
        s = p->scale;
    }
    COL(p->obj, 1) = 1.0f;
    COL(p->obj, 2) = 1.0f;
    COL(p->obj, 3) = 1.0f;
    FUN_0c073360();
    FUN_0c073a60(&p->pos);
    FUN_0c072ff0();
    FUN_0c073ab0();
    nlScale(s, s, 1.0f);
    FUN_0c074f20(p->scale);
    nlObjPut(p->obj);
    nlUnitMatrix();
    FUN_0c05b56c(FUN_0c070e60() & 0x1FF, FUN_0c070e60() & 0x1FF, FUN_0c070e60() & 0x1FF);
    FUN_0c072290(&D_0c10ccd0, &v);
    FUN_0c073c40(&p->vel, &p->vel, 0.95f);
    FUN_0c06e700(&p->vel, &v, 0.025f);
    nlAddVector(&p->pos, &p->vel);
    nlPopMatrix(1);
    p->time++;
    if (p->time > 90 || p->pos.y > -20.0f)
        nlCloseEvent(p);
}

/* throw up the drops, every fourth frame */
void FUN_0c06c8ea(SWIMMER *p)
{
    int i;
    DROP *e;

    if (D_0c1ea93c % 4)
        return;
    nlPushMatrix(&p->m);
    for (i = 0; i < D_0c111c8c; i++) {
        e = set_event(sizeof(DROP), FUN_0c06c760);
        if (e) {
            nlPushMatrix(0);
            nlMultiMatrix(&D_0c136778[D_0c111cb4[i]]);
            FUN_0c072230(&D_0c111c68[i], &e->pos);
            FUN_0c05b56c(FUN_0c070e60() & 0x3FF, FUN_0c070e60() & 0x3FF, FUN_0c070e60() & 0x3FF);
            FUN_0c072290(&D_0c111c90[i], &e->vel);
            FUN_0c073c40(&e->vel, &e->vel, (FUN_0c070e60() & 15) * 1.5f / 15.0f + 0.5f);
            e->scale = (FUN_0c070e60() & 15) * 2.0f / 15.0f + 2.0f;
            e->obj = D_0c13a3d4[FUN_0c070e60() % D_0c111cc0];
            e->time = 0;
            nlPopMatrix(1);
        }
    }
    nlPopMatrix(1);
}
