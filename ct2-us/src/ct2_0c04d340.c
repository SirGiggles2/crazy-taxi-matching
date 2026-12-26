/* @unit 0C04D340-0C04E470 -macsave=1 +res00 +asmfunc=FUN_0c04d5fa */
/* Not solved: FUN_0c04d5fa (47 instructions off): the build keeps Sega's instructions. */
/* Crazy Taxi 2 US 0C04D340-0C04E46A: people on the pavement: fill the places near the taxi, let them walk, jump away from the taxi and draw them */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } ANG;
typedef struct { unsigned int len; } MOTION;        /* frames */
typedef struct { MOTION *motion; float frame; float speed; } STEP;

typedef struct ext {            /* one person */
    VEC old;                    /* 00: where he was put */
    VEC pos;                    /* 0C */
    VEC vel;                    /* 18 */
    VEC shadow;                 /* 24 */
    int ang;                    /* 30 */
    short kind;                 /* 34: -1 not used */
    int place;                  /* 38: index in D_0c2af3cc, -1 none */
    int shade;                  /* 3C: draw the shadow */
    unsigned char set;          /* 40: 0 walks, 1 jumps away */
    unsigned char no;           /* 41 */
    unsigned short flags;       /* 42 */
    int len;                    /* 44: frames of the motion */
    float frame;                /* 48 */
    float speed;                /* 4C */
    float dist;                 /* 50: to the taxi, squared */
    int zone;                   /* 54 */
    int air;                    /* 58 */
    int walk;                   /* 5C: motion for walking */
    struct ext *next;           /* 60 */
} EXT;

typedef struct {                /* a place where people stand */
    int area;                   /* 00: -1 not used */
    VEC pos;                    /* 04 */
    float r;                    /* 10 */
    unsigned short num;         /* 14 */
    unsigned short type;        /* 16 */
    unsigned short seed;        /* 18 */
    short n;                    /* 1A: people now */
} PLACE;

typedef struct rec {            /* the same in the area's data */
    VEC pos;
    float r;                    /* 0C */
    char num;                   /* 10 */
    char type;                  /* 11 */
    short seed;                 /* 12 */
    struct rec *next;           /* 14 */
} REC;

typedef struct { VEC pos; VEC normal; int n18; int n1C; } GROUND;

typedef struct {
    char p0[0x7C];
    VEC pos;                    /* 7C */
    char p88[2];
    short dir;                  /* 8A */
    char p8C[0x6C];
    short yaw;                  /* F8 */
    char pFA[0x66];
    float speed;                /* 160 */
    char p164[0x38];
    short s19c;                 /* 19C */
    short s19e;                 /* 19E */
} CAR;

extern int D_0c1ea81c;              /* course; 2: the mini games */
extern int D_0c173d84;
extern CAR D_0c1739b4[];
extern VEC D_0c175e38;              /* eye position */
extern ANG D_0c175e50[];             /* camera: angles */
extern int D_0c175e5c[];            /* camera matrix */
extern int D_0c2abfc4;              /* current area */
extern int D_0c2abfd0[15];          /* extra areas, -1 ends */
extern int D_0c2ac1c8;              /* frames until the next cry */
extern EXT D_0c2ac1cc[128];
extern PLACE D_0c2af3cc[80];
extern int D_0c2afc8c;              /* place to fill next */
extern int D_0c2afc90;              /* area looked at */
extern unsigned int D_0c2afc94;     /* the way they turn */
extern int D_0c2afc98;              /* frames */
extern int D_0c2b7958[];
#define D_0c310000 ((REC **)0x0C310000)
extern int D_0c4f4988[];
extern int D_0c10a86c[];
extern int D_0c10a900[];
extern int D_0c10a910[];
extern int D_0c10a958[];
extern VEC D_0c10a9a0;
extern MOTION **D_0c12f348[];
extern int *D_0c12f350[];
extern int *D_0c12f398[];
extern int *D_0c12f3a4[];
extern int *D_0c12f3e4[];
extern unsigned int D_0c12f3f0[];
extern unsigned int D_0c12f3fc;     /* the seed */

void nlRotateAY(int ang);
void nlPopMatrix(int n);
void nlPushMatrix(float *m);
void nlUnitMatrix(void);
void nlGetMatrix(int *m);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlScaleUnitVector(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
void nlObjPutSetLightDirectionV(VEC *v);
void nlObjPutUseViewMatrix(int *obj);
void CalcShadow4Normal(VEC *out, VEC *n);
void CalcShadow2Matrix(VEC *v);
void FUN_0c026bd6(VEC *v);
void FUN_0c026c02(void);
GROUND *FUN_0c029b12(VEC *pos, float r);
void FUN_0c058ca6(int no, int a);
int FUN_0c05be5c(VEC *pos, float r);
void FUN_0c05d1b4(MOTION *motion, float frame, int a);
void FUN_0c05d1bc(int kind, int a);
void FUN_0c05f37e(STEP *step, int a, VEC *out);
int FUN_0c062270(void);
void FUN_0c072230(VEC *in, VEC *out);               /* nlCalcPoint */
void FUN_0c072290(VEC *in, VEC *out);               /* nlCalcVector */
void FUN_0c072b60(int *m);                          /* nlLoadMatrix */
void FUN_0c073360(void);                            /* nlPushUnitMatrix */
void FUN_0c073a60(VEC *v);                          /* nlTranslateV */
void FUN_0c073c40(VEC *out, VEC *in, float s);      /* nlScaleVector */
float FUN_0c073c60(VEC *v);                         /* nlScalor */
float FUN_0c073c80(VEC *v);                         /* nlScalor2 */
void FUN_0c075d50(void);
void FUN_0c075d60(int *obj);
void thunk_FUN_0c0765b0(void);

float _builtin_fabsf(float x);
int FUN_0c04dcf0(void);
void FUN_0c04e03c(void);
void FUN_0c04e152(EXT *e, int set, int no);
void FUN_0c04e192(EXT *e);
void FUN_0c04e3c0(EXT *e);
void FUN_0c04e43a(EXT *e);
int FUN_0c04e45e(VEC *pos, float *dist);
float FUN_0c04e526(EXT *e);
int FUN_0c04e64e(void);
float FUN_0c04e6a0(void);

void FUN_0c04d58c(void)
{
    int i;

    for (i = 0; i < 128; i++) {
        D_0c2ac1cc[i].kind = -1;
        D_0c2ac1cc[i].pos.x = 0.0f;
        D_0c2ac1cc[i].pos.y = 0.0f;
        D_0c2ac1cc[i].pos.z = 0.0f;
    }
    for (i = 0; i < 80; i++) {
        D_0c2af3cc[i].area = -1;
        D_0c2af3cc[i].pos.x = 0.0f;
        D_0c2af3cc[i].pos.y = 0.0f;
        D_0c2af3cc[i].pos.z = 0.0f;
        D_0c2af3cc[i].r = 0.0f;
        D_0c2af3cc[i].num = 0;
        D_0c2af3cc[i].type = 0;
        D_0c2af3cc[i].seed = 0;
        D_0c2af3cc[i].n = 0;
    }
    if (D_0c1ea81c != 2) {
        D_0c2ac1c8 = 0;
        D_0c2afc8c = 0;
        D_0c2afc90 = -1;
        D_0c2afc98 = 0;
    }
}

void FUN_0c04d5fa(void)
{
    VEC p;
    VEC d;
    VEC v;
    VEC w;
    float base, turn, dot, dy, rate;
    int i;
    EXT *e, *near, *far, *near_last, *far_last;
    GROUND *g;

    if (D_0c1ea81c == 2)
        return;
    if (FUN_0c04dcf0() == 0)
        FUN_0c04e03c();
    rate = _builtin_fabsf(D_0c1739b4->speed) * 30.0f;
    rate = rate * rate;
    turn = _builtin_fabsf((float)D_0c1739b4->s19e) / 384.0f;
    if (D_0c1739b4->speed < 0.0f)
        base = 6400.0f;
    else
        base = 900.0f;
    if (turn < 1.0f)
        turn = 1.0f;
    for (i = D_0c2afc98 % 4; i < 128; i = i + 4) {
        if (D_0c2ac1cc[i].kind == -1)
            goto next;
        e = &D_0c2ac1cc[i];
        e->zone = FUN_0c04e45e(&e->pos, &e->dist);
        if (e->zone == 3) {
            e->pos = e->old;
        } else {
            nlSubVector3op(&v, &e->pos, &D_0c1739b4->pos);
            FUN_0c073c40(&v, &v, 1.0f / FUN_0c073c60(&v));
            FUN_0c073360();
            w.x = 0.0f;
            w.y = 0.0f;
            w.z = 1.0f;
            nlRotateAY((unsigned short)D_0c1739b4->yaw);
            FUN_0c072230(&w, &w);
            nlPopMatrix(1);
            dot = w.x * v.x + w.z * v.z;
            dy = D_0c1739b4->pos.y - e->pos.y;
            dy *= dy;
            if (e->dist * turn < base + rate * dot * dot * (w.x * v.x + w.z * v.z) * 0.5f && dy < 400.0f && e->set == 0) {
                if (dot > 0.93f) {
                    if (D_0c1739b4->s19c > 768) {
                        if (D_0c1739b4->speed > 0.0f)
                            FUN_0c04e152(e, 1, 0);
                        else
                            FUN_0c04e152(e, 1, 1);
                    } else if (D_0c1739b4->s19c < -768) {
                        if (D_0c1739b4->speed > 0.0f)
                            FUN_0c04e152(e, 1, 1);
                        else
                            FUN_0c04e152(e, 1, 0);
                    } else {
                        if (FUN_0c04e526(e) > 0.0f)
                            FUN_0c04e152(e, 1, 1);
                        else
                            FUN_0c04e152(e, 1, 0);
                    }
                } else {
                    if (FUN_0c04e526(e) > 0.0f)
                        FUN_0c04e152(e, 1, 1);
                    else
                        FUN_0c04e152(e, 1, 0);
                }
                e->speed = 2.0f;
                e->frame = 10.0f;
                if (D_0c2ac1c8 == 0 || (FUN_0c04e64e() & 1)) {
                    FUN_0c058ca6(D_0c12f3e4[D_0c10a958[e->kind]][FUN_0c04e64e() % D_0c12f3f0[D_0c10a958[e->kind]]], 1);
                    D_0c2ac1c8 = 40;
                }
            }
        }
        p.x = e->pos.x + e->vel.x * 2.0f;
        p.y = e->pos.y + -0.122499995f;
        p.z = e->pos.z + e->vel.z * 2.0f;
        g = FUN_0c029b12(&p, 40.0f);
        if (g->n1C != -1 && g->n1C != 2 && g->n1C != 6) {
            if (!(e->pos.y > g->pos.y)) {
                if (g->pos.y - e->pos.y > 30.0f) {
                    FUN_0c04e43a(e);
                } else {
                    e->pos.y = g->pos.y;
                    e->vel.y = 0.0f;
                    e->air = 0;
                }
            } else {
                e->air = 1;
                if (e->vel.y > -0.16333333f)
                    e->vel.y = -0.16333333f;
            }
            if (g->n1C == 3 || g->n1C == 8 || g->n1C == 9 || g->n1C == 1 || g->n1C == 10) {
                CalcShadow4Normal(&e->shadow, &g->normal);
                e->shade = 1;
            } else {
                e->shade = 0;
            }
        } else {
            FUN_0c04e43a(e);
        }
    next:
        ;
    }
    if (D_0c2ac1c8 > 0)
        D_0c2ac1c8--;
    D_0c2afc94 = (unsigned short)(D_0c1739b4->yaw - D_0c1739b4->dir);
    if (D_0c2afc94 < 0x8000)
        D_0c2afc94 = (unsigned int)((float)(unsigned short)D_0c1739b4->dir + (float)D_0c2afc94 * 0.5f) & 0xFFFF;
    else
        D_0c2afc94 = (unsigned int)((float)(unsigned short)D_0c1739b4->yaw + (float)(0xFFFF - D_0c2afc94) * 0.5f) & 0xFFFF;
    near = far = 0;
    near_last = far_last = 0;
    for (i = 0; i < 128; i++) {
        if (D_0c2ac1cc[i].kind != -1) {
            e = &D_0c2ac1cc[i];
            FUN_0c04e192(e);
            switch (e->zone) {
            case 1:
            case 2:
                if (near_last == 0) {
                    near = near_last = e;
                } else {
                    near_last->next = e;
                    near_last = e;
                }
                e->next = 0;
                break;
            case 3:
            case 4:
                if (far_last == 0) {
                    far = far_last = e;
                } else {
                    far_last->next = e;
                    far_last = e;
                }
                e->next = 0;
                break;
            case 5:
            default:
                FUN_0c04e43a(e);
                break;
            }
        }
    }
    FUN_0c073360();
    FUN_0c072b60(D_0c175e5c);
    FUN_0c075d50();
    nlGetMatrix(D_0c2b7958);
    nlPopMatrix(1);
    FUN_0c073360();
    for (; near != 0; near = near->next) {
        if (FUN_0c05be5c(&near->pos, 15.0f))
            FUN_0c04e3c0(near);
    }
    nlPopMatrix(1);
    nlPushMatrix(0);
    FUN_0c073360();
    d.x = 0.0f;
    d.y = 0.0f;
    d.z = -1.0f;
    nlRotateAY(D_0c175e50->y);
    FUN_0c072230(&d, &d);
    nlPopMatrix(1);
    nlUnitMatrix();
    FUN_0c072b60(D_0c175e5c);
    FUN_0c026bd6(&p);
    FUN_0c072290(&p, &p);
    nlObjPutSetLightDirectionV(&p);
    nlRotateAY(D_0c175e50->y + 0x8000);
    thunk_FUN_0c0765b0();
    FUN_0c075d50();
    FUN_0c026c02();
    nlRotateAY(-D_0c175e50->y - 0x8000);
    for (; far != 0; far = far->next) {
        nlSubVector3op(&v, &far->pos, &D_0c175e38);
        v.y = 0.0f;
        nlScaleUnitVector(&v, &v, 1.0f);
        if (v.x * d.x + v.z * d.z > 0.2f) {
            if (FUN_0c05be5c(&far->pos, 15.0f)) {
                nlPushMatrix(0);
                FUN_0c073a60(&far->pos);
                nlRotateAY(D_0c175e50->y + 0x8000);
                FUN_0c075d60(D_0c12f350[far->kind]);
                nlPopMatrix(1);
            }
        }
    }
    nlPopMatrix(1);
    D_0c2afc98++;
}

int FUN_0c04dcf0(void)
{
    VEC v;
    int num;
    int n;
    int done;
    int i, k, ok;
    int *a;
    int seed;
    float r, q;
    PLACE *s;
    EXT *e;
    GROUND *g;

    done = 0;
    for (n = 0; n < 20; n++) {
        s = &D_0c2af3cc[D_0c2afc8c];
        if (s->area != -1 && s->n == 0) {
            ok = 0;
            if (D_0c2abfc4 == s->area) {
                ok = 1;
            } else {
                for (a = D_0c2abfd0; *a != -1; a++) {
                    if (*a == s->area) {
                        ok = 1;
                        break;
                    }
                }
            }
            if (ok == 0) {
                s->area = -1;
            } else {
                nlSubVector3op(&v, &D_0c1739b4->pos, &s->pos);
                v.y = FUN_0c073c80(&v);
                if (v.y > 160000.0f && v.y < 1960000.0f) {
                    k = 0;
                    i = 0;
                    if (D_0c1ea81c == 1 && D_0c173d84 == 1)
                        num = s->num - 2;
                    else
                        num = s->num - FUN_0c062270() / 2;
                    if (num > 0) {
                        e = D_0c2ac1cc;
                        seed = s->seed;
                        D_0c12f3fc = seed;
                        for (; i < num; i++) {
                            while (e->kind != -1) {
                                k++;
                                e++;
                                if (k >= 128)
                                    goto full;
                            }
                            if (k >= 128)
                                goto full;
                            e->old.y = s->pos.y;
                            q = (float)FUN_0c04e64e() * (1.0f / 32768.0f);
                            r = 5.0f + q * s->r;
                            q = (float)FUN_0c04e64e() * (1.0f / 32768.0f);
                            if (q < 0.5f)
                                r = -r;
                            e->old.x = s->pos.x + r;
                            q = (float)FUN_0c04e64e() * (1.0f / 32768.0f);
                            r = 5.0f + q * s->r;
                            q = (float)FUN_0c04e64e() * (1.0f / 32768.0f);
                            if (q < 0.5f)
                                r = -r;
                            e->old.z = s->pos.z + r;
                            g = FUN_0c029b12(&e->old, 40.0f);
                            e->old.y = g->pos.y;
                            e->pos = e->old;
                            e->vel.x = 0.0f;
                            e->vel.y = 0.0f;
                            e->vel.z = 0.0f;
                            e->ang = (unsigned short)D_0c1739b4[0].yaw;
                            e->place = D_0c2afc8c;
                            e->kind = D_0c12f398[s->type][FUN_0c04e64e() % D_0c10a86c[s->type]];
                            e->speed = 1.0f;
                            e->walk = D_0c12f3a4[D_0c10a910[e->kind]][FUN_0c04e64e() % D_0c10a900[D_0c10a910[e->kind]]];
                            FUN_0c04e152(e, 0, e->walk);
                            e->dist = 1000000.0f;
                            e->zone = 4;
                            e->next = 0;
                            CalcShadow4Normal(&e->shadow, &g->normal);
                            e->shade = 1;
                            done = 1;
                            s->n++;
                        }
                    full:
                        if (done)
                            break;
                    }
                }
            }
        }
        D_0c2afc8c++;
        if (D_0c2afc8c >= 80)
            D_0c2afc8c = 0;
    }
    return done;
}

void FUN_0c04e03c(void)
{
    int *area;
    int n, room, found, i;
    PLACE *s;
    REC *p;

    D_0c2afc90++;
    if (D_0c2afc90 >= 14 || D_0c2abfd0[D_0c2afc90] == -1) {
        area = &D_0c2abfc4;
        D_0c2afc90 = -1;
    } else {
        area = &D_0c2abfd0[D_0c2afc90];
    }
    found = 0;
    room = 0;
    for (i = 0; i < 80; i++) {
        if (D_0c2af3cc[i].area == -1)
            room++;
        if (*area == D_0c2af3cc[i].area) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        for (p = D_0c310000[*area], n = 0; p; p = p->next, n++)
            ;
        if (n >= room) {
            D_0c2afc90--;
        } else {
            i = 0;
            p = D_0c310000[*area];
            while (p) {
                while (D_0c2af3cc[i].area != -1)
                    i++;
                s = &D_0c2af3cc[i];
                s->area = *area;
                s->pos = p->pos;
                s->r = p->r;
                s->num = p->num;
                s->type = p->type;
                s->seed = p->seed;
                s->n = 0;
                p = p->next;
            }
        }
    }
}

void FUN_0c04e152(EXT *e, int set, int no)
{
    if (set != -1)
        e->set = set;
    if (no != -1)
        e->no = no;
    e->len = D_0c12f348[e->set][e->no]->len;
    e->frame = 0.0f;
    e->flags = 0x300;
}

void FUN_0c04e192(EXT *e)
{
    VEC d;
    STEP step;
    VEC v;
    float f;

    d.x = 0.0f;
    d.y = 0.0f;
    d.z = 0.0f;
    if (e->flags & 0x100) {
        e->flags &= 0xFF00;
        if ((unsigned short)(D_0c2afc94 - e->ang) < 0x8000u)
            e->ang += (float)(unsigned short)(D_0c2afc94 - e->ang) * 0.04f;
        else
            e->ang -= (float)(0xFFFF - (unsigned short)(D_0c2afc94 - e->ang)) * 0.04f;
        e->ang &= 0xFFFF;
        f = e->frame;
        e->frame += e->speed;
        step.motion = D_0c12f348[e->set][e->no];
        if (e->set == 0) {
            if (e->frame > (float)e->len - 1.0f) {
                e->frame -= (float)e->len - 1.0f;
                e->flags |= 2;
            }
            if (e->air) {
                e->vel.y += -0.040833333f;
                e->pos.y += e->vel.y;
            } else {
                e->vel.y = 0.0f;
            }
        } else {
            if (e->frame > (float)e->len - 1.0f) {
                e->frame = (float)e->len - 1.0f;
                e->flags |= 1;
                e->speed = 1.0f;
                FUN_0c04e152(e, 0, e->walk);
                e->vel.x = 0.0f;
                e->vel.z = 0.0f;
            } else {
                step.frame = f;
                step.speed = e->speed;
                FUN_0c05f37e(&step, 0, &d);
                FUN_0c073360();
                v = D_0c10a9a0;
                nlRotateAY(e->ang);
                FUN_0c073a60(&d);
                FUN_0c072230(&v, &v);
                e->vel.x = v.x * 1.6f;
                e->vel.z = v.z * 1.6f;
                if (e->air)
                    e->vel.y += -0.040833333f;
                else
                    e->vel.y = 0.0f;
                nlAddVector(&e->pos, &e->vel);
                nlPopMatrix(1);
            }
        }
    }
}

void FUN_0c04e3c0(EXT *e)
{
    if (e->flags & 0x200) {
        nlPushMatrix(0);
        FUN_0c073a60(&e->pos);
        nlRotateAY(e->ang);
        FUN_0c05d1b4(D_0c12f348[e->set][e->no], e->frame, 1);
        FUN_0c05d1bc(e->kind + 17, 1);
        if (e->shade) {
            CalcShadow2Matrix(&e->shadow);
            nlObjPutUseViewMatrix(D_0c4f4988);
        }
        nlPopMatrix(1);
    }
}

void FUN_0c04e43a(EXT *e)
{
    if (e->place >= 0)
        D_0c2af3cc[e->place].n--;
    e->place = -1;
    e->kind = -1;
}

int FUN_0c04e45e(VEC *pos, float *dist)
{
    VEC v;
    float d;

    nlSubVector3op(&v, &D_0c1739b4->pos, pos);
    d = FUN_0c073c80(&v);
    *dist = d;
    if (d < 160000.0f)
        return 1;
    if (d > 2560000.0f)
        return 0;
    nlSubVector3op(&v, &D_0c175e38, pos);
    if (FUN_0c073c80(&v) < 160000.0f)
        return 2;
    if (d > 2560000.0f)
        return 5;
    if (d > 1210000.0f)
        return 3;
    return 4;
}

float FUN_0c04e526(EXT *e)
{
    VEC v;
    VEC d;

    nlSubVector3op(&v, &e->pos, &D_0c1739b4->pos);
    FUN_0c073c40(&v, &v, 1.0f / FUN_0c073c60(&v));
    FUN_0c073360();
    d.x = 0.0f;
    d.y = 0.0f;
    d.z = -1.0f;
    nlRotateAY((unsigned short)D_0c1739b4[0].dir);
    FUN_0c072230(&d, &d);
    nlPopMatrix(1);
    d.y = d.z;
    d.z = d.x;
    d.x = -d.y;
    return d.x * v.x + d.z * v.z;
}

float FUN_0c04e5c0(EXT *e)
{
    VEC v;
    VEC d;

    nlSubVector3op(&v, &e->pos, &D_0c1739b4->pos);
    FUN_0c073c40(&v, &v, 1.0f / FUN_0c073c60(&v));
    FUN_0c073360();
    d.x = 0.0f;
    d.y = 0.0f;
    d.z = 1.0f;
    nlRotateAY((unsigned short)D_0c1739b4[0].yaw);
    FUN_0c072230(&d, &d);
    nlPopMatrix(1);
    return d.x * v.x + d.z * v.z;
}

void FUN_0c04e642(unsigned int seed)
{
    D_0c12f3fc = seed;
}

unsigned int FUN_0c04e648(void)
{
    return D_0c12f3fc;
}

int FUN_0c04e64e(void)
{
    D_0c12f3fc = D_0c12f3fc * 0x41C64E6D + 12345;
    return (D_0c12f3fc >> 16) & 0x7FFF;
}

float FUN_0c04e6a0(void)
{
    return (float)FUN_0c04e64e() * (1.0f / 32768.0f);
}
