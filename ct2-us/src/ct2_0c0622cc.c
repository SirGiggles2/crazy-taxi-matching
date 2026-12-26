/* @unit 0C0622CC-0C062730 -macsave=1 +res00 +tail=FUN_0c062030 */
/* Customer groups: puts a new group on the street, everybody on free ground and apart from the others, and calls a group into the cab as soon as it is ready. */

typedef struct { float x, y, z; } VEC3;
typedef struct { float m[16]; } MTX;

struct PARTY;

/* one person of a group (0x100 bytes) */
typedef struct {
    int     w00[2];
    float   f08;
    int     w0c;
    int     id;             /* 0x10 */
    int     w14[10];
    unsigned int a0:1, a1:31;   /* 0x3c */
    MTX     mat;            /* 0x40, row 3 (0x70) is the position */
    int     state;          /* 0x80 */
    int     no;             /* 0x84 */
    int     seat;           /* 0x88 */
    int     face;           /* 0x8c */
    VEC3    scale;          /* 0x90 */
    int     w9c[4];
    struct PARTY *party;    /* 0xac */
    int     wb0[12];
    int     motion;         /* 0xe0 */
    int     motion2;        /* 0xe4 */
    VEC3    target;         /* 0xe8 */
    int     angle;          /* 0xf4 */
    int     delay;          /* 0xf8 */
    unsigned int b0:1, b1:1, look:1, b3:1, b4:1, b5:1, b6:1, b7:1;      /* 0xfc */
    unsigned int mo_on:1, b9:1, b10:1, b11:1, b12:1, b13:1, right:1, b15:1;
    unsigned int mo_ent:1, b17:15;
} MAN;

/* a group */
typedef struct PARTY {
    MAN    *man;
    int     num;
    int     n08;
    int     step;           /* 0x0c */
    int     result;         /* 0x10 */
    int     mood;           /* 0x14 */
    int     place;          /* 0x18 */
    int     w1c[9];
    VEC3    goal;           /* 0x40 */
    int     w4c[3];
    int     timer;          /* 0x58 */
    int     w5c;
    unsigned int f0:1, f1:1, f2:1, f3:1, f4:1, f5:1, f6:1, f7:1, f8:24; /* 0x60 */
} PARTY;

/* what a new group shall be */
typedef struct {
    int     id;
    int     num;
    VEC3   *pos;            /* 0x08 */
    float   scale;          /* 0x0c */
    int     flag;           /* 0x10 */
} PARTYREQ;

/* waits until a group can be called */
typedef struct {
    int     w00[5];
    PARTY  *party;          /* 0x14 */
    int     place;          /* 0x18 */
    int     timer;          /* 0x1c */
} WAIT;

/* result of the ground check */
typedef struct { VEC3 pos, normal; int w18; int kind; } HIT;

#define VMAT(mtx, r)  ((VEC3 *)((mtx).m + (r) * 4))

extern int    D_0c2b8148;
extern int    D_0c1ea840;
extern VEC3   D_0c10ccb8;
extern VEC3   D_0c10ccd0;
extern int  (*D_0c10f664[])(void);

extern int   FUN_0c061bae(void);
extern void  FUN_0c05b3d4(void *, int);
extern void *nlMalloc(int);
extern void  nlFree(void *);
extern void  FUN_0c073360(void);
extern void  nlPopMatrix(int);
extern void  nlRotateAY(int);
extern void  FUN_0c072290(VEC3 *, VEC3 *);
extern void  FUN_0c073c40(VEC3 *, VEC3 *, float);
extern void  nlAddVector(VEC3 *, VEC3 *);
extern float nlLength(VEC3 *, VEC3 *);
extern HIT  *FUN_0c029b12(VEC3 *, float);
void FUN_0c064766(MAN *p, int id, VEC3 *pos);
extern void  CalcShadow4Normal(VEC3 *, VEC3 *);
extern void  FUN_0c067eee(PARTY *, float);
extern void  FUN_0c060210(PARTY *);
extern void  nlCloseEvent(void *);
extern void *set_event(int, void (*)(WAIT *));
extern void  FUN_0c06ce0a(PARTY *);
extern void  FUN_0c040bec(int, int);

#pragma inline(rnd)
static int rnd(void)
{
    return D_0c10f664[D_0c1ea840]();
}

void FUN_0c061bcc(PARTY *g, PARTYREQ *req)
{
    int i, j, k, r, id, step, ok;
    HIT *hit;
    VEC3 pos, v, normal;

    D_0c2b8148 = 0;
    if (req->id < 0 || req->id >= 82) {
        id = 81;
    } else {
        id = req->id;
    }
    FUN_0c05b3d4(g, sizeof(PARTY));
    g->man = nlMalloc(req->num * sizeof(MAN));
    FUN_0c05b3d4(g->man, req->num * sizeof(MAN));
    g->num = g->n08 = req->num;
    FUN_0c073360();
    if (req->num > 1) {
        step = 0x10000 / req->num;
    }
    pos = *req->pos;
    for (i = 0; i < req->num; i++) {
        j = 0;
        ok = 0;
        normal = D_0c10ccd0;
        if (i) {
            do {
                FUN_0c073c40(&v, &D_0c10ccb8, 15.0f + (float)(rnd() % 4 * 2));
                if (j) {
                    nlRotateAY(rnd() & 0xc00);
                } else {
                    nlRotateAY(step);
                }
                FUN_0c072290(&v, &v);
                nlAddVector(&v, &pos);
                hit = FUN_0c029b12(&v, 18.0f);
                if (hit->kind != -1 && hit->kind != 0 && hit->kind != 2 && hit->kind != 4 && hit->kind != 6) {
                    for (k = 0; k < i; k++) {
                        if (nlLength(&hit->pos, VMAT(g->man[k].mat, 3)) > 15.0f) {
                            ok = 1;
                            pos = hit->pos;
                            normal = hit->normal;
                            break;
                        }
                    }
                    if (ok) {
                        break;
                    }
                }
                j++;
            } while (j < 16);
        } else {
            v = pos;
        }
        FUN_0c064766(&g->man[i], id, &v);
        g->man[i].party = g;
        g->man[i].no = i;
        g->man[i].seat = i;
        CalcShadow4Normal(&g->man[i].scale, &normal);
    }
    nlPopMatrix(1);
    FUN_0c067eee(g, req->scale);
    g->goal = *VMAT(g->man->mat, 3);
    g->f6 = req->flag ? 1 : 0;
}

void FUN_0c061e50(PARTY *g)
{
    if (g->man) {
        nlFree(g->man);
        g->man = 0;
        g->num = 0;
    }
}

#pragma inline(FUN_0c061e6e)
void FUN_0c061e6e(PARTY *g, int result)
{
    g->result = result;
    g->f0 = 1;
}

int FUN_0c061e7c(PARTY *g)
{
    int i, ok;

    ok = 0;
    if (FUN_0c061bae() == 0 && g->step == 1) {
        ok = 1;
        for (i = 0; i < g->num; i++) {
            if (g->man[i].state >= 6 && g->man[i].state <= 8) {
                ok = 0;
                break;
            }
        }
    }
    return ok;
}

void FUN_0c061efc(WAIT *e)
{
    int go = 0;

    if (FUN_0c061e7c(e->party)) {
        go = 1;
    }
    e->timer++;
    if (e->timer > 90) {
        go = 1;
    }
    if (go) {
        FUN_0c061e6e(e->party, 2);
        e->party->place = e->place;
        FUN_0c060210(e->party);
        nlCloseEvent(e);
    }
}

void FUN_0c061f54(PARTY *g, int place)
{
    WAIT *e;

    e = set_event(sizeof(WAIT), FUN_0c061efc);
    if (e) {
        e->party = g;
        e->place = place;
        e->timer = 0;
    }
}

void FUN_0c061f7e(PARTY *g, int place)
{
    if (FUN_0c061e7c(g)) {
        FUN_0c061e6e(g, 2);
        g->place = place;
        FUN_0c060210(g);
    } else {
        FUN_0c061f54(g, place);
    }
}

void FUN_0c061fba(PARTY *g, int lost, int place)
{
    int i;

    FUN_0c061e6e(g, 8);
    g->mood = 2 - lost;
    g->place = place;
    g->f3 = 0;
    for (i = 0; i < g->num; i++) {
        g->man[i].b15 = 0;
    }
    FUN_0c06ce0a(g);
}

void FUN_0c062004(PARTY *g)
{
    g->f4 = 1;
    FUN_0c040bec(3, 2);
}

/* Stand-ins: these functions stand behind this file's end in the same source file. */
extern void _builtin_sleep(void);
#define S5   _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep();
#define S25  S5 S5 S5 S5 S5
#define S250 S25 S25 S25 S25 S25 S25 S25 S25 S25 S25

void FUN_0c062030(void)
{
    S250 S250 S250 S250 S250 S250 S250 S250 S250 S250
}

void FUN_0c064766(MAN *p, int id, VEC3 *pos)
{
}
