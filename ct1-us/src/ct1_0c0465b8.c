/* @unit 0C0465B8-0C0487FC -macsave=1 -extra=a=400 -round=zero +r01 */
typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;

typedef struct {
    VEC pos;                    /* 00 */
    VEC vec;                    /* 0C */
    float dist;                 /* 18 */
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
typedef struct { char pad00[100]; int i64; char pad68[16]; VEC pos; } PLAYER;

typedef struct { int start, end; } RANGE;
typedef struct { int wait; RANGE *at; int num; } STATION;      /* where the trains of a line stop */
typedef struct {
    char pad00[8];              /* 00 event header */
    PCAR *car;                  /* 08 */
    char pad0c[8];
    int kind;                   /* 14 */
    int shift[2];               /* 18 */
    int state[2];               /* 20 */
    VEC pos[2];                 /* 28 */
    int ang[2];                 /* 40 */
    int to[2];                  /* 48 */
    int timer[2];               /* 50 */
    int sound;                  /* 58 */
} CABLE;
typedef struct {
    char pad00[20];             /* 00 event header */
    int sound;                  /* 14 */
} TRAINCTL;

extern VEC D_0c0a35e8;
extern int D_0c29f7dc;
extern int D_0c2a2168;
extern LANE *D_0c2a4350;
extern PLAYER *D_0c29f7f0;
extern int D_0c2a2b04;
extern int D_0c2a2b08;
extern int D_0c2a2b0c;
extern int D_0c2a71f8;
extern RANGE D_0c0a26e4[3];
extern RANGE D_0c0a26fc[3];
extern int D_0c0a2714[3][4];
extern int D_0c62a1e8[];
extern STATION D_0c0f1898[4];       /* lines 59 to 62 */
extern float D_0c0c2d64[16];        /* speed of every kind of line */

int extRand(void);                 /* random number */
PCAR *nlSetEventNext(int size, void (*func)(PCAR *), PCAR *prev);
void nlCloseEvent(PCAR *car);
void KillColliObj(COLLI *c);
GROUND *GetCollision2D(VEC *pos, float h);
void GetRotVec4Ang(VEC *v, int x, int y, int z);
void courseStatusEntry(int lane, int seg);
void carResistance(PCAR *car);
void carColliReflection(PCAR *car);
void carEntry(PCAR *car);
int calcCheckExec(PCAR *car, int change);
void technicalCheck(PCAR *car);
void PcarEvInit(PCAR *car);
int convergeRot(short from, short to, float rate);
void getYXZrot(SVEC *ang);
void getNearLinkedLine(int n, int side, int *lane, int *seg, VEC *pos);
int nlArcTan2(float x, float y);
void nlCalcVector(VEC *in, VEC *out);
void nlGetTranslate(VEC *v);
void nlPushUnitMatrix(void);
void nlTranslate(float x, float y, float z);
void nlTranslateV(VEC *v);
void nlScaleVector(VEC *out, VEC *in, float s);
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
void nlUnitVector(VEC *v);

void *set_event(int size, void (*func)());
void getCoursePointMove(int *lane, int *seg, int n);
void nlGetAverageVector(VEC *a, VEC *b, float wa, float wb, VEC *out);
float nlLength(VEC *a, VEC *b);

int abs(int x);
int courseStatusGet(int lane, int seg, int from, int num);
int convergeRotLimit(short from, short to, float rate, float limit);
int dropOutCheck(PCAR *car);
void carSteering(PCAR *car);
int getSteering(PCAR *car, int *ang);
void carMultiCollision(PCAR *car, float h);
void carBalance(PCAR *car, VEC *v);
void cableCarDrive(PCAR *car);
void trainCarDrive(PCAR *car);
void getNearLineIndex(int n, VEC *pts, int num, int *seg, VEC *pos);
void Sound_Request(int voice, int n);
float nlInnerProduct(VEC *a, VEC *b);
void nlUnitMatrix(void);
void nlPushMatrix(int n);
void nlObjPutUseViewMatrix(int *model);

void cableControlExec(CABLE *p);
void trainControlExec(TRAINCTL *p);
void cableCarExec(PCAR *car);
void trainCarExec(PCAR *car);
void trainExec(PCAR *car);
void trailerExec(PCAR *car);

PCAR *TrainCarInit(int type, int lane, VEC *pos);

/* trainCarDrive: drives along the line, waits at the stations and behind the train in front */
void trainCarDrive(PCAR *car)
{
    LANE *lane;
    VEC *pts;
    STATION *st;
    int *cnt;
    RANGE *r;
    float top, d;
    int num, n, i, old;
    int near;
    VEC unused;

    lane = &D_0c2a4350[car->lane];
    num = *lane->num;
    pts = lane->pts;
    getNearLineIndex(1, pts, num, &car->seg, &car->pos);
    n = car->seg + 2;
    if (n >= num) n -= num;
    car->target.x += (pts[n].x - car->target.x) * 0.2f;
    car->target.y += (pts[n].y - car->target.y) * 0.2f;
    car->target.z += (pts[n].z - car->target.z) * 0.2f;
    old = car->i88;
    car->i88 = 0;
    if (*(int *)car->colli.pad24 & 0x3fff) {
        car->i88 = 5;
    } else {
        n = courseStatusGet(car->lane, car->seg, 0, 10);
        n >>= 1;
        if (n & 31) {
            car->i88 = 4;
        } else if (n) {
            car->i88 = 3;
        } else {
            i = 0;
            st = (STATION *)((char *)D_0c0f1898 + (char)((car->lane - 59) * 12));
            r = st->at;
            near = 0;
            for (cnt = &st->num; i < *cnt; r++, i++) {
                if (car->seg > r->start && car->seg < r->end) {
                    if (st->wait > 0) {
                        if (car->seg >= r->end - 2) {
                            st->wait--;
                            car->i88 = 4;
                        } else if (car->seg >= r->end - 10) {
                            car->i88 = 3;
                        } else {
                            car->i88 = 1;
                        }
                    }
                    near++;
                }
            }
            if (near == 0) {
                st->wait = (extRand() & 1) * 300;
            }
        }
    }
    car->ic0 += getSteering(car, &near);
    top = D_0c0c2d64[*D_0c2a4350[car->lane].kind & 15];
    switch (car->i88) {
    case 5:
    case 4:
        top = 0.0f;
        break;
    case 3:
        top = 0.92592603f;
        break;
    case 2:
        top = 1.8518521f;
        break;
    case 1:
        top = 2.7777782f;
        break;
    case 0:
        break;
    }
    car->fc8 = 0.0f;
    d = _builtin_fabsf(top - car->fcc);
    if (top == 0.0f) {
        car->fc4 = 0.0f;
        car->fc8 = car->fd0;
    } else {
        if (car->fcc <= top) {
            if (car->fc4 < car->fd0 * 2.0f) {
                car->fc4 += car->fd0 * 0.03f < 0.001f ? car->fd0 * 0.03f : 0.001f;
            }
        } else if (d < 0.23148151f) {
            car->fc4 *= 0.5f;
        } else {
            car->fc4 = 0.0f;
            if (d > 0.46296302f) {
                car->fc8 = car->fd0 * 0.5f;
            }
        }
        if (car->fc4 > car->fd0 * 2.0f) {
            car->fc4 = car->fd0;
        }
    }
    if (car->colli.dist < 800.0f) {
        if (car->i88 - old > 0) {
            if (car->i88 == 5) Sound_Request(0x90aa9, 1);
            if (car->i88 - old >= 3) {
                Sound_Request(0x60aa9, 1);
            } else if (car->i88 - old >= 2) {
                Sound_Request(0x50aa9, 1);
            }
        } else if (car->i88 - old < 0) {
            Sound_Request(0x40aa9, 1);
        }
    }
}

/* CableControlInit: the turntables at both ends of the cable car line, and two cable cars on each way */
void CableControlInit(int kind)
{
    CABLE *p;
    LANE *lane;

    D_0c2a2b04 = 0;
    p = set_event(sizeof(CABLE), cableControlExec);
    if (p == 0) return;
    p->kind = kind;
    p->shift[0] = 0;
    p->state[0] = 0;
    p->pos[0].x = 5300.0f;
    p->pos[0].y = 1370.2f;
    p->pos[0].z = 3100.0f;
    p->ang[0] = p->to[0] = 0;
    p->timer[0] = 0;
    p->shift[1] = 4;
    p->state[1] = 0;
    p->pos[1].x = 5150.0f;
    p->pos[1].y = -1049.8f;
    p->pos[1].z = 11530.0f;
    p->ang[1] = p->to[1] = 0x6000;
    p->timer[1] = 0;
    p->sound = 0;
    lane = &D_0c2a4350[288];
    TrainCarInit(15, 288, lane->pts + *lane->num - 10);
    TrainCarInit(15, 288, lane->pts + *lane->num - 160);
    lane = &D_0c2a4350[289];
    TrainCarInit(15, 289, lane->pts + *lane->num - 10);
    TrainCarInit(15, 289, lane->pts + *lane->num - 160);
}

/* trainControlInit: two trains on each of the two railways, not yet running */
void trainControlInit(void)
{
    TRAINCTL *p;
    PCAR *car;
    LANE *lane;
    int i;

    p = set_event(sizeof(TRAINCTL), trainControlExec);
    if (p == 0) return;
    p->sound = 0;
    D_0c2a2b08 = 0;
    for (i = 315; i < 317; i++) {
        lane = &D_0c2a4350[i];
        car = TrainCarInit(16, i, lane->pts + *lane->num - 10);
        car->flags &= ~1;
    }
    for (i = 317; i < 319; i++) {
        lane = &D_0c2a4350[i];
        car = TrainCarInit(19, i, lane->pts + *lane->num - 10);
        car->flags &= ~1;
    }
}

/* TrainCarInit */
PCAR *TrainCarInit(int type, int lane, VEC *pos)
{
    PCAR *car;

    car = set_event(sizeof(PCAR), type == 15 ? cableCarExec : trainCarExec);
    if (car != 0) {
        car->id = D_0c29f7dc++;
        D_0c2a2168++;
        car->type = type;
        car->lane = lane;
        if (pos == 0) {
            car->pos = *(D_0c2a4350[car->lane].pts + *D_0c2a4350[car->lane].num - 10);
        } else {
            car->pos = *pos;
        }
        PcarEvInit(car);
        car->fd0 = 1000.0f / car->weight * 0.01f + 0.06f;
        courseStatusEntry(car->lane, car->seg);
        calcCheckExec(car, car->flags);
        return car;
    }
    /* no return here: Sega's branch skips the move to r0, which still holds set_event's 0 */
}

/* TrailerInit */
void TrailerInit(PCAR *prev, int n)
{
    PCAR *car;
    GROUND *g;
    VEC *pts;
    VEC v;

    car = nlSetEventNext(sizeof(PCAR), trailerExec, prev);
    if (car == 0) return;
    car->id = D_0c29f7dc++;
    D_0c2a2168++;
    car->type = (extRand() & 1) + 12;
    car->lane = prev->lane;
    car->pos = prev->pos;
    car->seg = prev->seg;
    v.x = v.y = 0.0f;
    v.z = -(n * 100.0f);
    nlPushUnitMatrix();
    nlRotateAY(prev->ang.y);
    nlCalcVector(&v, &v);
    nlAddVector(&car->pos, &v);
    nlPopMatrix(1);
    PcarEvInit(car);
    if (car->lane == 0) {
        g = GetCollision2D(&car->pos, 30.0f);
        if (g->code != -1) {
            car->pos.y = g->y + 1.0f;
        }
    } else {
        pts = D_0c2a4350[car->lane].pts;
        car->pos.y = pts[car->seg].y + 1.0f;
    }
    car->vel = prev->vel;
    car->ang = prev->ang;
    courseStatusEntry(car->lane, car->seg);
    courseStatusEntry(car->lane, car->seg + 1);
    calcCheckExec(car, car->flags);
}

/* TrainInit */
void TrainInit(PCAR *prev, int n)
{
    PCAR *car;
    VEC *pts;
    VEC unused;

    car = nlSetEventNext(sizeof(PCAR), trainExec, prev);
    if (car == 0) return;
    car->id = D_0c29f7dc++;
    D_0c2a2168++;
    if (n == 5) {
        car->type = prev->type + 2;
    } else {
        car->type = prev->type + 1;
    }
    car->lane = prev->lane;
    car->seg = prev->seg - n * 6;
    getCoursePointMove(&car->lane, &car->seg, 0);
    pts = D_0c2a4350[car->lane].pts;
    car->pos = pts[car->seg];
    PcarEvInit(car);
    pts = D_0c2a4350[car->lane].pts;
    car->pos.y = pts[car->seg].y + 1.0f;
    car->vel = prev->vel;
    car->ang = prev->ang;
    courseStatusEntry(car->lane, car->seg);
    courseStatusEntry(car->lane, car->seg + 1);
    calcCheckExec(car, car->flags);
}

/* cableControlExec: the turntables at both ends of the cable car line */
void cableControlExec(CABLE *p)
{
    VEC v;
    int i, j, d, n;
    LANE *lane;
    int snd, near;
    PCAR *car;
    VEC *pts;

    n = D_0c29f7f0->i64;
    if (n < 0 || n > 5) return;
    for (i = 0; i < 2; i = i + 1) {
        switch (p->state[i]) {
        case 0:
            if (courseStatusGet(289 - i, *D_0c2a4350[289 - i].num - 1, 0, -16)) {
                p->state[i]++;
                pts = D_0c2a4350[289 - i].pts;
                j = *D_0c2a4350[289 - i].num;
                j -= 3;
                pts += j;
                p->ang[i] += 0x8000;
                p->to[i] = (unsigned short)nlArcTan2((pts + 2)->x - pts->x, (pts + 2)->z - pts->z);
            }
            break;
        case 1:
            if (p->ang[i] != p->to[i]) {
                p->ang[i] += convergeRotLimit(p->ang[i], p->to[i], 0.5f, 24.0f);
                if (abs((short)(p->ang[i] - p->to[i])) < 24) {
                    p->ang[i] = p->to[i];
                }
            } else {
                p->state[i]++;
            }
            break;
        case 2:
            car = (PCAR *)p;
            for (j = 0; j < 4; j++) {
                car = car->parent;
                if (car->lane == 289 - i && car->seg > 290 && _builtin_fabsf(car->fcc) < 0.002f) {
                    p->state[i]++;
                    pts = D_0c2a4350[288 + i].pts;
                    p->to[i] = (unsigned short)nlArcTan2(pts[2].x - pts->x, pts[2].z - pts->z);
                    p->timer[i] = 180;
                    break;
                }
            }
            break;
        case 3:
            if (--p->timer[i] == 0) {
                p->state[i]++;
            }
            break;
        case 4:
            if (p->ang[i] == p->to[i]) {
                p->state[i]++;
                p->timer[i] = 180;
            } else {
                d = convergeRotLimit(p->ang[i], p->to[i], 0.5f, 24.0f);
                if (abs(d) >= 24) {
                    p->ang[i] += d;
                } else {
                    p->ang[i] = p->to[i];
                }
                car = (PCAR *)p;
                for (j = 0; j < 4; j = j + 1) {
                    car = car->parent;
                    if (car->lane == 289 - i && car->seg > 290) {
                        nlPushUnitMatrix();
                        nlRotateAY(car->ang.y);
                        nlRotateAX(car->ang.x);
                        nlRotateAZ(car->ang.z);
                        nlRotateAY(d);
                        getYXZrot(&car->ang);
                        nlSubVector3op(&v, &car->colli.pos, &p->pos[i]);
                        nlUnitMatrix();
                        nlRotateAY(d);
                        nlCalcVector(&v, &v);
                        nlAddVector(&v, &p->pos[i]);
                        car->colli.pos = v;
                        nlPopMatrix(1);
                        break;
                    }
                }
            }
            break;
        case 5:
            if (--p->timer[i] == 0) {
                p->state[i]++;
            }
            break;
        case 6:
            p->state[i] = 0;
            break;
        }
        D_0c2a2b04 &= ~(15 << p->shift[i]);
        D_0c2a2b04 |= p->state[i] << p->shift[i];
        if (courseStatusGet(289 - i, *D_0c2a4350[289 - i].num - 17, 0, 23)) {
            courseStatusEntry(289 - i, *D_0c2a4350[289 - i].num - 18);
        }
    }
    if (courseStatusGet(289, 7, 0, 14) != 0) {
        courseStatusEntry(14, *D_0c2a4350[14].num - 2);
    }
    snd = near = 0;
    car = (PCAR *)p;
    for (j = 4; j; j--) {
        car = car->parent;
        if (car->type == 15 && car->colli.dist < 800.0f) {
            snd |= 1;
        }
    }
    for (i = 0; i < 2; i++) {
        if (nlLength(&D_0c29f7f0->pos, &p->pos[i]) < 800.0f && (p->state[i] == 1 || p->state[i] == 4)) {
            near |= 2;
        }
    }
    if (snd != (p->sound & 1)) {
        if (snd) {
            p->sound |= 1;
            Sound_Request(0x310a9, 1);
        } else {
            p->sound &= ~1;
            Sound_Request(0x410a9, 1);
        }
    }
    if (near != (p->sound & 2)) {
        if (near) {
            p->sound |= 2;
            Sound_Request(0x11a9, 1);
        } else {
            p->sound &= ~2;
            Sound_Request(0x111a9, 1);
        }
    }
    for (i = 0; i < 2; i++) {
        nlPushMatrix(0);
        nlTranslateV(&p->pos[i]);
        nlRotateAY(p->ang[i]);
        nlObjPutUseViewMatrix(D_0c62a1e8);
        nlPopMatrix(1);
    }
}

/* trainControlExec: starts and stops the sounds of the two trains */
void trainControlExec(TRAINCTL *p)
{
    VEC unused;
    int i;

    for (i = 0; i < 4; i++) {
        if (i >= 2 && D_0c2a71f8 == 0) {
            D_0c2a2b08 &= ~12;
        }
        if ((D_0c2a2b08 & (1 << i)) != (p->sound & (1 << i))) {
            if (D_0c2a2b08 & (1 << i)) {
                p->sound |= 1 << i;
                if (i == 0) {
                    Sound_Request(0x70aa9, 1);
                } else if (i == 1) {
                    Sound_Request(0x20aa9, 0);
                } else if (i == 2) {
                    Sound_Request(0x80aa9, 1);
                } else if (i == 3) {
                    Sound_Request(0xaa9, 0);
                }
            } else {
                p->sound &= ~(1 << i);
                if (i == 1) {
                    Sound_Request(0x30aa9, 0);
                } else if (i == 3) {
                    Sound_Request(0x10aa9, 0);
                }
            }
        }
    }
    D_0c2a2b08 = 0;
}

/* cableCarExec */
void cableCarExec(PCAR *car)
{
    VEC v, old;
    GROUND *g;
    float spin;
    int n;

    n = D_0c29f7f0->i64;
    if (n < 0 || n > 5) return;
    old = car->vel;
    technicalCheck(car);
    car->flags |= 13;
    cableCarDrive(car);
    if (car->flags & 8) {
        car->pos = car->colli.pos;
        car->vel = car->colli.vec;
        nlScaleVector(&car->rot, &car->rot, 0.2f);
        spin = nlInnerProduct(&car->rot, &car->front);
        car->spin = spin;
    }
    if (car->flags & 4) {
        car->vel.y -= 0.735f * 0.1f;
        if (car->life > 0) {
            car->life--;
            carSteering(car);
            carResistance(car);
        }
        nlScaleVector(&car->vel, &car->vel, 0.9998f);
        nlAddVector(&car->pos, &car->vel);
        g = GetCollision2D(&car->pos, 30.0f);
        if (g->code != -1) {
            car->normal = g->normal;
            car->ground = g->y;
            carMultiCollision(car, 28.5f);
            if (car->pos.y < car->ground) {
                car->pos.y = car->ground;
                carColliReflection(car);
                car->life += 5.0f;
            }
        } else {
            dropOutCheck(car);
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
    nlCalcVector(&car->vel, &v);
    car->fcc = v.z;
    nlPopMatrix(1);
    carEntry(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    nlScaleVector(&v, &car->front, car->spin - spin);
    nlAddVector(&car->rot, &v);
    nlScaleVector(&car->rot, &car->rot, 0.9f);
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
}

/* trailerExec */
void trailerExec(PCAR *car)
{
    VEC joint, old, v, dir;
    PCAR *prev;
    GROUND *g;
    int ang;

    technicalCheck(car);
    if (!(car->flags & 1)) {
        KillColliObj(&car->colli);
        nlCloseEvent(car);
        D_0c2a2168--;
        return;
    }
    prev = car->prev;
    nlPushUnitMatrix();
    nlTranslateV(&prev->pos);
    nlRotateAY(prev->ang.y);
    nlRotateAX(prev->ang.x);
    nlRotateAZ(prev->ang.z);
    nlTranslate(0.0f, prev->ff8 + prev->ffc, -32.0f);
    nlGetTranslate(&joint);
    nlPopMatrix(1);
    car->flags = prev->flags;
    car->fc8 = prev->fc8;
    old = car->pos;
    car->pos = car->colli.pos;
    car->vel = car->colli.vec;
    car->vel.y -= 0.735f * 0.1f;
    nlAddVector(&car->pos, &car->vel);
    g = GetCollision2D(&car->pos, 30.0f);
    if (g->code != -1) {
        car->normal = g->normal;
        car->ground = g->y;
        if (car->pos.y < car->ground) {
            car->pos.y = car->ground;
            carColliReflection(car);
        }
    }
    nlPushUnitMatrix();
    dir.x = dir.y = 0.0f;
    dir.z = 1.0f;
    nlSubVector3op(&v, &joint, &car->pos);
    nlUnitVector(&v);
    nlRotateV(&dir, &v);
    getYXZrot(&car->ang);
    nlPushUnitMatrix();
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    nlCalcVector(&car->normal, &v);
    car->ang.z = -nlArcTan2(v.x, v.y);
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlSubVector3op(&v, &joint, &car->pos);
    dir = v;
    nlScaleUnitVector(&dir, &dir, 100.0f);
    nlSubVector(&v, &dir);
    nlAddVector(&car->pos, &v);
    ang = convergeRot(car->ang.y, prev->ang.y, 1.0f);
    if (_builtin_fabsf((float)ang) > 12288.0f) {
        if (ang < 0) {
            ang += 0x3000;
        } else {
            ang += -0x3000;
        }
        nlPushUnitMatrix();
        nlSubVector3op(&v, &car->pos, &joint);
        nlRotateAY(ang);
        nlCalcVector(&v, &dir);
        nlAddVector3op(&car->pos, &joint, &dir);
        car->ang.y += ang;
        nlPopMatrix(1);
    }
    nlSubVector3op(&car->vel, &car->pos, &old);
    carResistance(car);
    nlScaleVector(&car->vel, &car->vel, 0.9998f);
    car->gang = car->ang;
    getNearLinkedLine(2, 0, &car->lane, &car->seg, &car->pos);
    nlPushUnitMatrix();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    nlCalcVector(&car->vel, &v);
    car->fcc = v.z;
    nlPopMatrix(1);
    carEntry(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    car->rot = D_0c0a35e8;
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
}

/* getCourseDistPoint: the point of the line at this distance */
VEC getCourseDistPoint(int dir, float dist, VEC *from, int lane, int seg)
{
    VEC cur, last, mid;
    int step;
    float d, old;

    getNearLinkedLine(2, 0, &lane, &seg, from);
    cur = D_0c2a4350[lane].pts[seg];
    if (dir >= 0) {
        step = 1;
    } else {
        step = -1;
    }
    for (;;) {
        seg += step;
        getCoursePointMove(&lane, &seg, 0);
        last = cur;
        cur = D_0c2a4350[lane].pts[seg];
        d = nlLength(from, &cur);
        if (d > dist) {
            old = d;
            while (1) {
                nlGetAverageVector(&cur, &last, 0.5f, 0.5f, &mid);
                d = nlLength(from, &mid);
                if (d > dist) {
                    cur = mid;
                } else {
                    last = mid;
                }
                d = _builtin_fabsf(d - dist);
                if (_builtin_fabsf(d - old) < 0.001f) break;
                old = d;
            }
            return mid;
        }
    }
}

/* trainCarExec: the engine of a train */
void trainCarExec(PCAR *car)
{
    VEC v, unused1, oldpos, old, unused2, unused3;
    GROUND *g;
    PCAR *p;
    float dist, spin;
    int i, j, seg;
    unsigned int k;

    technicalCheck(car);
    car->flags |= 12;
    dist = nlLength(&D_0c29f7f0->pos, &car->pos);
    if (dist < 3000.0f && ((car->type == 19 && D_0c2a71f8 != 0) || (car->type == 16 && D_0c2a2b0c == 1))) {
        if (!(car->flags & 1)) {
            car->flags |= 1;
            for (i = 5; i > 0; i--) {
                TrainInit(car, i);
            }
        }
    } else {
        if (car->flags & 1) {
            car->flags &= ~1;
            p = car;
            for (i = 0; i < 5; i++) {
                p = p->parent;
                p->flags &= ~1;
            }
        }
    }
    if (dist < 800.0f && car->fcc > 0.69444454f) {
        if (car->type == 16) {
            D_0c2a2b08 |= 3;
        } else if (car->type == 19) {
            D_0c2a2b08 |= 12;
        }
    }
    trainCarDrive(car);
    old = car->vel;
    if (car->flags & 8) {
        oldpos = car->pos;
        nlScaleVector(&car->rot, &car->rot, 0.2f);
        spin = nlInnerProduct(&car->rot, &car->front);
        car->spin = spin;
    }
    if (car->flags & 4) {
        car->vel.y -= 0.735f * 0.1f;
        if (car->life > 0) {
            car->life--;
            carSteering(car);
            carResistance(car);
        }
        nlScaleVector(&car->vel, &car->vel, 0.9998f);
        nlAddVector(&car->pos, &car->vel);
        g = GetCollision2D(&car->pos, 30.0f);
        if (g->code != -1) {
            car->normal = g->normal;
            car->ground = g->y;
            carMultiCollision(car, 45.0f);
            if (car->pos.y < car->ground) {
                car->pos.y = car->ground;
                carColliReflection(car);
                car->life += 5.0f;
            }
        } else {
            dropOutCheck(car);
        }
        if (car->life > 10) {
            car->life = 10;
        }
        car->life = 10;
        getNearLineIndex(2, D_0c2a4350[car->lane].pts, *D_0c2a4350[car->lane].num, &car->seg, &car->pos);
        nlSubVector3op(&old, &car->vel, &old);
        carBalance(car, &old);
        car->gang = car->ang;
    }
    nlPushUnitMatrix();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    nlCalcVector(&car->vel, &v);
    car->fcc = v.z;
    nlPopMatrix(1);
    carEntry(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    nlScaleVector(&v, &car->front, car->spin - spin);
    nlAddVector(&car->rot, &v);
    nlScaleVector(&car->rot, &car->rot, 0.9f);
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
    if (car->lane == 315) {
        for (k = 0; k < 3; k++) {
            if (car->seg >= D_0c0a26e4[k].start && car->seg <= D_0c0a26e4[k].end) {
                for (j = 0; j < 4; j++) {
                    courseStatusEntry(D_0c0a2714[k][j], *D_0c2a4350[D_0c0a2714[k][j]].num - 1);
                }
                break;
            }
        }
    } else if (car->lane == 316) {
        for (k = 0; k < 3; k++) {
            if (car->seg >= D_0c0a26fc[k].start && car->seg <= D_0c0a26fc[k].end) {
                for (j = 0; j < 4; j++) {
                    courseStatusEntry(D_0c0a2714[k][j], *D_0c2a4350[D_0c0a2714[k][j]].num - 1);
                }
                break;
            }
        }
    }
}

/* trainExec: a wagon */
void trainExec(PCAR *car)
{
    VEC joint, old, v, dir, front, tail;
    PCAR *prev;
    GROUND *g;

    technicalCheck(car);
    if (!(car->flags & 1)) {
        KillColliObj(&car->colli);
        nlCloseEvent(car);
        D_0c2a2168--;
        return;
    }
    prev = car->prev;
    nlPushUnitMatrix();
    nlTranslateV(&prev->pos);
    nlRotateAY(prev->ang.y);
    nlRotateAX(prev->ang.x);
    nlRotateAZ(prev->ang.z);
    nlTranslate(0.0f, prev->ff8 + prev->ffc, -85.0f);
    nlGetTranslate(&joint);
    nlPopMatrix(1);
    car->flags = prev->flags;
    car->fc8 = prev->fc8;
    car->i88 = prev->i88;
    old = car->pos;
    car->vel.y -= 0.735f * 0.1f;
    front = getCourseDistPoint(-1, 40.0f, &joint, car->lane, prev->seg);
    tail = getCourseDistPoint(-1, 90.0f, &front, car->lane, car->seg);
    g = GetCollision2D(&front, 10.0f);
    if (g->code != -1) {
        car->normal = g->normal;
        front.y = g->y;
        car->ground = g->y;
    }
    g = GetCollision2D(&tail, 10.0f);
    if (g->code != -1) {
        nlGetAverageVector(&car->normal, &g->normal, 0.5f, 0.5f, &car->normal);
        tail.y = g->y;
        car->ground = (g->y + car->ground) * 0.5f;
    }
    nlGetAverageVector(&front, &tail, 0.5f, 0.5f, &car->pos);
    nlPushUnitMatrix();
    dir.x = dir.y = 0.0f;
    dir.z = 1.0f;
    nlSubVector3op(&v, &front, &tail);
    nlUnitVector(&v);
    nlRotateV(&dir, &v);
    getYXZrot(&car->ang);
    nlPushUnitMatrix();
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    nlCalcVector(&car->normal, &v);
    car->ang.z = -nlArcTan2(v.x, v.y);
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlSubVector3op(&car->vel, &car->pos, &old);
    joint = getCourseDistPoint(1, 30.0f, &front, car->lane, car->seg);
    nlSubVector(&front, &joint);
    joint = getCourseDistPoint(1, 30.0f, &tail, car->lane, car->seg);
    nlSubVector(&tail, &joint);
    nlPushUnitMatrix();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    nlCalcVector(&front, &v);
    car->ic0 = nlArcTan2(v.x, v.z);
    nlCalcVector(&tail, &v);
    car->dang.y = nlArcTan2(v.x, v.z);
    nlPopMatrix(1);
    car->gang = car->ang;
    getNearLinkedLine(2, 0, &car->lane, &car->seg, &car->pos);
    nlPushUnitMatrix();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    nlCalcVector(&car->vel, &v);
    car->fcc = v.z;
    nlPopMatrix(1);
    carEntry(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    car->rot = D_0c0a35e8;
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
    if (nlLength(&D_0c29f7f0->pos, &car->pos) < 800.0f && car->fcc > 0.69444454f) {
        if (car->type <= 18) {
            D_0c2a2b08 |= 2;
        } else {
            D_0c2a2b08 |= 8;
        }
    }
}
