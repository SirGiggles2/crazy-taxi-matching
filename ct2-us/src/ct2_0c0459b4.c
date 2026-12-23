/* @unit 0C0459B4-0C045FB8 +res00 */
typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;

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

typedef struct PCAR {
    char pad00[4];              /* 00 event header */
    struct PCAR *prev;          /* 04 the car in front */
    struct PCAR *parent;        /* 08 */
    char pad0c[8];
    COLLI colli;                /* 14 */
    VEC front;                  /* 44 */
    VEC up;                     /* 50 */
    VEC rot;                    /* 5C */
    int hit;                    /* 68 */
    float f6c;                  /* 6C */
    float f70;                  /* 70 */
    int id;                     /* 74 */
    int type;                   /* 78 */
    int color;                  /* 7C */
    int lane;                   /* 80 */
    int flags;                  /* 84 */
    int i88;                    /* 88 */
    VEC pos;                    /* 8C */
    VEC vel;                    /* 98 */
    SVEC ang;                   /* A4 */
    SVEC dang;              /* AA */
    float height;               /* B0 */
    float weight;               /* B4 */
    float fb8;                  /* B8 */
    int ibc;                    /* BC */
    int ic0;                    /* C0 */
    float fc4, fc8, fcc, fd0;   /* C4 */
    int seg;                    /* D4 */
    int group;                  /* D8 */
    int idc;                    /* DC */
    VEC target;                 /* E0 */
    VEC normal;                 /* EC */
    float ff8, ffc;             /* F8 */
    float spin;                 /* 100 */
    float ground;               /* 104 */
    SVEC gang;                  /* 108 */
    int life;                   /* 110 */
    int i114, i118, i11c, i120; /* 114 */
    int tech;                   /* 124 */
    int i128;                   /* 128 */
} PCAR;

typedef struct { char pad[0x10]; float f10, f14; } MODEL;
typedef struct {
    MODEL *model;               /* 00 */
    char pad04[0x90];
    float weight;               /* 94 */
    float f98;
    int *color;                 /* 9C */
    void *colli;                /* A0 */
    int ia4;
} CARTYPE;

typedef struct { VEC *pts; int *num; int *kind; } LANE;
typedef struct { char pad00[12]; VEC normal; float y; int code; } GROUND;
typedef struct { char pad[88]; int mode; } PLAYER;

extern VEC D_0c0c1720;
extern VEC D_0c0c1740;
extern int D_0c2a3ac0;
extern int D_0c2a98ec;
extern LANE *D_0c2abb7c;

int FUN_0c046466(void);                 /* random number */
PCAR *nlSetEventNext(int size, void (*func)(PCAR *), PCAR *prev);
void nlCloseEvent(PCAR *car);
void KillColliObj(COLLI *c);
GROUND *FUN_0c029b12(VEC *pos, float h);
void GetRotVec4Ang(VEC *v, int x, int y, int z);
void FUN_0c03f9d0(int lane, int seg);
void FUN_0c041298(PCAR *car);
void FUN_0c0415ba(PCAR *car);
void FUN_0c0423c8(PCAR *car);
int FUN_0c0435e2(PCAR *car, int change);
void FUN_0c043706(PCAR *car);
void FUN_0c0438c0(PCAR *car);
int FUN_0c046724(int from, int to, float rate);
void FUN_0c046814(SVEC *ang);
void FUN_0c046d8c(int n, int side, int *lane, int *seg, VEC *pos);
int nlArcTan2(float x, float y);
void FUN_0c072290(VEC *in, VEC *out);
void FUN_0c072600(VEC *v);
void FUN_0c073360(void);
void FUN_0c073a30(float x, float y, float z);
void FUN_0c073a60(VEC *v);
void FUN_0c073c40(VEC *out, VEC *in, float s);
void nlPopMatrix(int n);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlRotateV(VEC *from, VEC *to);
void nlAddVector(VEC *a, VEC *b);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
void nlSubVector(VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlScaleUnitVector(VEC *out, VEC *in, float s);
void nlUnitVectorsd(VEC *in, VEC *out);

void FUN_0c045d66(PCAR *car);

/* TrailerInit */
void FUN_0c045bac(PCAR *prev, int n)
{
    PCAR *car;
    GROUND *g;
    VEC *pts;
    VEC v;
    float len;

    car = nlSetEventNext(sizeof(PCAR), FUN_0c045d66, prev);
    if (car == 0) return;
    car->id = D_0c2a3ac0++;
    D_0c2a98ec++;
    car->lane = prev->lane;
    car->pos = prev->pos;
    car->seg = prev->seg;
    len = n;
    if (prev->type == 19) {
        car->type = prev->type + (FUN_0c046466() & 1) + 1;
        len *= 132.0f;
    } else {
        car->type = prev->type + 1;
        len *= 127.0f;
    }
    v.z = -len;
    v.x = v.y = 0.0f;
    FUN_0c073360();
    nlRotateAY(prev->ang.y);
    FUN_0c072290(&v, &v);
    nlAddVector(&car->pos, &v);
    nlPopMatrix(1);
    FUN_0c0438c0(car);
    if (car->lane == 0) {
        g = FUN_0c029b12(&car->pos, 30.0f);
        if (g->code != -1) {
            car->pos.y = g->y + 1.0f;
        }
    } else {
        pts = D_0c2abb7c[car->lane].pts;
        car->pos.y = pts[car->seg].y + 1.0f;
    }
    car->vel = prev->vel;
    car->ang = prev->ang;
    FUN_0c03f9d0(car->lane, car->seg);
    FUN_0c03f9d0(car->lane, car->seg + 1);
    FUN_0c0435e2(car, car->flags);
}

/* trailerExec */
void FUN_0c045d66(PCAR *car)
{
    VEC joint, old, v, dir;
    PCAR *prev;
    GROUND *g;
    int ang;

    FUN_0c043706(car);
    if (!(car->flags & 1)) {
        KillColliObj(&car->colli);
        nlCloseEvent(car);
        D_0c2a98ec--;
        return;
    }
    prev = car->prev;
    FUN_0c073360();
    FUN_0c073a60(&prev->pos);
    nlRotateAY(prev->ang.y);
    nlRotateAX(prev->ang.x);
    nlRotateAZ(prev->ang.z);
    if (prev->type == 19) {
        FUN_0c073a30(0.0f, prev->ff8 + prev->ffc, -32.0f);
    } else {
        FUN_0c073a30(0.0f, prev->ff8 + prev->ffc, -65.9493f);
    }
    FUN_0c072600(&joint);
    nlPopMatrix(1);
    car->flags = prev->flags;
    car->fc8 = prev->fc8;
    old = car->pos;
    car->pos = car->colli.pos;
    car->vel = car->colli.vec;
    car->vel.y -= 0.0735f;
    nlAddVector(&car->pos, &car->vel);
    g = FUN_0c029b12(&car->pos, 30.0f);
    if (g->code != -1) {
        car->normal = g->normal;
        car->ground = g->y;
        if (car->pos.y < car->ground) {
            car->pos.y = car->ground;
            FUN_0c0415ba(car);
        }
    }
    FUN_0c073360();
    nlSubVector3op(&dir, &joint, &car->pos);
    nlUnitVectorsd(&dir, &v);
    nlRotateV(&D_0c0c1740, &v);
    FUN_0c046814(&car->ang);
    FUN_0c073360();
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    FUN_0c072290(&car->normal, &v);
    car->ang.z = -nlArcTan2(v.x, v.y);
    nlPopMatrix(1);
    nlPopMatrix(1);
    v = dir;
    if (prev->type == 19) {
        nlScaleUnitVector(&dir, &dir, 100.0f);
    } else {
        nlScaleUnitVector(&dir, &dir, 61.0507f);
    }
    nlSubVector(&v, &dir);
    nlAddVector(&car->pos, &v);
    ang = FUN_0c046724(car->ang.y, prev->ang.y, 1.0f);
    if (_builtin_fabsf((float)ang) > 12288.0f) {
        if (ang < 0) {
            ang = ang + 0x3000;
        } else {
            ang = ang + -0x3000;
        }
        FUN_0c073360();
        nlSubVector3op(&v, &car->pos, &joint);
        nlRotateAY(ang);
        FUN_0c072290(&v, &dir);
        nlAddVector3op(&car->pos, &joint, &dir);
        car->ang.y += ang;
        nlPopMatrix(1);
    }
    nlSubVector3op(&v, &car->pos, &old);
    v.y = car->vel.y;
    car->vel = v;
    FUN_0c041298(car);
    FUN_0c073c40(&car->vel, &car->vel, 0.9998f);
    car->gang = car->ang;
    FUN_0c046d8c(2, 0, &car->lane, &car->seg, &car->pos);
    FUN_0c073360();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    FUN_0c072290(&car->vel, &v);
    car->fcc = v.z;
    nlPopMatrix(1);
    FUN_0c0423c8(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    car->rot = D_0c0c1720;
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
}
