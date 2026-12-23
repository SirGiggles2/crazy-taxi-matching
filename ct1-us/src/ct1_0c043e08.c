/* @unit 0C043E08-0C044C30 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C043E08-0C044C30: how traffic cars drive */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;

typedef struct {
    VEC pos;                    /* 00 */
    VEC vec;                    /* 0C */
    float dist;                 /* 18 */
    float speed;                /* 1C */
    int flag;                   /* 20 */
    int mask;                   /* 24 */
    VEC *axis;                  /* 28 */
    int i2c;                    /* 2C */
} COLLI;

typedef struct PCAR {
    char pad00[8];              /* 00 event header */
    struct PCAR *parent;        /* 08 */
    void (*func)(struct PCAR *); /* 0C */
    char pad10[4];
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

typedef struct { int flags; short s4, s6, s8; unsigned short next; } ROADKIND;
typedef struct { VEC *pts; int *num; ROADKIND *kind; } LANE;

extern float D_0c0c2d64[16];
extern LANE *D_0c2a4350;
extern int D_0c0a25c8[4];

int courseStatusGet(int lane, int seg, int side, int n);
int getSteering(PCAR *car, int *ang);
void getNearLinkedLine(int n, int side, int *lane, int *seg, VEC *pos);
int nlRand(void);
void nlUnitVector(VEC *v);
void nlGetAverageVector(VEC *out, VEC *a, VEC *b, float s, float t);
int abs(int x);
int extRand(void);                 /* random number */
void pcarRejoinLane(PCAR *car);
void pcarDrive(PCAR *car);
void getNearLineIndex(int n, VEC *pts, int num, int *seg, VEC *pos);
void getCoursePointMove(int *lane, int *seg, int n);
void Sound_Request(int voice, int n);
void nlCalcVector(VEC *in, VEC *out);
void nlPushUnitMatrix(void);
void nlPopMatrix(int n);
void nlRotateAY(int ang);
float nlInnerProduct(VEC *a, VEC *b);
void nlAddVector(VEC *a, VEC *b);
void nlSubVector(VEC *a, VEC *b);
void nlScaleUnitVector(VEC *out, VEC *in, float s);
float nlLength(VEC *a, VEC *b);

void pcarExec(PCAR *car);

/* 60 frames a second: km/h to metres per frame */
#define KMH(x) ((x) * 0.01666667f * 0.2777778f)

void pcarTurnSelect(PCAR *car)
{
    int limit = 2;
    int n = *D_0c2a4350[car->lane].num - 14;
    ROADKIND *kind;
    int turn;

    limit = n > limit ? n : limit;
    if (car->seg < limit && car->seg > 0) {
        car->flags &= ~0x7200;
    } else if (!(car->flags & 0x1000)) {
        car->flags |= 0x1000;
        car->flags &= ~0xc00;
        kind = D_0c2a4350[car->lane].kind;
        if (kind->s6 != 0 && (extRand() & 1)) {
            car->flags |= 0x200;
        }
        if (!(car->flags & 0x200)) {
            turn = (kind->flags >> 16) & 3;
        } else {
            turn = (kind->flags >> 18) & 3;
        }
        if (turn == 2) {
            car->flags |= 0x4000;
        } else if (turn == 1) {
            car->flags |= 0x2000;
        }
    }
}

void pcarLaneChange(PCAR *car)
{
    int n;
    int num;
    int seg;
    VEC *pts;

    if (car->flags & 0x8000) return;
    if (!(car->flags & 0xc00)) {
        int line;

        if ((line = D_0c2a4350[car->lane].kind->next) != 0) {
            if (!(car->flags & 2)) {
                n = extRand() & 1023;
            } else if (car->flags & 0x100) {
                n = 0;
            } else {
                n = 1;
            }
            if (n != 0) return;
            num = *D_0c2a4350[car->lane].num;
            if (car->seg <= 23 || car->seg >= num - 23) return;
            seg = car->seg;
            pts = D_0c2a4350[line].pts;
            num = *D_0c2a4350[line].num;
            getNearLineIndex(2, pts, num, &seg, &car->pos);
            if (courseStatusGet(line, seg - 2, 0, 8) == 0) {
                if (D_0c2a4350[car->lane].kind->flags & 0x4000) {
                    car->flags |= 0x800;
                } else {
                    car->flags |= 0x400;
                }
                if (!(car->flags & 2)) {
                    car->i11c = 450;
                } else {
                    car->i11c = 360;
                }
            } else if (car->flags & 2) {
                car->flags |= 0x8000;
                car->i11c = 360;
            }
        } else if (car->flags & 2) {
            if (car->flags & 0x100) {
                car->flags |= 0x8000;
                car->i11c = 360;
            }
        }
    } else {
        if (car->i11c != 0) car->i11c--;
        if (car->i11c == 150.0f) {
            car->i11c = 0;
        } else if (car->i11c < 330.0f && car->i11c > 150.0f) {
            num = *D_0c2a4350[car->lane].num;
            if (car->seg > 23 && car->seg < num - 23) {
                int line = D_0c2a4350[car->lane].kind->next;
                seg = car->seg;
                pts = D_0c2a4350[line].pts;
                num = *D_0c2a4350[line].num;
                getNearLineIndex(2, pts, num, &seg, &car->pos);
                if (courseStatusGet(line, seg - 2, 0, 8) == 0) {
                    car->lane = line;
                    car->seg = seg;
                    car->i11c = 150;
                }
            }
        }
        if (!(car->flags & 2)) {
            if (car->i11c == 0 || car->fcc < KMH(100.0f)) {
                car->flags &= ~0xc00;
                car->i11c = 0;
            }
        } else {
            if (car->i11c == 0) {
                car->flags &= ~0xc00;
                car->i11c = 0;
            }
        }
    }
}

void pcarRejoinLane(PCAR *car)
{
    int change = car->flags & 0xc00;

    if (change == 0x400 || change == 0x800) {
        if (car->i11c > 150.0f) {
            car->i11c--;
        } else {
            getNearLinkedLine(2, 0, &car->lane, &car->seg, &car->pos);
            if (courseStatusGet(car->lane, car->seg - 2, 0, 8) == 0) {
                car->func = pcarExec;
                car->flags &= ~16;
                car->fd0 = 1000.0f / car->weight * 0.01f + 0.06f;
            }
        }
    } else if ((extRand() & 1023) == 0) {
        car->flags &= ~0xc00;
        if (D_0c2a4350[car->lane].kind->flags & 0x4000) {
            car->flags |= 0x800;
        } else {
            car->flags |= 0x400;
        }
        car->i11c = 270;
    }
}

/* point of the curve through four points, t from the second (0) to the third (1) */
VEC calcCurvePoint(VEC *ctl, float t)
{
    VEC v;
    float t1 = t - 1.0f;
    float t2 = t1 - 1.0f;
    float t3 = t1 + 2.0f;
    float c0 = -(t * t1 * t2 * (1.0f / 6.0f));
    float c1 = t1 * t2 * t3 * 0.5f;
    float c2 = -(t * t2 * t3 * 0.5f);
    float c3 = t * t1 * t3 * (1.0f / 6.0f);

    v.x = c0 * ctl[0].x + c1 * ctl[1].x + c2 * ctl[2].x + c3 * ctl[3].x;
    v.y = c0 * ctl[0].y + c1 * ctl[1].y + c2 * ctl[2].y + c3 * ctl[3].y;
    v.z = c0 * ctl[0].z + c1 * ctl[1].z + c2 * ctl[2].z + c3 * ctl[3].z;
    return v;
}

void pcarDrive(PCAR *car)
{
    int seg, lane;
    VEC *pts;
    int ang;
    VEC w;
    int side = 0;
    LANE *line;
    int num, n, look;
    float speed, d;

    pcarTurnSelect(car);
    if (car->flags & 0x200) side = 1;
    if (!(car->flags & 0x1000)) pcarLaneChange(car);
    getNearLinkedLine(2, side, &car->lane, &car->seg, &car->pos);
    lane = car->lane;
    if ((car->flags & 0xc00) && car->i11c < 150.0f) {
        seg = (car->i11c >> 4) + car->seg + 3;
    } else {
        seg = car->seg + 3;
    }
    getCoursePointMove(&lane, &seg, side);
    line = &D_0c2a4350[lane];
    if (car->ibc > 0 && car->i114 >= 0) {
        if (seg < 3) {
            VEC ctl[4];
            float best, t;

            pts = D_0c2a4350[car->lane].pts;
            num = *D_0c2a4350[car->lane].num;
            ctl[0] = pts[num - 2];
            ctl[1] = pts[num - 1];
            pts = D_0c2a4350[lane].pts;
            seg = 0;
            if (car->lane >= 283) {
                getNearLineIndex(0, pts, *D_0c2a4350[lane].num, &seg, &car->pos);
                seg += 2;
            }
            ctl[2] = pts[seg];
            ctl[3] = *(pts + seg + 1);
            best = 10000.0f;
            for (t = 0.05f; t <= 1.0f; t += 0.05f) {
                w = calcCurvePoint(ctl, t);
                d = nlLength(&car->pos, &w);
                if (d < best) {
                    best = d;
                } else {
                    w = calcCurvePoint(ctl, t + 0.2f);
                    break;
                }
            }
            car->target = w;
        } else {
            VEC v;

            pts = line->pts;
            w = pts[seg];
            if (car->flags & 0x8000) {
                v = w;
                nlSubVector(&v, &pts[car->seg]);
                nlScaleUnitVector(&v, &v, 30.0f);
                nlPushUnitMatrix();
                if (D_0c2a4350[car->lane].kind->flags & 0x4000) {
                    nlRotateAY(0x4000);
                } else {
                    nlRotateAY(0xc000);
                }
                nlCalcVector(&v, &v);
                nlAddVector(&w, &v);
                nlPopMatrix(1);
            }
            nlGetAverageVector(&car->target, &w, &car->target, 0.6f, 0.4f);
        }
    } else {
        pts = line->pts;
        w = pts[seg];
        nlGetAverageVector(&car->target, &w, &car->target, 0.7f, 0.3f);
    }
    if (car->flags & 0x8000) {
        if (car->i11c != 0) {
            car->i11c--;
        } else {
            car->flags &= ~0x8000;
        }
    }
    car->ic0 += getSteering(car, &ang);
    car->i88 = 0;
    car->flags &= ~0x100;
    if (!(car->flags & 0x8000)) {
        if (car->colli.flag & 1) {
            float hit = car->f70;
            if (hit > 0.05f || hit < -0.1f) car->i118 = 180;
        }
        if (car->i118 > 0) {
            car->i118--;
            car->fc4 = 0.0f;
            car->fc8 = 0.0f;
            return;
        }
        if (car->colli.mask & 0xe001) {
            car->i88 = 5;
            car->flags |= 0x100;
        } else {
            look = car->type < 10 ? 7 : 9;
            n = courseStatusGet(car->lane, car->seg, side, look) >> 1;
            look >>= 1;
            num = 32 - look;
            if (n & (0xffffffff << num >> num)) {
                car->i88 = 4;
                car->flags |= 0x100;
            } else if (n != 0) {
                car->i88 = 3;
                car->flags |= 0x100;
            }
        }
    }
    if (car->i88 == 0) {
        if (car->ibc > 0) {
            if (_builtin_fabsf(car->fcc) < car->fc4 * 2.0f) {
                car->i114++;
            } else if (car->i114 > 0) {
                car->i114--;
            } else if (car->i114 < 0) {
                car->i114++;
            }
            if (car->i114 > 120) {
                car->ibc = -1;
            }
            n = abs(ang);
            if (n > 0x1000) {
                car->i88 = 3;
            } else if (n > 0xd00) {
                car->i88 = 2;
            } else if (n > 0xa00) {
                car->i88 = 1;
            } else {
                VEC v;

                lane = car->lane;
                seg = car->seg + 8;
                getCoursePointMove(&lane, &seg, 0);
                pts = D_0c2a4350[lane].pts;
                w = car->target;
                nlSubVector(&w, &car->pos);
                v = pts[seg];
                nlSubVector(&v, &car->target);
                v.y = 0.0f;
                w.y = 0.0f;
                nlUnitVector(&w);
                nlUnitVector(&v);
                d = _builtin_fabsf(nlInnerProduct(&w, &v));
                if (d < 0.9f) {
                    car->i88 = 2;
                } else if (d < 0.95f) {
                    car->i88 = 1;
                }
            }
        } else {
            if (car->i114 == 0) {
                car->ibc = 1;
                car->i114 = -180;
            }
            car->i114--;
            car->i88 = 6;
        }
    }
    speed = D_0c0c2d64[D_0c2a4350[car->lane].kind->flags & 15];
    switch (car->i88) {
    case 6:
        speed = -KMH(150.0f);
        break;
    case 5:
    case 4:
        speed = 0.0f;
        car->i114 = 0;
        break;
    case 3:
        speed = KMH(150.0f);
        car->i114 = 0;
        break;
    case 2:
        if (speed > KMH(300.0f)) speed = KMH(300.0f);
        car->i114 = 0;
        break;
    case 1:
        if (speed > KMH(450.0f)) speed = KMH(450.0f);
        break;
    case 0:
        break;
    }
    if (car->flags & 2) {
        if (car->flags & 0x8000) {
            speed = speed * 1.3f > KMH(1000.0f) ? speed * 1.3f : KMH(1000.0f);
        } else if (car->i88 == 0) {
            speed = speed * 1.3f > KMH(1000.0f) ? speed * 1.3f : KMH(1000.0f);
        } else if (car->i88 <= 2) {
            speed *= 2.5f;
        }
    }
    car->fc8 = 0.0f;
    d = _builtin_fabsf(speed - car->fcc);
    if (speed == 0.0f) {
        car->fc4 = 0.0f;
        if (d > KMH(300.0f)) {
            car->fc8 = car->fd0 * 2.0f;
        } else {
            car->fc8 = car->fd0;
        }
    } else if (speed > 0.0f) {
        if (car->fcc <= speed) {
            if (car->fc4 < car->fd0 * 2.0f) {
                car->fc4 += car->fd0 * 0.03f < 0.001f ? car->fd0 * 0.03f : 0.001f;
            }
        } else {
            if (d < KMH(150.0f)) {
                car->fc4 *= 0.5f;
            } else {
                car->fc4 = 0.0f;
                if (d > KMH(300.0f)) {
                    car->fc8 = car->fd0 * 0.5f;
                }
            }
        }
        if (car->fc4 > car->fd0 * 2.0f) {
            car->fc4 = car->fd0;
        }
    } else if (speed < 0.0f) {
        if (d < KMH(150.0f)) {
            car->fc4 -= car->fd0 * 0.03f < 0.001f ? car->fd0 * 0.03f : 0.001f;
        } else {
            car->fc4 = 0.0f;
        }
    }
    if (car->colli.dist < 800.0f) {
        if (speed != 0.0f) {
            car->i120 = 0;
        } else if (car->i120++ == 120) {
            Sound_Request(D_0c0a25c8[car->type & 3], 2);
        } else if (car->i120 > (nlRand() & 15) + 240) {
            car->i120 = 120;
        }
    }
}
