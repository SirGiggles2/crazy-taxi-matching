/* @unit 0C021244-0C021970 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C021244-0C021970: car: weight transfer, side force, slip and grip of the wheels */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } ANG;
typedef struct { VEC p; ANG a; short pad; } POS;
typedef struct {
    int hit, old;                       /* 0: ground under the wheel, -1 = none */
    float load, add, grip, max;         /* 8 */
    float drive, roll, side;            /* 24 */
    float split, slip, brake;           /* 36 */
    float y, vy, lift, push;            /* 48 */
    float over;                         /* 64 */
    VEC force, force2, f92, pt, up;     /* 68 */
    unsigned short ang, pad;            /* 128 */
} WHEEL;
typedef struct {
    int i0[8], flags;                   /* 0 */
    int i36[10]; float f76; int i80, state;
    int i88, mode, i96[3];              /* 88 */
    VEC *axle, *box; int i116;          /* 108 */
    POS pos[2]; char c160[84];          /* 120 */
    unsigned short dir; ANG turn;       /* 244 */
    VEC vel, old;                       /* 252 */
    int i276; short steer, pad; float brake; int gear, i292;  /* 276 */
    float mass, radius, front, rear, shift, w, h, len;        /* 296 */
    float ix, iy, iz, torque, f344, speed, rev, f356;         /* 328 */
    float vf, vr, over, f372[3];        /* 360 */
    float sf, gf, f392, sr, gr, slip;   /* 384 */
    short yaw, roll, pitch, pad2;       /* 408 */
    WHEEL wheel[4];                     /* 416 */
    int type;                           /* 944 */
} CAR;
typedef struct { float v; } FLOAT;
typedef struct { char c0[44]; unsigned char port; char c45[3]; } PAD;

extern PAD D_0c1ebf6c[];
extern const FLOAT D_0c08a04c[];
extern const FLOAT D_0c08a0ac[];

void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlRotateAY(int ang);
void nlCalcVector(VEC *in, VEC *out);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
float nlScalor(VEC *v);
int nlArcTan(float x);
void ndPuru2Start(int port, int kind, int n);


void carLoadTransfer(CAR *car)
{
    WHEEL *w = car->wheel;
    VEC v, acc;
    float len, f, g, t;
    int i;

    nlPushMatrix(0);
    nlRotateAY(-car->pos[0].a.y);
    nlSubVector3op(&v, &car->vel, &car->old);
    nlCalcVector(&v, &acc);
    nlPopMatrix(1);
    if (car->flags & 0x801f7ffe) {
        acc.x *= 0.195f;
        acc.y *= 0.195f;
        acc.z *= 0.195f;
    }
    len = nlScalor(&v);
    if (len > 0.5f) {
        int n;

        if (len < 1.0f)
            n = 3;
        else if (len < 1.5f)
            n = 5;
        else
            n = 7;
        ndPuru2Start(D_0c1ebf6c[0].port, 0x10000000, n);
    }
    f = car->mass * acc.z * car->len / (car->front + car->rear);
    if (f > 120.0f)
        f = 120.0f;
    if (f < -180.0f)
        f = -180.0f;
    if (f >= 0.0f) {
        car->shift = car->rear * (f / car->mass) * 1.0f;
        if (car->shift > car->rear * 0.55f)
            car->shift = car->rear * 0.55f;
    } else {
        car->shift = car->front * (f / car->mass) * 1.0f;
        if (car->shift < -(car->front * 0.55f))
            car->shift = -(car->front * 0.55f);
    }
    g = car->mass * acc.x * car->len / car->h;
    if (g > 180.0f)
        g = 180.0f;
    if (g < -180.0f)
        g = -180.0f;
    car->old = car->vel;
    if (car->state == 0 || car->state == 3)
        g = f = 0.0f;
    w[0].load = car->mass * 0.25f - f * 1.5f - g * 0.4f;
    w[1].load = car->mass * 0.25f - f * 1.5f + g * 0.4f;
    w[2].load = car->mass * 0.25f + f * 1.5f - g * 0.4f;
    w[3].load = car->mass * 0.25f + f * 1.5f + g * 0.4f;
    w[0].grip = car->mass * 0.25f - f * 0.89f - g * 0.1f;
    w[1].grip = car->mass * 0.25f - f * 0.89f + g * 0.1f;
    w[2].grip = car->mass * 0.25f + f * 0.89f - g * 0.1f;
    w[3].grip = car->mass * 0.25f + f * 0.89f + g * 0.1f;
    car->slip = 0.0f;
    for (i = 0; i < 4; w++, i++) {
        w->load += w->add;
        w->add = 0.0f;
        if (i < 2)
            w->slip = (D_0c08a04c + w->hit + 1)->v * car->gf;
        else
            w->slip = (D_0c08a04c + w->hit + 1)->v * car->gr;
        car->slip += w->slip;
        w->brake = (D_0c08a0ac + w->hit + 1)->v * w->grip * car->radius;
        if (i < 2)
            w->max = w->slip * w->grip * car->radius * 0.1775f;
        else
            w->max = w->slip * w->grip * car->radius * 0.19879997f;
        if (_builtin_fabsf(car->speed) > 11.0f) {
            t = _builtin_fabsf(car->speed) / 11.0f;
            w->brake *= t * t * t;
            t = 11.0f / _builtin_fabsf(car->speed);
            w->max *= t * t * t;
        }
    }
    car->slip *= 0.25f;
}

void carCorneringForce(WHEEL *w, short ang)
{
    float x, y, f;

    if (f = (float)ang * 0.00022494652f, ang >= 0) {
        if (ang < 0x480) {
            x = f;
        } else {
            x = (1.0f - nlArcTan((ang - 0x500) / 5888.0f) / 16384.0f) * (ang - 0x500) * 0.00009104978f + 0.28793152f;
        }
        if (w->grip < 30.612246f) {
            y = w->grip * 0.2f;
        } else if (w->grip < 51.02041f) {
            y = (w->grip - 30.612246f) * (1.0f - nlArcTan((w->grip - 30.612246f) / 20.408164f) / 16384.0f) * 0.2f + 6.1224487f;
        } else {
            y = -((w->grip - 51.02041f) * 0.2f) + 8.163265f;
        }
    } else {
        if (ang > -0x480) {
            x = f;
        } else {
            x = (1.0f - nlArcTan((ang + 0x500) / -5888.0f) / 16384.0f) * (ang + 0x500) * 0.00009104978f - 0.28793152f;
        }
        if (w->grip < 30.612246f) {
            y = w->grip * 0.2f;
        } else if (w->grip < 51.02041f) {
            y = (w->grip - 30.612246f) * (1.0f - nlArcTan((w->grip - 30.612246f) / 20.408164f) / 16384.0f) * 0.2f + 6.1224487f;
        } else {
            y = -((w->grip - 51.02041f) * 0.2f) + 8.163265f;
        }
    }
    y *= 0.995f;
    if (y < 0.2f)
        y = 0.2f;
    w->side = x * y;
}

float carSlipRatio(float a, float b)
{
    float r;

    if (a >= b) {
        if (a != 0.0f) {
            r = _builtin_fabsf((a - b) / a);
            if (_builtin_fabsf(a) < 80.0f)
                r *= _builtin_fabsf(a / 75.0f);
        } else if (b == 0.0f) {
            r = 0.0f;
        } else {
            r = _builtin_fabsf(b / 75.0f) * 1.0f;
        }
    } else {
        if (b != 0.0f) {
            r = _builtin_fabsf((b - a) / b);
            if (_builtin_fabsf(b) < 80.0f)
                r *= _builtin_fabsf(b / 75.0f);
        } else if (a == 0.0f) {
            r = 0.0f;
        } else {
            r = _builtin_fabsf(a / 75.0f) * 1.0f;
        }
    }
    if (r > 1.0f)
        r = 1.0f;
    return r;
}

float carSpeedGripScale(float x)
{
    float r;

    x *= 0.0059999994f;
    if (x <= 100.0f)
        r = x * 0.002f + 1.0f;
    else if (x <= 170.0f)
        r = (x - 100.0f) * 0.007142857f + 1.2f;
    else
        r = (x - 170.0f) * 0.0014285713f + 1.7f;
    return r;
}

float carGripCurve(float x)
{
    float r;

    if (x < 0.01f)
        r = 1.07f - x * 21.0f;
    else if (x < 0.06f)
        r = (x - 0.01f) * 2.0f + 0.86f;
    else if (x < 0.11f)
        r = (x - 0.06f) * 2.0f + 0.96f;
    else if (x < 0.21f)
        r = 1.06f - (x - 0.11f) * 1.5f;
    else
        r = 0.91f - (x - 0.21f) * 0.425f;
    if (r < 0.72f)
        r = 0.72f;
    return r;
}
