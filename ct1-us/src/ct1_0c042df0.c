/* @unit 0C042DF0-0C043E08 -extra=a=400 -round=zero -macsave=1 +r01 */
/* Crazy Taxi 1 US 0C042DF0-0C043E08: traffic car body roll and drawing */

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
    short box;                  /* A0 */
    short sa2;
    int ia4;
} CARMODEL;

typedef struct { char pad00[0x64]; int area; } GAME;

extern float D_0c0ec47c[15][4];  /* half width, bottom, front, back */
extern VEC D_0c2a231c[15][8];
extern CARMODEL D_0c0a1488[22];
extern int D_0c0a2478[7];
extern VEC D_0c0a22f8[32];
extern int D_0c1ec050;
extern int D_0c2a71f8;
extern struct { GAME *p; } D_0c29f7f0;
extern VEC D_0c1775c0;
extern float D_0c177624;
extern unsigned int D_0c2a2188;
extern PCAR *D_0c2a218c[];
extern int D_0c2a2168;
extern int D_0c2a216c;
extern VEC D_0c2a2170;
extern VEC D_0c2a217c;
extern VEC D_0c0a35e8;

int convergeRot(unsigned short from, unsigned short to, float rate);
void getYXZrot(SVEC *ang);
int abs(int x);
int nlRand(void);
float nlRandom(void);
int nlArcTan2(float y, float x);
void nlPushUnitMatrix(void);
void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlSetTranslate(VEC *v);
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
void nlProjectScreen3D(VEC *in, VEC *out);
void nlObjPutUseViewMatrix(int *model);
void nlObjPutUseViewMatrixTrnsl(int *model, float alpha);
void D_0c07a2d0(int *model);
void SetFadeColorBaseMulti(float r, float g, float b);
void ResetFadeColor(void);
int CheckClippingProject3D(VEC *v, float r);
void Sound_Request(int voice, int n);
void courseStatusInit(int n);
void courseStatusEntry(int lane, int seg);
void getCoursePointMove(int *lane, int *seg, int n);
int replay(int n);

#define RAD2ANG(r) ((int)((r) * 65536.0f / 6.2831853f + 0.5f) & 0xffff)
#define SIGN(x) ((x) > 0 ? 1 : (x) < 0 ? -1 : 0)

void carBoxVertexInit(void)
{
    VEC v;
    int i, j;
    VEC *out;
    float *box;

    for (i = 0; i < 15; i++) {
        box = D_0c0ec47c[i];
        out = D_0c2a231c[i];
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
    }
}

void carBalanceRoll(PCAR *car)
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

    before = convergeRot(car->dang.z, to, 1.0f);
    if (_builtin_fabsf(car->spin) < 0.00001f) {
        if (abs(before) < 0x400) {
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
    after = convergeRot(car->dang.z, to, 1.0f);
    nlPushUnitMatrix();
    nlSetTranslate(&car->pos);
    nlRotateAZ(-car->gang.z);
    nlRotateAX(-car->gang.x);
    nlRotateAY(-car->gang.y);
    nlRotateAY(car->ang.y);
    nlRotateAX(car->ang.x);
    nlRotateAZ(car->ang.z);
    nlRotateAX(car->dang.x);
    nlRotateAZ(car->dang.z);
    box = D_0c2a231c[D_0c0a1488[car->type].box];
    low = car->ground;
    for (n = 8; n; n--) {
        nlCalcPoint(box++, &p);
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
                    unsigned int max = 6;
                unsigned int vol = (int)(car->spin * 8000.0f);

                vol = vol < max ? vol : max;
                Sound_Request(D_0c0a2478[vol], 1);
                }
            }
        } else if (before < 0) {
            car->spin -= car->weight * 0.0001f * 0.0001f;
        } else {
            car->spin += car->weight * 0.0001f * 0.0001f;
        }
    } else {
        car->spin *= 0.98f;
    }
    nlPopMatrix(1);
}

void carBalance(PCAR *car, VEC *force)
{
    SVEC s;
    VEC n;
    VEC acc;

    nlPushUnitMatrix();
    nlRotateAZ(-car->ang.z);
    nlRotateAX(-car->ang.x);
    nlRotateAY(-car->ang.y);
    nlCalcVector(&car->normal, &n);
    nlCalcVector(force, &acc);
    nlPopMatrix(1);
    s.x = -nlArcTan2(n.z, n.y);
    s.z = nlArcTan2(n.x, n.y);
    nlPushUnitMatrix();
    nlRotateAY(car->ang.y);
    nlRotateAX(car->ang.x);
    nlRotateAZ(car->ang.z);
    nlPushMatrix(0);
    nlRotateAX(-s.x);
    nlRotateAZ(-s.z);
    getYXZrot(&car->gang);
    nlPopMatrix(1);
    if (car->life) {
        nlPushMatrix(0);
        nlRotateAX(convergeRot(s.x, 0, 0.35f));
        nlRotateAZ(convergeRot(s.z, 0, 0.35f));
        getYXZrot(&car->ang);
        nlPopMatrix(1);
    } else {
        if (s.x < 0x3000 || s.x > 0xd000) car->ang.x += 0x40;
        car->ang.z += convergeRot(car->ang.z, car->gang.z, 0.2f);
    }
    nlPopMatrix(1);
    car->ang.y += RAD2ANG(car->rot.y * 8.0f);
    car->rot.y *= 0.95f;
    if (!(car->flags & 0x40)) {
        car->dang.z += RAD2ANG(acc.x * 0.1f);
        car->dang.z += convergeRot(car->dang.z, 0, 0.15f);
        if (car->dang.z < 0x8000 && car->dang.z > 0x400) car->dang.z = 0x400;
        else if (car->dang.z > 0x8000 && car->dang.z < 0xfc00) car->dang.z = 0xfc00;
        if (_builtin_fabsf(car->spin) > 0.0015f) car->flags |= 0x40;
    } else {
        carBalanceRoll(car);
    }
    car->dang.x -= RAD2ANG(acc.z * 0.02f);
    car->dang.x += convergeRot(car->dang.x, 0, 0.15f);
    if (car->dang.x < 0x8000 && car->dang.x > 0x200) car->dang.x = 0x200;
    else if (car->dang.x > 0x8000 && car->dang.x < 0xfe00) car->dang.x = 0xfe00;
}

void putCarModel(PCAR *car, int far)
{
    CARMODEL *m = &D_0c0a1488[car->type];
    int r, l;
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
        SetFadeColorBaseMulti(D_0c0a22f8[car->color].x, D_0c0a22f8[car->color].y, D_0c0a22f8[car->color].z);
    }
    nlObjPutUseViewMatrix(m->body[far]);
    ResetFadeColor();
    if (car->load) nlObjPutUseViewMatrix(car->load);
    if (m->glass[far]) nlObjPutUseViewMatrix(m->glass[far]);
    if (m->lampR[1]) {
        r = l = 0;
        if (D_0c1ec050 & 0x10) {
            if (car->flags & 0x2400) r = 1;
            if (car->flags & 0x4800) l = 1;
        }
        if (car->fc8 > 0.01f) {
            r += 2;
            l += 2;
        }
        if (r) nlObjPutUseViewMatrix(m->lampR[far * 4 + r]);
        if (l) nlObjPutUseViewMatrix(m->lampL[far * 4 + l]);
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
        nlObjPutUseViewMatrix(m->wheel[1][0]);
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
    CARMODEL *m = &D_0c0a1488[car->type];
    VEC *p;
    VEC v;
    VEC d;
    SVEC unused;                /* takes 8 bytes of Sega's stack frame */
    float c, r;
    float size, alpha;
    int ang;

    if (car->type == 19 && D_0c2a71f8 == 0) return;
    if (D_0c29f7f0.p->area == 56 || D_0c29f7f0.p->area == 65) {
        if (car->lane == 315 && car->seg > 250 && car->seg < 400) return;
        if (car->lane == 316 && car->seg > 450 && car->seg < 600) return;
    }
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
    nlObjPutUseViewMatrix(m->body[far]);
    if (m->lampR[1]) {
        p = &m->wpos[2];
        v = *p;
        v.x = 0.0f;
        nlCalcPoint(&v, &v);
        nlSubVector3op(&d, &D_0c1775c0, &v);
        nlUnitVector(&d);
        v.x = v.y = 0.0f;
        v.z = 1.0f;
        nlCalcVector(&v, &v);
        c = nlInnerProduct(&v, &d);
        alpha = 1.0f;
        if (c > 0) {
            size = c * c * 2.0f;
            ang = size * 32768.0f;
        } else {
            size = 0.0f;
            ang = 0;
        }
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
        nlObjPutUseViewMatrixTrnsl(m->lampR[1], alpha);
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

void carEntry(PCAR *car)
{
    if (D_0c2a2188 >= 100) return;
    D_0c2a218c[D_0c2a2188++] = car;
}

void entryCarPut(int mode)
{
    unsigned int i;
    int j;
    int far;
    int lane, seg;
    VEC scr;
    PCAR **p;
    PCAR *car;

    if (mode == 0) {
        D_0c2a2188 = 0;
        D_0c2a2168 = 0;
        for (j = 0; j < 100; j++) D_0c2a218c[j] = 0;
        D_0c2a216c = 0;
        D_0c2a2170 = D_0c0a35e8;
        D_0c2a217c.x = 0.0f;
        D_0c2a217c.y = 20.0f;
        D_0c2a217c.z = -100.0f;
        courseStatusInit(0);
        carBoxVertexInit();
        return;
    }
    courseStatusInit(2);
    i = 0;
    p = D_0c2a218c;
    for (; i < D_0c2a2188; i++, p = p + 1) {
        car = *p;
        if (!(car->flags & 0x10)) {
            courseStatusEntry(car->lane, car->seg);
            if (car->type >= 10) {
                lane = car->lane;
                seg = car->seg - 1;
                getCoursePointMove(&lane, &seg, 0);
                courseStatusEntry(lane, seg);
            }
        }
        nlProjectScreen3D(&car->pos, &scr);
        if (CheckClippingProject3D(&scr, car->height) && scr.z > -1800.0f) {
            car->flags |= 0x10000;
            far = 1;
            if (scr.z > -400.0f && _builtin_fabsf(scr.x) < 400.0f) far = 0;
            if (D_0c177624 < 40.0f) far = 0;
            nlPushMatrix(0);
            nlTranslateV(&car->pos);
            nlRotateAY(car->ang.y);
            nlRotateAX(car->ang.x);
            nlRotateAZ(car->ang.z);
            if (car->type < 16) putCarModel(car, far);
            else putTrainModel(car, far);
            nlPopMatrix(1);
        } else {
            car->flags &= ~0x10000;
        }
    }
    if (replay(0) != 4) D_0c2a2188 = 0;
}

void carListShiftBack(void)
{
    unsigned int i;
    PCAR **p;
    PCAR *car;

    i = 0;
    for (p = D_0c2a218c; i < D_0c2a2188; i++, p = p + 1) {
        car = *p;
        car->pos.z -= 10000.0f;
        car->seg -= 1000;
    }
}
