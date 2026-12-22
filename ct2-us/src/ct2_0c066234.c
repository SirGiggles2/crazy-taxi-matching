/* @unit 0c066234-0c068e28 @data 0C10F1D8-0C10F1F8 +res00 -macsave=1 */
/* Crazy Taxi 2 US 0C066234-0C068E28: passengers (walk, board, ride, pay, get off) and their effects */

typedef struct { float x, y, z; } VEC;
typedef struct { float m[4][4]; } MTX;
typedef struct { float x, y; } PT2;

struct cust;

/* one passenger: 0x100 bytes, cust.peds points at an array of them */
struct ped {
    int *motion;                /* 00 */
    float frame;                /* 04 */
    float speed;                /* 08 */
    int loop;                   /* 0C */
    int chr;                    /* 10 */
    char p14[0x20];
    void (*callback)();         /* 34 */
    int n38;
    union {                     /* 3C */
        unsigned int all;
        struct { unsigned int b31 : 1, b30 : 1, b29 : 1, b28 : 1, b00 : 28; } b;
    } flags;
    union {
        MTX mtx;                /* 40 */
        struct { VEC vx; float w0; VEC vy; float w1; VEC vz; float w2; VEC pos; float w3; } v;
    } u;
    int state;                  /* 80 */
    int no;                     /* 84 */
    int seat;                   /* 88 */
    int seat_next;              /* 8C */
    float shadow[3];            /* 90 */
    float walk;                 /* 9C */
    int nA0;
    int nA4;                    /* A4 */
    int nA8;                    /* A8 */
    struct cust *cust;          /* AC */
    VEC sway;                   /* B0 */
    VEC sway_v;                 /* BC */
    int ax, axv;                /* C8 */
    int az, azv;                /* D0 */
    int ay, ayv;                /* D8 */
    int motE0;                  /* E0 */
    int motE4;                  /* E4 */
    VEC goal;                   /* E8 */
    int timer;                  /* F4 */
    int wait;                   /* F8 */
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
    unsigned int f19 : 1;
    unsigned int f18 : 1;
    unsigned int f17 : 1;
    unsigned int f16 : 1;
    unsigned int f15 : 1;
    unsigned int f00 : 15;
};

/* a group of passengers */
struct cust {
    struct ped *peds;           /* 00 */
    int kind;                   /* 04 */
    int num;                    /* 08 */
    int nC;                     /* 0C */
    char p10[0xC];
    float jump;                 /* 1C */
    float jump_v;               /* 20 */
    int rot;                    /* 24 */
    VEC v28;                    /* 28 */
    VEC v34;                    /* 34 */
    VEC pos;                    /* 40 */
    VEC color;                  /* 4C */
    int n58;                    /* 58 */
    int n5C;                    /* 5C */
    unsigned int f31 : 1;       /* 60 */
    unsigned int f30 : 1;
    unsigned int f29 : 1;
    unsigned int f28 : 1;
    unsigned int f27 : 1;
    unsigned int f26 : 1;
    unsigned int f25 : 1;
    unsigned int f00 : 25;
};

struct car {
    char p0[0x58];
    int n58;
    char p5C[0x2E];
    short dir;                  /* 8A */
    char p8C[0x2C];
    union {
        MTX mtx;                /* B8 */
        struct { VEC vx; float w0; VEC vy; float w1; VEC vz; float w2; VEC pos; float w3; } v;
    } u;
};

/* the taxi's joint matrices */
struct jmtx { VEC vx; float w0; VEC vy; float w1; VEC vz; float w2; VEC pos; float w3; };
struct joint {
    struct jmtx m0;             /* 00 */
    struct jmtx m1;             /* 40 */
    struct jmtx m2;             /* 80 */
};

struct body { VEC pos; float w[4]; int rx, ry, rz, n28, n2C; };

struct ground { VEC pos; VEC normal; int n18; int n1C; };

/* thrown object */
struct throwev {
    char p0[0x14];
    MTX mtx;                    /* 14 */
    int *motion;                /* 54 */
    int kind;                   /* 58 */
    int sound;                  /* 5C */
    float hit;                  /* 60 */
    float frame;                /* 64 */
    float speed;                /* 68 */
};
struct fireev {
    char p0[0x14];
    MTX mtx;                    /* 14 */
    int timer;                  /* 54 */
};

struct spring { int *pos; int *vel; int force; int k; int damp; };

typedef void (*PEDFN)();

extern int D_0c1ea840, D_0c173d80, D_0c2b8148, D_0c2b7efc, D_0c1eadf0, D_0c1eade8;
extern int (*D_0c10f664[])(void);
extern struct car D_0c1739b4[];
extern int D_0c10e224[], *D_0c139404[], *D_0c139408[], D_0c10ef3c, D_0c10ef70;
extern int D_0c10ef00[], D_0c10ef0c[];
extern int *D_0c139118[], D_0c10de84[], D_0c1390f8[], D_0c1390d8[];
extern int D_0c10ef74[], D_0c10ef8c[], *D_0c139414[], D_0c10effc[];
extern PEDFN D_0c10f18c[], D_0c10f448[], D_0c10f46c[];
extern int D_0c10f02c[], D_0c10f04c[], D_0c10f06c[], D_0c10f08c[], D_0c10f0ac[], D_0c10f0cc[], D_0c10f0ec[];
extern int D_0c10f10c[], D_0c10f12c[], D_0c10f14c[], D_0c10f16c[];
extern float D_0c1390d4;
extern int D_0c10ddc8[];
extern VEC D_0c10f1a8[], D_0c10f1c0[];
extern int *D_0c139424[], D_0c10f1f8[], D_0c10f2c4[], D_0c10f378[];
extern int D_0c10f340[], D_0c10f344[], *D_0c13943c[], *D_0c139440[], *D_0c139444[], *D_0c139434[], *D_0c139438[];
extern int D_0c10f368[], D_0c10f330[], D_0c10f338[], D_0c10f3b8[], D_0c10f348[];
extern VEC D_0c10dc60[], D_0c10dca8[];
extern VEC D_0c10ccac, D_0c10ccd0, D_0c10cce8, D_0c10ccf4;
extern int D_0c138ff0[];
extern VEC D_0c2b7f1c;
extern VEC D_0c2b814c[], D_0c2b82b4[], D_0c2b841c[], D_0c2b8584[];
extern int D_0c2b86ec[];
extern VEC D_0c10f478[], D_0c10f508[], D_0c10f544[], D_0c10f590[];
/* Sega: "int model[4] = { 0x0c3cc8d8, 0x0c3be728, 0x0c3be9f0, 0x0c3bee28 };" inside FUN_0c067f60. Same code, but the
   constants sit after the file's other tables, which are not written here yet, so the copy names their address. */
struct models { int m[4]; };
extern struct models D_0c10f580;
extern volatile int D_0c175e58;
extern int D_0c175de8, D_0c1ea820;
extern VEC D_0c175e38;
/* motions and models */
extern int D_0cac1c60[], D_0c9263c8[], D_0c927978[], D_0c8f3aa8[], D_0c9fdfa0[];
extern int D_0c4f4988[], D_0c3bc430[], D_0c3c4d68[], D_0c3cc208[], D_0c3ccc68[];

int FUN_0c05f470(struct ped *, int, float, float);
int FUN_0c05f6f8(struct ped *, int *, int *);
int FUN_0c05f6fe(struct ped *);
int FUN_0c05f4c8(struct ped *);
struct joint *FUN_0c05f434(void);
struct body *FUN_0c05f42e(void);
int FUN_0c060354(int);
int FUN_0c06030a(void);
int FUN_0c06027a(void);
int FUN_0c069fbe(void);
int FUN_0c069f70(void);
int FUN_0c06a00c(void);
int FUN_0c069864(int);
int FUN_0c06a4e0(int, int, int);
int FUN_0c06a620(int, int, int);
int FUN_0c06a754(int, int, int);
int FUN_0c06a820(int, int, int);
int FUN_0c068c14(int *, struct ped *, float);
int FUN_0c068794(struct cust *);
int FUN_0c058ca6(int, int);
int FUN_0c05b410(float, float, float);
int FUN_0c05b3ea(void);
int FUN_0c05b3fc(void);
int FUN_0c05be5c(VEC *, float);
int FUN_0c05d1b4(int *, float, int);
int FUN_0c05d0d8(float);
int FUN_0c05edbe(int);
struct ground *FUN_0c029b12(VEC *, float);
int FUN_0c02e42a(VEC *, VEC *, int);
int FUN_0c072230(VEC *, VEC *);
int FUN_0c072290(VEC *, VEC *);
int FUN_0c072b60(void *);
int FUN_0c072ff0(void);
int FUN_0c073360(void);
int FUN_0c073a30(float, float, float);
int FUN_0c073a60(VEC *);
int FUN_0c073ab0(void);
float FUN_0c073b40(VEC *, VEC *);
int FUN_0c073c40(VEC *, VEC *, float);
float FUN_0c073c60(VEC *);
float FUN_0c073e10(VEC *);
int FUN_0c074f20(float);
int FUN_0c076230(float, float, float);
int FUN_0c06e700(VEC *, VEC *, float);
int FUN_0c070730(float);
void *BigOneRotate(int, int, int);
int CalcShadow2Matrix(float *);
int CalcShadow4Normal(float *, VEC *);
int nlPushMatrix(void *);
int nlPopMatrix(int);
int nlGetMatrix(void *);
int nlMultiMatrix(void *);
int nlGetMatrix33on44(void *);
int nlRotateAY(int);
int nlRotateAZ(int);
int nlRotateV(VEC *, VEC *);
int nlScale(float, float, float);
int nlOuterProduct(VEC *, VEC *, VEC *);
int nlAddVector(VEC *, VEC *);
int nlSubVector3op(VEC *, VEC *, VEC *);
float nlLength(VEC *, VEC *);
int nlObjPut(int);
int nlObjPutUseViewMatrix(int *);
int nlMakeModelViewProjectMatrix(float, float);
int nlProjectScreen(VEC *, PT2 *);
int nlCloseEvent(void *);
void *set_event(int, void (*)());

void FUN_0c066226(struct ped *p);
void FUN_0c0668c6(struct ped *p);
void FUN_0c066b3a(struct throwev *e);
void FUN_0c066c3c(struct fireev *e);
void FUN_0c066c84(struct ped *p);
void FUN_0c066cba(struct ped *p);
void FUN_0c066cc6(struct ped *p, VEC *v);
void FUN_0c0670ac(struct ped *p);
void FUN_0c067160(struct ped *p);
void FUN_0c067220(struct ped *p);
void FUN_0c0673da(int seat);
void FUN_0c067494(struct ped *p, int shadow);
int FUN_0c06753c(struct ped *p, int shadow);
void FUN_0c067718(struct ped *p);
void FUN_0c067804(struct spring *s);
void FUN_0c067898(struct ped *p);
void FUN_0c067b14(struct ped *p);
int FUN_0c067c2c(int *timer);
void FUN_0c068166(struct ped *p, VEC *v);
void FUN_0c068304(struct ped *p);
float FUN_0c0683b0(struct ped *p, VEC *goal, float max);

#define MOTION_END(p)   ((p)->flags.b.b28)
#define FRAME_HIT(p, t) ((p)->frame >= (t) && (p)->frame < (t) + (p)->speed)

#pragma inline(is_multi, car_dir, rnd)

static int rnd(void)
{
    return D_0c10f664[D_0c1ea840]();
}

static int is_multi(struct ped *p)
{
    return p->cust->num > 1 ? 1 : 0;
}

static int car_dir(void)
{
    if (D_0c173d80 < 16)
        return (unsigned short)(D_0c2b8148 - D_0c1739b4[0].dir + 0x1000) / 0x2000;
    else
        return (unsigned short)(D_0c2b8148 - D_0c1739b4[0].dir + 0x9000) / 0x2000;
}

void FUN_0c065b34(struct cust *c, struct ped *p)
{
    if (MOTION_END(p)) {
        p->state = 1;
        p->seat = p->seat_next;
        FUN_0c05f470(p, D_0c10e224[p->seat], 0.0f, 0.0f);
        p->f29 = 0;
        FUN_0c066226(p);
        FUN_0c073360();
        FUN_0c0673da(p->seat);
        nlGetMatrix(&p->u.mtx);
        nlPopMatrix(1);
    }
}

void FUN_0c065ba2(struct cust *c, struct ped *p)
{
    int m, n;

    if (c->n5C >= 1) {
        if (is_multi(p)) {
            if (c->n5C == 2) {
                m = D_0c139404[rnd() % D_0c10ef3c][p->no];
            } else {
                m = D_0c139408[rnd() % D_0c10ef70][p->no];
            }
        } else {
            if (c->n5C == 2) {
                m = D_0c10ef00[(unsigned int)rnd() % 3];
            } else {
                m = D_0c10ef0c[(unsigned int)rnd() % 8];
            }
        }
        FUN_0c05f470(p, m, 0.0f, 0.0f);
        p->state++;
    } else {
        p->state = 1;
        p->f27 = 0;
    }
    if (p->no == 0)
        FUN_0c06a4e0(p->chr, c->kind, c->n5C);
}

void FUN_0c065cf0(struct cust *c, struct ped *p)
{
    if (p->no == 0 && c->n5C == 2 && FRAME_HIT(p, 90.0f)) {
        FUN_0c060354(0);
        FUN_0c069fbe();
    }
    if (MOTION_END(p)) {
        FUN_0c05f470(p, D_0c10e224[p->seat], 0.0f, 15.0f);
        p->state++;
    }
}

void FUN_0c065d5a(struct cust *c, struct ped *p)
{
    if (MOTION_END(p)) {
        p->state = 1;
        p->f27 = 0;
        FUN_0c066226(p);
    }
}

void FUN_0c065dac(struct cust *c, struct ped *p)
{
    int dir;

    dir = car_dir();
    if (is_multi(p)) {
        FUN_0c05f470(p, D_0c139118[p->no][dir], 0.0f, 0.0f);
    } else {
        FUN_0c05f470(p, D_0c10de84[dir], 0.0f, 0.0f);
        FUN_0c05f6f8(p, (int *)D_0c1390d8[dir], (int *)D_0c1390f8[dir]);
    }
    p->f25 = 0;
    if (p->no == 0)
        FUN_0c06a620(p->chr, c->kind, dir);
    p->state++;
}

void FUN_0c065e82(struct cust *c, struct ped *p)
{
    if (MOTION_END(p)) {
        if (is_multi(p)) {
            FUN_0c05f470(p, D_0c10e224[p->seat], 0.0f, 15.0f);
            FUN_0c05f6fe(p);
            p->state = 10;
        } else {
            p->wait = 15;
            p->state++;
        }
    }
    if (FRAME_HIT(p, 30.0f)) {
        FUN_0c060354(1);
        FUN_0c069f70();
    }
}

void FUN_0c065f46(struct cust *c, struct ped *p)
{
    p->wait--;
    if (p->wait <= 0) {
        FUN_0c05f470(p, D_0c10e224[p->seat], 0.0f, 15.0f);
        FUN_0c05f6fe(p);
        p->state++;
    }
}

void FUN_0c065f84(struct cust *c, struct ped *p)
{
    if (MOTION_END(p)) {
        p->f25 = 1;
        p->state = 1;
        p->f28 = 0;
        FUN_0c066226(p);
    }
}

void FUN_0c065fb8(struct cust *c, struct ped *p)
{
    FUN_0c05f470(p, D_0c10ef74[p->seat], 0.0f, 0.0f);
    p->state++;
}

void FUN_0c065fe6(struct cust *c, struct ped *p)
{
    if (D_0c2b7efc != 2)
        p->state = 13;
}

void FUN_0c066028(struct cust *c, struct ped *p)
{
    FUN_0c05f470(p, D_0c10e224[p->seat], 0.0f, 20.0f);
    p->state++;
}

void FUN_0c066052(struct cust *c, struct ped *p)
{
    if (MOTION_END(p))
        p->state = 1;
}

void FUN_0c066068(struct cust *c, struct ped *p)
{
    if (c->kind == 1) {
        FUN_0c05f470(p, D_0c10ef8c[p->nA4], 0.0f, 0.0f);
        if (p->no == 0 && p->nA4 == 3) {
            FUN_0c06027a();
            FUN_0c06a00c();
        }
    } else if (p->nA8 % 5 == 0) {
        if (p->chr == 65 && c->kind == 2) {
            p->state = 18;
            p->f24 = 1;
            p->timer = 0;
            p->f25 = 0;
            return;
        }
        FUN_0c05f470(p, D_0c139414[p->chr - 62][p->seat], 0.0f, 0.0f);
        p->f25 = 0;
    } else {
        FUN_0c05f470(p, D_0c10ef8c[rnd() % 3], 0.0f, 0.0f);
    }
    if (p->no == 0)
        FUN_0c06a754(p->chr, p->cust->kind, p->nA4);
    if (p->no == 2)
        FUN_0c068c14(D_0c10effc, p, 1.0f);
    p->state++;
}

void FUN_0c0661aa(struct cust *c, struct ped *p)
{
    if (MOTION_END(p)) {
        FUN_0c05f470(p, D_0c10e224[p->seat], 0.0f, 20.0f);
        p->state++;
    }
}

void FUN_0c0661de(struct cust *c, struct ped *p)
{
    if (MOTION_END(p)) {
        p->state = 1;
        p->f25 = 1;
        FUN_0c066226(p);
    }
}

void FUN_0c066208(struct cust *c, struct ped *p)
{
    if (!p->f24) {
        p->state = 1;
        FUN_0c066226(p);
    }
}

void FUN_0c066226(struct ped *p)
{
    p->f27 = 0;
    p->f26 = 0;
    p->f24 = 0;
}

void FUN_0c066246(struct cust *c, int no)
{
    struct ped *p = &c->peds[no];

    if (p->state >= 0 && p->state < 7)
        D_0c10f18c[p->state](p);
}

void FUN_0c0662a8(struct ped *p)
{
    FUN_0c066226(p);
    FUN_0c067718(p);
    if (p->f23) {
        FUN_0c05f470(p, p->motE0, 0.0f, 15.0f);
        if (p->motE0 == 0x0c90658c || p->motE0 == 0x0c907f88)
            FUN_0c05f6f8(p, 0, D_0c10f02c);
        FUN_0c066c84(p);
        p->state++;
    } else {
        FUN_0c05f470(p, p->motE0, 0.0f, 15.0f);
        p->state = 5;
    }
    p->speed = D_0c1390d4;
}

void FUN_0c06634c(struct ped *p)
{
    struct cust *c = p->cust;
    struct car *car = D_0c1739b4;
    int *a, *b;

    if (p->frame == 0.0f)
        FUN_0c0668c6(p);
    if (p->motion == D_0cac1c60 && p->frame == 64.0f) {
        FUN_0c058ca6(0x207a9, 2);
        FUN_0c069864(2);
    }
    if (c->n58 == 0) {
        nlPushMatrix(&car->u.mtx);
        FUN_0c0673da(p->seat);
        nlGetMatrix(&p->u.mtx);
        nlPopMatrix(1);
        p->f25 = 0;
    }
    if (c->n58 > 0)
        FUN_0c067718(p);
    else
        FUN_0c067494(p, 0);
    if (MOTION_END(p)) {
        FUN_0c05f6fe(p);
        if (p->f15) {
            nlPushMatrix(&car->u.mtx);
            nlRotateAY(0x8000);
            nlGetMatrix33on44(&p->u.mtx);
            nlPopMatrix(1);
            p->u.v.pos = FUN_0c05f434()->m0.pos;
            p->u.v.pos = FUN_0c029b12(&p->u.v.pos, 18.0f)->pos;
            p->state = 3;
            FUN_0c05f470(p, D_0c10ddc8[p->chr - 35], 0.0f, 0.0f);
            p->speed = 0.0f;
        } else {
            nlPushMatrix(&car->u.mtx);
            nlRotateAY(0x8000);
            nlGetMatrix33on44(&p->u.mtx);
            nlPopMatrix(1);
            p->u.v.pos = FUN_0c05f434()->m0.pos;
            p->u.v.pos = FUN_0c029b12(&p->u.v.pos, 18.0f)->pos;
            FUN_0c05f470(p, p->motE4, 0.0f, 0.0f);
            a = 0;
            b = 0;
            switch (p->motE4) {
            case 0x0c91153c:
            case 0x0c9122cc:
                a = 0;
                b = D_0c10f04c;
                break;
            case 0x0c9156a8:
                a = D_0c10f06c;
                b = 0;
                break;
            case 0x0c917018:
                a = 0;
                b = D_0c10f08c;
                break;
            case 0x0c918988:
            case 0x0c919d30:
                a = D_0c10f0ac;
                b = 0;
                break;
            case 0x0c91c6a8:
            case 0x0c91e2cc:
                a = D_0c10f0cc;
                b = 0;
                break;
            case 0x0c91d500:
            case 0x0c91ec9c:
                a = 0;
                b = D_0c10f0cc;
                break;
            case 0x0c91f680:
                a = D_0c10f0ec;
                b = 0;
                break;
            case 0x0c9200dc:
                a = 0;
                b = D_0c10f0ec;
                break;
            case 0x0c920b38:
                a = 0;
                b = D_0c10f10c;
                break;
            case 0x0c9219cc:
                a = D_0c10f10c;
                b = 0;
                break;
            case 0x0c928f14:
            case 0x0c92a67c:
                a = D_0c10f12c;
                b = D_0c10f12c;
                break;
            case 0x0c92be0c:
                a = 0;
                b = D_0c10f14c;
                break;
            case 0x0c92d4c0:
                a = D_0c10f14c;
                b = 0;
                break;
            case 0x0c92eb88:
                a = 0;
                b = D_0c10f16c;
                break;
            case 0x0c9303a4:
                a = D_0c10f16c;
                b = 0;
                break;
            }
            FUN_0c05f6f8(p, a, b);
            FUN_0c066cba(p);
            p->speed = D_0c1390d4;
            p->state++;
        }
    }
}

void FUN_0c0666c0(struct ped *p)
{
    FUN_0c067494(p, 1);
    if (p->motion == D_0c9263c8 && FRAME_HIT(p, 69.0f))
        FUN_0c066cc6(p, D_0c10f1a8);
    else if (p->motion == D_0c927978 && FRAME_HIT(p, 69.0f))
        FUN_0c066cc6(p, D_0c10f1c0);
    if (MOTION_END(p)) {
        nlPushMatrix(FUN_0c05f434());
        nlRotateAY(0x8000);
        nlGetMatrix33on44(&p->u.mtx);
        nlPopMatrix(1);
        p->u.v.pos = FUN_0c05f434()->m0.pos;
        p->u.v.pos = FUN_0c029b12(&p->u.v.pos, 18.0f)->pos;
        FUN_0c05f6fe(p);
        p->state++;
    }
}

void FUN_0c0667cc(struct ped *p)
{
    p->u.v.vx.y = 0.0f;
    FUN_0c073e10(&p->u.v.vx);
    p->u.v.vz.y = 0.0f;
    FUN_0c073e10(&p->u.v.vz);
    nlOuterProduct((VEC *)p->u.mtx.m[2], (VEC *)p->u.mtx.m[0], (VEC *)p->u.mtx.m[1]);
    FUN_0c067494(p, 1);
    p->goal = p->cust->pos;
    p->timer = 300;
    p->state++;
}

void FUN_0c066832(struct ped *p)
{
    FUN_0c067494(p, 1);
}

void FUN_0c066836(struct ped *p)
{
    FUN_0c067718(p);
    if (MOTION_END(p))
        p->state = 6;
}

void FUN_0c06689c(struct ped *p)
{
    FUN_0c067718(p);
    p->speed = D_0c1390d4;
    p->f27 = 0;
    p->f26 = 0;
}

void FUN_0c0668c6(struct ped *p)
{
    int motion[2] = { 0, 0 };
    int kind[2] = { 0, 0 };
    int sound[2] = { 0, 0 };
    float hit[2] = { 0.0f, 0.0f };
    void (*fn)();
    int i;
    struct throwev *e;
    struct fireev *f;

    switch ((int)p->motion) {
    case 0x0caad704:
        motion[0] = 0x0caafc74;
        kind[0] = 2;
        sound[0] = 0x307a9;
        hit[0] = 100.0f;
        fn = FUN_0c066b3a;
        break;
    case 0x0cab037c:
        fn = FUN_0c066c3c;
        break;
    case 0x0cab267c:
        motion[0] = 0x0cab4f0c;
        kind[0] = 2;
        motion[1] = 0x0cab52b8;
        kind[1] = 3;
        sound[1] = 0x407a9;
        hit[1] = 75.0f;
        fn = FUN_0c066b3a;
        break;
    case 0x0cab7f44:
        motion[0] = 0x0caba158;
        kind[0] = 1;
        sound[0] = 0x7a9;
        hit[0] = 70.0f;
        fn = FUN_0c066b3a;
        break;
    case 0x0caba2e0:
        motion[0] = 0x0cabc7fc;
        kind[0] = 1;
        sound[0] = 0x7a9;
        hit[0] = 70.0f;
        fn = FUN_0c066b3a;
        break;
    case 0x0cabc9c0:
        motion[0] = 0x0cabf194;
        kind[0] = 0;
        fn = FUN_0c066b3a;
        break;
    case 0x0cac5458:
        motion[0] = 0x0cac8b3c;
        kind[0] = 1;
        sound[0] = 0x7a9;
        hit[0] = 71.0f;
        fn = FUN_0c066b3a;
        break;
    case 0x0cacd2c0:
        motion[0] = 0x0cad0b84;
        kind[0] = 2;
        motion[1] = 0x0cad0eb8;
        kind[1] = 3;
        sound[1] = 0x407a9;
        hit[1] = 76.0f;
        fn = FUN_0c066b3a;
        break;
    }
    if (fn == FUN_0c066b3a) {
        for (i = 0; i < sizeof(motion) / sizeof(motion[0]); i++) {
            if (motion[i]) {
                e = set_event(108, FUN_0c066b3a);
                if (e) {
                    e->mtx = p->u.mtx;
                    e->motion = (int *)motion[i];
                    e->kind = kind[i];
                    e->sound = sound[i];
                    e->hit = hit[i];
                    e->frame = 0.0f;
                    e->speed = 1.0f;
                }
            }
        }
    } else if (fn == FUN_0c066c3c) {
        f = set_event(88, FUN_0c066c3c);
        if (f) {
            nlPushMatrix(&D_0c1739b4[0].u.mtx);
            FUN_0c0673da(1);
            FUN_0c073a30(-2.2f, 19.1f, -5.3f);
            nlGetMatrix(&f->mtx);
            nlPopMatrix(1);
            f->timer = -46;
        }
    }
}

void FUN_0c066b3a(struct throwev *e)
{
    struct car *car = D_0c1739b4;

    nlPushMatrix(&car->u.mtx);
    nlMultiMatrix(&e->mtx);
    if (e->kind == 3)
        FUN_0c05b410(1.0f, 0.0f, 0.0f);
    FUN_0c05d1b4(e->motion, e->frame, 0);
    FUN_0c05edbe(e->kind);
    if (e->kind == 3)
        FUN_0c05b3fc();
    e->frame += e->speed;
    if (e->sound && FRAME_HIT(e, e->hit))
        FUN_0c058ca6(e->sound, 2);
    if ((int)e->frame >= *e->motion)
        nlCloseEvent(e);
    nlPopMatrix(1);
}

void FUN_0c066c3c(struct fireev *ev)
{
    struct fireev *e = ev;

    if (e->timer < 0) {
        e->timer++;
    } else {
        nlPushMatrix(&e->mtx);
        if (FUN_0c067c2c(&e->timer))
            nlCloseEvent(ev);
        nlPopMatrix(1);
    }
}

void FUN_0c066c84(struct ped *p)
{
    if (is_multi(p))
        FUN_0c068c14(D_0c139424[p->chr - 62], p, D_0c1390d4);
    else
        FUN_0c068c14(D_0c10f1f8, p, D_0c1390d4);
}

void FUN_0c066cba(struct ped *p)
{
    FUN_0c068c14(D_0c10f2c4, p, D_0c1390d4);
}

void FUN_0c066cc6(struct ped *p, VEC *v)
{
    VEC a, b;

    nlPushMatrix(&p->u.mtx);
    FUN_0c072230(&v[0], &a);
    FUN_0c072290(&v[1], &b);
    FUN_0c02e42a(&a, &b, 2);
    nlPopMatrix(1);
}

void FUN_0c066d08(struct cust *c, int no)
{
    struct ped *p = &c->peds[no];

    if (p->state >= 0 && p->state < 9)
        D_0c10f448[p->state](c, p);
}

void FUN_0c066d32(struct cust *c, struct ped *p)
{
    if (c->num == 1)
        FUN_0c05f470(p, (int)D_0c8f3aa8, 0.0f, 0.0f);
    else
        FUN_0c05f470(p, D_0c10f378[p->no], 0.0f, 0.0f);
    p->state = 1;
    if (p->no == 0)
        FUN_0c06a820(0, p->chr, c->kind);
    FUN_0c067718(p);
}

void FUN_0c066dd4(struct cust *c, struct ped *p)
{
    int no, time;

    if (MOTION_END(p)) {
        if (c->kind == 1)
            no = 0;
        else if (c->kind == 2 && p->seat == 5)
            no = 2;
        else
            no = p->no;
        time = (D_0c1eadf0 - 150) % 90;
        switch (time) {
        case 30:
            p->state = 5;
            if (c->num == 1)
                FUN_0c05f470(p, D_0c10f344[rnd() % 1], 0.0f, 0.0f);
            else
                FUN_0c05f470(p, D_0c13943c[rnd() % 1][no], 0.0f, 0.0f);
            if (p->no == 0)
                FUN_0c06a820(1, p->chr, p->cust->kind);
            break;
        case 60:
            p->state = 4;
            if (c->num == 1)
                FUN_0c05f470(p, D_0c10f340[rnd() % 1], 0.0f, 0.0f);
            else
                FUN_0c05f470(p, D_0c139440[rnd() % 1][no], 0.0f, 0.0f);
            if (p->no == 0)
                FUN_0c06a820(1, p->chr, p->cust->kind);
            break;
        default:
            FUN_0c067220(p);
            if (p->no == 0)
                FUN_0c06a820(1, p->chr, p->cust->kind);
            break;
        }
    }
    FUN_0c067718(p);
}

void FUN_0c066f1e(struct cust *c, struct ped *p)
{
    if (c->f27) {
        p->state = 7;
        p->f25 = 0;
        if (c->num == 1)
            FUN_0c05f470(p, D_0c10f368[(unsigned int)rnd() % 4], 0.0f, 0.0f);
        else
            FUN_0c05f470(p, D_0c139444[rnd() % 1][p->no], 0.0f, 0.0f);
        if (p->no == 0)
            FUN_0c06a820(2, p->chr, p->cust->kind);
    } else if (MOTION_END(p)) {
        if (c->f26) {
            if (p->state == 3)
                FUN_0c067220(p);
            else
                FUN_0c067160(p);
        } else if (D_0c1eade8 <= 105) {
            FUN_0c067160(p);
        } else {
            if (p->state == 6)
                FUN_0c0670ac(p);
            else
                FUN_0c067220(p);
        }
    }
    FUN_0c067718(p);
}

void FUN_0c067020(struct cust *c, struct ped *p)
{
    if (MOTION_END(p))
        FUN_0c067220(p);
    FUN_0c067718(p);
}

void FUN_0c06703c(struct cust *c, struct ped *p)
{
    if (MOTION_END(p))
        FUN_0c067160(p);
    FUN_0c067718(p);
}

void FUN_0c067058(struct cust *c, struct ped *p)
{
    if (FRAME_HIT(p, 110.0f))
        FUN_0c06030a();
    if (p->frame > 145.0f)
        p->state = 8;
    FUN_0c067718(p);
}

void FUN_0c067096(void)
{
}

void FUN_0c0670ac(struct ped *p)
{
    int no;

    p->state = 2;
    if (is_multi(p)) {
        if (p->cust->kind == 2 && p->seat == 5)
            no = 2;
        else
            no = p->no;
        FUN_0c05f470(p, D_0c139434[rnd() % 1][no], 0.0f, 0.0f);
    } else {
        FUN_0c05f470(p, D_0c10f330[(unsigned int)rnd() % 2], 0.0f, 0.0f);
    }
    if (p->no == 0)
        FUN_0c06a820(1, p->chr, p->cust->kind);
}

void FUN_0c067160(struct ped *p)
{
    p->state = 3;
    if (is_multi(p))
        FUN_0c05f470(p, D_0c139438[rnd() % 1][p->no], 0.0f, 0.0f);
    else
        FUN_0c05f470(p, D_0c10f338[(unsigned int)rnd() % 2], 0.0f, 0.0f);
    if (p->no == 0)
        FUN_0c06a820(1, p->chr, p->cust->kind);
}

void FUN_0c067220(struct ped *p)
{
    int dir;

    p->state = 6;
    if (is_multi(p)) {
        dir = car_dir();
        FUN_0c05f470(p, D_0c10f3b8[p->no * 8 + dir], 0.0f, 0.0f);
    } else {
        dir = car_dir();
        FUN_0c05f470(p, D_0c10f348[dir], 0.0f, 0.0f);
    }
    if (p->no == 0)
        FUN_0c06a820(1, p->chr, p->cust->kind);
}

void FUN_0c06734e(void)
{
}

void FUN_0c067352(struct ped *p)
{
    if (p->state >= 0 && p->state < 3)
        D_0c10f46c[p->state](p);
}

void FUN_0c067376(struct ped *p)
{
    FUN_0c068304(p);
    FUN_0c06753c(p, 1);
    p->state++;
}

void FUN_0c067392(struct ped *p)
{
    FUN_0c06753c(p, 1);
    if (FUN_0c0683b0(p, &p->goal, 0.42f) < 3.0f)
        p->state = 2;
    p->timer--;
    if (p->timer <= 0)
        p->state = 2;
}

void FUN_0c0673d6(void)
{
}

void FUN_0c0673da(int seat)
{
    VEC *a = &D_0c10dc60[seat];
    VEC *b = &D_0c10dca8[D_0c173d80];

    if (D_0c173d80 < 16) {
        FUN_0c073a30(b->x + a->x, b->y + a->y, b->z + a->z);
        nlRotateAY(0x8000);
    } else {
        FUN_0c073a30(b->x - a->x, b->y + a->y, b->z + a->z);
    }
}

void FUN_0c067494(struct ped *p, int shadow)
{
    nlPushMatrix(&p->u.mtx);
    FUN_0c05f4c8(p);
    if (shadow) {
        CalcShadow2Matrix(p->shadow);
        FUN_0c073a30(0.0f, 0.1f, 0.0f);
        nlObjPutUseViewMatrix(D_0c4f4988);
    }
    nlPopMatrix(1);
    if (p->f19) {
        nlPushMatrix(&FUN_0c05f434()->m2);
        nlObjPutUseViewMatrix(D_0c3bc430);
        nlPopMatrix(1);
    }
}

int FUN_0c06753c(struct ped *p, int shadow)
{
    VEC v;
    PT2 a, b;
    float len;
    int mark = 0;
    int near = 0;

    nlPushMatrix(&p->u.mtx);
    if (FUN_0c05be5c(&p->u.v.pos, 15.0f)) {
        nlPushMatrix(0);
        nlMakeModelViewProjectMatrix(640.0f, 480.0f);
        nlProjectScreen(&D_0c10ccac, &a);
        FUN_0c073c40(&v, &D_0c10ccd0, 20.0f);
        nlProjectScreen(&v, &b);
        a.x -= b.x;
        a.y -= b.y;
        len = a.x * a.x + a.y * a.y;
        nlPopMatrix(1);
        if (len < 1600.0f) {
            nlPushMatrix(0);
            FUN_0c072ff0();
            FUN_0c073ab0();
            nlRotateAY(0x8000);
            nlObjPut(D_0c138ff0[p->chr - 35]);
            nlPopMatrix(1);
            p->flags.b.b30 = 1;
            mark = 1;
        } else {
            near = 1;
        }
    } else {
        p->flags.b.b30 = 1;
    }
    FUN_0c05f4c8(p);
    p->flags.b.b30 = 0;
    if (shadow && !p->flags.b.b30) {
        CalcShadow2Matrix(p->shadow);
        FUN_0c073a30(0.0f, 0.1f, 0.0f);
        nlObjPutUseViewMatrix(D_0c4f4988);
    }
    nlPopMatrix(1);
    if (near && p->f19) {
        nlPushMatrix(&FUN_0c05f434()->m2);
        nlObjPutUseViewMatrix(D_0c3bc430);
        nlPopMatrix(1);
    }
    return mark;
}

void FUN_0c067718(struct ped *p)
{
    struct cust *c = p->cust;

    if (p->f25)
        p->callback = FUN_0c067898;
    nlPushMatrix(&D_0c1739b4[0].u.mtx);
    nlMultiMatrix(&p->u.mtx);
    FUN_0c05f4c8(p);
    nlPopMatrix(1);
    if (p->f30) {
        c->v34 = FUN_0c05f434()->m0.pos;
        c->v28 = FUN_0c05f434()->m2.pos;
        FUN_0c068794(c);
    }
    if (p->f24)
        FUN_0c067b14(p);
    if (p->f19) {
        nlPushMatrix(&FUN_0c05f434()->m2);
        nlObjPutUseViewMatrix(D_0c3bc430);
        nlPopMatrix(1);
    }
}

void FUN_0c0677c4(struct ped *p)
{
    p->f25 = 1;
    p->sway = p->sway_v = D_0c10ccac;
    p->ax = p->axv = 0;
    p->az = p->azv = 0;
    p->ay = p->ayv = 0;
}

void FUN_0c067804(struct spring *s)
{
    *s->vel += s->force;
    *s->vel -= *s->pos * s->k / 100;
    *s->vel = *s->vel * s->damp / 100;
    *s->pos += *s->vel;
}

void FUN_0c067898(struct ped *p)
{
    VEC acc;
    struct spring s;
    VEC v;
    float len;
    struct body *q;

    q = FUN_0c05f42e();
    acc.x = FUN_0c073b40(&D_0c2b7f1c, (VEC *)&D_0c1739b4[0].u.mtx);
    acc.y = FUN_0c073b40(&D_0c2b7f1c, (VEC *)((float *)&D_0c1739b4[0].u.mtx + 4));
    acc.z = FUN_0c073b40(&D_0c2b7f1c, (VEC *)((float *)&D_0c1739b4[0].u.mtx + 8));
    v = acc;
    FUN_0c06e700(&v, &p->sway, -0.2f);
    nlAddVector(&v, &p->sway_v);
    FUN_0c073c40(&p->sway_v, &v, 0.8f);
    nlAddVector(&p->sway, &p->sway_v);
    p->sway.z = 0.0f;
    len = FUN_0c073c60(&p->sway);
    if (len > 3.0f)
        FUN_0c073c40(&p->sway, &p->sway, 3.0f / len);
    if (len < 0.001f)
        p->sway = D_0c10ccac;
    if (FUN_0c05d0d8(p->sway.x))
        p->sway = D_0c10ccac;
    if (FUN_0c05d0d8(p->sway.y))
        p->sway = D_0c10ccac;
    if (FUN_0c05d0d8(p->sway.z))
        p->sway = D_0c10ccac;
    nlAddVector(&q->pos, &p->sway);

    s.pos = &p->ax;
    s.vel = &p->axv;
    s.force = (int)-(acc.z * 2500.0f);
    s.k = 20;
    s.damp = 85;
    FUN_0c067804(&s);
    if (*s.pos > 3640)
        *s.pos = 3640;
    else if (*s.pos < -910)
        *s.pos = -910;
    q->rx += *s.pos;

    s.pos = &p->az;
    s.vel = &p->azv;
    s.force = (int)-(acc.x * 2000.0f);
    s.k = 10;
    s.damp = 70;
    FUN_0c067804(&s);
    if (*s.pos > 2730)
        *s.pos = 2730;
    else if (*s.pos < -2730)
        *s.pos = -2730;
    q->ry += *s.pos;

    s.pos = &p->ay;
    s.vel = &p->ayv;
    s.force = (int)(acc.z * 5000.0f);
    s.k = 10;
    s.damp = 70;
    FUN_0c067804(&s);
    if (*s.pos > 5460)
        *s.pos = 5460;
    else if (*s.pos < -5460)
        *s.pos = -5460;
    q->n2C += *s.pos;
}

void FUN_0c067b14(struct ped *p)
{
    if (p->seat == 4) {
        if (p->timer > 0) {
            nlPushMatrix(&FUN_0c05f434()->m2);
            FUN_0c073a30(0.0f, 3.2f, 0.0f);
            if (FUN_0c067c2c(&p->timer)) {
                p->cust->peds[0].f24 = 0;
                p->cust->peds[1].f24 = 0;
            }
            nlPopMatrix(1);
        }
    } else if (p->seat == 5) {
        if (p->timer == 0) {
            FUN_0c05f470(p, (int)D_0c9fdfa0, 0.0f, 0.0f);
            p->timer++;
        } else if (FRAME_HIT(p, 50.0f)) {
            p->cust->peds[p->no ? 0 : 1].timer++;
            FUN_0c058ca6(0x107a9, 2);
        }
    } else {
        p->f24 = 0;
    }
}

int FUN_0c067c2c(int *timer)
{
    VEC d;
    int i, num;
    float len;

    if (*timer < 5) {
        int i, n;

        nlPushMatrix(0);
        n = *timer * 6;
        for (i = 0; i < 6; i++) {
            FUN_0c072b60(BigOneRotate((rnd() & 0x7ff) + 0x1000, (rnd() & 0xff) << 8, 0));
            FUN_0c073c40(&D_0c2b841c[n], &D_0c10ccd0, 3.5f);
            FUN_0c072290(&D_0c2b841c[n], &D_0c2b841c[n]);
            D_0c2b82b4[n] = D_0c2b814c[n] = D_0c10ccac;
            D_0c2b8584[n] = D_0c10f478[(unsigned int)rnd() % 12];
            D_0c2b86ec[n] = rnd() * 2;
            n++;
        }
        nlPopMatrix(1);
    }
    num = (*timer + 1) * 6;
    if (num > 30)
        num = 30;
    FUN_0c05b3ea();
    for (i = 0; i < num; i++) {
        nlPushMatrix(0);
        nlSubVector3op(&d, &D_0c2b814c[i], &D_0c2b82b4[i]);
        len = FUN_0c073e10(&d);
        if (len < 0.3f)
            len = 0.4f;
        FUN_0c073a60(&D_0c2b82b4[i]);
        nlRotateV(&D_0c10cce8, &d);
        nlRotateAZ(D_0c2b86ec[i]);
        nlScale(1.0f, 0.3f, len);
        FUN_0c074f20(len > 1.0f ? len : 1.0f);
        FUN_0c076230(D_0c2b8584[i].x, D_0c2b8584[i].y, D_0c2b8584[i].z);
        nlObjPutUseViewMatrix(D_0c3c4d68);
        nlPopMatrix(1);
        D_0c2b82b4[i] = D_0c2b814c[i];
        FUN_0c06e700(&D_0c2b841c[i], &D_0c10ccd0, -0.05f);
        FUN_0c073c40(&D_0c2b841c[i], &D_0c2b841c[i], 0.85f);
        nlAddVector(&D_0c2b814c[i], &D_0c2b841c[i]);
        D_0c2b86ec[i] += 0x1000;
    }
    FUN_0c05b3fc();
    (*timer)++;
    if (*timer > 60)
        return 1;
    return 0;
}

void FUN_0c067eee(struct cust *c, float t)
{
    int i;

    c->jump = 35.0f;
    c->jump_v = 0.7f;
    c->rot = 0;
    if (t >= 0.0f) {
        i = (int)(t * 4.0f);
        if (i < 0)
            i = 0;
        else if (i > 4)
            i = 4;
        c->color = D_0c10f508[i];
    } else {
        c->color = D_0c10f544[c->kind];
    }
}

void FUN_0c067f60(struct cust *c)
{
    struct models model;
    volatile int *mode;

    model = D_0c10f580;
    mode = &D_0c175e58;
    if (*mode == 0 || *mode == 1 || *mode == 2 || *mode == 13) {
        if (c->f25 && D_0c175de8 && D_0c1ea820 != 2) {
            FUN_0c073360();
            FUN_0c073a30(c->pos.x, c->pos.y + c->jump, c->pos.z);
            nlRotateAY(c->rot);
            FUN_0c05b410(c->color.x, c->color.y, c->color.z);
            nlPushMatrix(0);
            if (D_0c1739b4[0].n58) {
                nlScale(0.5f, 0.5f, 0.5f);
                FUN_0c074f20(0.5f);
            }
            if (nlLength(&c->pos, &D_0c175e38) < 450.0f) {
                nlObjPutUseViewMatrix(D_0c3cc208);
            } else {
                nlObjPutUseViewMatrix(D_0c3ccc68);
                nlRotateAY(0x8000);
                nlObjPutUseViewMatrix(D_0c3ccc68);
            }
            nlPopMatrix(1);
            FUN_0c072ff0();
            FUN_0c073ab0();
            if (D_0c1739b4[0].n58) {
                nlScale(0.5f, 0.5f, 0.5f);
                FUN_0c074f20(0.5f);
            }
            nlObjPut(model.m[c->kind - 1]);
            FUN_0c05b3fc();
            nlPopMatrix(1);
            c->jump += c->jump_v;
            if (c->jump < 35.0f) {
                c->jump = 35.0f;
                c->jump_v = 0.7f;
            }
            c->jump_v -= 0.025f;
            c->rot += 0x100;
        }
    }
}

void FUN_0c068166(struct ped *p, VEC *v)
{
    struct ground *g;
    struct cust *c;
    float d;

    g = FUN_0c029b12(v, 18.0f);
    c = p->cust;
    if (g->n1C != -1)
        d = _builtin_fabsf(v->y - g->pos.y);
    else
        d = 3.40282347e+38f;
    if (c->nC == 3 || p->f22) {
        if (d < 18.0f) {
            p->u.v.pos = g->pos;
            CalcShadow4Normal(p->shadow, &g->normal);
        } else {
            p->u.v.pos.x = v->x;
            p->u.v.pos.z = v->z;
        }
    } else if (d < 18.0f) {
        p->u.v.pos = g->pos;
        CalcShadow4Normal(p->shadow, &g->normal);
    }
}

void FUN_0c06823e(struct ped *p, VEC *goal, int num, int den)
{
    VEC d, z, x;
    int ang;

    nlSubVector3op(&d, goal, &p->u.v.pos);
    if (FUN_0c073e10(&d) < 0.0001f)
        d = D_0c10ccf4;
    z.x = -p->u.v.vz.x;
    z.y = -p->u.v.vz.y;
    z.z = -p->u.v.vz.z;
    ang = FUN_0c070730(FUN_0c073b40(&d, &z)) * num / den;
    nlOuterProduct(&d, &D_0c10ccd0, &x);
    if (FUN_0c073b40(&z, &x) < 0.0f)
        ang = -ang;
    FUN_0c073360();
    nlRotateAY(ang);
    nlMultiMatrix(&p->u.mtx);
    nlGetMatrix33on44(&p->u.mtx);
    nlPopMatrix(1);
}

void FUN_0c068304(struct ped *p)
{
    FUN_0c05f470(p, D_0c10ddc8[p->chr - 35], (float)(rnd() % 40), 10.0f);
    p->loop = 1;
    p->flags.b.b31 = 1;
}

float FUN_0c0683b0(struct ped *p, VEC *goal, float max)
{
    VEC dir;
    VEC corner[4];
    VEC b;
    VEC x;
    VEC c;
    float len, side, dist, d;
    int i, near;
    int turn;
    struct car *car = D_0c1739b4;

    nlSubVector3op(&dir, goal, &p->u.v.pos);
    dir.y = 0.0f;
    len = FUN_0c073c60(&dir);
    if (len < 0.0001f) {
        p->walk = 0.0f;
        return 0.0f;
    } else {
        FUN_0c073c40(&dir, &dir, 1.0f / len);
    }
    dist = 3.40282347e+38f;
    near = -1;
    nlPushMatrix(&car->u.mtx);
    for (i = 0; i < 4; i++) {
        nlSubVector3op(&b, (VEC *)((float *)&car->u.mtx + 12), &p->u.v.pos);
        b.y = 0.0f;
        nlOuterProduct(&dir, &b, &x);
        side = FUN_0c073b40(&x, &D_0c10ccd0);
        FUN_0c072230(&D_0c10f590[i], &corner[i]);
        nlSubVector3op(&b, &corner[i], &p->u.v.pos);
        b.y = 0.0f;
        nlOuterProduct(&dir, &b, &x);
        if (side * FUN_0c073b40(&x, &D_0c10ccd0) < 0.0f) {
            nlSubVector3op(&c, &corner[i], (VEC *)((float *)&car->u.mtx + 12));
            nlSubVector3op(&b, &p->u.v.pos, (VEC *)((float *)&car->u.mtx + 12));
            b.y = 0.0f;
            nlOuterProduct(&c, &b, &x);
            side = FUN_0c073b40(&x, &D_0c10ccd0);
            nlSubVector3op(&b, goal, (VEC *)((float *)&car->u.mtx + 12));
            b.y = 0.0f;
            nlOuterProduct(&c, &b, &x);
            if (side * FUN_0c073b40(&x, &D_0c10ccd0) < 0.0f) {
                d = nlLength(&corner[i], &p->u.v.pos);
                if (d < dist) {
                    dist = d;
                    near = i;
                }
            }
        }
    }
    nlPopMatrix(1);
    if (near >= 0) {
        nlSubVector3op(&b, &corner[near], &p->u.v.pos);
        b.y = 0.0f;
        d = FUN_0c073c60(&b);
        if (d > 0.0001f)
            FUN_0c073c40(&dir, &b, 1.0f / d);
    }
    if (len < 10.0f)
        turn = 980;
    else if (len > 110.0f)
        turn = 300;
    else
        turn = ((int)len - 10) * 680 / 100 + 300;
    b.x = -p->u.v.vz.x;
    b.y = -p->u.v.vz.y;
    b.z = -p->u.v.vz.z;
    turn = FUN_0c070730(FUN_0c073b40(&dir, &b)) * turn / 1000;
    nlOuterProduct(&dir, &D_0c10ccd0, &x);
    if (FUN_0c073b40(&b, &x) < 0.0f)
        turn = -turn;
    p->walk += 0.02f;
    if (p->walk > max)
        p->walk = max;
    p->speed = p->walk / 0.5f;
    FUN_0c073360();
    nlRotateAY(turn);
    nlMultiMatrix(&p->u.mtx);
    nlGetMatrix33on44(&p->u.mtx);
    b = p->u.v.pos;
    FUN_0c06e700(&b, &p->u.v.vz, -p->walk);
    FUN_0c068166(p, &b);
    nlPopMatrix(1);
    return len;
}
