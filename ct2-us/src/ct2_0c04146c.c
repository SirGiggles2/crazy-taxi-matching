/* @unit 0C04146C-0C041B64 -macsave=1 +res00 +asmfunc=FUN_0c041664 */
/* Crazy Taxi 2 US 0C04146C-0C041B64: traffic cars: corners of their boxes, rolling over, leaning with the road and the speed.
 * From ct1_0c042df0.c (Crazy Taxi 1).
 * FUN_0c041664 stays Sega's bytes: the C differs in which of r9 and r10 holds the 2 and which the third corner value. */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;

typedef struct {
    VEC pos;                    /* 00 */
    VEC vec;                    /* 0C */
    float dist;                 /* 18 */
    float speed;                /* 1C */
    int flag;                   /* 20 */
    int mask;                   /* 24 */
    VEC *axis;                  /* 28 */
    int i2c;                    /* 2C */
} COLLI;

typedef struct PCAR {
    char pad00[8];              /* 00 event header */
    struct PCAR *parent;        /* 08 */
    void (*func)(struct PCAR *); /* 0C */
    char pad10[4];
    COLLI colli;                /* 14 */
    VEC front;                  /* 44 */
    VEC up;                     /* 50 */
    VEC rot;                    /* 5C */
    int hit;                    /* 68 */
    float f6c;                  /* 6C */
    float f70;                  /* 70 */
    int id;                     /* 74 */
    int type;                   /* 78 */
    int color;                  /* 7C */
    int lane;                   /* 80 */
    int flags;                  /* 84 */
    int i88;                    /* 88 */
    VEC pos;                    /* 8C */
    VEC vel;                    /* 98 */
    SVEC ang;                   /* A4 */
    SVEC dang;                  /* AA */
    float height;               /* B0 */
    float weight;               /* B4 */
    float fb8;                  /* B8 */
    int ibc;                    /* BC */
    int ic0;                    /* C0 */
    float fc4, fc8, fcc, fd0;   /* C4 */
    int seg;                    /* D4 */
    int group;                  /* D8 */
    int idc;                    /* DC */
    VEC target;                 /* E0 */
    VEC normal;                 /* EC */
    float ff8, ffc;             /* F8 */
    float spin;                 /* 100 */
    float ground;               /* 104 */
    SVEC gang;                  /* 108 */
    int life;                   /* 110 */
    int i114, i118, i11c, i120; /* 114 */
    int tech;                   /* 124 */
    int *load;                  /* 128 extra model */
} PCAR;

typedef struct {
    int *body[2];               /* 00 near, far */
    int *shadow[2];             /* 08 */
    int *glass[2];              /* 10 */
    int *lampR[8];              /* 18 near, far: 4 each */
    int *lampL[8];              /* 38 */
    int *wheel[3][2];           /* 58 */
    VEC wpos[3];                /* 70 */
    int i94, i98, i9c;          /* 94 */
    int box;                    /* A0 */
    int ia4;
} CARMODEL;

typedef struct { char pad00[0x64]; int area; } GAME;

extern float D_0c126b84[15][4];  /* half width, bottom, front, back */
extern VEC D_0c2a9a08[15][8];
extern CARMODEL D_0c0bf07c[22];
extern int D_0c0c05d0[7];
extern struct { GAME *p; } D_0c29f7f0;

int FUN_0c046724(int from, int to, float rate);
float FUN_0c073b40(VEC *a, VEC *b);
void FUN_0c046814(SVEC *ang);
int FUN_0c07ffac(int x);
int nlArcTan2(float y, float x);
void FUN_0c073360(void);
void nlPushMatrix(int n);
void nlPopMatrix(int n);
void FUN_0c0739a0(VEC *v);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void FUN_0c072230(VEC *in, VEC *out);
void FUN_0c072290(VEC *in, VEC *out);
void FUN_0c058ca6(int voice, int n);

#define RAD2ANG(r) ((int)((r) * 65536.0f / 6.2831853f + 0.5f) & 0xffff)
#define SIGN(x) ((x) > 0 ? 1 : (x) < 0 ? -1 : 0)

void FUN_0c041664(void)
{
    VEC v;
    int i, j;
    VEC *out;
    float *box;

    i = 0;
    do {
        box = D_0c126b84[i];
        out = D_0c2a9a08[i];
        for (j = 0; j < 2; j++) {
            v.y = box[1] * j;
            v.x = -box[0];
            v.z = box[3];
            *out++ = v;
            v.x = box[0];
            *out++ = v;
            v.z = box[2];
            *out++ = v;
            v.x = -box[0];
            *out++ = v;
        }
    } while (++i < 20);
}

void FUN_0c041718(PCAR *car)
{
    int to;
    int before, after;
    VEC *box;
    VEC p;
    float low;
    int n;

    if (car->dang.z >= 0x3000) {
        if (car->dang.z < 0x4800) to = 0x4000;
        else if (car->dang.z < 0xb800) to = 0x8000;
        else if (car->dang.z < 0xd000) to = 0xc000;
        else to = 0;
    } else {
        to = 0;
    }
    if (to == 0) car->flags &= ~0x20;
    else car->flags |= 0x20;

    before = FUN_0c046724(car->dang.z, to, 1.0f);
    if (_builtin_fabsf(car->spin) < 0.00001f) {
        if (FUN_0c07ffac(before) < 0x400) {
            car->dang.z = to;
            car->spin = 0.0f;
            if (to == 0) {
                car->ffc = 0.0f;
                car->flags &= ~0x60;
            }
            return;
        }
    }
    car->dang.z += RAD2ANG(car->spin * 50.0f);
    after = FUN_0c046724(car->dang.z, to, 1.0f);
    FUN_0c073360();
    FUN_0c0739a0(&car->pos);
    nlRotateAZ(-car->gang.z);
    nlRotateAX(-car->gang.x);
    nlRotateAY(-car->gang.y);
    nlRotateAY(car->ang.y);
    nlRotateAX(car->ang.x);
    nlRotateAZ(car->ang.z);
    nlRotateAX(car->dang.x);
    nlRotateAZ(car->dang.z);
    box = D_0c2a9a08[D_0c0bf07c[car->type].box];
    low = car->ground;
    for (n = 8; n; n--) {
        FUN_0c072230(box++, &p);
        if (low > p.y) low = p.y;
    }
    low = car->ground - low;
    if (low > 0) {
        car->ffc = low;
        if (SIGN(after) != SIGN(before)) {
            if (_builtin_fabsf(car->spin) < 0.0001f) {
                car->spin = 0.0f;
            } else {
                car->spin *= 0.3f;
                if (car->colli.dist < 100.0f) {
                    unsigned int max = 10;
                unsigned int vol = (int)(car->spin * 4000.0f);

                vol = vol < max ? vol : max;
                FUN_0c058ca6(D_0c0c05d0[vol], 1);
                }
            }
        } else if (before < 0) {
            car->spin -= car->weight * 0.00000001f;
        } else {
            car->spin += car->weight * 0.00000001f;
        }
    } else {
        car->spin *= 0.98f;
    }
    nlPopMatrix(1);
}

void FUN_0c041a44(PCAR *car, VEC *force)
{
    SVEC s;
    VEC n;
    VEC acc;
    float spin;

    FUN_0c073360();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    FUN_0c072290(&car->normal, &n);
    FUN_0c072290(force, &acc);
    nlPopMatrix(1);
    s.x = -nlArcTan2(n.z, n.y);
    s.z = nlArcTan2(n.x, n.y);
    FUN_0c073360();
    nlRotateAY(car->ang.y);
    nlRotateAX(car->ang.x);
    nlRotateAZ(car->ang.z);
    nlPushMatrix(0);
    nlRotateAX(-s.x);
    nlRotateAZ(-s.z);
    FUN_0c046814(&car->gang);
    nlPopMatrix(1);
    if (car->life) {
        nlPushMatrix(0);
        nlRotateAX(FUN_0c046724(s.x, 0, 0.35f));
        nlRotateAZ(FUN_0c046724(s.z, 0, 0.35f));
        FUN_0c046814(&car->ang);
        nlPopMatrix(1);
    } else {
        if (s.x < 0x3000 || s.x > 0xd000) car->ang.x += 0x40;
        car->ang.z += FUN_0c046724(car->ang.z, car->gang.z, 0.2f);
    }
    nlPopMatrix(1);
    car->ang.y += RAD2ANG(car->rot.y * 8.0f);
    car->rot.y *= 0.95f;
    if (!(car->flags & 0x40)) {
        car->dang.z += RAD2ANG(acc.x * 0.1f);
        car->dang.z += FUN_0c046724(car->dang.z, 0, 0.15f);
        if (car->dang.z < 0x8000 && car->dang.z > 0x400) car->dang.z = 0x400;
        else if (car->dang.z > 0x8000 && car->dang.z < 0xfc00) car->dang.z = 0xfc00;
        spin = _builtin_fabsf(car->spin);
        if (spin > 0.0015f && spin > _builtin_fabsf(FUN_0c073b40(&car->rot, &car->up))) car->flags |= 0x40;
    } else {
        FUN_0c041718(car);
    }
    car->dang.x -= RAD2ANG(acc.z * 0.02f);
    car->dang.x += FUN_0c046724(car->dang.x, 0, 0.15f);
    if (car->dang.x < 0x8000 && car->dang.x > 0x200) car->dang.x = 0x200;
    else if (car->dang.x > 0x8000 && car->dang.x < 0xfe00) car->dang.x = 0xfe00;
}





