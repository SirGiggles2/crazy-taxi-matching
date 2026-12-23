/* @unit 0C036ED0-0C03793C +r01 -round=zero -extra=a=400 -macsave=1 */
/* Crazy Taxi 1 US 0C036ED0-0C03793C: street objects that a car can knock over */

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

typedef struct { int *mem; char p4[0x10]; PLACE *grp; FLY *fly; } GROUP;
typedef struct { char p0[0x78]; VEC pos; } CAR;

extern OBJ D_0c5e0600;
extern VEC D_0c095b68;
extern VEC D_0c095bbc;
extern KIND D_0c0ec998[];
extern struct { OBJ *obj; } *D_0c0ecf8c[];
extern float D_0c2734f0;                        /* nearer: put the group out */
extern float D_0c2734f4;                        /* farther: take an object away */
extern CAR D_0c176e4c[];
extern int D_0c1ebf54;
extern int D_0c2a2b10;
extern int D_0c177214;
extern int D_0c2734f8;                          /* first group */
extern int D_0c2734fc;                          /* last group + 1 */
extern PLACE *D_0c0ec990;                       /* the groups */
extern int CourseMode;
extern int MiniGame_No;


void Sound_Request(int no, int a);
float nlScalor(VEC *v);
void nlPushUnitMatrix(void);
void nlTranslateV(VEC *v);
void nlRotate(VEC *v, int ang);
void MultiRot4Vec(ROT *rot);
void nlObjPutUseViewMatrix(OBJ *obj);
void nlPopMatrix(int n);
void GetRotVec(ROT *rot);
void nlScaleVector(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
void CheckColliWall(FLY *p, float len);
void nlCalcPoint(VEC *in, VEC *out);
void nlCalcVector(VEC *in, VEC *out);
void nlScaleUnitVector(VEC *out, VEC *in, float s);
COL *GetCollision2D(VEC *pos, float r);
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
void nlSubVector(VEC *a, VEC *b);
float nlInnerProduct(VEC *a, VEC *b);
float nlScalor2(VEC *v);
void nlRotateAY(int ang);
void nlRotateAX(int ang);
void SetColliObj(FLY *p, int type);
void KillColliObj(FLY *p);
float nlLength(VEC *a, VEC *b);
void nlCloseEvent(void *e);
void *set_event(int size, void (*func)());
void *nlMalloc(int size);


void SetObjFly(FLY *p)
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
        if ((p->hit & 1) && p->obj != &D_0c5e0600 && p->power > k) {
            Sound_Request(p->kind->sound, 1);
        }
    }
    s = nlScalor(&p->spin);
    if (s <= 0.001f && p->state == 5) {
        p->spin = p->vel = p->v58 = D_0c095b68;
        p->state = 0;
    }
    if (p->state == 0 && p->dist >= 1000.0f) {
        return;
    }
    nlPushUnitMatrix();
    nlTranslateV(&p->pos);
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
    nlScaleVector(&p->vel, &p->vel, 0.98f);
    nlScaleVector(&p->spin, &p->spin, 0.96f);
    p->vel.y -= 0.16666667f;
    nlAddVector(&p->pos, &p->vel);
    CheckColliWall(p, p->kind->len);
    c = D_0c095b68;
    s = 0.0f;
    pts = p->kind->pts;
    part = p->kind->part;
    for (i = p->kind->num, sum = hits = 0; i != 0; part++, i--) {
        if (part->size < 0.0f) {
            nlCalcPoint(pts++, &v);
            nlOuterProduct(&p->rot.v[1], &D_0c095bbc, &t);
            nlOuterProduct(&p->rot.v[1], &t, &t);
            nlScaleUnitVector(&t, &t, -part->size);
            nlAddVector(&v, &t);
        } else {
            nlCalcVector(pts++, &v);
            v.y -= part->size;
            if (v.y > 0.0f) {
                goto next;
            }
            nlAddVector(&v, &p->pos);
        }
        col = GetCollision2D(&v, 10.0f);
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
        col = GetCollision2D(&v, 10.0f);
        n = col->n;
        nlScaleVector(&c, &c, 1.0f / (float)hits);
        nlSubVector(&c, &p->pos);
        p->pos.y -= s;
        nlOuterProduct(&p->spin, &c, &t);
        nlAddVector(&t, &p->vel);
        s = -nlInnerProduct(&t, &n);
        if (s > 0.0f) {
            if (p->state < 3) {
                f = nlInnerProduct(&n, &c);
                f *= -f;
                f += nlScalor2(&c);
                f = _builtin_sqrtf(f) * p->kind->grip;
                nlScaleVector(&q, &n, s);
                nlAddVector(&q, &t);
                nlScaleVector(&q, &q, k);
                s *= 1.6f;
                nlScaleVector(&t, &n, (1.0f - f) * s);
                nlSubVector(&t, &q);
                nlAddVector(&p->vel, &t);
                s *= f;
                nlScaleVector(&t, &n, s / p->kind->mass);
                nlSubVector(&t, &q);
                nlOuterProduct(&c, &t, &t);
                nlAddVector(&p->spin, &t);
                p->state++;
            } else {
                nlSubVector(&p->vel, &t);
                nlScaleVector(&t, &t, -0.3333333f / p->kind->mass);
                nlOuterProduct(&c, &t, &t);
                nlAddVector(&p->spin, &t);
                if (sum > 2) {
                    nlScaleVector(&p->spin, &p->spin, 0.9f);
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


void setObjPlace(PLACE *src, FLY *p)
{
    if (src->kind == -1) {
        return;
    }
    p->pos = src->pos;
    p->vel = D_0c095b68;
    p->dist = 0.0f;
    nlPushUnitMatrix();
    nlRotateAY(src->ang);
    nlRotateAX(D_0c0ec998[src->kind].ang);
    GetRotVec(&p->rot);
    nlPopMatrix(1);
    p->spin = D_0c095b68;
    p->rotp = &p->rot;
    p->v58 = D_0c095b68;
    if (src->kind == 17 || src->kind == 20 || src->kind == 19 || src->kind == 7 || src->kind == 16) {
        p->state = 0;
    } else {
        p->state = 1;
    }
    p->kind = &D_0c0ec998[src->kind];
    p->no = src->no;
    p->obj = D_0c0ecf8c[src->kind][src->no].obj;
    if (src->kind == 7 || src->kind == 8 || src->kind == 10 || src->kind == 14) {
        SetColliObj(p, 17);
    } else if (src->kind == 11 || src->kind == 12 || src->kind == 15 || src->kind == 16) {
        SetColliObj(p, 18);
    } else if (src->kind == 19) {
        SetColliObj(p, 19);
    } else if (src->kind == 20) {
        SetColliObj(p, 20);
    } else {
        SetColliObj(p, 16);
    }
}


void setObjGroupExec(GROUP *e)
{
    int i, n;
    PLACE *s;

    n = 0;
    for (i = 0; i < e->grp->kind; i++) {
        if (e->fly[i].state >= 0) {
            if (e->fly[i].dist > D_0c2734f4) {
                if (0) {}       /* no code, but it moves the next registers to Sega's */
                KillColliObj(&e->fly[i]);
                e->fly[i].state = -1;
            } else {
                SetObjFly(&e->fly[i]);
                n++;
            }
        }
    }
    if (nlLength(&e->grp->pos, &D_0c176e4c[0].pos) < D_0c2734f0) {
        if (n < e->grp->kind) {
            s = e->grp->next;
            for (i = 0; s != 0; i++) {
                if (e->fly[i].state == -1) {
                    setObjPlace(s, &e->fly[i]);
                    if (D_0c1ebf54 == 1 && D_0c2a2b10 == 0) {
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

void setObjGroupOpen(PLACE *g)
{
    GROUP *e;
    int *p;
    int i;

    if ((e = set_event(sizeof(GROUP), setObjGroupExec)) != 0) {
        if ((p = nlMalloc(g->kind * sizeof(FLY) + 4)) != 0) {
            e->mem = p;
            *p = 0;
            p++;
            e->grp = g;
            e->fly = g->fly = (FLY *)p;
            for (i = 0; i < g->kind; i++) {
                e->fly[i].state = -1;
            }
        } else {
            nlCloseEvent(e);
        }
    }
}

void ExecSetObject(void)
{
    int i;
    float len;

    if (CourseMode == 1) {
        if (D_0c177214 != 0) {
            D_0c2734f0 = 1000.0f;
            D_0c2734f4 = 1200.0f;
        } else {
            D_0c2734f0 = 1800.0f;
            D_0c2734f4 = 2000.0f;
        }
    }
    for (i = D_0c2734f8; i < D_0c2734fc; i++) {
        if (D_0c0ec990[i].kind > 0 && D_0c0ec990[i].fly == 0) {
            if ((len = nlLength(&D_0c0ec990[i].pos, &(*D_0c176e4c).pos)) < D_0c2734f0) {
                setObjGroupOpen(&D_0c0ec990[i]);
            }
        }
    }
}

void InitSetObject(void)
{
    int i, j;
    VEC *pts;
    PART *part;
    float r, len;

    for (i = 0; i < 28; i++) {
        r = 0.0f;
        pts = D_0c0ec998[i].pts;
        part = D_0c0ec998[i].part;
        for (j = 0; j < D_0c0ec998[i].num; j++) {
            len = nlScalor(pts++);
            if (part->size > 0.0f) {
                len += part->size;
            }
            if (len > r) {
                r = len;
            }
            part++;
        }
        D_0c0ec998[i].len = r;
        D_0c0ec998[i].grip = 2.5f / (r * r);
    }
    if (CourseMode == 2 && MiniGame_No != 9) {
        D_0c2734f0 = 3.4028235e+38f;
        D_0c2734f4 = 3.4028235e+38f;
    } else {
        D_0c2734f0 = 1800.0f;
        D_0c2734f4 = 2000.0f;
    }
    for (i = 0; i < 63; i++) {
        D_0c0ec990[i].fly = 0;
    }
    if (CourseMode == 0) {
        D_0c0ec990[24].next = 0;
        D_0c0ec990[24].kind = 0;
    }
    if (CourseMode == 2) {
        if (MiniGame_No == 3) {
            D_0c2734f8 = 0;
            D_0c2734fc = 1;
        } else if (MiniGame_No == 1) {
            D_0c2734f8 = 1;
            D_0c2734fc = 3;
        } else if (MiniGame_No == 8) {
            D_0c2734f8 = 3;
            D_0c2734fc = 4;
        } else if (MiniGame_No == 9) {
            D_0c2734f8 = 4;
            D_0c2734fc = 10;
        } else if (MiniGame_No == 14) {
            D_0c2734f8 = 10;
            D_0c2734fc = 24;
        } else {
            D_0c2734f8 = 24;
            D_0c2734fc = 58;
        }
    } else if (CourseMode == 1) {
        D_0c2734f8 = 0;
        D_0c2734fc = 63;
    } else {
        D_0c2734f8 = 0;
        D_0c2734fc = 58;
    }
}

/* the table was made for address 0D5F0000: move its links to where it is */
void MoveDefPosTbl(void)
{
    PLACE *p;
    int d;

    p = D_0c0ec990;
    d = D_0c0ec990 - (PLACE *)0x0d5f0000;
    for (; p < (PLACE *)0x0ce98000; p++) {
        if (p->next != 0) {
            p->next += d;
        }
    }
}
