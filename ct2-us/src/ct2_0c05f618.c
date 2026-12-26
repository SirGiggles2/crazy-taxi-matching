/* @unit 0C05F618-0C05FE88 -macsave=1 +res00 +tail=far_away +asmfunc=FUN_0c05efcc:0C05F82C,FUN_0c05f12c,FUN_0c05f4c8,FUN_0c05f6d4,FUN_0c05f6f8,FUN_0c05f6fe,FUN_0c05f72a,FUN_0c05f736 */
/* Not solved: FUN_0c05efcc (9 instructions off), FUN_0c05f4c8 (11 off), and FUN_0c05f12c, where only two constants are swapped. The build
   keeps Sega's instructions for them, and for the five small functions at the end, which are solved but stand between FUN_0c05f4c8 and its
   constants. */
/* Motions of the people: reads the values of a motion at a frame, blends two motions, sets the joints, and bends the one-piece skin of a body to them. */

typedef struct { float x, y, z; } VEC3;
typedef struct { float m[16]; } MTX;

/* the values of a motion: one curve for each axis of each joint */
typedef struct {
    int     type;
    int     flags;          /* 0x04 bit 1: angles */
} CURVE;

typedef struct {
    int     frames;
    int     num;            /* 0x04 how many curves */
    int     w08[2];
    int     curve[1];       /* 0x10 where they start, in words from here */
} MOTION;

/* what a hand or a face shows from a frame on */
typedef struct { float frame; int no; } KEY;

/* the part that every person has: the motion that plays */
typedef struct PLAY {
    MOTION *motion;         /* 0x00 */
    float   frame;          /* 0x04 */
    float   speed;          /* 0x08 */
    int     loop;           /* 0x0c */
    int     id;             /* 0x10 */
    MOTION *prev;           /* 0x14 the motion before this one */
    float   last;           /* 0x18 */
    float   rate;           /* 0x1c how far it has changed to the new motion, 0 to 1 */
    float   step;           /* 0x20 */
    KEY    *key1;           /* 0x24 */
    KEY    *key2;           /* 0x28 */
    void  (*blended)(struct PLAY *);    /* 0x2c */
    void  (*func)(struct PLAY *);       /* 0x30 */
    void  (*hook)(struct PLAY *);       /* 0x34 */
    void  (*after)(struct PLAY *);      /* 0x38 */
    unsigned int a0:1, a1:1, a2:1, end:1, a4:28;        /* 0x3c */
} PLAY;

/* two motions to blend */
typedef struct {
    MOTION *m1;
    float   frame1;
    MOTION *m2;             /* 0x08 */
    float   frame2;
    float   rate;           /* 0x10 */
} BLEND;

/* a point of the skin */
typedef struct {
    int     no;             /* where it stands in the model, in words */
    VEC3    pos;
    VEC3    normal;         /* 0x10 */
} POINT;

/* a part of a body (8 bytes) */
typedef struct { int obj, w04; } PART;

typedef union { int i; float f; } VALUE;

extern int    D_0c136770;
extern MTX    D_0c136778[];
extern POINT  D_0c1351e4[197];
extern int    D_0c1368cc[];
extern float  D_0c1368b8[];
extern MOTION *D_0c134e50;
extern VEC3   D_0c134e54;
extern MOTION D_0cb1bde0;
extern VEC3   D_0c2b7998[];
extern VEC3   D_0c2b7a7c[];
extern int    D_0c636f00[];
extern PART  *D_0c138d60[];
extern int   *D_0c138ea8[];

extern float FUN_0c05b422(float, int);
extern void  FUN_0c05b3d4(void *, int);
extern void  FUN_0c05b586(VEC3 *);
extern int   FUN_0c05b724(int, int, float);
extern void  FUN_0c072230(VEC3 *, VEC3 *);
extern void  FUN_0c072290(VEC3 *, VEC3 *);
extern void  FUN_0c073360(void);
extern void  FUN_0c073a30(float, float, float);
extern void  FUN_0c073a60(VEC3 *);
extern void  nlPushMatrix(MTX *);
extern void  nlPopMatrix(int);
extern void  nlGetMatrix(MTX *);
extern void  nlLoadMatrix8(MTX *);
extern void  nlQuickInvertMatrix(void);
extern void  nlObjPutUseViewMatrix(int *);

int FUN_0c05f6d4(KEY *k, float frame);

#define CURVE_OF(m, i)  ((CURVE *)((int *)(m) + (m)->curve[i]))

void FUN_0c05d118(CURVE *c, float frame, VALUE *v);
void FUN_0c05d156(MOTION *m, int loop, VEC3 *v, float frame);
void FUN_0c05d1bc(int id, int loop);

#pragma inline(FUN_0c05f72a)
void FUN_0c05f72a(PLAY *p);

void FUN_0c05ef18(void)
{
    VEC3 *v = D_0c2b7998;
    MTX *m0 = &D_0c136778[0];
    VEC3 w;

    FUN_0c073360();
    FUN_0c073a60(v);
    v++;
    nlPushMatrix(0);
    FUN_0c073a60(v);
    v++;
    FUN_0c05b586(v);
    v++;
    nlGetMatrix(&D_0c136778[1]);
    FUN_0c073a30(72.9291f, 0.0f, 0.0f);
    FUN_0c05b586(v);
    v++;
    nlGetMatrix(&D_0c136778[2]);
    FUN_0c073a30(51.6999f, 0.0f, 0.0f);
    FUN_0c05b586(v);
    v++;
    nlGetMatrix(&D_0c136778[3]);
    FUN_0c073a30(49.6636f, 0.0f, 0.0f);
    FUN_0c05b586(v);
    v++;
    nlGetMatrix(&D_0c136778[4]);
    nlPopMatrix(1);
    FUN_0c073a60(v);
    v++;
    FUN_0c05b586(v);
    nlGetMatrix(m0);
    nlPopMatrix(1);
}

void FUN_0c05efcc(void)
{
    int n;
    POINT *p;
    int *end;
    float *limit;
    MTX *m;

    if (D_0c136770) {
        p = D_0c1351e4;
        n = 197;
        limit = D_0c1368b8;
        end = D_0c1368cc;
        while (n > 0 ? 1 : 0) {
            p++;
            n--;
            if (p[-1].pos.z >= *limit && p->pos.z < *limit) {
                *end = p - D_0c1351e4;
                limit = limit + 1;
                end = end + 1;
            }
        }
        D_0c134e50 = &D_0cb1bde0;
        FUN_0c05d156(D_0c134e50, 0, D_0c2b7998, 0.0f);
        FUN_0c05ef18();
        p = D_0c1351e4;
        n = 197;
        nlPushMatrix(D_0c136778);
        nlQuickInvertMatrix();
        m = D_0c136778;
        end = D_0c1368cc;
        while (n > 0 ? 1 : 0) {
            FUN_0c072230(&p->pos, &p->pos);
            FUN_0c072290(&p->normal, &p->normal);
            p++;
            n--;
            if (p - D_0c1351e4 > *end) {
                m = m + 1;
                end = end + 1;
                nlLoadMatrix8(m);
                nlQuickInvertMatrix();
            }
        }
        nlPopMatrix(1);
        D_0c136770 = 0;
    }
}

void FUN_0c05f12c(void)
{
    POINT *p;
    int n = 197;
    int *end;
    MTX *m;
    int *obj;

    p = D_0c1351e4;
    FUN_0c05ef18();
    nlPushMatrix(D_0c136778);
    m = D_0c136778;
    end = D_0c1368cc;
    obj = D_0c636f00;
    while (n > 0) {
        int *q;
        int no = p->no;

        q = obj + no;
        FUN_0c072230(&p->pos, (VEC3 *)q);
        *q |= 1;
        q += 3;
        FUN_0c072290(&p->normal, (VEC3 *)q);
        p++;
        n--;
        if (p - D_0c1351e4 > *end) {
            m = m + 1;
            end = end + 1;
            nlLoadMatrix8(m);
        }
    }
    nlPopMatrix(1);
    nlObjPutUseViewMatrix(obj);
}

VEC3 *FUN_0c05f1b6(BLEND *b, int flags)
{
    int i, n, max;
    int rest = 0;
    int *c1, *c2;
    VALUE *out;
    float f1, f2, r1, r2;
    VALUE v1, v2;

    c1 = (int *)&((int **)b)[0][4];
    f1 = FUN_0c05b422(b->frame1, b->m1->frames);
    c2 = (int *)&((int **)b)[2][4];
    f2 = FUN_0c05b422(b->frame2, b->m2->frames);
    if (flags & 2) {
        n = 30;
    } else {
        int n1 = b->m1->num;
        int n2 = b->m2->num;

        if (n1 == n2) {
            n = n1;
        } else {
            if (n1 < n2) {
                n = n1;
                max = n2;
            } else {
                n = n2;
                max = n1;
            }
            rest = 1;
        }
    }
    r2 = b->rate;
    r1 = 1.0f - r2;
    out = (VALUE *)D_0c2b7998;
    for (i = 0; i < n; i++) {
        FUN_0c05d118((CURVE *)((int *)b->m1 + *c1), f1, &v1);
        FUN_0c05d118((CURVE *)((int *)b->m2 + *c2), f2, &v2);
        if (((CURVE *)((int *)b->m1 + *c1))->flags & 2) {
            out->i = (short)FUN_0c05b724(v1.i, v2.i, r1);
        } else {
            out->f = r1 * v1.f + r2 * v2.f;
        }
        c1++;
        c2++;
        out++;
    }
    if (rest) {
        int *q = (int *)D_0c2b7998 + n;
        int k = n;

        for (; k < max; k++, q++) {
            *q = 0;
        }
    }
    return D_0c2b7998;
}

void FUN_0c05f314(MOTION *m, int frame, VEC3 *v)
{
    int *c = m->curve;

    frame = (int)FUN_0c05b422((float)frame, m->frames);
    FUN_0c05d118((CURVE *)((int *)m + c[0]), (float)frame, (VALUE *)v);
    FUN_0c05d118((CURVE *)((int *)m + c[1]), (float)frame, (VALUE *)&v->y);
    FUN_0c05d118((CURVE *)((int *)m + c[2]), (float)frame, (VALUE *)&v->z);
}

/* how much a value changes in this frame */
void FUN_0c05f37e(PLAY *p, int no, VALUE *out)
{
    CURVE *c = CURVE_OF(p->motion, no);
    VALUE now, next;
    float g;

    g = FUN_0c05b422(p->frame, p->motion->frames);
    FUN_0c05d118(c, g, &now);
    g = FUN_0c05b422(p->frame + p->speed, p->motion->frames);
    FUN_0c05d118(c, g, &next);
    if (c->flags & 2) {
        out->i = next.i - now.i;
    } else {
        out->f = next.f - now.f;
    }
}

void FUN_0c05f3fe(PLAY *p, int no, VEC3 *v)
{
    FUN_0c05f37e(p, no, (VALUE *)&v->x);
    FUN_0c05f37e(p, no + 1, (VALUE *)&v->y);
    FUN_0c05f37e(p, no + 2, (VALUE *)&v->z);
}

VEC3 *FUN_0c05f42e(void)
{
    return D_0c2b7998;
}

VEC3 *FUN_0c05f434(void)
{
    return D_0c2b7a7c;
}

void FUN_0c05f43a(VEC3 *v)
{
    D_0c134e54 = *v;
}

void FUN_0c05f44c(PLAY *p, int id)
{
    FUN_0c05b3d4(p, sizeof(PLAY));
    p->speed = 1.0f;
    p->id = id;
}

void FUN_0c05f470(PLAY *p, MOTION *m, float frame, float time)
{
    if (time > 0.0f) {
        if (p->motion) {
        p->prev = m;
        p->last = frame;
        p->rate = 0.0f;
        p->step = 1.0f / time;
        p->a2 = 1;
        goto ok;
        }
    }
        p->motion = m;
        p->frame = frame;
        p->a2 = 0;
ok:
    p->loop = 0;
    FUN_0c05f72a(p);
    p->a0 = 0;
    p->a1 = 0;
    p->end = 0;
}

VEC3 *FUN_0c05f4c8(PLAY *p)
{
    BLEND b;
    int no;

    if (p->motion == 0) {
        return 0;
    }
    if (p->a2) {
        b.m1 = p->motion;
        b.frame1 = p->frame;
        b.m2 = p->prev;
        b.frame2 = p->last;
        b.rate = p->rate;
        if (!p->a1) {
            FUN_0c05f1b6(&b, p->loop);
        }
        p->rate += p->step;
        if (p->rate >= 1.0f) {
            p->motion = p->prev;
            p->frame = p->last;
            p->a2 = 0;
            if (p->blended) {
                p->blended(p);
                p->blended = 0;
            }
        }
    } else {
        if (!p->a1) {
            D_0c134e50 = p->motion;
            FUN_0c05d156(p->motion, p->loop, D_0c2b7998, p->frame);
        }
        if (!p->end) {
            p->frame += p->speed;
        }
        if (p->speed >= 0.0f) {
            if (p->frame >= (float)(p->motion->frames - 1)) {
                if (p->a0) {
                    p->frame = FUN_0c05b422(p->frame, p->motion->frames);
                } else {
                    p->frame = (float)(p->motion->frames - 1);
                    p->end = 1;
                }
                if (p->func) {
                    p->func(p);
                    p->func = 0;
                }
            }
        } else {
            if (p->frame <= 0.0f) {
                if (p->a0) {
                    p->frame = FUN_0c05b422(p->frame, p->motion->frames);
                } else {
                    p->frame = 0.0f;
                    p->end = 1;
                }
                if (p->func) {
                    p->func(p);
                    p->func = 0;
                }
            }
        }
    }
    if (p->hook) {
        p->hook(p);
        p->hook = 0;
    }
    if (!p->a1) {
        if (p->key1) {
            no = FUN_0c05f6d4(p->key1, p->frame);
            D_0c138d60[p->id][5].obj = D_0c138ea8[p->id][no];
        }
        if (p->key2) {
            no = FUN_0c05f6d4(p->key2, p->frame);
            D_0c138d60[p->id][8].obj = D_0c138ea8[p->id][no + 4];
        }
        FUN_0c05d1bc(p->id, p->loop);
    }
    if (p->after) {
        p->after(p);
        p->after = 0;
    }
    return D_0c2b7998;
}

int FUN_0c05f6d4(KEY *k, float frame)
{
    int no = 0;

    for (; k->frame < 3.40282347e+38f; k++) {
        if (k->frame <= frame && k[1].frame > frame) {
            no = k->no;
            break;
        }
    }
    return no;
}

void FUN_0c05f6f8(PLAY *p, KEY *key1, KEY *key2)
{
    p->key1 = key1;
    p->key2 = key2;
}

void FUN_0c05f6fe(PLAY *p)
{
    p->key1 = 0;
    p->key2 = 0;
    D_0c138d60[p->id][5].obj = D_0c138ea8[p->id][0];
    D_0c138d60[p->id][8].obj = D_0c138ea8[p->id][4];
}

void FUN_0c05f72a(PLAY *p)
{
    p->blended = 0;
    p->func = 0;
    p->hook = 0;
    p->after = 0;
}

void FUN_0c05f736(PLAY *p)
{
    p->a0 = 0;
    p->a1 = 0;
    p->a2 = 0;
    p->end = 0;
}

/* Stand-ins, not Sega's code: these functions stand in the same source file, but too far away for bsr. They are not in the unit. */
extern void _builtin_sleep(void);
#define S5   _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep();
#define S25  S5 S5 S5 S5 S5
#define S100 S25 S25 S25 S25
#define S500 S100 S100 S100 S100 S100

void far_away(void) { S500 S500 S500 S500 S500 S500 S500 S100 S100 S25 S5 S5 S5 S5 _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); }
void FUN_0c05d118(CURVE *c, float frame, VALUE *v) { S25 _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); }
void FUN_0c05d156(MOTION *m, int loop, VEC3 *v, float frame) { S25 S5 S5 S5 S5 }
void FUN_0c05d1bc(int id, int loop) { S5 }
