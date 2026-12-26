/* @unit 0C065E04-0C066074 -macsave=1 +res00 */
/* A customer who sits down in the cab: start of the motion, waiting for its end, and the change to the seated state. */

struct PARTY;

/* one person of a group (0x100 bytes) */
typedef struct MAN {
    int     motion;         /* 0x00 the motion that plays */
    float   frame;          /* 0x04 */
    float   speed;          /* 0x08 */
    int     w0c[12];
    unsigned int a0:1, a1:1, a2:1, end:1, a4:28;        /* 0x3c */
    int     w40[16];
    int     state;          /* 0x80 */
    int     no;             /* 0x84 */
    int     seat;           /* 0x88 */
    int     w8c[8];
    struct PARTY *party;    /* 0xac */
    int     wb0[17];
    int     kind;           /* 0xf4 which of the motions */
    int     delay;          /* 0xf8 */
    unsigned int b0:1, b1:1, look:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:24;   /* 0xfc */
} MAN;

/* a group */
typedef struct PARTY {
    MAN    *man;
    int     num;
    int     n08;
} PARTY;

extern int    D_0c10de84[];
extern int    D_0c10e224[];
extern void (*D_0c10eea0[])(MAN *);
extern void (*D_0c10eeb4[])(PARTY *, MAN *);
extern int    D_0c1390d8[];
extern int    D_0c1390f8[];
extern int   *D_0c139118[];

extern void  FUN_0c05f470(MAN *, int, float, float);
extern void  FUN_0c05f6f8(MAN *, int, int);
extern void  FUN_0c05f6fe(MAN *);
extern void  FUN_0c060354(int);
extern void  FUN_0c067718(MAN *);
extern void  FUN_0c069ef2(int);

#pragma inline(several)
static int several(MAN *p)
{
    return p->party->n08 > 1 ? 1 : 0;
}

void FUN_0c065704(PARTY *g, int no)
{
    MAN *p = &g->man[no];

    if (p->state >= 0 && p->state < 5) {
        D_0c10eea0[p->state](p);
    }
    FUN_0c067718(p);
}

void FUN_0c065734(MAN *p)
{
    p->b6 = 0;
    if (several(p)) {
        FUN_0c05f470(p, D_0c139118[p->no][p->kind], 0.0f, 0.0f);
    } else {
        FUN_0c05f470(p, D_0c10de84[p->kind], 0.0f, 0.0f);
    }
    FUN_0c05f6f8(p, D_0c1390d8[p->kind], D_0c1390f8[p->kind]);
    p->state++;
}

void FUN_0c0657b8(MAN *p)
{
    if (several(p)) {
        if (p->end) {
            FUN_0c05f470(p, D_0c10e224[p->seat], 0.0f, 15.0f);
            FUN_0c05f6fe(p);
            p->state = 3;
        }
    } else {
        if (p->end) {
            p->delay = 15;
            p->state++;
        }
    }
    if (p->frame >= 30.0f && p->frame < p->speed + 30.0f) {
        FUN_0c060354(1);
        FUN_0c069ef2(several(p));
    }
}

void FUN_0c065894(MAN *p)
{
    p->delay--;
    if (p->delay <= 0) {
        FUN_0c05f470(p, D_0c10e224[p->seat], 0.0f, 15.0f);
        FUN_0c05f6fe(p);
        p->state++;
    }
}

void FUN_0c0658d2(MAN *p)
{
    if (p->end) {
        p->b6 = 1;
        p->b4 = 0;
        p->b5 = 0;
        p->b7 = 0;
        p->state++;
    }
}

void FUN_0c065910(void)
{
}

void FUN_0c065914(PARTY *g, int no)
{
    MAN *p = &g->man[no];

    if (p->state >= 0 && p->state < 19) {
        D_0c10eeb4[p->state](g, p);
    }
    FUN_0c067718(p);
}
