/* @unit 0C0424C0-0C043278 +res00 */
/* Crazy Taxi 2 US 0C0424C0-0C043278: how traffic cars drive (names from Crazy Taxi 1) */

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

extern float D_0c0f1b84[16];
extern LANE *D_0c2abb7c;
extern int D_0c0c07b4[20];
extern int D_0c2abfc0;

int FUN_0c03fa18(int lane, int seg, int side, int n);
int FUN_0c041070(PCAR *car, int *ang);
void FUN_0c046d8c(int n, int side, int *lane, int *seg, VEC *pos);
void FUN_0c05c00c(VEC *ctl, VEC *out, float t);
int FUN_0c070e60(void);
void FUN_0c073e90(VEC *v);
void nlGetAverageVector(VEC *out, VEC *a, VEC *b, float s, float t);
int FUN_0c07ffac(int x);                /* abs */
int FUN_0c046466(void);                 /* random number */
void pcarRejoinLane(PCAR *car);
void FUN_0c042ba8(PCAR *car);
void FUN_0c0469e2(int n, VEC *pts, int num, int *seg, VEC *pos);
void FUN_0c046fde(int *lane, int *seg, int n);
void FUN_0c058ca6(int voice, int n);
void FUN_0c072290(VEC *in, VEC *out);
void FUN_0c073360(void);
void nlPopMatrix(int n);
void nlRotateAY(int ang);
float FUN_0c073b40(VEC *a, VEC *b);
void nlAddVector(VEC *a, VEC *b);
void nlSubVector(VEC *a, VEC *b);
void nlScaleUnitVector(VEC *out, VEC *in, float s);
float nlLength(VEC *a, VEC *b);

void FUN_0c0440a4(PCAR *car);

/* 60 frames a second: km/h to metres per frame */
#define KMH(x) ((x) * 1000.0f / 216000.0f)

/* pcarTurnSelect */
void FUN_0c0426b8(PCAR *car)
{
    int limit = 2;
    int n = *D_0c2abb7c[car->lane].num - 14;
    ROADKIND *kind;
    int turn;

    limit = n > limit ? n : limit;
    if (car->seg < limit && car->seg > 0) {
        car->flags &= ~0x7200;
    } else if (!(car->flags & 0x1000)) {
        car->flags |= 0x1000;
        car->flags &= ~0xc00;
        kind = D_0c2abb7c[car->lane].kind;
        if (kind->s6 != 0 && (FUN_0c046466() & 1)) {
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

/* pcarLaneChange */
void FUN_0c042798(PCAR *car)
{
    int n;
    int num;
    int seg;
    VEC *pts;

    if (car->flags & 0x8000) return;
    if (!(car->flags & 0xc00)) {
        int line;

        if ((line = D_0c2abb7c[car->lane].kind->next) != 0) {
            if (!(car->flags & 2)) {
                n = FUN_0c046466() & 1023;
            } else if (car->flags & 0x100) {
                n = 0;
            } else {
                n = 1;
            }
            if (n != 0) return;
            num = *D_0c2abb7c[car->lane].num;
            if (car->seg <= 23 || car->seg >= num - 23) return;
            seg = car->seg;
            pts = D_0c2abb7c[line].pts;
            num = *D_0c2abb7c[line].num;
            FUN_0c0469e2(2, pts, num, &seg, &car->pos);
            if (FUN_0c03fa18(line, seg - 2, 0, 8) == 0) {
                if (D_0c2abb7c[car->lane].kind->flags & 0x4000) {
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
                if (D_0c2abb7c[car->lane].kind->flags & 0x100000) return;
                car->flags |= 0x8000;
                car->i11c = 360;
            }
        } else if (car->flags & 2) {
            if (car->flags & 0x100) {
                if (D_0c2abb7c[car->lane].kind->flags & 0x100000) return;
                car->flags |= 0x8000;
                car->i11c = 360;
            }
        }
    } else {
        if (car->i11c != 0) car->i11c--;
        if (car->i11c == 150.0f) {
            car->i11c = 0;
        } else if (car->i11c < 330.0f && car->i11c > 150.0f) {
            num = *D_0c2abb7c[car->lane].num;
            if (car->seg > 23 && car->seg < num - 23) {
                int line = D_0c2abb7c[car->lane].kind->next;
                seg = car->seg;
                pts = D_0c2abb7c[line].pts;
                num = *D_0c2abb7c[line].num;
                FUN_0c0469e2(2, pts, num, &seg, &car->pos);
                if (FUN_0c03fa18(line, seg - 2, 0, 8) == 0) {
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
            FUN_0c046d8c(2, 0, &car->lane, &car->seg, &car->pos);
            if (FUN_0c03fa18(car->lane, car->seg - 2, 0, 8) == 0) {
                car->func = FUN_0c0440a4;
                car->flags &= ~16;
                car->fd0 = 1000.0f / car->weight * 0.01f + 0.06f;
            }
        }
    } else if ((FUN_0c046466() & 1023) == 0) {
        car->flags &= ~0xc00;
        if (D_0c2abb7c[car->lane].kind->flags & 0x4000) {
            car->flags |= 0x800;
        } else {
            car->flags |= 0x400;
        }
        car->i11c = 270;
    }
}

/* pcarDrive */
void FUN_0c042ba8(PCAR *car)
{
    int seg, lane;
    VEC *pts;
    int ang;
    VEC w;
    int side = 0;
    LANE *line;
    float step;
    int num, n, look;
    float speed, d;

    FUN_0c0426b8(car);
    if (car->flags & 0x200) side = 1;
    if (!(car->flags & 0x1000)) FUN_0c042798(car);
    FUN_0c046d8c(2, side, &car->lane, &car->seg, &car->pos);
    lane = car->lane;
    if ((car->flags & 0xc00) && car->i11c < 150.0f) {
        seg = (car->i11c >> 4) + car->seg + 3;
    } else {
        seg = car->seg + 3;
    }
    FUN_0c046fde(&lane, &seg, side);
    line = &D_0c2abb7c[lane];
    step = 0.05f;
    if (car->ibc > 0 && car->i114 >= 0) {
        if (seg < 1) {
            pts = D_0c2abb7c[car->lane].pts;
            num = *D_0c2abb7c[car->lane].num;
            car->target = pts[num - 1];
        } else if (seg < 3) {
            VEC ctl[4];
            float best, t;

            pts = D_0c2abb7c[car->lane].pts;
            num = *D_0c2abb7c[car->lane].num;
            ctl[0] = pts[num - 2];
            ctl[1] = pts[num - 1];
            line = &D_0c2abb7c[lane];
            pts = line->pts;
            seg = 0;
            ctl[2] = pts[seg];
            ctl[3] = *(pts + seg + 1);
            best = 3.4028234e38f;
            t = step;
            do {
                FUN_0c05c00c(ctl, &w, t);
                d = nlLength(&car->pos, &w);
                if (d < best) {
                    best = d;
                } else {
                    if (t >= 0.2f) {
                        w = ctl[2];
                    } else {
                        FUN_0c05c00c(ctl, &w, t + 0.2f);
                    }
                    break;
                }
                t += step;
            } while (t <= 1.0f);
            car->target = w;
        } else {
            VEC v;

            pts = line->pts;
            w = pts[seg];
            if (car->flags & 0x8000) {
                v = w;
                nlSubVector(&v, &pts[car->seg]);
                nlScaleUnitVector(&v, &v, 30.0f);
                FUN_0c073360();
                if (D_0c2abb7c[car->lane].kind->flags & 0x4000) {
                    nlRotateAY(0x4000);
                } else {
                    nlRotateAY(0xc000);
                }
                FUN_0c072290(&v, &v);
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
            if (car->seg > *D_0c2abb7c[car->lane].num - 7) {
                car->i11c = 0;
            } else {
                car->i11c--;
            }
        } else {
            car->flags &= ~0x8000;
        }
    }
    car->ic0 += FUN_0c041070(car, &ang);
    car->i88 = 0;
    car->flags &= ~0x100;
    if (!(car->flags & 0x8000)) {
        if (car->colli.flag & 1) {
            float hit = car->f70;

            if (hit > step || hit < -0.1f) car->i118 = 180;
        }
        if (car->i118 > 0) {
            car->i118--;
            car->fc4 = 0.0f;
            car->fc8 = 0.0f;
            return;
        }
        if (car->colli.mask & 0x160001) {
            car->i88 = 5;
            car->flags |= 0x100;
        } else {
            look = car->type < 15 ? 7 : 9;
            n = FUN_0c03fa18(car->lane, car->seg, side, look) >> 1;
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
            n = FUN_0c07ffac(ang);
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
                FUN_0c046fde(&lane, &seg, 0);
                pts = D_0c2abb7c[lane].pts;
                w = car->target;
                nlSubVector(&w, &car->pos);
                v = pts[seg];
                nlSubVector(&v, &car->target);
                v.y = 0.0f;
                w.y = 0.0f;
                FUN_0c073e90(&w);
                FUN_0c073e90(&v);
                d = _builtin_fabsf(FUN_0c073b40(&w, &v));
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
    speed = D_0c0f1b84[D_0c2abb7c[car->lane].kind->flags & 15];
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
            car->i120 = 120;
        } else if (D_0c2abfc0 < 1) {
            if (--car->i120 < 0) {
                car->i120 = FUN_0c070e60() & 511;
                FUN_0c058ca6(D_0c0c07b4[car->type], 2);
            }
        }
    }
}
