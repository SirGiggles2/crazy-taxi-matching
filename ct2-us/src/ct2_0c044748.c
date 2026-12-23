/* Partial, not a build unit yet: 0C044748-0C0459B4, options +res00. */
typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;

typedef struct {
    VEC pos;                    /* 00 */
    VEC vec;                    /* 0C */
    float dist;                 /* 18 to the player */
    float speed;                /* 1C */
    int flag;                   /* 20 */
    int hit;                    /* 24 kinds of things touched */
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
typedef struct { char pad[124]; VEC pos; } RIDER;

typedef struct {
    int seg;                    /* 00 where the train is on its line */
    int count;                  /* 04 */
    PCAR *car;                  /* 08 0 while nobody is near */
} TRAIN;
typedef struct { int start, end; } STOP;
typedef struct {
    int time;                   /* 00 time left at the station */
    STOP *stop;                 /* 04 */
    int num;                    /* 08 */
} STATION;

extern int D_0c0c0848[2];
extern int D_0c0c08d0[3];
extern VEC D_0c0c1720;
extern VEC D_0c0c1740;
extern float D_0c0f1b84[16];
extern STATION D_0c12ae94[2];
extern int D_0c2a3ac0;
extern RIDER *D_0c2a3ad4;
extern int D_0c2a98ec;
extern int D_0c2aa3c8;
extern TRAIN D_0c2aa3cc[2];
extern int D_0c2aa3e4;
extern int D_0c2aa3e8;
extern int D_0c2aa3ec;
extern LANE *D_0c2abb7c;
extern int D_0c2abfbc;
extern int D_0c2abfc0;

PCAR *set_event(int size, void (*func)(PCAR *));
PCAR *nlSetEventNext(int size, void (*func)(PCAR *), PCAR *prev);
void nlCloseEvent(PCAR *car);
void KillColliObj(COLLI *c);
GROUND *FUN_0c029b12(VEC *pos, float h);
void GetRotVec4Ang(VEC *v, int x, int y, int z);
void FUN_0c03f9d0(int lane, int seg);
int FUN_0c03fa18(int lane, int seg, int from, int num);
void FUN_0c041178(PCAR *car);
void FUN_0c041298(PCAR *car);
void FUN_0c0415ba(PCAR *car);
void FUN_0c0423c8(PCAR *car);
int FUN_0c0435e2(PCAR *car, int change);
void FUN_0c043706(PCAR *car);
void FUN_0c0438c0(PCAR *car);
void FUN_0c0469e2(int n, VEC *pts, int num, int *seg, VEC *pos);
void FUN_0c046814(SVEC *ang);
void FUN_0c046d8c(int n, int side, int *lane, int *seg, VEC *pos);
void FUN_0c046fde(int *lane, int *seg, int n);
void FUN_0c058ca6(int voice, int n);
int nlArcTan2(float x, float y);
void FUN_0c072290(VEC *in, VEC *out);
void FUN_0c072600(VEC *v);
void FUN_0c073360(void);
void FUN_0c0739a0(VEC *v);
void FUN_0c073a30(float x, float y, float z);
void FUN_0c073a60(VEC *v);
float FUN_0c073b40(VEC *a, VEC *b);
void FUN_0c073c40(VEC *out, VEC *in, float s);
float FUN_0c073c60(VEC *v);
void FUN_0c073e90(VEC *v);
void nlPopMatrix(int n);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlRotateV(VEC *from, VEC *to);
void nlAddVector(VEC *a, VEC *b);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlGetAverageVector(VEC *a, VEC *b, float wa, float wb, VEC *out);
float nlLength(VEC *a, VEC *b);

PCAR *FUN_0c044edc(int type, int lane, VEC *pos);
void FUN_0c044f9a(PCAR *prev, int n);
void FUN_0c045284(PCAR *car);
void FUN_0c04586c(PCAR *car);

/* the stations start with their full waiting time */
void FUN_0c044940(int n)
{
    int i;

    if (n == 0) {
        D_0c2aa3c8 = 0;
        D_0c2aa3ec = 0;
        for (i = 0; i < 2; i++) {
            D_0c12ae94[i].time = 300;
        }
    }
}

/* moves both trains along their lines, makes one real when the player is near */
void FUN_0c044964(int n)
{
    int i, j;
    int seg, best;
    int *id;
    TRAIN *t;
    LANE *lane;
    PCAR *car;
    float min, d;
    int bit, change;

    if (n == 0) {
        for (i = 0, t = D_0c2aa3cc; i < 2; i = i + 1, t++) {
            t->seg = 0;
            t->count = 0;
            t->car = 0;
        }
        D_0c2aa3e4 = 0;
        D_0c2aa3e8 = 0;
    }
    id = D_0c0c0848;
    t = D_0c2aa3cc;
    lane = &D_0c2abb7c[*id];
    for (j = 2; j; lane++, t++, id++, j--) {
        min = 3.40282347e+38f;
        best = t->seg;
        for (i = 0, seg = best; i < 4; i = i + 1, seg += 500) {
            if (seg >= *lane->num) {
                seg -= *lane->num;
            }
            d = nlLength(&D_0c2a3ad4->pos, &lane->pts[seg]);
            if (min > d) {
                best = seg;
                min = d;
            }
        }
        if (t->seg != best) {
            t->seg = best;
        } else {
            best = -1;
        }
        if (D_0c2abfc0 != 0 && min < 3000.0f && best < 0) {
            if (t->car == 0) {
                car = FUN_0c044edc(27, *id, &lane->pts[t->seg]);
                car->flags |= 1;
                t->car = car;
                for (i = 5; i > 0; i--) {
                    FUN_0c044f9a(car, i);
                }
            }
        } else {
            if (t->car != 0) {
                t->car->flags &= ~1;
                t->car = 0;
            }
        }
        if (t->car != 0) {
            t->seg = t->car->seg;
            t->count = 0;
        } else {
            if (++t->count > 7.20000029f) {
                if (++t->seg >= *lane->num) {
                    t->seg = 0;
                }
                t->count = 0;
            }
        }
    }
    if (D_0c2abfbc == 0) {
        D_0c2aa3e8 &= ~3;
    }
    change = D_0c2aa3e4 ^ D_0c2aa3e8;
    for (i = 0; i < 2; i++) {
        bit = 1 << i;
        if (change & bit) {
            if (D_0c2aa3e8 & bit) {
                D_0c2aa3e4 |= bit;
                FUN_0c058ca6(D_0c0c08d0[i], 0);
            } else {
                D_0c2aa3e4 &= ~bit;
                if (i == 1) {
                    FUN_0c058ca6((D_0c0c08d0 + i)[1], 0);
                }
            }
        }
    }
    D_0c2aa3e8 = 0;
}

/* picks the speed of the train: signals, stations, cars on the rails */
void FUN_0c044ba0(PCAR *car)
{
    VEC v;
    int old;
    int state;
    STOP *stop;
    int i, num;
    int up;
    LANE *lane;
    STATION *s;
    int *count;
    float speed, d;
    VEC *pts;

    FUN_0c073360();
    FUN_0c0739a0(&car->pos);
    nlRotateAY(car->ang.y);
    nlRotateAX(car->ang.x);
    nlRotateAZ(car->ang.z);
    FUN_0c073a30(0.0f, 0.0f, 45.0f);
    FUN_0c072600(&v);
    nlPopMatrix(1);
    lane = &D_0c2abb7c[car->lane];
    pts = lane->pts;
    num = *lane->num;
    FUN_0c0469e2(1, pts, num, &car->seg, &v);
    old = car->i88;
    car->i88 = 0;
    if (car->colli.hit & 0xbffff) {
        car->i88 = 5;
    } else {
        state = FUN_0c03fa18(car->lane, car->seg, 0, 10) >> 1;
        if (state & 31) {
            car->i88 = 4;
        } else if (state) {
            car->i88 = 3;
        } else {
            s = &D_0c12ae94[car->lane - D_0c0c0848[0]];
            num = 0;
            for (i = 0, stop = s->stop, count = &s->num; i < *count; stop++, i++) {
                if (car->seg > stop->start && car->seg < stop->end) {
                    if (s->time > 0) {
                        if (car->seg >= stop->end - 2) {
                            s->time--;
                            car->i88 = 4;
                        } else if (car->seg >= stop->end - 10) {
                            car->i88 = 3;
                        } else {
                            car->i88 = 1;
                        }
                    }
                    num++;
                }
            }
            if (num == 0) {
                s->time = 300;
            }
        }
    }
    car->ic0 = 0;
    speed = D_0c0f1b84[*D_0c2abb7c[car->lane].kind & 15];
    switch (car->i88) {
    case 5:
    case 4:
        speed = 0.0f;
        break;
    case 3:
        speed = 0.92592591f;
        break;
    case 2:
        speed = 1.85185182f;
        break;
    case 1:
        speed = 2.77777767f;
        break;
    case 0:
        break;
    }
    car->fc8 = 0.0f;
    d = _builtin_fabsf(speed - car->fcc);
    if (speed == 0.0f) {
        car->fc4 = 0.0f;
        car->fc8 = car->fd0;
    } else {
        if (car->fcc <= speed) {
            if (car->fc4 < car->fd0 * 2.0f) {
                car->fc4 += 0.001f > car->fd0 * 0.03f ? car->fd0 * 0.03f : 0.001f;
            }
        } else {
            if (d < 0.231481478f) {
                car->fc4 *= 0.5f;
            } else {
                car->fc4 = 0.0f;
                if (d > 0.462962955f) {
                    car->fc8 = car->fd0 * 0.5f;
                }
            }
        }
        if (car->fc4 > car->fd0 * 2.0f) {
            car->fc4 = car->fd0;
        }
    }
    if (car->colli.dist < 800.0f) {
        up = car->i88 - old;
        if (up > 0) {
            if (up >= 3) {
                FUN_0c058ca6(0x409a9, 1);
            } else if (up >= 2) {
                FUN_0c058ca6(0x309a9, 1);
            }
        } else if (up < 0) {
            FUN_0c058ca6(0x209a9, 1);
        }
    }
}

/* TrainCarInit */
PCAR *FUN_0c044edc(int type, int lane, VEC *pos)
{
    PCAR *car;

    car = set_event(sizeof(PCAR), FUN_0c045284);
    if (car != 0) {
        car->id = D_0c2a3ac0++;
        D_0c2a98ec++;
        car->type = type;
        car->lane = lane;
        if (pos == 0) {
            car->pos = *(D_0c2abb7c[car->lane].pts + *D_0c2abb7c[car->lane].num - 10);
        } else {
            car->pos = *pos;
        }
        FUN_0c0438c0(car);
        car->fd0 = 1000.0f / car->weight * 0.01f + 0.06f;
        FUN_0c03f9d0(car->lane, car->seg);
        FUN_0c0435e2(car, car->flags);
        return car;
    }
    /* no return here: Sega's branch skips the move to r0, which still holds set_event's 0 */
}

/* TrainInit */
void FUN_0c044f9a(PCAR *prev, int n)
{
    PCAR *car;
    VEC *pts;
    VEC unused;

    car = nlSetEventNext(sizeof(PCAR), FUN_0c04586c, prev);
    if (car == 0) return;
    car->id = D_0c2a3ac0++;
    D_0c2a98ec++;
    if (n == 5) {
        car->type = prev->type + 2;
    } else {
        car->type = prev->type + 1;
    }
    car->lane = prev->lane;
    car->seg = prev->seg - n * 6;
    FUN_0c046fde(&car->lane, &car->seg, 0);
    pts = D_0c2abb7c[car->lane].pts;
    car->pos = pts[car->seg];
    FUN_0c0438c0(car);
    pts = D_0c2abb7c[car->lane].pts;
    car->pos.y = pts[car->seg].y + 1.0f;
    car->vel = prev->vel;
    car->ang = prev->ang;
    FUN_0c03f9d0(car->lane, car->seg);
    FUN_0c03f9d0(car->lane, car->seg + 1);
    FUN_0c0435e2(car, car->flags);
}

/* getCourseDistPoint: the point of the line at this distance */
VEC FUN_0c045108(int dir, float dist, VEC *from, int lane, int seg)
{
    VEC cur, last, mid;
    int step;
    float d, old;

    FUN_0c046d8c(2, 0, &lane, &seg, from);
    cur = D_0c2abb7c[lane].pts[seg];
    if (dir >= 0) {
        step = 1;
    } else {
        step = -1;
    }
    for (;;) {
        seg += step;
        FUN_0c046fde(&lane, &seg, 0);
        last = cur;
        cur = D_0c2abb7c[lane].pts[seg];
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

/* trainCarExec: the engine */
void FUN_0c045284(PCAR *car)
{
    VEC v, w, old, front, tail;
    int next, seg;
    GROUND *g;
    VEC *pt;
    PCAR *p;
    float spin, dist, len;

    FUN_0c043706(car);
    if (!(car->flags & 1)) {
        p = car;
        for (seg = 0; seg < 5; seg++) {
            p = p->parent;
            p->flags = p->flags & ~1;
        }
        KillColliObj(&car->colli);
        nlCloseEvent(car);
        D_0c2a98ec--;
        return;
    }
    dist = nlLength(&D_0c2a3ad4->pos, &car->pos);
    if (dist < 800.0f && car->fcc > 0.694444418f) {
        D_0c2aa3e8 |= 3;
    }
    FUN_0c044ba0(car);
    old = car->vel;
    if (car->flags & 8) {
        FUN_0c073c40(&car->rot, &car->rot, 0.2f);
        car->spin = spin = FUN_0c073b40(&car->rot, &car->front);
    }
    if (car->flags & 4) {
        car->vel.y -= 0.0735f;
        if (car->life > 0) {
            car->life--;
            FUN_0c041178(car);
            FUN_0c041298(car);
        }
        FUN_0c073c40(&car->vel, &car->vel, 0.9998f);
        FUN_0c073360();
        nlRotateAZ(-car->ang.z);
        nlRotateAX(-car->ang.x);
        nlRotateAY(-car->ang.y);
        FUN_0c072290(&car->vel, &v);
        dist = v.z;
        car->fcc = dist;
        nlPopMatrix(1);
        FUN_0c073360();
        FUN_0c0739a0(&car->pos);
        nlRotateAY(car->ang.y);
        nlRotateAX(car->ang.x);
        nlRotateAZ(car->ang.z);
        FUN_0c073a30(0.0f, 0.0f, 45.0f);
        FUN_0c072600(&front);
        nlPopMatrix(1);
        seg = car->seg;
        FUN_0c0469e2(2, D_0c2abb7c[car->lane].pts, *D_0c2abb7c[car->lane].num, &seg, &front);
        pt = &D_0c2abb7c[car->lane].pts[seg];
        nlSubVector3op(&v, pt, &front);
        next = seg + 1;
        FUN_0c046fde(&car->lane, &next, 0);
        nlSubVector3op(&w, &D_0c2abb7c[car->lane].pts[next], pt);
        len = FUN_0c073b40(&v, &w);
        if (len < 0.0f) {
            seg = next;
            nlSubVector3op(&v, &D_0c2abb7c[car->lane].pts[seg], &front);
        }
        len = FUN_0c073c60(&v);
        while (dist > len) {
            dist -= len;
            front = D_0c2abb7c[car->lane].pts[seg];
            seg++;
            FUN_0c046fde(&car->lane, &seg, 0);
            nlSubVector3op(&v, &D_0c2abb7c[car->lane].pts[seg], &front);
            len = FUN_0c073c60(&v);
        }
        len = dist / len;
        FUN_0c073c40(&v, &v, len);
        nlAddVector3op(&front, &front, &v);
        tail = FUN_0c045108(-1, 90.0f, &front, car->lane, car->seg);
        nlGetAverageVector(&front, &tail, 0.5f, 0.5f, &car->pos);
        g = FUN_0c029b12(&car->pos, 10.0f);
        if (g->code != -1) {
            car->normal = g->normal;
            car->ground = g->y;
            FUN_0c0415ba(car);
        }
        car->life = 10;
        FUN_0c0469e2(2, D_0c2abb7c[car->lane].pts, *D_0c2abb7c[car->lane].num, &car->seg, &car->pos);
        nlSubVector3op(&old, &car->vel, &old);
        FUN_0c073360();
        nlSubVector3op(&v, &front, &tail);
        FUN_0c073e90(&v);
        nlRotateV(&D_0c0c1740, &v);
        FUN_0c046814(&car->ang);
        FUN_0c073360();
        nlRotateAX(-car->ang.x);
        nlRotateAY(-car->ang.y);
        FUN_0c072290(&car->normal, &v);
        car->ang.z = -nlArcTan2(v.x, v.y);
        nlPopMatrix(1);
        nlPopMatrix(1);
        car->gang = car->ang;
    }
    FUN_0c0423c8(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    FUN_0c073c40(&v, &car->front, car->spin - spin);
    nlAddVector(&car->rot, &v);
    FUN_0c073c40(&car->rot, &car->rot, 0.9f);
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
}

/* trainExec: a wagon */
void FUN_0c04586c(PCAR *car)
{
    VEC joint, old, v, unused, front, tail;
    PCAR *prev;
    GROUND *g;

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
    FUN_0c073a30(0.0f, prev->ff8 + prev->ffc, -85.0f);
    FUN_0c072600(&joint);
    nlPopMatrix(1);
    car->flags = prev->flags;
    car->fc8 = prev->fc8;
    car->i88 = prev->i88;
    old = car->pos;
    car->vel.y -= 0.0735f;
    front = FUN_0c045108(-1, 40.0f, &joint, car->lane, prev->seg);
    tail = FUN_0c045108(-1, 90.0f, &front, car->lane, car->seg);
    nlGetAverageVector(&front, &tail, 0.5f, 0.5f, &car->pos);
    g = FUN_0c029b12(&car->pos, 10.0f);
    if (g->code != -1) {
        car->normal = g->normal;
        car->ground = g->y;
        FUN_0c0415ba(car);
    }
    FUN_0c073360();
    nlSubVector3op(&v, &front, &tail);
    FUN_0c073e90(&v);
    nlRotateV(&D_0c0c1740, &v);
    FUN_0c046814(&car->ang);
    FUN_0c073360();
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    FUN_0c072290(&car->normal, &v);
    car->ang.z = -nlArcTan2(v.x, v.y);
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlSubVector3op(&car->vel, &car->pos, &old);
    car->gang = car->ang;
    FUN_0c046d8c(2, 0, &car->lane, &car->seg, &car->pos);
    car->fcc = prev->fcc;
    FUN_0c0423c8(car);
    car->colli.pos = car->pos;
    car->colli.vec = car->vel;
    car->rot = D_0c0c1720;
    GetRotVec4Ang(&car->front, car->ang.x, car->ang.y, car->ang.z);
    car->hit = 0;
    if (nlLength(&D_0c2a3ad4->pos, &car->pos) < 800.0f && car->fcc > 0.694444418f) {
        D_0c2aa3e8 |= 2;
    }
}
