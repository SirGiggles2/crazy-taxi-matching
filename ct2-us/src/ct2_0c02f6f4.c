/* @unit 0C02F6F4-0C02FE2C +res00 -macsave=1 */
/* Crazy Taxi 2 US 0C02F6F4-0C02FE2C: street objects that a car can knock over (names from Crazy Taxi 1) */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC v[2]; } ROT;
typedef struct { char p0[0x20]; unsigned int attr; char p24[0x20]; float alpha; } OBJ;
typedef struct { VEC pos; VEC n; float y; int hit; } COL;
typedef struct { int weight; float size; } PART;

struct FLY;

typedef struct {                /* one kind of object */
    VEC *pts;                   /* 00 */
    PART *part;                 /* 04 */
    int num;                    /* 08 */
    int ang;                    /* 0C */
    void (*func)(struct FLY *); /* 10 */
    int sound;                  /* 14 */
    float mass;                 /* 18 */
    float len;                  /* 1C */
    float grip;                 /* 20 */
} KIND;

typedef struct FLY {            /* one object */
    VEC pos;                    /* 00 */
    VEC vel;                    /* 0C */
    float dist;                 /* 18 */
    float power;                /* 1C */
    int hit;                    /* 20 */
    int p24;
    ROT *rotp;                  /* 28 */
    int p2c;
    ROT rot;                    /* 30 */
    VEC spin;                   /* 48 */
    KIND *kind;                 /* 54 */
    VEC v58;                    /* 58 */
    OBJ *obj;                   /* 64 */
    int state;                  /* 68 */
    int no;                     /* 6C */
} FLY;

typedef struct PLACE {          /* a place on the map, or the head of a group */
    VEC pos;                    /* 00 */
    int ang;                    /* 0C */
    short kind;                 /* 10, a group: how many */
    short no;                   /* 12 */
    struct PLACE *next;         /* 14 */
    int p18;
    FLY *fly;                   /* 1C */
} PLACE;

typedef struct { char p0[0x14]; PLACE *grp; FLY *fly; } GROUP;
typedef struct { char p0[0x7c]; VEC pos; } CAR;

extern OBJ D_0c446108;
extern VEC D_0c0a33cc;
extern VEC D_0c0a3420;
extern KIND D_0c127140[28];
extern struct { OBJ *obj; } *D_0c12775c[];
extern float D_0c277160;                        /* nearer: put the group out */
extern float D_0c277164;                        /* farther: take an object away */
extern CAR D_0c1739b4[];
extern int D_0c1ea840;
extern int D_0c2aa3f4;

void FUN_0c058ca6(int no, int a);                   /* Sound_Request */
float FUN_0c073c60(VEC *v);                         /* nlScalor */
void FUN_0c073360(void);                            /* nlPushUnitMatrix */
void FUN_0c073a60(VEC *v);                          /* nlTranslateV */
void nlRotate(VEC *v, int ang);
void MultiRot4Vec(ROT *rot);
void nlObjPutUseViewMatrix(OBJ *obj);
void nlPopMatrix(int n);
void GetRotVec(ROT *rot);
void FUN_0c073c40(VEC *out, VEC *in, float s);      /* nlScaleVector */
void nlAddVector(VEC *a, VEC *b);
void FUN_0c02be68(FLY *p, float len);               /* CheckColliWall */
void FUN_0c072230(VEC *in, VEC *out);               /* nlCalcPoint */
void FUN_0c072290(VEC *in, VEC *out);               /* nlCalcVector */
void nlScaleUnitVector(VEC *out, VEC *in, float s);
COL *FUN_0c029b12(VEC *pos, float r);               /* GetCollision2D */
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
void nlSubVector(VEC *a, VEC *b);
float FUN_0c073b40(VEC *a, VEC *b);                 /* nlInnerProduct */
float FUN_0c073c80(VEC *v);                         /* nlScalor2 */
void nlRotateAY(int ang);
void nlRotateAX(int ang);
void SetColliObj(FLY *p, int type);
void KillColliObj(FLY *p);
float nlLength(VEC *a, VEC *b);
void nlCloseEvent(void *e);

/* SetObjFly */
void FUN_0c02f6e8(FLY *p)
{
    VEC c, v, t, q, n;
    COL *col;
    VEC *pts;
    PART *part;
    int i, hits, sum;
    float k = 0.01f;
    float s, y, f;

    if (p->hit) {
        p->state = 1;
        if ((p->hit & 1) && p->obj != &D_0c446108 && p->power > k) {
            FUN_0c058ca6(p->kind->sound, 1);
        }
    }
    s = FUN_0c073c60(&p->spin);
    if (s <= 0.001f && p->state == 5) {
        p->spin = p->vel = p->v58 = D_0c0a33cc;
        p->state = 0;
    }
    if (p->state == 0 && p->dist >= 1000.0f) {
        return;
    }
    FUN_0c073360();
    FUN_0c073a60(&p->pos);
    if (s > 0.001f) {
        nlRotate(&p->spin, (int)(s * 65536.0f / 6.2831853f + 0.5f) & 0xffff);
    }
    MultiRot4Vec(&p->rot);
    if (p->dist < 1000.0f) {
        nlObjPutUseViewMatrix(p->obj);
    }
    if (p->state == 0) {
        nlPopMatrix(1);
        return;
    }
    GetRotVec(&p->rot);
    FUN_0c073c40(&p->vel, &p->vel, 0.98f);
    FUN_0c073c40(&p->spin, &p->spin, 0.96f);
    p->vel.y -= 0.16666667f;
    nlAddVector(&p->pos, &p->vel);
    FUN_0c02be68(p, p->kind->len);
    c = D_0c0a33cc;
    s = 0.0f;
    pts = p->kind->pts;
    part = p->kind->part;
    for (i = p->kind->num, sum = hits = 0; i != 0; part++, i--) {
        if (part->size < 0.0f) {
            FUN_0c072230(pts++, &v);
            nlOuterProduct(&p->rot.v[1], &D_0c0a3420, &t);
            nlOuterProduct(&p->rot.v[1], &t, &t);
            nlScaleUnitVector(&t, &t, -part->size);
            nlAddVector(&v, &t);
        } else {
            FUN_0c072290(pts++, &v);
            v.y -= part->size;
            if (v.y > 0.0f) {
                goto next;
            }
            nlAddVector(&v, &p->pos);
        }
        col = FUN_0c029b12(&v, 10.0f);
        if (col->hit != -1) {
            y = v.y - col->y;
            if (y < 0.0f) {
                nlAddVector(&c, &v);
                hits++;
                if (s > y) {
                    s = y;
                }
                sum += part->weight;
            }
        }
next:
        ;
    }
    if (hits != 0) {
        col = FUN_0c029b12(&v, 10.0f);
        n = col->n;
        FUN_0c073c40(&c, &c, 1.0f / (float)hits);
        nlSubVector(&c, &p->pos);
        p->pos.y -= s;
        nlOuterProduct(&p->spin, &c, &t);
        nlAddVector(&t, &p->vel);
        s = -FUN_0c073b40(&t, &n);
        if (s > 0.0f) {
            if (p->state < 3) {
                f = FUN_0c073b40(&n, &c);
                f *= -f;
                f += FUN_0c073c80(&c);
                f = _builtin_sqrtf(f) * p->kind->grip;
                FUN_0c073c40(&q, &n, s);
                nlAddVector(&q, &t);
                FUN_0c073c40(&q, &q, k);
                s *= 1.6f;
                FUN_0c073c40(&t, &n, (1.0f - f) * s);
                nlSubVector(&t, &q);
                nlAddVector(&p->vel, &t);
                s *= f;
                FUN_0c073c40(&t, &n, s / p->kind->mass);
                nlSubVector(&t, &q);
                nlOuterProduct(&c, &t, &t);
                nlAddVector(&p->spin, &t);
                p->state++;
            } else {
                nlSubVector(&p->vel, &t);
                FUN_0c073c40(&t, &t, -0.3333333f / p->kind->mass);
                nlOuterProduct(&c, &t, &t);
                nlAddVector(&p->spin, &t);
                if (sum > 2) {
                    FUN_0c073c40(&p->spin, &p->spin, 0.9f);
                    p->state = 5;
                }
            }
        } else {
            p->state = 1;
        }
    }
    nlPopMatrix(1);
    if (p->kind->func != 0) {
        p->kind->func(p);
    }
}

/* setObjPlace */
void FUN_0c02fb94(PLACE *src, FLY *p)
{
    if (src->kind == -1) {
        return;
    }
    p->pos = src->pos;
    p->vel = D_0c0a33cc;
    p->dist = 0.0f;
    FUN_0c073360();
    nlRotateAY(src->ang);
    nlRotateAX(D_0c127140[src->kind].ang);
    GetRotVec(&p->rot);
    nlPopMatrix(1);
    p->spin = D_0c0a33cc;
    p->rotp = &p->rot;
    p->v58 = D_0c0a33cc;
    if (src->kind == 17 || src->kind == 20 || src->kind == 19 || src->kind == 7 || src->kind == 16) {
        p->state = 0;
    } else {
        p->state = 1;
    }
    p->kind = &D_0c127140[src->kind];
    p->no = src->no;
    p->obj = D_0c12775c[src->kind][src->no].obj;
    if (src->kind == 7 || src->kind == 8 || src->kind == 10 || src->kind == 14) {
        SetColliObj(p, 22);
    } else if (src->kind == 11 || src->kind == 12 || src->kind == 15 || src->kind == 16) {
        SetColliObj(p, 23);
    } else if (src->kind == 19) {
        SetColliObj(p, 24);
    } else if (src->kind == 20) {
        SetColliObj(p, 25);
    } else {
        SetColliObj(p, 21);
    }
}

/* setObjGroupExec */
void FUN_0c02fcdc(GROUP *e)
{
    int i, n;
    PLACE *s;

    n = 0;
    for (i = 0; i < e->grp->kind; i++) {
        if (e->fly[i].state >= 0) {
            if (e->fly[i].dist > D_0c277164) {
                if (0) {}       /* no code, but it moves the next registers to Sega's */
                KillColliObj(&e->fly[i]);
                e->fly[i].state = -1;
            } else {
                FUN_0c02f6e8(&e->fly[i]);
                n++;
            }
        }
    }
    if (nlLength(&e->grp->pos, &D_0c1739b4[0].pos) < D_0c277160) {
        if (n < e->grp->kind) {
            s = e->grp->next;
            for (i = 0; s != 0; i++) {
                if (e->fly[i].state == -1) {
                    FUN_0c02fb94(s, &e->fly[i]);
                    if (D_0c1ea840 == 1 && D_0c2aa3f4 == 0) {
                        break;
                    }
                }
                s = s->next;
            }
        }
    } else if (n == 0) {
        e->grp->fly = 0;
        nlCloseEvent(e);
    }
}
