/* @unit 0C064F8C-0C065870 +res00 +tail=FUN_0c065170 +csym=0C10EDCC */
/* Crazy Taxi 2 US 0C064F8C-0C065870 */
/* A person who waits for the cab at a distance: looks at it, idles, waves, runs up to it and jumps out of its way. */

typedef struct { float x, y, z; } VEC3;
typedef struct { float m[16]; } MTX;

struct PARTY;

/* one person of a group (0x100 bytes) */
typedef struct MAN {
    int     motion;         /* 0x00 the motion that plays */
    float   frame;          /* 0x04 */
    float   speed;          /* 0x08 */
    int     loop;           /* 0x0c */
    int     id;             /* 0x10 */
    int     w14[9];
    void  (*after)(struct MAN *);   /* 0x38 */
    unsigned int a0:1, a1:1, a2:1, end:1, a4:28;        /* 0x3c */
    MTX     mat;            /* 0x40, row 3 (0x70) is the position */
    int     state;          /* 0x80 */
    int     no;             /* 0x84 */
    int     seat;           /* 0x88 */
    int     face;           /* 0x8c */
    VEC3    scale;          /* 0x90 */
    int     w9c;
    int     danger;         /* 0xa0 rises while the cab comes at him */
    int     wa4[2];
    struct PARTY *party;    /* 0xac */
    int     wb0[14];
    VEC3    target;         /* 0xe8 */
    int     timer;          /* 0xf4 */
    int     delay;          /* 0xf8 */
    unsigned int b0:1, b1:1, look:1, b3:1, b4:1, b5:1, b6:1, b7:1;      /* 0xfc */
    unsigned int mo_on:1, b9:1, b10:1, b11:1, b12:1, b13:1, right:1, b15:1;
    unsigned int mo_ent:1, b17:15;
} MAN;

/* a group */
typedef struct PARTY {
    MAN    *man;
    int     num;
    int     w08[22];
    unsigned int f0:1, f1:1, f2:1, f3:1, f4:1, f5:1, f6:1, f7:1, f8:24; /* 0x60 */
} PARTY;

typedef struct {
    int     w00[31];
    VEC3    pos;            /* 0x7c */
    int     w88[12];
    MTX     mat;            /* 0xb8 */
    int     wf8[26];
    float   speed;          /* 0x160 */
} CAR;

/* what FUN_0c05f3fe needs to find the root position of a motion */
typedef struct { int motion; float frame, speed; } PLAY;

#define VMAT(mtx, r)  ((VEC3 *)((mtx).m + (r) * 4))

extern CAR   D_0c1739b4[];
extern int   D_0c1ea840;
extern int   D_0c1eada4;
extern VEC3  D_0c2b7f84[];          /* the cab's way, 35 points */
extern VEC3  D_0c10ccd0;
extern int (*D_0c10f664[])(void);
extern void (*D_0c10ed70[])(MAN *);
extern int   D_0c10ed98[], D_0c10eda4;
extern int   D_0c10eda8[], D_0c10edb8;
extern int   D_0c10edbc[], D_0c10edc8;

extern int   FUN_0c061bae(void);
extern void  FUN_0c05f3fe(PLAY *, int, VEC3 *);
extern void  FUN_0c05f470(MAN *, int, float, float);
extern MTX  *FUN_0c05f434(MAN *);
extern void  FUN_0c06753c(MAN *, int);
extern float FUN_0c0683b0(MAN *, VEC3 *, float);
extern void  FUN_0c068166(MAN *, VEC3 *);
extern void  FUN_0c06823e(MAN *, VEC3 *, int, int);
extern void  FUN_0c068304(MAN *);
extern void  FUN_0c06a1d0(int);
extern void  FUN_0c06a242(int);
extern void  FUN_0c06a2a0(int);
extern void  FUN_0c072600(VEC3 *);
extern void  FUN_0c073a30(float, float, float);
extern float FUN_0c073b40(VEC3 *, VEC3 *);
extern void  FUN_0c073c40(VEC3 *, VEC3 *, float);
extern float FUN_0c073c60(VEC3 *);
extern float nlLength(VEC3 *, VEC3 *);
extern void  nlOuterProduct(VEC3 *, VEC3 *, VEC3 *);
extern void  nlSubVector3op(VEC3 *, VEC3 *, VEC3 *);
extern void  nlPushMatrix(MTX *);
extern void  nlPopMatrix(int);

void FUN_0c064f6e(MAN *p);
void FUN_0c064f92(MAN *p);
void FUN_0c065080(MAN *p);
void FUN_0c065170(MAN *p);

#pragma inline(rnd)
static int rnd(void)
{
    return D_0c10f664[D_0c1ea840]();
}

void FUN_0c06488c(PARTY *g, int no)
{
    MAN *p = &g->man[no];

    if (p->state >= 0 && p->state < 10) {
        if (p->state != 9 && p->b0) {
            CAR *car = D_0c1739b4;
            int out = 1;
            VEC3 v;
            float d;

            nlSubVector3op(&v, &p->target, VMAT(car->mat, 3));
            d = FUN_0c073b40(&v, VMAT(car->mat, 2));
            if (d >= -27.0f && d <= 22.0f) {
                d = FUN_0c073b40(&v, VMAT(car->mat, 0));
                if (d >= -8.0f && d <= 8.0f) {
                    out = 0;
                }
            }
            if (out) {
                p->state = 9;
                FUN_0c068304(p);
            }
        }
        D_0c10ed70[p->state](p);
    }
}

void FUN_0c064936(MAN *p)
{
    FUN_0c064f92(p);
    FUN_0c06823e(p, &D_0c1739b4[0].pos, 1, 20);
    FUN_0c06753c(p, 1);
}

void FUN_0c064958(MAN *p)
{
    FUN_0c06823e(p, &D_0c1739b4[0].pos, 1, 20);
    FUN_0c06753c(p, 1);
    FUN_0c064f92(p);
    FUN_0c065170(p);
}

void FUN_0c0649b4(MAN *p)
{
    int no = 0;
    int motion;
    float blend;

    FUN_0c06823e(p, &D_0c1739b4[no].pos, 1, 20);
    FUN_0c06753c(p, 1);
    if (!FUN_0c061bae() && nlLength(&p->target, &D_0c1739b4[no].pos) > 150.0f) {
        FUN_0c06a242(p->id);
        p->state = 0;
    } else {
        if (FUN_0c061bae()) {
            p->timer++;
            if (p->timer > 60) {
                p->timer = 0;
                if (p->b10) {
                    motion = D_0c10eda8[rnd() % D_0c10edb8];
                } else {
                    motion = D_0c10edbc[rnd() % D_0c10edc8];
                }
                if (p->motion == motion) {
                    blend = 0.0f;
                } else {
                    blend = 30.0f;
                }
                FUN_0c05f470(p, motion, 0.0f, blend);
                p->loop = 1;
            }
        } else {
            motion = D_0c10ed98[rnd() % D_0c10eda4];
            if (p->motion == motion) {
                blend = 0.0f;
            } else {
                blend = 15.0f;
            }
            FUN_0c05f470(p, motion, 0.0f, blend);
            p->loop = 1;
        }
        p->state++;
    }
    FUN_0c065170(p);
}

void FUN_0c064b10(MAN *p)
{
    FUN_0c06823e(p, &D_0c1739b4[0].pos, 1, 20);
    FUN_0c06753c(p, 1);
    FUN_0c065170(p);
    if (p->end) {
        p->state = 4;
    }
}

void FUN_0c064b46(MAN *p)
{
    int far_r[] = { 0x0c8e4aa4, 0x0c8e825c, 0x0c8eacb8 };
    int far_l[] = { 0x0c8e6608, 0x0c8e9780, 0x0c8ec2e0 };
    int far_num = sizeof(far_r) / sizeof(far_r[0]);
    int near_r[] = { 0x0c8ed908 };
    int near_l[] = { 0x0c8eed14 };
    int near_num = sizeof(near_r) / sizeof(near_r[0]);
    VEC3 dir, side, rel;
    int i, near, k;
    float d, min, len;

    near = 0;
    min = 3.0e30f;
    for (i = 0; i < 34; i++) {
        d = nlLength(VMAT(p->mat, 3), &D_0c2b7f84[i]);
        if (d < min) {
            min = d;
            near = i;
        }
    }
    nlSubVector3op(&dir, &D_0c2b7f84[near] + 1, &D_0c2b7f84[near]);
    len = FUN_0c073c60(&dir);
    if (len > 0.0001f) {
        FUN_0c073c40(&dir, &dir, 1.0f / len);
    } else {
        dir = *VMAT(D_0c1739b4[0].mat, 2);
    }
    nlOuterProduct(&D_0c10ccd0, &dir, &side);
    nlSubVector3op(&rel, VMAT(p->mat, 3), &D_0c1739b4[0].pos);
    if (FUN_0c073b40(&side, &rel) > 0.0f) {
        p->right = 0;
    } else {
        p->right = 1;
    }
    if (nlLength(VMAT(p->mat, 3), &D_0c1739b4[0].pos) > 90.0f) {
        k = rnd() % far_num;
        FUN_0c05f470(p, p->right ? far_r[k] : far_l[k], 20.0f, 5.0f);
    } else {
        k = rnd() % near_num;
        FUN_0c05f470(p, p->right ? near_r[k] : near_l[k], 20.0f, 5.0f);
    }
    p->loop = 1;
    p->b13 = 1;
    FUN_0c06a2a0(p->id);
    FUN_0c06823e(p, &D_0c1739b4[0].pos, 1, 20);
    FUN_0c06753c(p, 1);
    p->state++;
}

void FUN_0c064da4(MAN *p)
{
    FUN_0c06823e(p, &D_0c1739b4[0].pos, 1, 20);
    FUN_0c06753c(p, 1);
    if (!p->a2) {
        p->state++;
    }
}

void FUN_0c064dd6(MAN *p)
{
    PLAY play;
    VEC3 v, pos;
    int i, near;
    float d, min;

    min = 1.0e30f;
    near = 0;
    for (i = 0; i < 34; i++) {
        d = nlLength(VMAT(p->mat, 3), &D_0c2b7f84[i]);
        if (d < min) {
            min = d;
            near = i;
        }
    }
    FUN_0c06823e(p, &D_0c2b7f84[near], 1, 25);
    play.motion = p->motion;
    play.frame = p->frame;
    play.speed = p->speed;
    FUN_0c05f3fe(&play, 0, &v);
    v.y = 0.0f;
    FUN_0c073c40(&v, &v, 1.75f);
    nlPushMatrix(&p->mat);
    FUN_0c073a30(v.x + (p->right ? -0.075f : 0.075f), 0.0f, v.z + 0.2f);
    FUN_0c072600(&pos);
    FUN_0c068166(p, &pos);
    nlPopMatrix(1);
    FUN_0c06753c(p, 1);
    if (p->end) {
        p->after = FUN_0c064f6e;
        p->state = 0;
        p->b0 = 1;
    }
}

void FUN_0c064f20(MAN *p)
{
    FUN_0c06753c(p, 1);
    if (FUN_0c0683b0(p, &p->target, 0.42f) < 3.0f) {
        p->state = 0;
        FUN_0c068166(p, &p->target);
        p->b13 = 0;
        p->b0 = 0;
    }
    FUN_0c065170(p);
}

void FUN_0c064f6e(MAN *p)
{
    p->mat = *FUN_0c05f434(p);
    FUN_0c068166(p, VMAT(p->mat, 3));
}

void FUN_0c064f92(MAN *p)
{
    float range[] = { 3.0e30f, 450.0f, 350.0f, 250.0f, 150.0f, -3.0e-30f };
    float d;

    if (p->party->f6) {
        d = nlLength(VMAT(p->mat, 3), &D_0c1739b4[0].pos);
        if (d > range[p->state]) {
            if (p->state > 1) {
                p->state--;
                FUN_0c065080(p);
            }
        } else if (d < (range + p->state)[1]) {
            p->state++;
            FUN_0c065080(p);
            if (p->no == 0 && p->state == 4) {
                FUN_0c06a1d0(p->id);
            }
        }
    } else if (p->state != 1) {
        p->state = 1;
        FUN_0c065080(p);
    }
}

void FUN_0c065080(MAN *p)
{
    int idle[] = { 0x0c8d6458, 0x0c8d6b94, 0x0c8d72d0, 0x0c8d7a0c, 0x0c8d8148, 0x0c8d8884, 0x0c8d9150, 0x0c8d988c };
    int idle_num = sizeof(idle) / sizeof(idle[0]);
    int idle2[] = { 0x0c8d9fc8, 0x0c8da704, 0x0c8dae40, 0x0c8db57c };
    int idle2_num = sizeof(idle2) / sizeof(idle2[0]);
    int look[] = { 0x0c8dbcb8, 0x0c8dc3f4, 0x0c8ddb38, 0x0c8de274, 0x0c8de9b0, 0x0c8df0ec, 0x0c8e09d4 };
    int look_num = sizeof(look) / sizeof(look[0]);
    int wave[] = { 0x0c8dcb30, 0x0c8dd334, 0x0c8df8dc, 0x0c8e0090, 0x0c8e1110 };
    int wave_num = sizeof(wave) / sizeof(wave[0]);
    int *list;
    int num;

    switch (p->state) {
    case 2:
        list = look;
        num = look_num;
        break;
    case 3:
        list = wave;
        num = wave_num;
        break;
    default:
        if (p->b10) {
            list = idle;
            num = idle_num;
        } else {
            list = idle2;
            num = idle2_num;
        }
        break;
    }
    FUN_0c05f470(p, list[rnd() % num], 0.0f, 15.0f);
    p->loop = 1;
}

/* Stand-in for FUN_0c065170, which follows in the same Sega file: only its size matters here, so that the compiler
   writes the literal pool in front of it. */
#define S10 _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); \
            _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep();
void FUN_0c065170(MAN *p)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
}
