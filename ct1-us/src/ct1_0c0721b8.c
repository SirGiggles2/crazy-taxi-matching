/* @unit 0C0721B8-0C072B04 -extra=a=400 -round=zero +r01 +csym=0C0D5020 +asmfunc=BigOneSwimMove,BigOneRotate,BigOneSwims */
/* Crazy Taxi 1 US 0C0721B8-0C072B04: the big fish that follows the taxi under water
 *
 * BigOneSwimMove, BigOneRotate and BigOneSwims keep their original instructions (+asmfunc). The first two differ only in the
 * order of instructions, BigOneSwims in its first loads: BigOneSwimMove (the step of the vertex pointer stands in the
 * delay slot of each vertex loop, Sega has the store of the counter there) and BigOneRotate (a few loads and pointer steps). */

typedef struct { float x, y, z; } VEC;
typedef struct { int x, y, z; } ANG;

typedef struct {
    VEC pos;                    /* 00 */
    ANG ang;                    /* 0C */
    float speed;                /* 18 */
    int stop;                   /* 1C: not 0 leaves out one step */
    VEC ofs;                    /* 20: from pos, by the swimming motion */
    ANG body;                   /* 2C */
    float frame;                /* 38: motion frame, 0 to 38 */
    float step;                 /* 3C: frames for each game frame */
    ANG head;                   /* 40: against the body */
    ANG tail;                   /* 4C */
    ANG fin;                    /* 58 */
} BIGONE;

/* one key of a motion curve */
typedef struct {
    float frame;                /* 00 */
    float value;                /* 04 */
    float in;                   /* 08 */
    float out;                  /* 0C */
} KEY;

/* one vertex that moves with a part */
typedef struct {
    VEC pos;                    /* 00 */
    VEC normal;                 /* 0C */
    int no;                     /* 18: word in the model */
} VERTEX;

typedef struct {
    char pad00[0x78];
    VEC pos;                    /* 78 */
    char pad84[0x1D8];
} CAR;

extern CAR D_0c176e4c[];
extern VEC D_0c2aa690;
extern VEC D_0c0d43b4;          /* 0, 0, 1 */
extern int D_0c1ebf30;
extern BIGONE D_0c2ac0b8;
extern int D_0c13e5a0[];        /* model */
extern KEY D_0c13e220[4];       /* body x */
extern KEY D_0c13e260[2];       /* body y */
extern KEY D_0c13e280[4];
extern KEY D_0c13e2c0[2];
extern KEY D_0c13e2e0[2];
extern KEY D_0c13e300[6];
extern KEY D_0c13e360[5];
extern KEY D_0c13e3b0[2];
extern KEY D_0c13e3d0[6];
extern KEY D_0c13e430[6];
extern KEY D_0c13e490[2];
extern KEY D_0c13e4b0[8];
extern KEY D_0c13e530[7];
extern VERTEX D_0c13fbc0[45];
extern VERTEX D_0c1400ac[16];
extern VERTEX D_0c14026c[25];

float _builtin_sqrtf(float x);
void nlPushMatrix(int m);
void nlPushUnitMatrix(void);
void nlGetPushedMatrix(int n);
void nlPopMatrix(int n);
void nlMultiMatrix8(int m);
void nlTranslateV(VEC *v);
void nlTranslateNV(VEC *v);
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlRotateAZ(int a);
void nlCalcPoint(VEC *in, VEC *out);
void nlCalcVector(VEC *in, VEC *out);
void nlScaleVector(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
void nlSubVector(VEC *a, VEC *b);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
float nlUnitVector(VEC *v);
int nlArcTan2(float x, float z);
float nlFloor(float x);
void nlFastSinCos(int ang, float *s, float *c);
void nlObjPutSetFadeColor(float r, float g, float b);
void nlObjPutUseViewMatrix(int *model);
void D_0c079a00(int *model, int tex);   /* nlObjPutLoadTexture */
void ResetFadeColor(void);
void HomingAngle1(float rate, int goal, int *ang);
int CheckColliWall(VEC *pos, float r);

void BigOneFollowTaxi(float y);
void BigOneSwimMove(void);
float BigOneKeyValue(KEY *key, int n, float frame);
void BigOneRotate(int x, int y, int z);
void BigOneHomeAngle(float rate, int goal, int *ang);

void BigOneResetState(void)
{
    D_0c2ac0b8.pos.x = 10430.0f;
    D_0c2ac0b8.pos.y = -1251.0f;
    D_0c2ac0b8.pos.z = 13740.0f;
    D_0c2ac0b8.ang.x = D_0c2ac0b8.ang.y = D_0c2ac0b8.ang.z = 0;
    D_0c2ac0b8.stop = 0;
    D_0c2ac0b8.ofs.x = D_0c2ac0b8.ofs.y = D_0c2ac0b8.ofs.z = 0.0f;
    D_0c2ac0b8.body.x = D_0c2ac0b8.body.y = D_0c2ac0b8.body.z = 0;
    D_0c2ac0b8.frame = 0.0f;
    D_0c2ac0b8.step = 0.4f;
    D_0c2ac0b8.head.x = D_0c2ac0b8.head.y = D_0c2ac0b8.head.z = 0;
    D_0c2ac0b8.tail.x = D_0c2ac0b8.tail.y = D_0c2ac0b8.tail.z = 0;
    D_0c2ac0b8.fin.x = D_0c2ac0b8.fin.y = D_0c2ac0b8.fin.z = 0;
}

void BigOnePut(float y)
{
    nlPushUnitMatrix();
    BigOneFollowTaxi(y);
    BigOneSwimMove();
    nlTranslateV(&D_0c2ac0b8.pos);
    nlRotateAY(D_0c2ac0b8.ang.y);
    nlTranslateV(&D_0c2ac0b8.ofs);
    nlRotateAZ(D_0c2ac0b8.body.z);
    nlRotateAY(D_0c2ac0b8.body.y);
    nlRotateAX(D_0c2ac0b8.body.x);
    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
    nlObjPutUseViewMatrix(D_0c13e5a0);
    ResetFadeColor();
    nlPopMatrix(1);
}

void BigOneFollowTaxi(float y)
{
    VEC unused;
    VEC goal;
    VEC d;
    VEC v;
    int a;
    float max;
    float one = 1.0f;

    if (y - D_0c176e4c[0].pos.y > 30.0f) {
        nlScaleVector(&d, &D_0c2aa690, 100.0f);
        nlAddVector3op(&goal, &D_0c176e4c[0].pos, &d);
        nlSubVector3op(&d, &goal, &D_0c2ac0b8.pos);
        d.y = 0.0f;
        nlUnitVector(&d);
        a = nlArcTan2(d.x, d.z);
        HomingAngle1(0.01f, a, &D_0c2ac0b8.ang.y);
        max = (a > D_0c2ac0b8.ang.y ? a - D_0c2ac0b8.ang.y : D_0c2ac0b8.ang.y - a) > 0x2000 ? 0.4f : one;
        if (D_0c2ac0b8.speed < max) {
            D_0c2ac0b8.speed += 0.02f;
        } else if (D_0c2ac0b8.speed > max) {
            D_0c2ac0b8.speed -= 0.02f;
        }
    } else {
        if (D_0c2ac0b8.speed > 0.0f) {
            D_0c2ac0b8.speed -= 0.02f;
        } else {
            D_0c2ac0b8.speed = 0.0f;
            if ((int)D_0c2ac0b8.frame != 10) {
                D_0c2ac0b8.frame += 0.1f;
            }
        }
    }
    nlPushUnitMatrix();
    nlRotateAY(D_0c2ac0b8.ang.y);
    nlCalcVector(&D_0c0d43b4, &d);
    nlScaleVector(&v, &d, D_0c2ac0b8.speed);
    nlAddVector(&D_0c2ac0b8.pos, &v);
    CheckColliWall(&D_0c2ac0b8.pos, 21.0f);
    nlPopMatrix(1);
    D_0c2ac0b8.step = D_0c2ac0b8.speed * one / one;
}

#define ANGLE(deg) ((int)((deg) * 65536.0f / 360.0f + 0.5f) & 0xffff)

void BigOneSwimMove(void)
{
    VEC joint[3] = { { 0.0f, 0.0f, -19.0f }, { 0.0f, 0.0f, -35.0f }, { 0.0f, -1.0f, 10.0f } };
    VEC base;
    VEC v;
    int x, y;
    unsigned int i;
    int *p;
    VERTEX *s;

    switch (D_0c2ac0b8.stop) {
    case 0:
        D_0c2ac0b8.ofs.x = BigOneKeyValue(D_0c13e2c0, 2, D_0c2ac0b8.frame);
        D_0c2ac0b8.ofs.y = BigOneKeyValue(D_0c13e280, 4, D_0c2ac0b8.frame);
        D_0c2ac0b8.ofs.z = D_0c2ac0b8.ofs.x;
        x = ANGLE(BigOneKeyValue(D_0c13e220, 4, D_0c2ac0b8.frame));
        y = ANGLE(BigOneKeyValue(D_0c13e260, 2, D_0c2ac0b8.frame));
        BigOneHomeAngle(0.075f, x, &D_0c2ac0b8.body.x);
        BigOneHomeAngle(0.075f, y, &D_0c2ac0b8.body.y);
        D_0c2ac0b8.body.z = D_0c2ac0b8.body.y;
        nlPushUnitMatrix();
        BigOneRotate(D_0c2ac0b8.body.x, D_0c2ac0b8.body.y, D_0c2ac0b8.body.z);

        nlPushMatrix(0);
        nlCalcPoint(&joint[2], &base);
        v.x = BigOneKeyValue(D_0c13e2e0, 2, D_0c2ac0b8.frame);
        v.y = BigOneKeyValue(D_0c13e300, 6, D_0c2ac0b8.frame);
        v.z = BigOneKeyValue(D_0c13e360, 5, D_0c2ac0b8.frame);
        nlSubVector(&v, &base);
        x = nlArcTan2(v.y, _builtin_sqrtf(v.x * v.x + v.z * v.z)) - D_0c2ac0b8.body.x;
        y = nlArcTan2(v.x, v.z) - D_0c2ac0b8.body.y - D_0c2ac0b8.body.y;
        BigOneHomeAngle(0.075f, x, &D_0c2ac0b8.head.x);
        BigOneHomeAngle(0.075f, y, &D_0c2ac0b8.head.y);
        nlTranslateV(&joint[2]);
        BigOneRotate(D_0c2ac0b8.head.x, D_0c2ac0b8.head.y, D_0c2ac0b8.head.z);
        nlTranslateNV(&joint[2]);
        s = D_0c13fbc0;
        for (i = 0; i < 45; i++, s++) {
            p = &D_0c13e5a0[s->no];
            nlCalcPoint(&s->pos, (VEC *)p);
            *p |= 1;
            p += 3;
            nlCalcVector(&s->normal, (VEC *)p);
        }

        nlGetPushedMatrix(0);
        nlCalcPoint(&joint[0], &base);
        v.x = BigOneKeyValue(D_0c13e3b0, 2, D_0c2ac0b8.frame);
        v.y = BigOneKeyValue(D_0c13e3d0, 6, D_0c2ac0b8.frame);
        v.z = BigOneKeyValue(D_0c13e430, 6, D_0c2ac0b8.frame);
        nlSubVector(&v, &base);
        x = nlArcTan2(v.y, _builtin_sqrtf(v.x * v.x + v.z * v.z)) - D_0c2ac0b8.body.x;
        y = nlArcTan2(v.x, -v.z) - D_0c2ac0b8.body.y;
        BigOneHomeAngle(0.075f, x, &D_0c2ac0b8.tail.x);
        BigOneHomeAngle(0.075f, y, &D_0c2ac0b8.tail.y);
        nlTranslateV(&joint[0]);
        BigOneRotate(D_0c2ac0b8.tail.x, D_0c2ac0b8.tail.y, D_0c2ac0b8.tail.z);
        nlTranslateNV(&joint[0]);
        s = D_0c1400ac;
        for (i = 0; i < 16; i++, s++) {
            p = &D_0c13e5a0[s->no];
            nlCalcPoint(&s->pos, (VEC *)p);
            *p |= 1;
            p += 3;
            nlCalcVector(&s->normal, (VEC *)p);
        }

        nlCalcPoint(&joint[1], &base);
        v.x = BigOneKeyValue(D_0c13e490, 2, D_0c2ac0b8.frame);
        v.y = BigOneKeyValue(D_0c13e4b0, 8, D_0c2ac0b8.frame);
        v.z = BigOneKeyValue(D_0c13e530, 7, D_0c2ac0b8.frame);
        nlSubVector(&v, &base);
        x = nlArcTan2(v.y, _builtin_sqrtf(v.x * v.x + v.z * v.z)) - D_0c2ac0b8.body.x - D_0c2ac0b8.tail.x;
        y = nlArcTan2(v.x, -v.z) - D_0c2ac0b8.body.y - D_0c2ac0b8.tail.y;
        BigOneHomeAngle(0.075f, x, &D_0c2ac0b8.fin.x);
        BigOneHomeAngle(0.075f, y, &D_0c2ac0b8.fin.y);
        nlTranslateV(&joint[1]);
        BigOneRotate(D_0c2ac0b8.fin.x, D_0c2ac0b8.fin.y, D_0c2ac0b8.fin.z);
        nlTranslateNV(&joint[1]);
        s = D_0c14026c;
        for (i = 0; i < 25; i++, s++) {
            p = &D_0c13e5a0[s->no];
            nlCalcPoint(&s->pos, (VEC *)p);
            *p |= 1;
            p += 3;
            nlCalcVector(&s->normal, (VEC *)p);
        }
        nlPopMatrix(2);
        D_0c2ac0b8.frame += D_0c2ac0b8.step;
        D_0c2ac0b8.frame = D_0c2ac0b8.frame - nlFloor(D_0c2ac0b8.frame / 38.0f) * 38.0f;
        break;
    default:
        D_0c2ac0b8.stop = 0;
        break;
    }
}

float BigOneKeyValue(KEY *key, int n, float frame)
{
    int i;
    float t, t2, t3;

    for (i = 0; i < n - 1; i++) {
        if (key[i].frame <= frame && key[i + 1].frame > frame) {
            t = frame - key[i].frame;
            t /= key[i + 1].frame - key[i].frame;
            if (t < 0.0f) {
                t = 0.0f;
            } else if (t > 1.0f) {
                t = 1.0f;
            }
            t2 = t * t;
            t3 = t * t2;
            return key[i].value * (t3 * 2.0f - t2 * 3.0f + 1.0f)
                 + key[i + 1].value * (t2 * 3.0f - t3 * 2.0f)
                 + key[i].out * (t - t2 * 2.0f + t3)
                 + key[i].in * (t3 - t2);
        }
        if (key[i + 1].frame == frame) {
            return key[i + 1].value;
        }
    }
    return 0.0f;
}

/* The address as a number gives Sega's three pointers stepped by 16; an extern array or struct gives one base register. */
#define MATRIX(i, j) (*(float *)(0x0c140528 + (i) * 16 + (j) * 4))

void BigOneRotate(int x, int y, int z)
{
    float sx, sy, sz, cx, cy, cz;

    nlFastSinCos(x, &sx, &cx);
    nlFastSinCos(y, &sy, &cy);
    nlFastSinCos(z, &sz, &cz);
    MATRIX(0, 0) = cy * cz;
    MATRIX(0, 1) = cy * sz;
    MATRIX(0, 2) = -sy;
    MATRIX(1, 0) = sx * sy * cz - cx * sz;
    MATRIX(1, 1) = sx * sy * sz + cx * cz;
    MATRIX(1, 2) = sx * cy;
    MATRIX(2, 0) = cx * sy * cz + sx * sz;
    MATRIX(2, 1) = cx * sy * sz - sx * cz;
    MATRIX(2, 2) = cx * cy;
    nlMultiMatrix8(0x0c140528);
}

void BigOneHomeAngle(float rate, int goal, int *ang)
{
    int d = (short)goal - (short)*ang;

    if (d >= -d) {
        *ang -= (int)((float)-d * rate);
    } else {
        *ang += (int)((float)d * rate);
    }
}

void LoadBigOne(int tex)
{
    D_0c079a00(D_0c13e5a0, tex);
}

void thunk_BigOneResetState(void)
{
    BigOneResetState();
}

void BigOneSwims(void)
{
    switch (D_0c1ebf30) {
    case 0:
        if (D_0c176e4c[0].pos.y <= -1237.0f) {
            BigOnePut(-1237.0f);
        }
        break;
    case 1:
        break;
    case 2:
        break;
    }
}
