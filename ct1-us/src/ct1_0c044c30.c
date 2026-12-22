/* @unit 0C044C30-0C0460C4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C044C30-0C0460C4: traffic cars, set-up and per-frame code */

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

extern CARTYPE D_0c0a1488[];
extern struct { int voice; } D_0c0a25d8[4];
extern int CourseMode;
extern int MiniGame_No;
extern int D_0c0f1888[4];
extern int D_0c0a25e8[7];
extern VEC D_0c0a35e8;
extern SVEC D_0c0a35f4;
extern float D_0c0c2d64[16];
extern struct { char pad[44]; unsigned char port; char pad2d[3]; } D_0c1ebf6c[];
extern int D_0c29f7dc;
extern PLAYER *D_0c29f7f0;
extern VEC D_0c29f7f4;
extern float D_0c29f7d8;
extern int D_0c29f834;
extern int D_0c2a2168;
extern LANE *D_0c2a4350;

int abs(int x);                
int extRand(void);                 /* random number */
PCAR *set_event(int size, void (*func)(PCAR *));
void nlCloseEvent(PCAR *car);
void SetColliObj(COLLI *c, void *shape);
void KillColliObj(COLLI *c);
GROUND *GetCollision2D(VEC *pos, float h);
void GetRotVec4Ang(VEC *v, int x, int y, int z);
int pointEventGet(int n);
void courseStatusEntry(int lane, int seg);
void TrafficLevelChange(int n);
void setTechnicalBonus(int n, int v);
void carSteering(PCAR *car);
void carResistance(PCAR *car);
void carMultiCollision(PCAR *car, float h);
void carColliReflection(PCAR *car);
void carBalance(PCAR *car, VEC *v);
void carEntry(PCAR *car);
void pcarRejoinLane(PCAR *car);
void pcarDrive(PCAR *car);
void TrailerInit(PCAR *car, int n);
void getNearLineIndex(int n, VEC *pts, int num, int *seg, VEC *pos);
void getCoursePointMove(int *lane, int *seg, int n);
void ndPuru2Start(int port, int kind, int n);
void Sound_Request(int voice, int n);
int nlArcTan2(float x, float y);
void nlCalcPoint(VEC *in, VEC *out);
void nlCalcVector(VEC *in, VEC *out);
void nlPushUnitMatrix(void);
void nlPopMatrix(int n);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
float nlInnerProduct(VEC *a, VEC *b);
void nlScaleVector(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
void nlSubVector(VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlScaleUnitVector(VEC *out, VEC *in, float s);
float nlLength(VEC *a, VEC *b);
void nlProjectScreen3D(VEC *in, VEC *out);

void pcarExec(PCAR *car);
void stopingCarExec(PCAR *car);
void parkingCarExec(PCAR *car);

#define GRAVITY (0.735f * 0.1f)     /* a product: Sega's constant is cut off twice, 0.0735f is not */

/* a car at rest on the ground needs no collision */
#define COLLI_CHECK(car) \
    if ((car)->fc4 == 0.0f && _builtin_fabsf((car)->fcc) < 0.002f && _builtin_fabsf((car)->rot.y) < 1.0e-7f \
        && abs((short)(car)->dang.x) < 16 && _builtin_fabsf((car)->spin) < 1.0e-7f \
        && _builtin_fabsf((car)->pos.y - (car)->ground) < GRAVITY) { \
        (car)->flags &= ~4; \
        (car)->vel = D_0c0a35e8; \
    } else { \
        (car)->flags |= 4; \
    }

void calcColliCheck(PCAR *car)
{
    COLLI_CHECK(car)
}

void calcCheck(PCAR *car)
{
    if (nlLength(&D_0c29f7f4, &car->pos) < D_0c29f7d8 + 30.0f) {
        car->flags |= 13;
    } else {
        car->flags &= ~13;
    }
    COLLI_CHECK(car)
}

int calcCheckExec(PCAR *car, int change)
{
    if (change & 8) {
        if (car->flags & 8) {
            car->colli.pos = car->pos;
            car->colli.vec = car->vel;
            car->colli.axis = &car->front;
            car->colli.i2c = 0;
            car->rot = D_0c0a35e8;
            car->front = D_0c0a35e8;
            car->hit = 0;
            car->f6c = 0.0f;
            car->f70 = 0.0f;
            SetColliObj(&car->colli, D_0c0a1488[car->type].colli);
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

void pcarEnd(PCAR *car)
{
    PCAR *parent;

    if (car->type == 11) {
        parent = car->parent;
        parent->flags &= ~1;
    }
    KillColliObj(&car->colli);
    nlCloseEvent(car);
    D_0c2a2168--;
}

int dropOutCheck(PCAR *car)
{
    if (car->pos.y < -35000.0f) return 1;
    return 0;
}

void technicalCheck(PCAR *car)
{
    VEC scr;
    int n;

    if (CourseMode == 2 && MiniGame_No != 12 && MiniGame_No != 9) return;
    if (car->colli.flag & 1) {
        if (car->f70 > 0.05f || car->f70 < -0.1f) {
            car->tech = -1;
            setTechnicalBonus(-1, 0);
            TrafficLevelChange(-1);
            if (D_0c29f834 == 0) {
                n = car->colli.speed * 1.5f;
                n = n < sizeof(D_0c0a25e8) / sizeof(D_0c0a25e8[0]) - 1 ? n : sizeof(D_0c0a25e8) / sizeof(D_0c0a25e8[0]) - 1;
                Sound_Request(D_0c0a25e8[n], 1);
            }
            D_0c29f834 = 5;
        } else {
            ndPuru2Start(D_0c1ebf6c[0].port, 0x1000000, 0);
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
                Sound_Request((D_0c0a25d8 + (car->type & 1))->voice, 2);
            } else {
                Sound_Request((D_0c0a25d8 + (car->type & 1) + 2)->voice, 2);
            }
        }
        if (car->f6c > 2.5f) {
            car->tech = 1;
        } else {
            car->tech = -1;
        }
    } else if (car->tech != 0) {
        car->tech = 0;
        if (D_0c29f7f0->mode != 1) return;
        setTechnicalBonus(0, (int)(car->f6c * 0.2f) + 1);
    }
}

/* common part of the three set-up functions */
void PcarEvInit(PCAR *car)
{
    int *color;
    VEC *pts;
    int num;
    int lane, seg;
    MODEL *model;

    car->pos.y += 1.0f;
    car->vel = D_0c0a35e8;
    car->ang = D_0c0a35f4;
    car->dang = D_0c0a35f4;
    car->height = (model = D_0c0a1488[car->type].model)->f14 + model->f10;
    if ((color = D_0c0a1488[car->type].color) != 0) {
        car->color = color[extRand() & 31];
    } else {
        car->color = -1;
    }
    car->weight = D_0c0a1488[car->type].weight;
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
    car->gang = D_0c0a35f4;
    car->normal = D_0c0a35e8;
    car->normal.y = 1.0f;
    car->life = 0;
    car->i114 = 0;
    car->i118 = 0;
    car->i11c = 0;
    car->i120 = 0;
    car->i88 = 0;
    car->flags = 13;
    car->tech = 0;
    if (car->type == 10) {
        car->i128 = D_0c0f1888[extRand() % 4];
    } else {
        car->i128 = 0;
    }
    pts = D_0c2a4350[car->lane].pts;
    num = *D_0c2a4350[car->lane].num;
    getNearLineIndex(0, pts, num, &car->seg, &car->pos);
    lane = car->lane;
    seg = car->seg + 3;
    getCoursePointMove(&lane, &seg, 0);
    pts = D_0c2a4350[lane].pts;
    car->target = pts[seg];
    car->ang.y = nlArcTan2(car->target.x - car->pos.x, car->target.z - car->pos.z);
    car->rot = D_0c0a35e8;
    car->front = D_0c0a35e8;
    car->colli.i2c = 0;
    car->colli.axis = &car->front;
}

void PcarInit(int type, int lane, VEC *pos)
{
    PCAR *car;
    int special = 0;
    float speed;

    car = set_event(sizeof(PCAR), pcarExec);
    if (car == 0) return;
    car->id = D_0c29f7dc++;
    D_0c2a2168++;
    car->type = type;
    if ((extRand() & 15) == 0) {
        special = 1;
    }
    if (special) {
        car->type = 0;
    }
    car->lane = lane;
    if (pos == 0) {
        car->pos = D_0c2a4350[car->lane].pts[0];
    } else {
        car->pos = *pos;
    }
    PcarEvInit(car);
    car->fd0 = 1000.0f / car->weight * 0.01f + 0.06f;
    if (special) {
        car->flags |= 2;
    }
    car->vel = car->target;
    nlSubVector(&car->vel, &car->pos);
    speed = D_0c0c2d64[*D_0c2a4350[car->lane].kind & 15];
    nlScaleUnitVector(&car->vel, &car->vel, speed * 0.7f);
    courseStatusEntry(car->lane, car->seg);
    calcCheckExec(car, car->flags);
    if (car->type == 11) {
        TrailerInit(car, 1);
    }
}

void StopingCarInit(int type, int lane, VEC *pos)
{
    PCAR *car;
    GROUND *g;
    VEC v;

    car = set_event(sizeof(PCAR), stopingCarExec);
    if (car == 0) return;
    car->id = D_0c29f7dc++;
    D_0c2a2168++;
    car->type = type;
    car->lane = lane;
    if (pos == 0) {
        car->pos = D_0c2a4350[car->lane].pts[0];
    } else {
        car->pos = *pos;
    }
    PcarEvInit(car);
    car->flags |= 16;
    v = D_0c0a35e8;
    v.x = -50.0f;
    nlPushUnitMatrix();
    nlRotateAY(car->ang.y);
    nlCalcPoint(&v, &v);
    nlAddVector(&car->pos, &v);
    nlAddVector(&car->target, &v);
    nlPopMatrix(1);
    if ((extRand() & 3) != 0 && car->type < 8) {
        car->ang.y += 0x2000;
    } else {
        car->flags |= 0xc00;
    }
    car->fc8 = 0.01f;
    g = GetCollision2D(&car->pos, 30.0f);
    if (g->code != -1 && g->code != 12) {
        car->normal = g->normal;
        car->life = 10;
        car->pos.y = car->ground = g->y;
    } else {
        nlCloseEvent(car);
        D_0c2a2168--;
        return;
    }
    v = D_0c0a35e8;
    carBalance(car, &v);
    car->ang = car->gang;
    calcCheckExec(car, car->flags);
}

PCAR *ParkingCarInit(int type, int group, int lane, VEC *pos, int ang)
{
    PCAR *car;
    GROUND *g;
    VEC v;
    int a;

    a = extRand() << 4;
    car = set_event(sizeof(PCAR), parkingCarExec);
    if (car == 0) return 0;
    car->id = D_0c29f7dc++;
    D_0c2a2168++;
    car->type = type;
    car->lane = 0;
    if (!(a & 0x8000) && lane != 0) {
        car->lane = lane;
    }
    if (pos == 0) {
        car->pos = D_0c2a4350[car->lane].pts[0];
    } else {
        car->pos = *pos;
    }
    PcarEvInit(car);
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
    g = GetCollision2D(&car->pos, 30.0f);
    if (g->code != -1) {
        car->normal = g->normal;
        car->life = 10;
        car->pos.y = car->ground = g->y;
    }
    v = D_0c0a35e8;
    carBalance(car, &v);
    car->ang = car->gang;
    calcCheckExec(car, car->flags);
    if (car->type == 11) {
        TrailerInit(car, 1);
    }
    return car;
}

void pcarExec(PCAR *car)
{
    VEC old, w;
    GROUND *g;
    int change;
    float spin;

    old = car->vel;
    technicalCheck(car);
    change = car->flags;
    calcCheck(car);
    change ^= car->flags;
    if (change != 0) {
        if (calcCheckExec(car, change) == 0) goto end;
    }
    pcarDrive(car);
    if (car->flags & 8) {
        car->pos = car->colli.pos;
        car->vel = car->colli.vec;
        spin = nlInnerProduct(&car->rot, &car->front);
        car->spin = spin;
    }
    if (car->flags & 4) {
        car->vel.y -= GRAVITY;
        if (car->life > 0) {
            car->life--;
            if (!(car->flags & 32) && car->rot.y < 1.0e-5f) {
                carSteering(car);
            }
            carResistance(car);
        }
        nlScaleVector(&car->vel, &car->vel, 0.9998f);
        nlAddVector(&car->pos, &car->vel);
        g = GetCollision2D(&car->pos, 30.0f);
        if (g->code != -1) {
            car->normal = g->normal;
            car->ground = g->y;
            if (car->type == 10) {
                carMultiCollision(car, 36.7f);
            }
            if (car->pos.y < car->ground) {
                car->pos.y = car->ground;
                carColliReflection(car);
                car->life += 5.0f;
            }
        } else if (dropOutCheck(car)) {
end:
            pcarEnd(car);
            return;
        }
        if (car->life > 10) {
            car->life = 10;
        }
        nlSubVector3op(&old, &car->vel, &old);
        car->ff8 -= old.y * 2.0f;
        car->ff8 *= 0.85f;
        carBalance(car, &old);
    }
    nlPushUnitMatrix();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    nlCalcVector(&car->vel, &w);
    car->fcc = w.z;
    nlPopMatrix(1);
    carEntry(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    nlScaleVector(&w, &car->front, car->spin - spin);
    nlAddVector(&car->rot, &w);
    nlScaleVector(&car->rot, &car->rot, 0.997f);
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
}

void stopingCarExec(PCAR *car)
{
    VEC w, old;
    GROUND *g;
    int change;
    float spin;

    old = car->vel;
    technicalCheck(car);
    change = car->flags;
    calcCheck(car);
    change ^= car->flags;
    if (change != 0) {
        if (calcCheckExec(car, change) == 0) goto end;
    }
    pcarRejoinLane(car);
    if (car->flags & 8) {
        car->pos = car->colli.pos;
        car->vel = car->colli.vec;
        spin = nlInnerProduct(&car->rot, &car->front);
        car->spin = spin;
    }
    if (car->flags & 4) {
        car->vel.y -= GRAVITY;
        if (car->life > 0) {
            car->life--;
            carResistance(car);
        }
        nlScaleVector(&car->vel, &car->vel, 0.9998f);
        nlAddVector(&car->pos, &car->vel);
        g = GetCollision2D(&car->pos, 30.0f);
        if (g->code != -1) {
            car->normal = g->normal;
            car->ground = g->y;
            if (car->pos.y < car->ground) {
                car->pos.y = car->ground;
                carColliReflection(car);
                car->life += 5.0f;
            }
        } else if (dropOutCheck(car)) {
end:
            pcarEnd(car);
            return;
        }
        if (car->life > 10) {
            car->life = 10;
        }
        nlSubVector3op(&old, &car->vel, &old);
        car->ff8 -= old.y * 2.0f;
        car->ff8 *= 0.8f;
        carBalance(car, &old);
    }
    nlPushUnitMatrix();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    nlCalcVector(&car->vel, &w);
    car->fcc = w.z;
    nlPopMatrix(1);
    carEntry(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    nlScaleVector(&w, &car->front, car->spin - spin);
    nlAddVector(&car->rot, &w);
    nlScaleVector(&car->rot, &car->rot, 0.997f);
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
}

void parkingCarExec(PCAR *car)
{
    VEC w, old;
    GROUND *g;
    float spin;

    old = car->vel;
    technicalCheck(car);
    calcColliCheck(car);
    if (pointEventGet(car->group) == 0 && !(car->flags & 0x10000)) goto end;
    if (car->lane != 0) {
        pcarRejoinLane(car);
    }
    if (car->flags & 8) {
        car->pos = car->colli.pos;
        car->vel = car->colli.vec;
        spin = nlInnerProduct(&car->rot, &car->front);
        car->spin = spin;
    }
    if (car->flags & 4) {
        car->vel.y -= GRAVITY;
        if (car->life > 0) {
            car->life--;
            carResistance(car);
        }
        nlScaleVector(&car->vel, &car->vel, 0.9998f);
        nlAddVector(&car->pos, &car->vel);
        g = GetCollision2D(&car->pos, 30.0f);
        if (g->code != -1) {
            car->normal = g->normal;
            car->ground = g->y;
            if (car->pos.y < car->ground) {
                car->pos.y = car->ground;
                carColliReflection(car);
                car->life += 5.0f;
            }
        } else if (dropOutCheck(car)) {
end:
            pcarEnd(car);
            return;
        }
        if (car->life > 10) {
            car->life = 10;
        }
        nlSubVector3op(&old, &car->vel, &old);
        car->ff8 -= old.y * 2.0f;
        car->ff8 *= 0.8f;
        carBalance(car, &old);
    }
    nlPushUnitMatrix();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    nlCalcVector(&car->vel, &w);
    car->fcc = w.z;
    nlPopMatrix(1);
    carEntry(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    nlScaleVector(&w, &car->front, car->spin - spin);
    nlAddVector(&car->rot, &w);
    nlScaleVector(&car->rot, &car->rot, 0.997f);
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
}
