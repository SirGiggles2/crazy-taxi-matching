/* @unit 0c06291c-0c064f8c +res00 */
/* Customer groups of one to four people: boarding the cab, getting off, and the wait before each. */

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

typedef struct {
    int     w00[31];
    VEC3    pos;            /* 0x7c */
    short   s88;
    short   dir;            /* 0x8a */
    int     w8c[11];
    MTX     mat;            /* 0xb8 */
} CAR;

typedef struct { int motion, voice; } ENTRY;

/* result of the ground and wall checks */
typedef struct { VEC3 pos; int w0c[4]; int kind; } HIT;

typedef struct { void *w[3]; } LIST;

/* sort entry of a person waiting for a door */
typedef struct NODE {
    struct NODE *prev, *next;
    int     no;             /* 0x08 */
    float   side;           /* 0x0c */
    MAN     man;            /* 0x10 */
} NODE;

#define VMAT(mtx, r)  ((VEC3 *)((mtx).m + (r) * 4))

extern int    D_0c1ea81c;
extern int    D_0c1ea824;
extern int    D_0c1ea840;
extern int    D_0c1eade8;
extern int    D_0c1eadf0;
extern PARTY *D_0c2b7f04;
extern int    D_0c2b7f08;
extern int    D_0c2b8148;
extern CAR    D_0c1739b4[];
extern int    D_0c173d80;
extern VEC3   D_0c10ccac;
extern VEC3   D_0c10ccd0;
extern int    D_0c10d8c0[];
extern VEC3   D_0c10dc60[];
extern VEC3   D_0c10dca8[];
extern int    D_0c10e1f4[];
extern float  D_0c10e200[];
extern int    D_0c10e20c[];
extern int    D_0c10e218[];
extern int    D_0c10e224[];
extern VEC3   D_0c10e23c[];
extern int    D_0c10ed20[];
extern int    D_0c10ed4c[];
extern int    D_0c10ed5c[];
extern int    D_0c10ed64[];
extern int  (*D_0c10f664[])(void);
extern float  D_0c1390d4;
extern int ***D_0c139188[];
extern int   *D_0c139190[];
extern int  **D_0c1391b8[];
extern int   *D_0c1391c8[];
extern VEC3  *D_0c1391d8[];
extern int  **D_0c139214[];
extern int   *D_0c13921c[];
extern ENTRY **D_0c13923c[];
extern int   *D_0c139244[];
extern ENTRY **D_0c13927c[];
extern int   *D_0c139284[];
extern ENTRY **D_0c1392bc[];
extern int   *D_0c1392c4[];
extern ENTRY ***D_0c1393cc[];
extern int   **D_0c1393dc[];
extern int   *D_0c1393ec[];
extern int   *D_0c1393f4[];
extern int   *D_0c1393fc[];
extern MTX    D_0c145468;

extern int   FUN_0c061bae(void);
extern void  FUN_0c05f72a(MAN *);
extern void  FUN_0c05f6fe(MAN *);
extern void  FUN_0c067f60();
extern void  FUN_0c06cda4(PARTY *);
extern void  FUN_0c040bec(int, int);
extern void  FUN_0c06e700(VEC3 *, VEC3 *, float);
extern void  FUN_0c073c40(VEC3 *, VEC3 *, float);
extern HIT  *FUN_0c0297f4(VEC3 *, VEC3 *, float);
extern HIT  *FUN_0c029b12(VEC3 *, float);
extern void  nlAddVector(VEC3 *, VEC3 *);
extern void  nlSubVector(VEC3 *, VEC3 *);
extern void  nlSubVector3op(VEC3 *, VEC3 *, VEC3 *);
extern float nlLength(VEC3 *, VEC3 *);
extern float FUN_0c073b40(VEC3 *, VEC3 *);
extern float FUN_0c073c60(VEC3 *);
extern void  nlPushMatrix(MTX *);
extern void  nlPopMatrix(int);
extern void  nlUnitMatrix(void);
extern void  nlGetMatrix(MTX *);
extern void  FUN_0c0673da(int);
extern void  FUN_0c05f314(int *, int, VEC3 *);
extern void  FUN_0c073a40(VEC3 *);
extern void  FUN_0c072600(VEC3 *);
extern void  FUN_0c072230(VEC3 *, VEC3 *);
extern void  FUN_0c05c080(LIST *);
extern void  FUN_0c05c084(LIST *);
extern NODE *FUN_0c05c0f6(int);
extern void  FUN_0c05c1dc(LIST *, NODE *, int (*)(NODE *, NODE *));
extern NODE *FUN_0c05c0e6(LIST *);
extern NODE *FUN_0c05c0ea(LIST *);
extern NODE *FUN_0c05c0ee(NODE *);
extern NODE *FUN_0c05c0f2(NODE *);
extern void  psgTimeDispInit(PARTY *);
extern void  FUN_0c06a2fe(int, int, int);
extern int   FUN_0c05bf60(void);
extern void  FUN_0c060298(int, int, int);
extern void  FUN_0c06ac1a(int, int, int, int);
extern void  FUN_0c0602f8(PARTY *);
extern void  FUN_0c05b3d4(void *, int);
extern void  FUN_0c05f44c(MAN *, int);
extern void  FUN_0c05f470(MAN *, int, float, float);

int  FUN_0c06221c(PARTY *g, int i);
int  FUN_0c062258(PARTY *g);
int  FUN_0c062270(void);
void FUN_0c0622a4(PARTY *g);
void FUN_0c0622f4(PARTY *g);
void FUN_0c0622fa(PARTY *g);
void FUN_0c0623b8(PARTY *g);
void FUN_0c062466(PARTY *g, int *blocked);
void FUN_0c062554(PARTY *g, int *blocked);
int  FUN_0c062bc6(NODE *a, NODE *b);
void FUN_0c062bda(PARTY *g, int *blocked);
void FUN_0c063458(PARTY *g);
void FUN_0c06356c(PARTY *g);
void FUN_0c063680(PARTY *g);
void FUN_0c0636b4(PARTY *g);
void FUN_0c06374e(PARTY *g);
void FUN_0c06383e(PARTY *g);
int  FUN_0c0638e6(PARTY *g);
void FUN_0c063a2a(PARTY *g, int side);
void FUN_0c064656(PARTY *g);
void FUN_0c0646e0(PARTY *g);
void FUN_0c06475e(void);
void FUN_0c064762(void);
void FUN_0c064766(MAN *p, int id, VEC3 *pos);

int FUN_0c06221c(PARTY *g, int i)
{
    if (g->man[i].b9 && g->man[i].state >= 2) {
        return 1;
    }
    if (g->step == 11 && g->man[i].state >= 8) {
        return 1;
    }
    return 0;
}

#pragma inline(is_multi)
static int is_multi(MAN *p)
{
    return p->party->n08 > 1 ? 1 : 0;
}

int FUN_0c062258(PARTY *g)
{
    return is_multi(g->man);
}

int FUN_0c062270(void)
{
    if (D_0c1ea824 == 14 || D_0c1ea824 == 15) {
        return 2;
    }
    if (FUN_0c061bae()) {
        return D_0c2b7f04->num;
    }
    return 0;
}

void FUN_0c0622a4(PARTY *g)
{
    int i;
    MAN *p;

    for (i = 0; i < g->num; i++) {
        p = &g->man[i];
        p->state = 0;
        FUN_0c05f72a(p);
        FUN_0c05f6fe(p);
    }
    g->step++;
    FUN_0c067f60(g);
}

void FUN_0c0622f4(PARTY *g)
{
    FUN_0c067f60(g);
}

void FUN_0c0622fa(PARTY *g)
{
    int i;
    MAN *p;
    int blocked[3];

    for (i = 0; i < g->num; i++) {
        p = &g->man[i];
        p->state = 0;
        FUN_0c05f72a(p);
        FUN_0c05f6fe(p);
    }
    FUN_0c0623b8(g);
    FUN_0c062466(g, blocked);
    if (g->num > 1 && g->mood == 0) {
        FUN_0c062554(g, blocked);
    } else {
        FUN_0c062bda(g, blocked);
    }
    g->timer = 450;
    g->step++;
    FUN_0c06cda4(g);
    FUN_0c040bec(2, (g->f2 ? 1 : 0) + g->mood);
}

void FUN_0c0623b8(PARTY *g)
{
    int n, i;
    float dx, dz, d;

    n = 0;
    for (i = 0; i < g->num; i++) {
        if (g->man[i].b13) {
            n++;
        }
    }
    if (n > g->num / 2) {
        g->mood = 1;
        g->f2 = 1;
    } else {
        for (i = 0; i < g->num; i++) {
            dx = D_0c1739b4[0].pos.x - VMAT(g->man[i].mat, 3)->x;
            dz = D_0c1739b4[0].pos.z - VMAT(g->man[i].mat, 3)->z;
            d = dx * dx + dz * dz;
            if (d < 4900.0f) {
                continue;
            }
            n++;
        }
        if (n <= g->num * 0) {
            g->mood = 0;
        } else {
            g->mood = 1;
        }
        g->f2 = 0;
    }
}

void FUN_0c062466(PARTY *g, int *blocked)
{
    CAR *car = D_0c1739b4;
    int i;
    HIT *hit;
    VEC3 pos, dir;

    for (i = 0; i < 3; i++) {
        pos = *VMAT(car->mat, 3);
        FUN_0c06e700(&pos, VMAT(car->mat, 1), D_0c10dc60[D_0c10e1f4[i]].y + D_0c10dca8[D_0c173d80].y + 5.0f);
        FUN_0c06e700(&pos, VMAT(car->mat, 2), D_0c10dc60[D_0c10e1f4[i]].z + D_0c10dca8[D_0c173d80].z);
        FUN_0c073c40(&dir, VMAT(car->mat, 0), D_0c10e200[i]);
        hit = FUN_0c0297f4(&pos, &dir, 0.0f);
        if (hit->kind == -1) {
            *blocked = 1;
        } else {
            *blocked = 0;
        }
        blocked++;
    }
}

#pragma inline(man_swap)
static void man_swap(MAN *a, MAN *b)
{
    MAN tmp;

    tmp = *a;
    *a = *b;
    *b = tmp;
}

#pragma inline(motion_goal)
static void motion_goal(int *m, VEC3 *v)
{
    FUN_0c05f314(m, (int)(float)(*m - 1), v);
    v->y = 0.0f;
}

void FUN_0c062554(PARTY *g, int *blocked)
{
    CAR *car = D_0c1739b4;
    int i, j, k;
    int side;
    int kind;
    int **set;
    float d, len_min, len_max;
    HIT *hit;
    VEC3 *u;
    MAN *p;
    int *motion[4];
    int seat[4];
    VEC3 pts[4];
    VEC3 v;

    for (i = 0; i < g->num; i++) {
        seat[i] = i;
    }
    v = D_0c10ccac;
    for (i = 0; i < g->num; i++) {
        nlAddVector(&v, VMAT(g->man[i].mat, 3));
    }
    d = 1.0f / g->num;
    FUN_0c073c40(&v, &v, d);
    nlSubVector(&v, VMAT(car->mat, 3));
    if (FUN_0c073b40(&v, VMAT(car->mat, 0)) > 0.0f) {
        side = 0;
    } else {
        side = 1;
    }
    if (side == 0 && blocked[0] == 0) {
        side = 1;
    } else if (side == 1 && (blocked[1] == 0 || blocked[2] == 0)) {
        side = 0;
    }
    if (D_0c173d80 >= 16) {
        side = side ? 0 : 1;
    }
    kind = g->man->id - 62;
    k = D_0c10f664[D_0c1ea840]();
    set = (int **)D_0c139188[side][kind][k % D_0c139190[side][kind]];
    for (i = 0; i < g->num; i++) {
        motion[i] = set[i];
    }
    switch (g->man->id) {
    case 62:
        if (g->num == 3) {
            if (motion[2] == (int *)0x0c96836c) {
                motion[2] = (int *)0x0c971edc;
            }
        } else if (g->num == 2) {
            if (motion[1] == (int *)0x0c96d958) {
                motion[1] = (int *)0x0c96f2c8;
                seat[1] = 2;
            } else if (motion[0] == (int *)0x0c96530c) {
                motion[0] = (int *)0x0c971edc;
                seat[0] = 2;
            }
        }
        break;
    case 63:
        if (g->num == 3) {
            if (motion[0] == (int *)0x0c973cac) {
                motion[0] = (int *)0x0c98deb0;
            } else if (motion[0] == (int *)0x0c980f70) {
                motion[0] = (int *)0x0c98f780;
            }
        } else if (g->num == 2) {
            if (motion[0] == (int *)0x0c973cac) {
                motion[0] = (int *)0x0c9771a8;
                seat[0] = 2;
            } else if (motion[0] == (int *)0x0c980f70) {
                motion[0] = (int *)0x0c98423c;
                seat[0] = 2;
            } else if (motion[0] == (int *)0x0c97a0c8 && motion[1] == (int *)0x0c97bfec) {
                motion[0] = (int *)0x0c992948;
                seat[0] = 2;
                motion[1] = (int *)0x0c9910b4;
            } else if (motion[0] == (int *)0x0c9871c0 && motion[1] == (int *)0x0c9890bc) {
                motion[0] = (int *)0x0c995818;
                seat[0] = 2;
                motion[1] = (int *)0x0c9940d8;
            }
        }
        break;
    case 64:
        if (g->num == 3) {
            if (motion[2] == (int *)0x0c9a59cc) {
                motion[2] = (int *)0x0c9afe08;
            } else if (motion[1] == (int *)0x0c9aa270) {
                motion[1] = (int *)0x0c9b2d8c;
            }
        } else if (g->num == 2) {
            if (motion[0] == (int *)0x0c9a2e58) {
                motion[0] = (int *)0x0c9ae704;
                seat[0] = 2;
            } else if (motion[0] == (int *)0x0c9a8c20 && motion[1] == (int *)0x0c9aa270) {
                motion[0] = (int *)0x0c9ab7f8;
                seat[0] = 2;
                motion[1] = (int *)0x0c9b1688;
            }
        }
        break;
    case 65:
        if (g->num == 3) {
            if (motion[2] == (int *)0x0c9b77f8) {
                motion[2] = (int *)0x0c9cd770;
            } else if (motion[1] == (int *)0x0c9bcbdc) {
                motion[1] = (int *)0x0c9ced84;
            }
        } else if (g->num == 2) {
            if (motion[1] == (int *)0x0c9bcbdc) {
                motion[1] = (int *)0x0c9be45c;
                seat[1] = 2;
            } else if (motion[0] == (int *)0x0c9c1774) {
                motion[0] = (int *)0x0c9c4604;
                seat[0] = 2;
            } else if (motion[0] == (int *)0x0c9c777c) {
                motion[0] = (int *)0x0c9ca620;
                seat[0] = 2;
            }
        }
        break;
    }
    for (i = 0; i < g->num; i++) {
        nlPushMatrix(&car->mat);
        FUN_0c0673da(seat[i]);
        FUN_0c05f314(motion[i], (int)(float)(*motion[i] - 1), &v);
        v.y = 0.0f;
        FUN_0c073a40(&v);
        FUN_0c072600(&pts[i]);
        hit = FUN_0c029b12(&pts[i], 18.0f);
        if (hit->kind != -1) {
            pts[i] = hit->pos;
        }
        nlPopMatrix(1);
    }
    for (i = 0; i < g->num; i++) {
        len_min = 3.40282347e+38f;
        k = i;
        u = VMAT(g->man[i].mat, 3);
        for (j = i; j < g->num; j++) {
            u = VMAT(g->man[i].mat, 3);
            d = nlLength(&pts[i], u);   /* Sega: i here, not j */
            if (d < len_min) {
                len_min = d;
                k = j;
            }
        }
        man_swap(&g->man[k], &g->man[i]);
        g->man[i].motion = (int)motion[i];
        g->man[i].target = pts[i];
        g->man[i].right = side ? 0 : 1;
        g->man[i].no = i;
        g->man[i].seat = seat[i];
    }
    {
        float len[4];

        len_max = 0.0f;

        for (i = 0; i < g->num; i++) {
            len[i] = (p = &g->man[i], nlLength(VMAT(p->mat, 3), &p->target));
            if (len[i] > len_max) {
                len_max = len[i];
            }
        }
        for (i = 0; i < g->num; i++) {
            g->man[i].delay = (int)((len_max - len[i]) / 0.42f);
        }
    }
    if (g->num == 2) {
        if (D_0c10e20c[g->man[0].seat] < D_0c10e20c[g->man[1].seat]) {
            g->man[0].face = 5;
            g->man[1].face = 4;
        } else {
            g->man[0].face = 4;
            g->man[1].face = 5;
        }
        g->man[0].look = 1;
        g->man[1].look = 1;
    }
}

int FUN_0c062bc6(NODE *a, NODE *b)
{
    return (int)((a->side - b->side) * 100.0f);
}

#pragma inline(rnd)
static int rnd(void)
{
    return D_0c10f664[D_0c1ea840]();
}

void FUN_0c062bda(PARTY *g, int *blocked)
{
    int i, j, k, n, s;
    int plus, minus, t;
    float d, len_min;
    HIT *hit;
    NODE *p;
    int *motion[4][2];
    VEC3 pts[4][2];
    int time[4];
    VEC3 v;
    CAR *car;
    struct { int l, r; } *sel;

    car = D_0c1739b4;
    *(int *)motion = blocked[0];
    sel = (void *)motion;
    (&sel[1].l)[0] = blocked[0];
    (&sel[2].l)[0] = blocked[0];
    (&sel[3].l)[0] = blocked[0];
    ((int *)motion)[1] = blocked[1];
    (sel + 1)->r = blocked[1];
    (sel + 2)->r = blocked[1];
    (sel + 3)->r = blocked[2];
    for (i = 0; i < 4; i++) {
        if (motion[i][0] == 0 && motion[i][1] == 0) {
            motion[i][1] = (int *)1;
        }
    }
    for (i = 0; i < 4; i++) {
        nlPushMatrix(&car->mat);
        for (FUN_0c0673da(i), j = 0; j < 2; j++) {
            if (motion[i][j]) {
                motion[i][j] = (int *)*(D_0c1391b8[i][j] + rnd() % D_0c1391c8[i][j]);
                FUN_0c05f314(motion[i][j], (int)(float)(*motion[i][j] - 1), &v);
                v.y = 0.0f;
                nlPushMatrix((MTX *)0);
                FUN_0c073a40(&v);
                FUN_0c072600(&pts[i][j]);
                nlPopMatrix(1);
                hit = FUN_0c029b12(&pts[i][j], 18.0f);
                if (hit->kind != -1) {
                    pts[i][j] = hit->pos;
                }
            } else {
                pts[i][j].x = 3.40282347e+38f;
                pts[i][j].y = 3.40282347e+38f;
                pts[i][j].z = 3.40282347e+38f;
            }
        }
        nlPopMatrix(1);
    }
    if (g->num == 4) {
        VEC3 (*row)[2];

        k = 0;
        s = 0;
        len_min = 3.40282347e+38f;
        for (i = 0; i < g->num; i++) {
            for (j = 0; j < 2; j++) {
                d = nlLength(VMAT(g->man[i].mat, 3), &(&(row = pts)[0][j])[6]);
                if (d < len_min) {
                    len_min = d;
                    k = i;
                    s = j;
                }
            }
        }
        man_swap(&g->man[3], &g->man[k]);
        g->man[3].no = 3;
        g->man[3].seat = 3;
        g->man[3].motion = (s + (int *)motion)[6];
        g->man[3].motion2 = 0;
        g->man[3].target = *(VEC3 *)((int)pts + s * 12 + 72);
        g->man[3].right = s ? 1 : 0;
        time[3] = (int)(nlLength(VMAT(g->man[3].mat, 3), &g->man[3].target) / 0.21f);
    }
    n = g->num >= 3 ? 3 : g->num;
    if (n == 1) {
        s = nlLength(VMAT(g->man[0].mat, 3), &pts[0][0]) < nlLength(VMAT(g->man[0].mat, 3), &pts[0][1]) ? 0 : 1;
        g->man[0].no = 0;
        g->man[0].seat = 0;
        g->man[0].motion = ((int *)sel)[s];
        g->man[0].motion2 = 0;
        g->man[0].target = pts[0][s];
        g->man[0].right = s ? 1 : 0;
    } else {
        LIST list;

        FUN_0c05c080(&list);
        for (i = 0; i < n; i++) {
            p = FUN_0c05c0f6(sizeof(NODE));
            if (p) {
                p->no = i;
                nlSubVector3op(&v, VMAT(g->man[i].mat, 3), VMAT(car->mat, 3));
                p->side = FUN_0c073c60(&v) * (FUN_0c073b40(&v, VMAT(car->mat, 0)) > 0.0f ? 1.0f : -1.0f);
                if (D_0c173d80 >= 16) {
                    p->side *= -1.0f;
                }
                FUN_0c05c1dc(&list, p, FUN_0c062bc6);
            }
        }
        plus = 0;
        minus = 0;
        for (p = FUN_0c05c0e6(&list); p; p = FUN_0c05c0f2(p)) {
            if (p->side >= 0.0f) {
                plus++;
            } else {
                minus++;
            }
        }
        if (plus > 0) {
            p = FUN_0c05c0ea(&list);
            for (i = 3 - n; p; i++) {
                NODE *q = p;

                k = D_0c10e218[i];
                if (q->side < 0.0f && blocked[1] == 1) {
                    break;
                }
                if (motion[k][0]) {
                    s = 0;
                } else {
                    s = 1;
                }
                q->man = g->man[q->no];
                q->man.no = k;
                q->man.seat = k;
                q->man.motion = (int)motion[k][s];
                q->man.target = pts[k][s];
                q->man.right = 1;
                time[k] = (int)(nlLength(VMAT(q->man.mat, 3), &pts[k][0]) / 0.21f);
                p = FUN_0c05c0ee(p);
            }
            p = FUN_0c05c0e6(&list);
            if (g->num == 4 && g->man[3].right) {
                t = time[3];
            } else {
                t = -16383;
            }
            while (p) {
                NODE *q = p;

                if (q->side < 0.0f && blocked[1] == 1) {
                    p = FUN_0c05c0f2(p);
                    continue;
                }
                q->man.delay = t - time[q->man.no] + 60;
                if (q->man.delay < 0) {
                    q->man.delay = 0;
                } else if (q->man.delay > 90) {
                    q->man.delay = 90;
                }
                t = time[q->man.no];
                p = FUN_0c05c0f2(p);
            }
        }
        if (minus > 0) {
            p = FUN_0c05c0e6(&list);
            for (i = 2; p; i--) {
                NODE *q = p;

                k = D_0c10e218[i];
                if (q->side >= 0.0f && blocked[0] == 1) {
                    break;
                }
                if (motion[k][1]) {
                    s = 1;
                } else {
                    s = 0;
                }
                q->man = g->man[q->no];
                q->man.no = k;
                q->man.seat = k;
                q->man.motion = (int)motion[k][s];
                q->man.target = pts[k][s];
                q->man.right = 0;
                time[k] = (int)(nlLength(VMAT(p->man.mat, 3), &pts[k][1]) / 0.21f);
                p = FUN_0c05c0f2(p);
            }
            p = FUN_0c05c0ea(&list);
            if (g->num == 4 && !g->man[3].right) {
                t = time[3];
            } else {
                t = -16383;
            }
            while (p) {
                NODE *q = p;

                if (q->side >= 0.0f && blocked[0] == 1) {
                    p = FUN_0c05c0ee(p);
                    continue;
                }
                q->man.delay = t - time[q->man.no] + 60;
                if (q->man.delay < 0) {
                    q->man.delay = 0;
                } else if (q->man.delay > 90) {
                    q->man.delay = 90;
                }
                t = time[q->man.no];
                p = FUN_0c05c0ee(p);
            }
        }
        for (p = FUN_0c05c0e6(&list); p; p = FUN_0c05c0f2(p)) {
            g->man[p->man.no] = p->man;
        }
        FUN_0c05c084(&list);
    }
    if (g->num == 2) {
        g->man[0].face = 5;
        g->man[0].look = 1;
        g->man[1].face = 4;
        g->man[1].look = 1;
    }
}

void FUN_0c063458(PARTY *g)
{
    int i, n, m;

    g->timer--;
    for (i = 0; i < g->num; i++) {
        if (g->man[i].state == 1 && g->timer <= 0) {
            *VMAT(g->man[i].mat, 3) = g->man[i].target;
        }
    }
    n = 0;
    for (i = 0; i < g->num; i++) {
        if (g->man[i].state == 3) {
            n++;
        }
    }
    if (n == g->num) {
        for (i = 0; i < g->num; i++) {
            g->man[i].state = 4;
            g->man[i].f08 = 1.0f;
        }
    }
    m = 0;
    n = 0;
    for (i = 0; i < g->num; i++) {
        if (g->man[i].b15) {
            m++;
        }
        if (g->man[i].state == 5) {
            n++;
        }
    }
    if (m == g->num) {
        g->f3 = 1;
    }
    if (n == g->num) {
        g->step++;
        FUN_0c06356c(g);
    }
}

#pragma inline(party_angle)
static int party_angle(void)
{
    if (D_0c173d80 < 16)
        return (unsigned short)(D_0c2b8148 - D_0c1739b4[0].dir + 0x1000) / 0x2000;
    else
        return (unsigned short)(D_0c2b8148 - D_0c1739b4[0].dir + 0x9000) / 0x2000;
}

void FUN_0c06356c(PARTY *g)
{
    int i;
    MAN *p;

    nlPushMatrix((MTX *)0);
    for (i = 0; i < g->num; i++) {
        p = &g->man[i];
        p->state = 0;
        FUN_0c05f72a(p);
        FUN_0c05f6fe(p);
        nlUnitMatrix();
        FUN_0c0673da(g->man[i].seat);
        nlGetMatrix(&g->man[i].mat);
    }
    nlPopMatrix(1);
    for (i = 0; i < g->num; i++) {
        int dir = party_angle();

        g->man[i].angle = dir;
    }
    if (D_0c1ea840 == 1) {
        psgTimeDispInit(g);
        g->f1 = 1;
    }
    FUN_0c06a2fe(g->man->id, g->num, g->n08 > 1 ? -1 : g->place);
    g->step++;
}

void FUN_0c063680(PARTY *g)
{
    int i, n;

    n = 0;
    for (i = 0; i < g->num; i++) {
        if (g->man[i].state == 4) {
            n++;
        }
    }
    if (n == g->num) {
        g->step++;
        FUN_0c0636b4(g);
    }
}

void FUN_0c0636b4(PARTY *g)
{
    int i;
    MAN *p;

    for (i = 0; i < g->num; i++) {
        p = &g->man[i];
        p->state = 0;
        FUN_0c05f72a(p);
        FUN_0c05f6fe(p);
        g->man[i].motion = D_0c10e224[g->man[i].seat];
    }
    g->timer = 0;
    g->step++;
}

void FUN_0c06374e(PARTY *g)
{
    int i, ok;

    if (!g->f7 && D_0c1eade8 <= 0) {
        g->f5 = 1;
    }
    if (!g->f7 && D_0c1eade8 <= D_0c1eadf0 - 1) {
        ok = 1;
        for (i = 0; i < g->num; i++) {
            if (g->man[i].look) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            ok = 10;
            g->result = ok;
            g->f0 = 1;
        }
    } else {
        if (D_0c2b7f08 > 0) {
            g->w5c = D_0c2b7f08;
            for (i = 0; i < g->num; i++) {
                g->man[i].b4 = 1;
            }
        }
        if (!g->man->b3) {
            g->timer++;
            if (g->timer > 420) {
                g->timer = 0;
                for (i = 0; i < g->num; i++) {
                    g->man[i].b3 = 1;
                }
            }
        }
    }
}

void FUN_0c06383e(PARTY *g)
{
    int i;
    MAN *p;

    if (D_0c1ea81c == 2) {
        D_0c1390d4 = 1.5f;
    } else {
        D_0c1390d4 = 1.0f;
    }
    for (i = 0; i < g->num; i++) {
        p = &g->man[i];
        p->state = 0;
        FUN_0c05f72a(p);
        FUN_0c05f6fe(p);
    }
    g->goal = D_0c1391d8[D_0c1ea81c][g->place];
    {
        int side = FUN_0c0638e6(g);

        FUN_0c063a2a(g, side);
    }
    if (D_0c1ea81c == 2) {
        g->timer = 90;
    } else {
        g->timer = D_0c10ed20[g->mood];
    }
    g->step++;
    FUN_0c040bec(3, g->mood);
}

int FUN_0c0638e6(PARTY *g)
{
    int i, side, found, k;
    HIT *hit;
    VEC3 v, pos;

    found = 0;
    nlSubVector3op(&v, &g->goal, &D_0c1739b4[0].pos);
    if (FUN_0c073b40(&v, VMAT(D_0c1739b4[0].mat, 0)) > 0.0f) {
        side = 0;
    } else {
        side = 1;
    }
    nlPushMatrix(&D_0c1739b4[0].mat);
    for (i = 0; i < 2; i++) {
        k = (side + i) & 1;
        FUN_0c072230(&D_0c10e23c[k], &pos);
        pos.y += 7.5f;
        hit = FUN_0c029b12(&pos, 18.0f);
        if (hit->kind != -1) {
            FUN_0c073c40(&v, VMAT(D_0c1739b4[0].mat, 0), k ? -20.0f : 20.0f);
            hit = FUN_0c0297f4(&pos, &v, 0.0f);
            if (hit->kind == -1) {
                pos = hit->pos;
                found = 1;
                break;
            }
        }
    }
    nlPopMatrix(1);
    if (!found) {
        k = 1;
    }
    return k;
}

void FUN_0c063a2a(PARTY *g, int side)
{
    int i, k, m, m2, n, talk, motion, voice, kind, sel, swap;
    int *list;
    ENTRY *ent, *tb2, *tbl;

    for (i = 0; i < g->num; i++) {
        g->man[i].motion = 0;
        g->man[i].motion2 = 0;
    }
    kind = g->man->id - 62;
    if (!(g->mood & 1)) {
        if (g->n08 > 1) {
            talk = 1;
        } else if (g->mood == 0) {
            talk = (FUN_0c05bf60() & 1) ? 1 : 0;
        } else {
            talk = 0;
        }
    } else {
        talk = 0;
    }
    switch (g->num) {
    case 4:
        if (talk) {
            if (g->mood == 0) {
                tbl = D_0c1393cc[kind][side][3];
                n = D_0c1393dc[kind][side][3];
            } else if (g->mood == 2) {
                tbl = D_0c1392bc[side][3];
                n = D_0c1392c4[side][3];
            }
            ent = &tbl[FUN_0c05bf60() % n];
            g->man[3].motion = ent->motion;
            g->man[3].motion2 = 0;
            g->man[3].mo_ent = 1;
            voice = ent->voice;
            motion = 0;
        } else {
            list = D_0c139214[side][3];
            n = D_0c13921c[side][3];
            g->man[3].motion = list[FUN_0c05bf60() % n];
            tbl = D_0c13923c[side][g->mood];
            n = D_0c139244[side][g->mood];
            ent = &tbl[FUN_0c05bf60() % n];
            g->man[3].motion2 = ent->motion;
            voice = D_0c1393ec[side][g->mood];
            motion = ent->voice;
        }
        g->man[3].mo_on = 1;
        g->man[3].right = (k = side ? 0 : 1);
        for (i = 0; i <= 2; i++) {
            g->man[i].mo_on = 0;
            if (g->mood == 0) {
                g->man[i].motion = D_0c10ed64[i];
                g->man[i].motion2 = 0;
            } else {
                g->man[i].motion = D_0c10e224[i];
                g->man[i].motion2 = 0;
            }
        }
        break;
    case 3:
        if (side) {
            if (talk) {
                if (g->mood == 0) {
                    tbl = D_0c1393cc[kind][side][1];
                    n = D_0c1393dc[kind][side][1];
                } else if (g->mood == 2) {
                    tbl = D_0c1392bc[side][1];
                    n = D_0c1392c4[side][1];
                }
                ent = &tbl[FUN_0c05bf60() % n];
                g->man[1].motion = ent->motion;
                g->man[1].motion2 = 0;
                g->man[1].mo_ent = 1;
                voice = ent->voice;
                motion = 0;
            } else {
                list = D_0c139214[side][1];
                n = D_0c13921c[side][1];
                g->man[1].motion = list[FUN_0c05bf60() % n];
                tbl = D_0c13923c[side][g->mood];
                n = D_0c139244[side][g->mood];
                ent = &tbl[FUN_0c05bf60() % n];
                g->man[1].motion2 = ent->motion;
                voice = D_0c1393ec[side][g->mood];
                motion = ent->voice;
            }
            g->man[1].mo_on = 1;
            g->man[1].right = (k = side ? 0 : 1);
            g->man[0].mo_on = 0;
            g->man[0].face = 4;
            g->man[0].look = 1;
            g->man[2].mo_on = 0;
            g->man[2].face = 5;
            g->man[2].look = 1;
            if (g->mood == 0) {
                g->man[0].motion = 0x0cb1a2d0;
                g->man[0].motion2 = 0;
                g->man[2].motion = 0x0cb1ae58;
                g->man[2].motion2 = 0;
            } else {
                g->man[0].motion = D_0c10e224[0];
                g->man[0].motion2 = 0;
                g->man[2].motion = D_0c10e224[2];
                g->man[2].motion2 = 0;
            }
            man_swap(&g->man[1], &g->man[2]);
        } else {
            if (talk) {
                if (g->mood == 0) {
                    tbl = D_0c1393cc[kind][side][2];
                    n = D_0c1393dc[kind][side][2];
                } else if (g->mood == 2) {
                    tbl = D_0c1392bc[side][2];
                    n = D_0c1392c4[side][2];
                }
                ent = &tbl[FUN_0c05bf60() % n];
                g->man[2].motion = ent->motion;
                g->man[2].motion2 = 0;
                g->man[2].mo_ent = 1;
                voice = ent->voice;
                motion = 0;
            } else {
                list = D_0c139214[side][2];
                n = D_0c13921c[side][2];
                g->man[2].motion = list[FUN_0c05bf60() % n];
                tbl = D_0c13923c[side][g->mood];
                n = D_0c139244[side][g->mood];
                ent = &tbl[FUN_0c05bf60() % n];
                g->man[2].motion2 = ent->motion;
                voice = D_0c1393ec[side][g->mood];
                motion = ent->voice;
            }
            g->man[2].mo_on = 1;
            g->man[2].right = (k = side ? 0 : 1);
            g->man[0].face = 5;
            g->man[0].look = 1;
            g->man[1].face = 4;
            g->man[1].look = 1;
            if (g->mood == 0) {
                g->man[0].motion = 0x0cb18980;
                g->man[0].motion2 = 0;
                g->man[1].motion = 0x0cb196bc;
                g->man[1].motion2 = 0;
            } else {
                g->man[0].motion = D_0c10e224[0];
                g->man[0].motion2 = 0;
                g->man[1].motion = D_0c10e224[1];
                g->man[1].motion2 = 0;
            }
        }
        break;
    case 2:
        sel = side ? 4 : 5;
        swap = 0;
        for (i = 0; i < g->num; i++) {
            if (g->man[i].seat == sel || g->man[i].face == sel) {
                if (talk) {
                    if (g->mood == 0) {
                        tbl = D_0c1393cc[kind][side][sel];
                        n = D_0c1393dc[kind][side][sel];
                    } else if (g->mood == 2) {
                        tbl = D_0c1392bc[side][sel];
                        n = D_0c1392c4[side][sel];
                    }
                    ent = &tbl[FUN_0c05bf60() % n];
                    g->man[i].motion = ent->motion;
                    g->man[i].motion2 = 0;
                    g->man[i].mo_ent = 1;
                    voice = ent->voice;
                    motion = 0;
                } else {
                    list = D_0c139214[side][sel];
                    n = D_0c13921c[side][sel];
                    g->man[i].motion = list[FUN_0c05bf60() % n];
                    tbl = D_0c13923c[side][g->mood];
                    n = D_0c139244[side][g->mood];
                    ent = &tbl[FUN_0c05bf60() % n];
                    g->man[i].motion2 = ent->motion;
                    voice = D_0c1393ec[side][g->mood];
                    motion = ent->voice;
                }
                g->man[i].mo_on = 1;
                g->man[i].right = (k = side ? 0 : 1);
                if (i == 0) {
                    swap = 1;
                }
            } else {
                g->man[i].face = 0;
                g->man[i].look = 1;
            }
        }
        if (swap) {
            man_swap(&g->man[0], &g->man[1]);
        }
        switch (g->man[1].motion) {
        case 0x0ca5e4bc: g->man[0].motion = 0x0ca60cf8; break;
        case 0x0ca6187c: g->man[0].motion = 0x0ca641cc; break;
        case 0x0ca64d50: g->man[0].motion = 0x0ca676f8; break;
        case 0x0ca68e24: g->man[0].motion = 0x0ca6b97c; break;
        case 0x0ca7f534: g->man[0].motion = 0x0ca812f0; break;
        case 0x0ca824a4: g->man[0].motion = 0x0ca84440; break;
        case 0x0ca85860: g->man[0].motion = 0x0ca8770c; break;
        case 0x0ca889ec: g->man[0].motion = 0x0ca8a94c; break;
        case 0x0caa04b8: g->man[0].motion = 0x0caa2adc; break;
        case 0x0caa3628: g->man[0].motion = 0x0caa5f64; break;
        case 0x0caa6a60: g->man[0].motion = 0x0caa916c; break;
        case 0x0caaa218: g->man[0].motion = 0x0caacbf4; break;
        case 0x0cac1c60: g->man[0].motion = 0x0cac40b4; break;
        case 0x0cac5458: g->man[0].motion = 0x0cac7964; break;
        case 0x0cac8c9c: g->man[0].motion = 0x0cacba54; break;
        case 0x0cacd2c0: g->man[0].motion = 0x0cacfad8; break;
        default: g->man[0].motion = D_0c10e224[g->man[0].seat]; break;
        }
        g->man[0].mo_on = 0;
        break;
    case 1:
        if (talk) {
            if (g->mood == 0) {
                if (g->n08 == 1) {
                    tbl = D_0c13927c[side][0];
                    n = D_0c139284[side][0];
                } else {
                    tbl = D_0c1393cc[kind][side][0];
                    n = D_0c1393dc[kind][side][0];
                }
            } else if (g->mood == 2) {
                tbl = D_0c1392bc[side][0];
                n = D_0c1392c4[side][0];
            }
            ent = &tbl[FUN_0c05bf60() % n];
            g->man[0].motion = ent->motion;
            g->man[0].motion2 = 0;
            g->man[0].mo_ent = 1;
            voice = ent->voice;
            motion = 0;
        } else {
            list = D_0c139214[side][0];
            n = D_0c13921c[side][0];
            g->man[0].motion = list[FUN_0c05bf60() % n];
            tbl = D_0c13923c[side][g->mood];
            n = D_0c139244[side][g->mood];
            ent = &tbl[FUN_0c05bf60() % n];
            g->man[0].motion2 = ent->motion;
            voice = D_0c1393ec[side][g->mood];
            motion = ent->voice;
        }
        g->man[0].mo_on = 1;
        g->man[0].right = (k = side ? 0 : 1);
        break;
    }
    for (i = 0; i < g->num; i++) {
        g->man[i].no = i;
    }
    if (motion == 0) {
        switch (g->mood) {
        case 1:
            motion = D_0c1393f4[side][FUN_0c05bf60() % D_0c10ed4c[side]];
            break;
        case 2:
            if (!talk) {
                motion = D_0c1393fc[side][FUN_0c05bf60() % D_0c10ed5c[side]];
            }
            break;
        }
    }
    FUN_0c060298(voice, motion, g->mood);
    FUN_0c06ac1a(g->man->id, g->mood, g->num, talk);
}

void FUN_0c064656(PARTY *g)
{
    int i, n;

    g->timer--;
    if (g->timer <= 0) {
        g->f3 = 1;
        n = 0;
        for (i = 0; i < g->num; i++) {
            if (g->man[i].state >= 4) {
                n++;
            }
        }
        if (n == g->num) {
            g->man[g->num - 1].b9 = 1;
            g->man[g->num - 1].state = 0;
            g->num--;
            if (g->num > 0) {
                g->step = 6;
                FUN_0c0636b4(g);
            } else {
                g->step = 12;
                FUN_0c0602f8(g);
            }
        }
    }
}

void FUN_0c0646e0(PARTY *g)
{
    int i;
    MAN *p;

    for (i = 0; i < g->num; i++) {
        p = &g->man[i];
        p->state = 0;
        FUN_0c05f72a(p);
        FUN_0c05f6fe(p);
    }
    g->step++;
}

void FUN_0c06475e(void)
{
}

void FUN_0c064762(void)
{
}

void FUN_0c064766(MAN *p, int id, VEC3 *pos)
{
    HIT *hit;

    FUN_0c05b3d4(p, sizeof(MAN));
    FUN_0c05f44c(p, id);
    FUN_0c05f470(p, 0x0c8d6458, 0.0f, 0.0f);
    p->w0c = 1;
    p->a0 = 1;
    p->mat = D_0c145468;
    hit = FUN_0c029b12(pos, 18.0f);
    if (hit->kind != -1) {
        *VMAT(p->mat, 3) = hit->pos;
        if (hit->kind == 14) {
            p->b12 = 1;
        }
    } else {
        *VMAT(p->mat, 3) = *pos;
    }
    p->scale = D_0c10ccd0;
    p->target = *pos;
    p->b10 = (D_0c10d8c0[id - 35] & 1) ? 0 : 1;
    p->b11 = (D_0c10d8c0[id - 35] & 2) ? 1 : 0;
}
