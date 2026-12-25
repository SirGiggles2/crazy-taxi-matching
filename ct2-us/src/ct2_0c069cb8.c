/* @unit 0C069CB8-0C06A2EC +res00 +tail=FUN_0c069bec */
/* Crazy Taxi 2 US 0C069CB8-0C06A2EC: the picture over a passenger's seat, and the event that holds a group of passengers */
/* 0C069D7E-0C06A210 was worked out from the equivalent C in https://github.com/MemoryCard8MB/crazy-taxi-2-decomp and Sega's listing. */

typedef struct { float x, y, z; } VEC;
typedef struct { float m[4][4]; } MTX;

/* a model is a table of words: a header of 6, then its first mesh, whose word 11 is the alpha of the face colour */
#define OBJ_ALPHA   (6 + 11)

/* one passenger: 0x100 bytes */
struct ped {
    int *motion;                /* 00 */
    float frame;                /* 04 */
    float speed;                /* 08 */
    int loop;                   /* 0C */
    int chr;                    /* 10 */
    char p14[0x2C];
    VEC vx; float w0;           /* 40 */
    VEC vy; float w1;           /* 50 */
    VEC vz; float w2;           /* 60 */
    VEC pos; float w3;          /* 70 */
    char p80[0x7C];
    unsigned int f31 : 1;       /* FC */
    unsigned int f30 : 1;
    unsigned int f29 : 1;
    unsigned int f28 : 1;
    unsigned int f27 : 1;
    unsigned int f26 : 1;
    unsigned int f25 : 1;
    unsigned int f24 : 1;
    unsigned int f23 : 1;
    unsigned int f22 : 1;
    unsigned int f21 : 1;
    unsigned int f20 : 1;
    unsigned int f00 : 20;
};

/* a group of passengers */
struct party {
    struct ped *peds;           /* 00 */
    int num;                    /* 04 */
    int n08;
    int step;                   /* 0C */
    char p10[0x30];
    VEC pos;                    /* 40 */
    char p4C[0x14];
    unsigned int f31 : 1;       /* 60 */
    unsigned int f30 : 1;
    unsigned int f29 : 1;
    unsigned int f28 : 1;
    unsigned int f27 : 1;
    unsigned int f26 : 1;
    unsigned int f25 : 1;
    unsigned int f24 : 1;
    unsigned int f00 : 24;
};

/* what a new group is made from */
struct partyreq {
    int n00;                    /* 00 */
    int kind;                   /* 04 */
    int n08;                    /* 08 */
    float scale;                /* 0C */
    int n10;                    /* 10 */
};

/* the event of a group */
struct partyev {
    char p0[0x14];
    struct party party;         /* 14 */
    int kind;                   /* 78 */
    int state;                  /* 7C */
    int timer;                  /* 80 */
};

/* a picture that grows and fades out */
struct popup {
    int *obj;                   /* 00 */
    float alpha;                /* 04 */
    float w;                    /* 08 */
    float h;                    /* 0C */
};

/* the event of a picture over a seat */
struct popupev {
    char p0[0x14];
    struct popup pop;           /* 14 */
    int seat;                   /* 24 */
    int timer;                  /* 28 */
};

struct car {
    char p0[0x54];
    int free;                   /* 54 */
    char p58[0x24];
    VEC pos;                    /* 7C */
    char p88[0x30];
    MTX mtx;                    /* B8 */
    char pF8[0x68];
    float speed;                /* 160 */
    char p164[0x264];
    int n3C8;                   /* 3C8 */
};

struct partyflags {
    unsigned int f31 : 1;
    unsigned int f30 : 1;
    unsigned int f29 : 1;
    unsigned int f28 : 1;
    unsigned int f27 : 1;
    unsigned int f26 : 1;
    unsigned int f00 : 26;
};

/* somebody with a taxi, and what they do next */
struct actor {
    char p0[0x88];
    struct {
        int *motion;            /* 88 */
        float frame;            /* 8C */
        float speed;            /* 90 */
        int loop;               /* 94 */
        int chr;                /* 98 */
        char p14[0x28];
        unsigned int a31 : 1;   /* C4 */
        unsigned int a30 : 1;
        unsigned int a29 : 1;
        unsigned int end : 1;   /* the motion has come to its end */
        unsigned int a00 : 28;
        MTX mtx;                /* C8 */
    } man;
    char p108[0x64];
    int state;                  /* 16C */
    int timer;                  /* 170 */
    int count;                  /* 174 */
    int max;                    /* 178 */
    struct partyflags flags;    /* 17C */
};

extern int D_0c889200[];
extern int *D_0c139448[];
extern struct car D_0c1739b4[];
extern int D_0c10f610[];
extern struct partyflags D_0c2b8904;
extern int D_0c10d8c0[];
extern int D_0c1ea840;
extern int (*D_0c10f664[])(void);
extern VEC D_0c10ccb8;
extern void (*D_0c10f61c[])();
extern char D_0c10f634[];

void FUN_0c05f470(struct ped *p, int motion, float frame, float blend);
int FUN_0c070e60(void);
void FUN_0c074f20(float s);
void nlObjPutTrnsl(int *obj, float alpha);
void nlScale(float x, float y, float z);
void FUN_0c0673da(int seat);
void FUN_0c072ff0(void);
void FUN_0c073a30(float x, float y, float z);
void FUN_0c073ab0(void);
void FUN_0c076270(int src, int dst);
void nlCloseEvent(void *e);
void nlPopMatrix(int n);
void nlPushMatrix(MTX *m);
void *set_event(int size, void (*func)());
void FUN_0c072290(VEC *src, VEC *dst);
void FUN_0c073360(void);
void FUN_0c073c40(VEC *dst, VEC *src, float s);
void nlAddVector(VEC *a, VEC *b);
void nlRotateAY(int ang);
void FUN_0c061bcc(struct party *g, struct partyreq *req);
void FUN_0c0620ac(struct party *g);
void ETD_EntryRecvFunc(int w, int h);
void FUN_0c06f240(void);
void nlLocate(int x, int y);
void nlPrintf(char *fmt, ...);

void FUN_0c069790(struct popupev *e);
void FUN_0c069a62(struct partyev *e);

#pragma inline(rnd)

static int rnd(void)
{
    return D_0c10f664[D_0c1ea840]();
}

extern int D_0c889cbc[];
extern struct actor D_0c2b8788;
void FUN_0c060354(int);
void FUN_0c058ca6(int, int);
void FUN_0c069864(int seat);

void FUN_0c0695b8(void)
{
    D_0c2b8788.timer--;
    if (D_0c2b8788.timer == 25)
        FUN_0c060354(0);
    if (D_0c2b8788.timer <= 0) {
        D_0c2b8788.count++;
        if (D_0c2b8788.count >= D_0c2b8788.max) {
            D_0c2b8788.state = 4;
            FUN_0c05f470((struct ped *)&D_0c2b8788.man, (int)D_0c889cbc, 0.0f, 0.0f);
            D_0c2b8788.man.speed = 1.0f;
        } else {
            D_0c2b8788.state = 2;
            D_0c2b8788.flags.f30 = 0;
            D_0c2b8788.flags.f28 = 1;
            D_0c2b8788.flags.f27 = 1;
            FUN_0c05f470((struct ped *)&D_0c2b8788.man, (int)D_0c889200, 0.0f, 0.0f);
            D_0c2b8788.man.speed = 1.0f;
        }
    }
}

void FUN_0c06964a(void)
{
    if (D_0c2b8788.man.end) {
        D_0c2b8788.flags.f26 = 0;
        D_0c2b8788.state = 5;
        FUN_0c069864(1);
        FUN_0c058ca6(0x507A9, 2);
    }
}

void FUN_0c06967a(void)
{
}

void FUN_0c06967e(struct ped *p)
{
    FUN_0c05f470(p, (int)D_0c889200, 0.0f, 0.0f);
    p->speed = 0.0f;
}

void FUN_0c0696a0(struct popup *p)
{
    p->obj = D_0c139448[FUN_0c070e60() & 3];
    p->alpha = 1.0f;
    p->w = 1.0f;
    p->h = 2.0f;
}

int FUN_0c069700(struct popup *p)
{
    if (p->alpha > 0.0f) {
        *(float *)(p->obj + OBJ_ALPHA) = 1.0f;
        nlScale(p->w, p->h, 1.0f);
        FUN_0c074f20(p->h);
        nlObjPutTrnsl(p->obj, p->alpha);
        p->alpha -= 0.03f;
        p->w += (2.0f - p->w) * 0.05f;
        p->h += (4.0f - p->h) * 0.095f;
        return 0;
    }
    return 1;
}

void FUN_0c069790(struct popupev *e)
{
    int n;

    nlPushMatrix(&D_0c1739b4[0].mtx);
    FUN_0c0673da(D_0c10f610[e->seat]);
    FUN_0c073a30(0.0f, 5.0f, 0.0f);
    FUN_0c072ff0();
    FUN_0c073ab0();
    FUN_0c076270(4, 1);
    n = 0;
    if (FUN_0c069700(&e->pop))
        n++;
    FUN_0c076270(4, 5);
    nlPopMatrix(1);
    if (n >= 1) {
        nlCloseEvent(e);
        return;
    }
    e->timer--;
    if (e->timer <= 0)
        nlCloseEvent(e);
}

void FUN_0c069864(int seat)
{
    struct popupev *e;

    e = set_event(sizeof(struct popupev), FUN_0c069790);
    if (e) {
        FUN_0c0696a0(&e->pop);
        e->seat = seat;
        e->timer = 180;
    }
}

void FUN_0c069890(void)
{
    D_0c2b8904.f30 = 1;
}

int FUN_0c06989a(void)
{
    if (D_0c2b8904.f27)
        return 1;
    return 0;
}

void FUN_0c0698ac(struct party *g, int chr)
{
    int i;

    for (i = 0; i < g->num; i++) {
        g->peds[i].chr = chr;
        g->peds[i].f21 = (D_0c10d8c0[chr - 35] & 1) ? 0 : 1;
        g->peds[i].f20 = (D_0c10d8c0[chr - 35] & 2) ? 1 : 0;
    }
}

void FUN_0c06991a(struct party *g, VEC *at)
{
    VEC pos, dir;
    int i;

    pos = *at;
    FUN_0c073360();
    for (i = 0; i < g->num; i++) {
        if (i != 0) {
            FUN_0c073c40(&dir, &D_0c10ccb8, (float)(rnd() % 5 * 5) + 7.5f);
            nlRotateAY((rnd() & 0x1fff) + 0x4000);
            FUN_0c072290(&dir, &dir);
            nlAddVector(&pos, &dir);
        }
        g->peds[i].pos = pos;
    }
    nlPopMatrix(1);
}

void FUN_0c069a04(int a, int kind, int c)
{
    struct partyreq req;
    struct partyev *e;

    e = set_event(sizeof(struct partyev), FUN_0c069a62);
    if (e) {
        req.n00 = a;
        req.kind = kind;
        req.n08 = c;
        req.scale = 1.0f;
        req.n10 = 1;
        FUN_0c061bcc(&e->party, &req);
        e->party.f24 = 1;
        e->state = 0;
        e->timer = 0;
        e->kind = kind;
    }
}

void FUN_0c069a62(struct partyev *e)
{
    FUN_0c0620ac(&e->party);
    if (e->state >= 0 && e->state < 6) {
        D_0c10f61c[e->state](e);
    } else {
        nlLocate(5, 5);
        ETD_EntryRecvFunc(16, 16);
        nlPrintf(D_0c10f634);
        FUN_0c06f240();
        FUN_0c06f240();
        for (;;) {
        }
    }
}

void FUN_0c069afc(struct partyev *e)
{
    if (e->party.step >= 1)
        e->state++;
}

extern int D_0c2aa3f4;
extern float nlLength(VEC *a, VEC *b);
extern float _builtin_fabsf(float);
extern void _builtin_sleep(void);
void FUN_0c061f7e(struct party *g, int no);
void FUN_0c069d2c(struct partyev *e);

#pragma inline(partyReady)

static int partyReady(struct party *g)
{
    return g->f28 ? 1 : 0;
}

void FUN_0c069b10(struct partyev *e)
{
    struct car *car = D_0c1739b4;
    float d;

    d = nlLength(&e->party.pos, &car->pos);
    if (d > 750.0f)
        e->state = 5;
    if (d < 50.0f && !(_builtin_fabsf(car->speed) > 0.15f) && car->n3C8) {
        car->free = 0;
        FUN_0c061f7e(&e->party, 0);
        e->state++;
    }
    if (!D_0c2aa3f4)
        FUN_0c069d2c(e);
}

void FUN_0c069b84(struct partyev *e)
{
    struct car *car = D_0c1739b4;

    if (partyReady(&e->party)) {
        car->free = 1;
        e->state++;
        e->timer = 0;
    }
}

/* Stand-ins for the functions that follow in the same Sega file: only their size matters here, so that the compiler
   writes the literal pool in front of them and reaches FUN_0c069d2c with bra. */
#define S10 _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); \
            _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep();
void FUN_0c069bec(struct partyev *e)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
}

void FUN_0c069d2c(struct partyev *e)
{
    S10
}
