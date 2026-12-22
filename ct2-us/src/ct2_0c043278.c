/* @unit 0C043278-0C044748 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C043278-0C044748: traffic cars, set-up and per-frame code (names from Crazy Taxi 1) */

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
    char pad00[8];              /* 00 event header */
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

extern CARTYPE D_0c0bf07c[];
extern struct { int voice; } D_0c0c080c[4];
extern int D_0c0c081c[11];
extern VEC D_0c0c1720;
extern SVEC D_0c0c172c;
extern float D_0c0f1b84[16];
extern struct { char pad[44]; unsigned char port; char pad2d[3]; } D_0c1ea858[];
extern int D_0c2a3ac0;
extern PLAYER *D_0c2a3ad4;
extern VEC D_0c2a3ad8;
extern float D_0c2a3abc;
extern int D_0c2a3b1c;
extern int D_0c2a98ec;
extern LANE *D_0c2abb7c;

int FUN_0c07ffac(int x);                /* abs */
int FUN_0c046466(void);                 /* random number */
PCAR *set_event(int size, void (*func)(PCAR *));
void nlCloseEvent(PCAR *car);
void SetColliObj(COLLI *c, void *shape);
void KillColliObj(COLLI *c);
GROUND *FUN_0c029b12(VEC *pos, float h);
void GetRotVec4Ang(VEC *v, int x, int y, int z);
int FUN_0c03fbbc(int n);
void FUN_0c03f9d0(int lane, int seg);
void TrafficLevelChange(int n);
void FUN_0c040704(int n, int v);
void FUN_0c040bec(int n, int v);
void FUN_0c041178(PCAR *car);
void FUN_0c041298(PCAR *car);
void carMultiCollision(PCAR *car, float h);
void FUN_0c0415ba(PCAR *car);
void FUN_0c041a44(PCAR *car, VEC *v);
void FUN_0c0423c8(PCAR *car);
void pcarRejoinLane(PCAR *car);
void FUN_0c042ba8(PCAR *car);
void FUN_0c045bac(PCAR *car, int n);
void FUN_0c0469e2(int n, VEC *pts, int num, int *seg, VEC *pos);
void FUN_0c046fde(int *lane, int *seg, int n);
void FUN_0c057aec(int port, int kind, int n);
void FUN_0c058ca6(int voice, int n);
int nlArcTan2(float x, float y);
void FUN_0c072230(VEC *in, VEC *out);
void FUN_0c072290(VEC *in, VEC *out);
void FUN_0c073360(void);
void nlPopMatrix(int n);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
float FUN_0c073b40(VEC *a, VEC *b);
void FUN_0c073c40(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
void nlSubVector(VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlScaleUnitVector(VEC *out, VEC *in, float s);
float nlLength(VEC *a, VEC *b);
void nlProjectScreen3D(VEC *in, VEC *out);

void FUN_0c0440a4(PCAR *car);
void FUN_0c0443ac(PCAR *car);
void FUN_0c044664(PCAR *car);

/* a car at rest on the ground needs no collision */
#define COLLI_CHECK(car) \
    if ((car)->fc4 == 0.0f && _builtin_fabsf((car)->fcc) < 0.002f && _builtin_fabsf((car)->rot.y) < 1.0e-7f \
        && FUN_0c07ffac((short)(car)->dang.x) < 16 && _builtin_fabsf((car)->spin) < 1.0e-7f \
        && _builtin_fabsf((car)->pos.y - (car)->ground) < 0.0735f) { \
        (car)->flags &= ~4; \
        (car)->vel = D_0c0c1720; \
    } else { \
        (car)->flags |= 4; \
    }

void calcColliCheck(PCAR *car)
{
    COLLI_CHECK(car)
}

void calcCheck(PCAR *car)
{
    if (nlLength(&D_0c2a3ad8, &car->pos) < D_0c2a3abc + 30.0f) {
        car->flags |= 13;
    } else {
        car->flags &= ~13;
    }
    COLLI_CHECK(car)
}

/* calcCheckExec */
int FUN_0c0435e2(PCAR *car, int change)
{
    if (change & 8) {
        if (car->flags & 8) {
            car->colli.pos = car->pos;
            car->colli.vec = car->vel;
            car->colli.axis = &car->front;
            car->colli.i2c = 0;
            car->rot = D_0c0c1720;
            car->hit = 0;
            car->f6c = 0.0f;
            car->f70 = 0.0f;
            SetColliObj(&car->colli, D_0c0bf07c[car->type].colli);
        } else {
            KillColliObj(&car->colli);
        }
    }
    if (!(car->flags & 1)) {
        if (car->flags & 8) {
            KillColliObj(&car->colli);
        }
        return 0;
    }
    return 1;
}

/* pcarEnd */
void FUN_0c0436b8(PCAR *car)
{
    PCAR *parent;

    if (car->type == 19 || car->type == 17) {
        parent = car->parent;
        parent->flags &= ~1;
    }
    KillColliObj(&car->colli);
    nlCloseEvent(car);
    D_0c2a98ec--;
}

/* dropOutCheck */
int FUN_0c0436f6(PCAR *car)
{
    if (car->pos.y < -35000.0f) return 1;
    return 0;
}

/* technicalCheck */
void FUN_0c043706(PCAR *car)
{
    VEC scr;
    int n;

    if (car->colli.flag & 1) {
        if (car->f70 > 0.05f || car->f70 < -0.1f) {
            car->tech = -1;
            FUN_0c040704(-1, 0);
            TrafficLevelChange(-1);
            if (D_0c2a3b1c == 0) {
                n = car->colli.speed * 1.5f;
                n = n < sizeof(D_0c0c081c) / sizeof(D_0c0c081c[0]) - 1 ? n : sizeof(D_0c0c081c) / sizeof(D_0c0c081c[0]) - 1;
                FUN_0c058ca6(D_0c0c081c[n], 1);
            }
            D_0c2a3b1c = 5;
        } else {
            FUN_0c057aec(D_0c1ea858[0].port, 0x1000000, 0);
        }
    }
    if (car->tech == -1) {
        if (car->hit == 0) {
            car->tech = 0;
        }
    } else if (car->hit != 0) {
        if (car->tech == 0) {
            nlProjectScreen3D(&car->pos, &scr);
            if (scr.x < 0.0f) {
                FUN_0c058ca6((D_0c0c080c + (car->type & 1))->voice, 2);
            } else {
                FUN_0c058ca6((D_0c0c080c + (car->type & 1) + 2)->voice, 2);
            }
        }
        if (car->f6c > 2.5f) {
            car->tech = 1;
        } else {
            car->tech = -1;
        }
    } else if (car->tech != 0) {
        car->tech = 0;
        FUN_0c040bec(4, (int)(car->f6c * 0.2f) + 1);
        if (D_0c2a3ad4->mode != 2) return;
        FUN_0c040704(0, (int)(car->f6c * 0.2f) + 1);
    }
}

/* common part of the three set-up functions */
void FUN_0c0438c0(PCAR *car)
{
    int *color;
    VEC *pts;
    int num;
    int lane, seg;
    MODEL *model;

    car->pos.y += 1.0f;
    car->vel = D_0c0c1720;
    car->ang = D_0c0c172c;
    car->dang = D_0c0c172c;
    car->height = (model = D_0c0bf07c[car->type].model)->f14 + model->f10;
    if ((color = D_0c0bf07c[car->type].color) != 0) {
        car->color = color[FUN_0c046466() & 31];
    } else {
        car->color = -1;
    }
    car->weight = D_0c0bf07c[car->type].weight;
    car->fb8 = 0.0f;
    car->ibc = 1;
    car->ic0 = 0;
    car->fc4 = 0.0f;
    car->fc8 = 0.0f;
    car->fcc = 0.0f;
    car->fd0 = 0.0f;
    car->idc = 0;
    car->ff8 = 0.0f;
    car->ffc = 0.0f;
    car->spin = 0.0f;
    car->ground = 0.0f;
    car->gang = D_0c0c172c;
    car->normal = D_0c0c1720;
    car->normal.y = 1.0f;
    car->life = 0;
    car->i114 = 0;
    car->i118 = 0;
    car->i11c = 0;
    car->i120 = 120;
    car->i88 = 0;
    car->flags = 13;
    car->tech = 0;
    pts = D_0c2abb7c[car->lane].pts;
    num = *D_0c2abb7c[car->lane].num;
    FUN_0c0469e2(0, pts, num, &car->seg, &car->pos);
    lane = car->lane;
    seg = car->seg + 3;
    FUN_0c046fde(&lane, &seg, 0);
    pts = D_0c2abb7c[lane].pts;
    car->target = pts[seg];
    car->ang.y = nlArcTan2(car->target.x - car->pos.x, car->target.z - car->pos.z);
    car->rot = D_0c0c1720;
    car->up.x = car->up.z = car->front.x = car->front.y = 0.0f;
    car->up.y = car->front.z = 1.0f;
    car->colli.i2c = 0;
    car->colli.axis = &car->front;
}

/* PcarInit */
void FUN_0c043b00(int type, int lane, VEC *pos)
{
    PCAR *car;
    int special = 0;
    float speed;

    car = set_event(sizeof(PCAR), FUN_0c0440a4);
    if (car == 0) return;
    car->id = D_0c2a3ac0++;
    D_0c2a98ec++;
    car->type = type;
    if (car->type < 15) {
        if ((FUN_0c046466() & 15) == 0) {
            special = 1;
        }
        if (special) {
            car->type = 0;
        }
    }
    car->lane = lane;
    if (pos == 0) {
        car->pos = D_0c2abb7c[car->lane].pts[0];
    } else {
        car->pos = *pos;
    }
    FUN_0c0438c0(car);
    car->fd0 = 1000.0f / car->weight * 0.01f + 0.06f;
    if (special) {
        car->flags |= 2;
    }
    car->vel = car->target;
    nlSubVector(&car->vel, &car->pos);
    speed = D_0c0f1b84[*D_0c2abb7c[car->lane].kind & 15];
    if (car->seg > *D_0c2abb7c[car->lane].num - 4) {
        speed *= 0.3f;
    }
    nlScaleUnitVector(&car->vel, &car->vel, speed * 0.7f);
    FUN_0c03f9d0(car->lane, car->seg);
    FUN_0c0435e2(car, car->flags);
    if (car->type == 19 || car->type == 17) {
        FUN_0c045bac(car, 1);
    }
}

/* StopingCarInit */
void FUN_0c043ccc(int type, int lane, VEC *pos)
{
    PCAR *car;
    GROUND *g;
    VEC v;

    car = set_event(sizeof(PCAR), FUN_0c0443ac);
    if (car == 0) return;
    car->id = D_0c2a3ac0++;
    D_0c2a98ec++;
    car->type = type;
    car->lane = lane;
    if (pos == 0) {
        car->pos = D_0c2abb7c[car->lane].pts[0];
    } else {
        car->pos = *pos;
    }
    FUN_0c0438c0(car);
    car->flags |= 16;
    v = D_0c0c1720;
    v.x = -50.0f;
    FUN_0c073360();
    nlRotateAY(car->ang.y);
    FUN_0c072230(&v, &v);
    nlAddVector(&car->pos, &v);
    nlAddVector(&car->target, &v);
    nlPopMatrix(1);
    if ((FUN_0c046466() & 3) != 0 && car->type < 12) {
        car->ang.y += 0x2000;
    } else {
        car->flags |= 0xc00;
    }
    car->fc8 = 0.01f;
    g = FUN_0c029b12(&car->pos, 30.0f);
    if (g->code != -1 && g->code != 12) {
        car->normal = g->normal;
        car->life = 10;
        car->pos.y = car->ground = g->y;
    } else {
        nlCloseEvent(car);
        D_0c2a98ec--;
        return;
    }
    v = D_0c0c1720;
    FUN_0c041a44(car, &v);
    car->ang = car->gang;
    FUN_0c0435e2(car, car->flags);
}

/* ParkingCarInit */
PCAR *FUN_0c043e98(int type, int group, int lane, VEC *pos, int ang)
{
    PCAR *car;
    GROUND *g;
    VEC v;
    int a;

    a = FUN_0c046466() << 4;
    car = set_event(sizeof(PCAR), FUN_0c044664);
    if (car == 0) return 0;
    car->id = D_0c2a3ac0++;
    D_0c2a98ec++;
    car->type = type;
    car->lane = 0;
    if (type >= 17) {
        a &= 0xffff7fff;
    }
    if (!(a & 0x8000) && lane != 0) {
        car->lane = lane;
    }
    if (pos == 0) {
        car->pos = D_0c2abb7c[car->lane].pts[0];
    } else {
        car->pos = *pos;
    }
    FUN_0c0438c0(car);
    car->flags |= 16;
    if (car->type == 0) {
        car->flags |= 2;
    }
    car->group = group;
    car->fc8 = 0.01f;
    if (ang & 0x80000000) {
        car->ang.y = (a & 0x3ff) + ang;
    } else {
        car->ang.y = (a & 0x83ff) + ang;
    }
    g = FUN_0c029b12(&car->pos, 30.0f);
    if (g->code != -1) {
        car->normal = g->normal;
        car->life = 10;
        car->pos.y = car->ground = g->y;
    }
    v = D_0c0c1720;
    FUN_0c041a44(car, &v);
    car->ang = car->gang;
    FUN_0c0435e2(car, car->flags);
    if (car->type == 19 || car->type == 17) {
        FUN_0c045bac(car, 1);
    }
    return car;
}

/* pcarExec */
void FUN_0c0440a4(PCAR *car)
{
    VEC old, w;
    GROUND *g;
    int change;
    float spin;

    old = car->vel;
    FUN_0c043706(car);
    change = car->flags;
    calcCheck(car);
    change ^= car->flags;
    if (change != 0) {
        if (FUN_0c0435e2(car, change) == 0) goto end;
    }
    FUN_0c042ba8(car);
    if (car->flags & 8) {
        car->pos = car->colli.pos;
        car->vel = car->colli.vec;
        spin = FUN_0c073b40(&car->rot, &car->front);
        car->spin = spin;
    }
    if (car->flags & 4) {
        car->vel.y -= 0.0735f;
        if (car->life > 0) {
            car->life--;
            if (!(car->flags & 32) && car->rot.y < 1.0e-5f) {
                FUN_0c041178(car);
            }
            FUN_0c041298(car);
        }
        FUN_0c073c40(&car->vel, &car->vel, 0.9998f);
        nlAddVector(&car->pos, &car->vel);
        g = FUN_0c029b12(&car->pos, 30.0f);
        if (g->code != -1) {
            car->normal = g->normal;
            car->ground = g->y;
            if (car->type == 15 || car->type == 16) {
                carMultiCollision(car, 36.7f);
            }
            if (car->pos.y < car->ground) {
                car->pos.y = car->ground;
                FUN_0c0415ba(car);
                car->life += 5.0f;
            }
        } else if (FUN_0c0436f6(car)) {
end:
            FUN_0c0436b8(car);
            return;
        }
        if (car->life > 10) {
            car->life = 10;
        }
        nlSubVector3op(&old, &car->vel, &old);
        car->ff8 -= old.y * 2.0f;
        car->ff8 *= 0.85f;
        FUN_0c041a44(car, &old);
    }
    FUN_0c073360();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    FUN_0c072290(&car->vel, &w);
    car->fcc = w.z;
    nlPopMatrix(1);
    FUN_0c0423c8(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    FUN_0c073c40(&w, &car->front, car->spin - spin);
    nlAddVector(&car->rot, &w);
    FUN_0c073c40(&car->rot, &car->rot, 0.99f);
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
}

/* stopingCarExec */
void FUN_0c0443ac(PCAR *car)
{
    VEC w, old;
    GROUND *g;
    int change;
    float spin;

    old = car->vel;
    FUN_0c043706(car);
    change = car->flags;
    calcCheck(car);
    change ^= car->flags;
    if (change != 0) {
        if (FUN_0c0435e2(car, change) == 0) goto end;
    }
    pcarRejoinLane(car);
    if (car->flags & 8) {
        car->pos = car->colli.pos;
        car->vel = car->colli.vec;
        spin = FUN_0c073b40(&car->rot, &car->front);
        car->spin = spin;
    }
    if (car->flags & 4) {
        car->vel.y -= 0.0735f;
        if (car->life > 0) {
            car->life--;
            FUN_0c041298(car);
        }
        FUN_0c073c40(&car->vel, &car->vel, 0.9998f);
        nlAddVector(&car->pos, &car->vel);
        g = FUN_0c029b12(&car->pos, 30.0f);
        if (g->code != -1) {
            car->normal = g->normal;
            car->ground = g->y;
            if (car->pos.y < car->ground) {
                car->pos.y = car->ground;
                FUN_0c0415ba(car);
                car->life += 5.0f;
            }
        } else if (FUN_0c0436f6(car)) {
end:
            FUN_0c0436b8(car);
            return;
        }
        if (car->life > 10) {
            car->life = 10;
        }
        nlSubVector3op(&old, &car->vel, &old);
        car->ff8 -= old.y * 2.0f;
        car->ff8 *= 0.8f;
        FUN_0c041a44(car, &old);
    }
    FUN_0c073360();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    FUN_0c072290(&car->vel, &w);
    car->fcc = w.z;
    nlPopMatrix(1);
    FUN_0c0423c8(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    FUN_0c073c40(&w, &car->front, car->spin - spin);
    nlAddVector(&car->rot, &w);
    FUN_0c073c40(&car->rot, &car->rot, 0.997f);
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
}

/* parkingCarExec */
void FUN_0c044664(PCAR *car)
{
    VEC w, old;
    GROUND *g;
    float spin;

    old = car->vel;
    FUN_0c043706(car);
    calcColliCheck(car);
    if (FUN_0c03fbbc(car->group) == 0 && !(car->flags & 0x10000)) goto end;
    if (car->lane != 0) {
        pcarRejoinLane(car);
    }
    if (car->flags & 8) {
        car->pos = car->colli.pos;
        car->vel = car->colli.vec;
        spin = FUN_0c073b40(&car->rot, &car->front);
        car->spin = spin;
    }
    if (car->flags & 4) {
        car->vel.y -= 0.0735f;
        if (car->life > 0) {
            car->life--;
            FUN_0c041298(car);
        }
        FUN_0c073c40(&car->vel, &car->vel, 0.9998f);
        nlAddVector(&car->pos, &car->vel);
        g = FUN_0c029b12(&car->pos, 30.0f);
        if (g->code != -1) {
            car->normal = g->normal;
            car->ground = g->y;
            if (car->pos.y < car->ground) {
                car->pos.y = car->ground;
                FUN_0c0415ba(car);
                car->life += 5.0f;
            }
        } else if (FUN_0c0436f6(car)) {
end:
            FUN_0c0436b8(car);
            return;
        }
        if (car->life > 10) {
            car->life = 10;
        }
        nlSubVector3op(&old, &car->vel, &old);
        car->ff8 -= old.y * 2.0f;
        car->ff8 *= 0.8f;
        FUN_0c041a44(car, &old);
    }
    FUN_0c073360();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    FUN_0c072290(&car->vel, &w);
    car->fcc = w.z;
    nlPopMatrix(1);
    FUN_0c0423c8(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    FUN_0c073c40(&w, &car->front, car->spin - spin);
    nlAddVector(&car->rot, &w);
    FUN_0c073c40(&car->rot, &car->rot, 0.997f);
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
}
