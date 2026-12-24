/* @unit 0C041B64-0C0421D0 +res00 -macsave=1 +r01 +abs=_D_0c0bf07c=0C0BF07C,_D_0c0c042c=0C0C042C,_D_0c0c1740=0C0C1740,_D_0c175e38=0C175E38,_D_0c1ea93c=0C1EA93C,_D_0c2abfbc=0C2ABFBC */
/* Crazy Taxi 2 US 0C041B64-0C0421D0: draw a traffic car and a train
 * Based on ct1-us/src/ct1_0c042df0.c; changed: no extra model, more checks for missing models, no hidden areas, the light uses a constant vector. */

/* names the other files of this repo use for these */
#define nlTranslate FUN_0c073a30
#define nlPushUnitMatrix FUN_0c073360
#define D_0c07a2d0 FUN_0c075c60
#define SetFadeColorBaseMulti FUN_0c026c82
#define nlObjPutUseViewMatrix FUN_0c05a356
#define ResetFadeColor FUN_0c026ce6
#define nlRotateRX FUN_0c0737d0
#define nlTranslateV FUN_0c073a60
#define nlCalcPoint FUN_0c072230
#define nlUnitVector FUN_0c073e90
#define nlCalcVector FUN_0c072290
#define nlInnerProduct FUN_0c073b40
#define nlRand FUN_0c070e60
#define nlRandom FUN_0c070e80
#define nlSetScaleFactor FUN_0c074f20
#define nlObjPutUseViewMatrixTrnsl FUN_0c05a37e
#define putCarModel FUN_0c041d5c
#define putTrainModel FUN_0c0420b0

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

extern CARMODEL D_0c0bf07c[];
extern VEC D_0c0c042c[];
extern int D_0c1ea93c;
extern int D_0c2abfbc;
extern struct { GAME *p; } D_0c29f7f0;
extern VEC D_0c0c1740;                  /* straight ahead */
extern VEC D_0c175e38;

int nlRand(void);
float nlRandom(void);
void nlPushUnitMatrix(void);
void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlTranslate(float x, float y, float z);
void nlTranslateV(VEC *v);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlRotateRX(float ang);
void nlScale(float x, float y, float z);
void nlSetScaleFactor(float s);
void nlCalcPoint(VEC *in, VEC *out);
void nlCalcVector(VEC *in, VEC *out);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlUnitVector(VEC *v);
float nlInnerProduct(VEC *a, VEC *b);
void nlObjPutUseViewMatrix(int *model);
void nlObjPutUseViewMatrixTrnsl(int *model, float alpha);
void D_0c07a2d0(int *model);
void SetFadeColorBaseMulti(float r, float g, float b);
void ResetFadeColor(void);


void putCarModel(PCAR *car, int far)
{
    CARMODEL *m = &D_0c0bf07c[car->type];
    int l;
    int r;
    VEC *p;

    nlPushMatrix(0);
    if (m->shadow[far]) {
        nlPushUnitMatrix();
        nlTranslate(car->pos.x, car->ground, car->pos.z);
        nlRotateAY(car->gang.y);
        nlRotateAX(car->gang.x);
        nlRotateAZ(car->gang.z);
        D_0c07a2d0(m->shadow[far]);
        nlPopMatrix(1);
    }
    nlTranslate(0.0f, car->ff8 + car->ffc, 0.0f);
    nlRotateAX(car->dang.x);
    nlRotateAZ(car->dang.z);
    if (car->color >= 0) {
        SetFadeColorBaseMulti(D_0c0c042c[car->color].x, D_0c0c042c[car->color].y, D_0c0c042c[car->color].z);
    }
    if (m->body[far]) nlObjPutUseViewMatrix(m->body[far]);
    ResetFadeColor();
    if (m->glass[far]) nlObjPutUseViewMatrix(m->glass[far]);
    if (m->lampR[1]) {
        r = l = 0;
        if (D_0c1ea93c & 0x10) {
            if (car->flags & 0x2400) r = 1;
            if (car->flags & 0x4800) l = 1;
        }
        if (car->fc8 > 0.01f) {
            r += 2;
            l += 2;
        }
        if (r) if (m->lampR[far * 4 + r]) nlObjPutUseViewMatrix(m->lampR[far * 4 + r]);
        if (l) if (m->lampL[far * 4 + l]) nlObjPutUseViewMatrix(m->lampL[far * 4 + l]);
    }
    if (far == 0 && m->wheel[1][0]) {
        car->fb8 += car->fcc * 0.2f;
        if (m->wheel[0][0]) {
            p = &m->wpos[0];
            nlPushMatrix(0);
            nlTranslateV(p);
            nlRotateRX(car->fb8);
            nlObjPutUseViewMatrix(m->wheel[0][0]);
            nlPopMatrix(1);
            if (m->wheel[0][1]) {
                nlPushMatrix(0);
                nlTranslate(-p->x, p->y, p->z);
                nlRotateRX(car->fb8);
                nlObjPutUseViewMatrix(m->wheel[0][1]);
                nlPopMatrix(1);
            }
        }
        p = &m->wpos[1];
        nlPushMatrix(0);
        nlTranslateV(p);
        nlRotateRX(car->fb8);
        if (m->wheel[1][0]) nlObjPutUseViewMatrix(m->wheel[1][0]);
        nlPopMatrix(1);
        if (m->wheel[1][1]) {
            nlPushMatrix(0);
            nlTranslate(-p->x, p->y, p->z);
            nlRotateRX(car->fb8);
            nlObjPutUseViewMatrix(m->wheel[1][1]);
            nlPopMatrix(1);
        }
        if (m->wheel[2][0]) {
            p = &m->wpos[2];
            nlPushMatrix(0);
            nlTranslateV(p);
            nlRotateRX(car->fb8);
            nlObjPutUseViewMatrix(m->wheel[2][0]);
            nlPopMatrix(1);
            if (m->wheel[2][1]) {
                nlPushMatrix(0);
                nlTranslate(-p->x, p->y, p->z);
                nlRotateRX(car->fb8);
                nlObjPutUseViewMatrix(m->wheel[2][1]);
                nlPopMatrix(1);
            }
        }
    }
    nlPopMatrix(1);
}

void putTrainModel(PCAR *car, int far)
{
    CARMODEL *m = &D_0c0bf07c[car->type];
    VEC *p;
    VEC v;
    VEC d;
    SVEC unused;                /* takes 8 bytes of Sega's stack frame */
    float c, r;
    float size, alpha;
    int ang;

    if (car->type == 27 && D_0c2abfbc == 0) return;
    nlPushMatrix(0);
    if (m->shadow[far]) {
        nlPushUnitMatrix();
        nlTranslate(car->pos.x, car->ground, car->pos.z);
        nlRotateAY(car->gang.y);
        nlRotateAX(car->gang.x);
        nlRotateAZ(car->gang.z);
        D_0c07a2d0(m->shadow[far]);
        nlPopMatrix(1);
    }
    nlTranslate(0.0f, car->ff8 + car->ffc, 0.0f);
    nlRotateAX(car->dang.x);
    nlRotateAZ(car->dang.z);
    if (m->body[far]) nlObjPutUseViewMatrix(m->body[far]);
    if (m->lampR[1]) {
        p = &m->wpos[2];
        v = *p;
        v.x = 0.0f;
        nlCalcPoint(&v, &v);
        nlSubVector3op(&d, &D_0c175e38, &v);
        nlUnitVector(&d);
        nlCalcVector(&D_0c0c1740, &v);
        c = nlInnerProduct(&v, &d);
        if (c > 0) {
            size = c * c * 2.0f;
            ang = size * 32768.0f;
        } else {
            size = 0.0f;
            ang = 0;
        }
        alpha = 1.0f;
        if (!(nlRand() & 7)) {
            r = nlRandom();
            size *= r * 0.2f + 0.8f;
            alpha = r * 0.5f + 0.5f;
        }
        if (!m->lampL[1]) size *= 1.5f;
        nlPushMatrix(0);
        nlTranslateV(p);
        nlRotateAZ(ang);
        nlScale(size, size, size);
        if (size > 1.0f) nlSetScaleFactor(size);
        if (m->lampR[1]) nlObjPutUseViewMatrixTrnsl(m->lampR[1], alpha);
        nlPopMatrix(1);
        if (m->lampL[1]) {
            nlPushMatrix(0);
            nlTranslate(-p->x, p->y, p->z);
            nlRotateAZ(ang);
            nlScale(size, size, size);
            if (size > 1.0f) nlSetScaleFactor(size);
            nlObjPutUseViewMatrixTrnsl(m->lampL[1], alpha);
            nlPopMatrix(1);
        }
    }
    if (m->wheel[0][0]) {
        p = &m->wpos[0];
        nlPushMatrix(0);
        nlTranslateV(p);
        nlRotateAY(car->ic0);
        nlObjPutUseViewMatrix(m->wheel[0][0]);
        nlPopMatrix(1);
    }
    if (m->wheel[1][0]) {
        p = &m->wpos[1];
        nlPushMatrix(0);
        nlTranslateV(p);
        nlRotateAY(car->dang.y);
        nlObjPutUseViewMatrix(m->wheel[1][0]);
        nlPopMatrix(1);
    }
    nlPopMatrix(1);
}

