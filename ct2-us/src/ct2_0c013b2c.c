/* @unit 0C013B2C-0C014364 +res00 */
/* Crazy Taxi 2 US 0C013B2C-0C014364 */
/* car: keep the car on the course (lift it out of the ground, tip it off a wall, put it back on a road when it fell out),
   and where the player starts */

/* names the other files of this repo use for these */
#define GetCollisionFirst            FUN_0c0297f4
#define GetCollision2D               FUN_0c029b12
#define nlFastSinCos                 FUN_0c072150
#define nlCalcPoint                  FUN_0c072230
#define nlSetTranslate               FUN_0c0739a0
#define getNearLineIndexAll          FUN_0c0468aa
#define getNearLineIndex             FUN_0c0469e2

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { VEC pos; SVEC ang; short pad; } PLACE;         /* where the player starts */
typedef struct { VEC pos; VEC n; float t; int kind; } RESULT;   /* t: part of the move, or the height */
typedef struct { float dist; unsigned short next[2]; unsigned short prev; } LINK;
typedef struct { VEC *point; int *num; LINK *link; } LINE;      /* one line of the course */

typedef struct {
    char p00[0x30];
    float sink;                 /* 30: how far the wheel is pushed in */
    char p34[0x50];
} WHEEL;

typedef struct {
    char p00[0x70];
    VEC *tire;                  /* 70: where the four wheels stand under the car */
    char p74[8];
    VEC pos;                    /* 7C */
    SVEC ang;                   /* 88 */
    short p8e;
    VEC old;                    /* 90 */
    char p9c[0x5c];
    unsigned short yaw;         /* F8 */
    char pfa[6];
    VEC vel;                    /* 100 */
    VEC move;                   /* 10C */
    char p118[0x18];
    float radius;               /* 130: of a wheel */
    char p134[0x2c];
    float speed;                /* 160 */
    float turns;                /* 164: turns of a wheel in a minute */
    char p168[0x34];
    short dax, day, daz;        /* 19C: how fast the car tips */
    short p1a2;
    WHEEL wheel[4];             /* 1A4 */
} CAR;

extern PLACE D_0c097630[5];
extern PLACE D_0c097694[5];
extern PLACE D_0c0976f8;
extern PLACE D_0c09770c;
extern VEC D_0c097b20;                  /* zero */
extern int D_0c1179e4;                  /* how often the car was too deep in the ground */
extern CAR D_0c1739b4[];
extern int D_0c173d84;
extern int D_0c173d88;                  /* the ground under the first wheel that has one */
extern VEC D_0c1ea7a4;
extern int D_0c1ea81c;                  /* course */
extern int D_0c1ea820;
extern int D_0c1ea824;
extern PLACE D_0c28e4bc;
extern PLACE D_0c28ebec;
extern int D_0c2a2764;
extern LINE *D_0c2abb7c;

RESULT *GetCollisionFirst(VEC *pos, VEC *vel, float radius);
RESULT *GetCollision2D(VEC *pos, float h);
int FUN_0c03f154(int n);
float getNearLineIndexAll(int area, VEC *pos);
float getNearLineIndex(int mode, VEC *point, int num, int *index, VEC *pos);
void nlFastSinCos(int ang, float *s, float *c);
void nlCalcPoint(VEC *in, VEC *out);
void nlPushMatrix(void *m);
void nlPopMatrix(int n);
void nlSetTranslate(VEC *v);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlGetAverageVector(VEC *a, VEC *b, float wa, float wb, VEC *out);
float nlLength(VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);

void FUN_0c013b2c(CAR *car)
{
    VEC top[4], bottom[4];
    VEC front, back;
    VEC fwd, rev;
    VEC *tire, *p, *q;
    WHEEL *w;
    RESULT *col;
    float max = 0.0f;
    int wall, slide, none, hit;
    int n, i, index, kind, kind2;
    float t, t2, d, min;

    hit = none = slide = wall = 0;
    D_0c173d88 = -1;
    nlPushMatrix(0);
    nlSetTranslate(&car->pos);
    nlRotateAY(car->ang.y);
    nlRotateAX(car->ang.x);
    nlRotateAZ(car->ang.z);
    w = car->wheel;
    p = &top[0];
    q = &bottom[0];
    tire = car->tire;
    for (n = 4; n != 0; n--) {
        D_0c1ea7a4.x = tire->x;
        D_0c1ea7a4.y = car->radius - w->sink + -0.7f;
        D_0c1ea7a4.z = tire->z;
        nlCalcPoint(&D_0c1ea7a4, p);
        D_0c1ea7a4.x = tire->x;
        D_0c1ea7a4.y = 3.0f;
        D_0c1ea7a4.z = tire->z;
        nlCalcPoint(&D_0c1ea7a4, q);
        col = GetCollision2D(p, 20.0f);
        if (col->kind != -1) {
            if (D_0c173d88 == -1) {
                D_0c173d88 = col->kind;
            }
            if (col->t > p->y) {
                hit++;
                if (col->t - p->y > max) {
                    if (col->t - p->y + 1.0f < 25.0f || D_0c1179e4 > 20) {
                        max = col->t - p->y + 1.0f;
                        D_0c1179e4 = 0;
                    } else {
                        D_0c1179e4++;
                    }
                }
            }
            D_0c1ea7a4.x = 0.0f;
            D_0c1ea7a4.y = 35.0f;
            D_0c1ea7a4.z = 0.0f;
            col = GetCollisionFirst(p, &D_0c1ea7a4, 10.0f);
            if (col->kind == 22) {
                wall++;
            }
        } else {
            none++;
        }
        p++;
        tire++;
        q++;
        w++;
    }
    nlPopMatrix(1);
    if (hit > 0) {
        if (wall < 3) {
            car->day = 0;
            car->dax = 0;
            car->daz = 0;
            car->vel.y *= 0.1f;
            car->speed *= 0.1f;
        } else {
            max = 0.0f;
            hit = 0;
        }
    } else {
        nlGetAverageVector(&bottom[0], &bottom[1], 0.5f, 0.5f, &front);
        nlGetAverageVector(&bottom[2], &bottom[3], 0.5f, 0.5f, &back);
        nlSubVector3op(&fwd, &back, &front);
        col = GetCollisionFirst(&front, &fwd, 0.0f);
        t = col->t;
        kind = col->kind;
        if (col->kind == 22) {
            if (wall > 0) {
                car->daz = -1024;
            } else {
                car->daz = -512;
            }
            car->vel.y += 0.088f;
        } else {
            nlSubVector3op(&rev, &front, &back);
            col = GetCollisionFirst(&back, &rev, 0.0f);
            t2 = col->t;
            kind2 = col->kind;
            if (col->kind == 22) {
                if (wall > 0) {
                    car->daz = 1024;
                } else {
                    car->daz = 512;
                }
                car->vel.y += 0.088f;
            } else if (kind == 2 || kind == 6) {
                if (kind2 == 2 || kind2 == 6) {
                    if (t2 > t) {
                        car->speed -= 2.0f;
                        car->daz = -512.0f - (1.0f - t) * 512.0f;
                        car->vel.y += (1.8f - t) * 0.11f;
                        slide = 1;
                    } else {
                        car->speed += 2.0f;
                        car->daz = (1.0f - t2) * 512.0f + 512.0f;
                        car->vel.y += (1.8f - t2) * 0.11f;
                        slide = 1;
                    }
                } else {
                    car->speed += 2.0f;
                    car->daz = (1.0f - t) * 512.0f + 512.0f;
                    car->vel.y += (1.8f - t) * 0.11f;
                    slide = 1;
                }
            } else if (kind2 == 2 || kind2 == 6) {
                car->speed -= 2.0f;
                slide = 1;
                car->daz = -512.0f - (1.0f - t2) * 512.0f;
                car->vel.y += (1.8f - t2) * 0.11f;
            }
        }
        if (slide) {
            nlFastSinCos(car->yaw, &car->vel.x, &car->vel.z);
            car->vel.x *= car->speed;
            car->vel.z *= car->speed;
            car->move = car->vel;
            car->turns = car->speed * (1.0f / (car->radius * 6.283f)) * 3600.0f;
        }
    }
    if (hit == 0) {
        D_0c1179e4 = 0;
    }
    if (max > 0.0f) {
        D_0c1179e4 = 0;
        car->pos.y += max;
        car->old.y = car->pos.y;
    }
    if (none > 3) {
        if (D_0c1ea81c != 2) {
            if (D_0c1ea81c == 1) {
                if (D_0c173d88 >= 17) {
                    min = 99999.9f;
                    front = car->pos;
                    for (i = 0; i < 2; i++) {
                        d = getNearLineIndex(0, (D_0c2abb7c + i)[331].point, *(D_0c2abb7c + i)[331].num, &index, &front);
                        if (d < min) {
                            min = d;
                            car->pos = (D_0c2abb7c + i)[331].point[index];
                        }
                    }
                } else {
                    min = 99999.9f;
                    front = car->pos;
                    getNearLineIndexAll(D_0c1ea820 + D_0c1ea824, &front);
                    if (nlLength(&front, &car->pos) > min) {
                        car->pos = back;
                    } else {
                        car->pos = front;
                    }
                }
            } else {
                getNearLineIndexAll(D_0c1ea820 + D_0c1ea824, &car->pos);
            }
        } else {
            /* the cast is only there to match: with a plain &car->pos 60 instructions differ */
            getNearLineIndexAll(D_0c1ea820 + D_0c1ea824, (VEC *)&car->pos.x);
        }
        car->pos.y += 30.0f;
        car->old = car->pos;
        car->speed = car->turns = 0.0f;
        car->move = car->vel = D_0c097b20;
    }
    if (_builtin_fabsf(car->vel.y) > 16.5f) {
        if (car->vel.y > 18.0f) {
            car->vel.y = 18.0f;
        } else if (-18.0f > car->vel.y) {
            car->vel.y = -18.0f;
        } else {
            car->vel.y *= 0.85f;
        }
        car->move.y = car->vel.y;
    }
    if (_builtin_fabsf(car->speed) > 14.5f) {
        if (car->speed > 18.0f) {
            car->speed = 18.0f;
        } else if (-18.0f > car->speed) {
            car->speed = -18.0f;
        } else {
            car->speed *= 0.85f;
        }
        nlFastSinCos(car->yaw, &car->vel.x, &car->vel.z);
        car->vel.x *= car->speed;
        car->vel.z *= car->speed;
        car->move = car->vel;
        car->turns = car->speed * (1.0f / (car->radius * 6.283f)) * 3600.0f;
    }
}

/* the place where the player starts; the answer says if the course has to be set up for it */
int FUN_0c01422e(PLACE *place)
{
    switch (D_0c1ea820) {
    case 0:
    default:
        if (FUN_0c03f154(0) == 3) {
            *place = D_0c097630[D_0c2a2764 % 5];
        } else if (D_0c173d84 != 1) {
            *place = D_0c0976f8;
        } else {
            *place = D_0c28e4bc;
        }
        return 1;
        break;
    case 1:
        if (FUN_0c03f154(0) == 3) {
            *place = D_0c097694[D_0c2a2764 % 5];
        } else if (D_0c173d84 != 1) {
            *place = D_0c09770c;
        } else {
            *place = D_0c28ebec;
        }
        break;                  /* no value on this way out, as in Sega's code */
    case 2:
        *place = *(PLACE *)&D_0c1739b4[0].pos;
        return 0;
    }
}
