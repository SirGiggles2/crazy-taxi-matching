/* Partial, not a build unit yet: 0C0210D4-0C0230BC, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Crazy Taxi 1 US 0C0210D4-0C0230BC: car physics: steering, weight transfer, tyre forces, turning, wheels on the ground
 * carSteerWheels and carSpreadWheelLoad (from ct1_0c0210d4.c): first draft from consolesplayingconsoles/crazy-taxi-decomp (European release).
 * The other functions are written from the US code. */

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
typedef struct { int i0[6]; float dist; int hit, i32[8], flags; } COL;
typedef struct { float v; } FLOAT;
typedef struct { char c0[44]; unsigned char port; char c45[3]; } PAD;

extern CAR D_0c176e4c;
extern PAD D_0c1ebf6c[];
extern VEC D_0c1ebec8, D_0c1ebed4;
extern const float D_0c08a034[];
extern const FLOAT D_0c08a04c[];
extern const FLOAT D_0c08a0ac[];
extern const VEC D_0c08a484;
extern const ANG D_0c08a49c;
extern int D_0c177208;
extern int D_0c1ebf54;
extern float D_0c177230;
extern float D_0c177234;
extern float D_0c177238;
extern float D_0c17723c;
extern float D_0c177240;
extern float D_0c177244;
extern float D_0c177248;

void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlPushUnitMatrix(void);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlSetTranslate(VEC *v);
void nlCalcVector(VEC *in, VEC *out);
void nlCalcPoint(VEC *in, VEC *out);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
float nlScalor(VEC *v);
int nlArcTan(float x);
void ndPuru2Start(int port, int kind, int n);
COL *GetCollision(VEC *pos, VEC *dir, float a, float b);
COL *GetCollisionFirst(VEC *pos, VEC *dir, float r);
void PutCollisionEffect(VEC *pos, VEC *vel, int type);

void carSteerWheels(CAR *car)
{
    WHEEL *w = car->wheel;

    if (car->mode != 3) {
        w->ang = car->steer;
        w++;
        w->ang = car->steer;
        w++;
        if (car->steer < 0x600 && car->steer > -0x600) {
            w->ang = car->steer * 0.37f;
            w++;
            w->ang = car->steer * 0.37f;
        } else if (car->steer > 0) {
            w->ang = -((car->steer - 0x600) * 0.16f) + 568.32f;
            w++;
            w->ang = -((car->steer - 0x600) * 0.16f) + 568.32f;
        } else {
            w->ang = -((car->steer + 0x600) * 0.16f) - 568.32f;
            w++;
            w->ang = -((car->steer + 0x600) * 0.16f) - 568.32f;
        }
    } else {
        car->wheel[1].ang = car->steer * 0.1f;
        car->wheel[0].ang = car->steer * 0.1f;
        car->wheel[3].ang = -car->steer;
        car->wheel[2].ang = -car->steer;
    }
}

void carSpreadWheelLoad(float side, float front, float load)
{
    CAR *car = &D_0c176e4c;
    WHEEL *w = car->wheel;

    w->add = (1.0f - side) * (1.0f - front) * load;
    w++;
    w->add = side * (1.0f - front) * load;
    w++;
    w->add = (1.0f - side) * front * load;
    w++;
    w->add = side * front * load;
}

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

void carWheelForces(CAR *car)
{
    WHEEL *w;
    float front, rear, all, torque, brake, rev, slip, f, vx, vz, far, long2, side, total, sum, old;
    int i;

    carSteerWheels(car);
    carLoadTransfer(car);
    rear = 0.0f;
    front = 0.0f;
    all = 0.0f;
    w = car->wheel;
    torque = car->torque * D_0c08a034[car->gear];
    for (i = 0; i < 4; i++, w++) {
        if (i <= 1)
            brake = -(car->brake * 26.499999f);
        else
            brake = -(car->brake * 39.749998f);
        w->roll = torque * w->split;
        if (i <= 1)
            rev = car->vf;
        else
            rev = car->vr;
        if (car->speed >= 0.0f)
            carCorneringForce(w, w->ang + car->pos[0].a.y - car->dir);
        else
            carCorneringForce(w, -(short)w->ang - car->pos[0].a.y + car->dir);
        if (i >= 2)
            w->side *= 1.02f;
        if (_builtin_fabsf(car->speed) < 0.35f)
            w->side *= _builtin_fabsf(car->speed) / 0.35f;
        w->side *= car->radius;
        if (car->type == 2) {
            w->side *= 0.8f;
            if (i >= 2)
                w->roll *= 3.0f;
        }
        nlPushMatrix(0);
        nlRotateAY(car->dir - car->pos[0].a.y - w->ang);
        nlRotateAX(car->pos[0].a.x);
        nlRotateAZ(car->pos[0].a.z);
        D_0c1ebec8.x = D_0c1ebec8.y = 0.0f;
        D_0c1ebec8.z = car->rev;
        nlCalcVector(&D_0c1ebec8, &D_0c1ebed4);
        vz = D_0c1ebed4.z;
        vx = D_0c1ebed4.x;
        nlPopMatrix(1);
        if (rev != 0.0f) {
            if (rev < 0.0f)
                f = -(brake * 2.0f);
            else
                f = brake * 2.0f;
        } else {
            f = 0.0f;
        }
        slip = rev - vz;
        if (w->hit != -1) {
            if (slip != 0.0f) {
                if (slip > 0.0f)
                    f = f - w->brake * carSpeedGripScale(_builtin_fabsf(slip * car->radius * 6.283f)) * 2.0f;
                else
                    f = f + w->brake * carSpeedGripScale(_builtin_fabsf(slip * car->radius * 6.283f)) * 2.0f;
                f -= w->grip * w->slip * ((rev - vz) / 3600.0f) * car->radius * 2.5f;
                if (car->type == 4)
                    f *= 0.8f;
            }
        }
        if (i <= 1)
            front += (w->roll + f) / 6.28318f;
        else
            rear += (w->roll + f) / 6.28318f;
        if (car->type == 2)
            w->drive = w->grip * w->slip * ((rev - vz) / 3600.0f) * car->radius * 13.0f;
        else if (car->type == 4)
            w->drive = w->grip * w->slip * ((rev - vz) / 3600.0f) * car->radius * 2.5f;
        else
            w->drive = w->grip * w->slip * ((rev - vz) / 3600.0f) * car->radius * 5.5f;
        if (car->gear == 0) {
            if (w->drive > 0.0f)
                w->drive = 0.0f;
        } else {
            if (w->drive < 0.0f)
                w->drive = 0.0f;
        }
        if (vz != 0.0f) {
            if (vz > 0.0f) {
                far = brake;
                long2 = -(w->brake * carSpeedGripScale(_builtin_fabsf(vz) * car->radius * 6.283f) * 1.5f);
            } else {
                far = -brake;
                long2 = w->brake * carSpeedGripScale(_builtin_fabsf(vz) * car->radius * 6.283f) * 1.5f;
            }
        } else {
            far = 0.0f;
            long2 = 0.0f;
        }
        if (vx != 0.0f) {
            if (car->type == 2) {
                if (vx > 0.0f)
                    side = -(w->brake * carSpeedGripScale(_builtin_fabsf(vx) * car->radius * 6.283f) * 32.0f);
                else
                    side = w->brake * carSpeedGripScale(_builtin_fabsf(vx) * car->radius * 6.283f) * 32.0f;
            } else if (car->type == 4) {
                if (vx > 0.0f)
                    side = -(w->brake * carSpeedGripScale(_builtin_fabsf(vx) * car->radius * 6.283f) * 1.0f);
                else
                    side = w->brake * carSpeedGripScale(_builtin_fabsf(vx) * car->radius * 6.283f) * 1.0f;
            } else {
                if (vx > 0.0f)
                    side = -(w->brake * carSpeedGripScale(_builtin_fabsf(vx) * car->radius * 6.283f) * 7.0f);
                else
                    side = w->brake * carSpeedGripScale(_builtin_fabsf(vx) * car->radius * 6.283f) * 7.0f;
            }
        } else {
            side = 0.0f;
        }
        if (w->roll != 0.0f || w->side != 0.0f)
            total = _builtin_sqrtf((w->roll + far) * (w->roll + far) + w->side * w->side);
        else if (w->roll == 0.0f)
            total = w->side;
        else
            total = 0.0f;
        if (w->max == 0.0f) {
            w->side = 0.0f;
            far = 0.0f;
            w->drive = 0.0f;
            w->over = 1.0f;
        } else {
            w->over = (total - w->max) / w->max;
            if (total > w->max && total != 0.0f) {
                if (car->type == 2) {
                    w->drive *= w->max / total * 1.94f;
                    w->side *= w->max / total * 0.06f;
                    far *= w->max / total * 1.94f;
                } else {
                    w->drive *= w->max / total;
                    w->side *= w->max / total;
                    far *= w->max / total;
                }
            }
        }
        car->over += w->over;
        nlPushMatrix(0);
        if (car->type != 2)
            nlRotateAY(w->ang);
        nlRotateAX(car->pos[0].a.x);
        nlRotateAZ(car->pos[0].a.z);
        D_0c1ebec8.x = w->side;
        D_0c1ebec8.y = 0.0f;
        D_0c1ebec8.z = w->drive;
        nlCalcVector(&D_0c1ebec8, &w->force);
        nlPopMatrix(1);
        nlPushMatrix(0);
        nlRotateAY(car->pos[0].a.y - car->dir + w->ang);
        nlRotateAX(car->pos[0].a.x);
        nlRotateAZ(car->pos[0].a.z);
        D_0c1ebec8.x = w->side + side;
        D_0c1ebec8.y = 0.0f;
        D_0c1ebec8.z = w->drive + long2 + far;
        nlCalcVector(&D_0c1ebec8, &w->force2);
        nlPopMatrix(1);
        all += w->force2.z / 6.28318f;
    }
    car->over *= 0.25f;
    if (car->over > 1.0f)
        car->over = 1.0f;
    car->vf += front;
    car->vr += rear;
    old = car->rev;
    car->rev += all;
    if ((old > 0.0f && car->rev < 0.0f) || (old < 0.0f && car->rev > 0.0f))
        car->rev = 0.0f;
    car->speed = car->rev / 3600.0f * car->radius * 6.283f;
}

void carInitDriveSplit(CAR *car)
{
    int no;

    switch (no = D_0c177208, car->mode) {
    case 0:
    default:
        car->wheel[1].split = car->wheel[0].split = 0.0f;
        car->wheel[3].split = car->wheel[2].split = 0.5f;
        break;
    case 1:
        car->wheel[1].split = car->wheel[0].split = 0.5f;
        car->wheel[3].split = car->wheel[2].split = 0.0f;
        break;
    case 2:
        if (no < 4) {
            car->wheel[1].split = car->wheel[0].split = 0.115f;
            car->wheel[3].split = car->wheel[2].split = 0.385f;
        } else {
            car->wheel[1].split = car->wheel[0].split = 0.08f;
            car->wheel[3].split = car->wheel[2].split = 0.42f;
        }
        break;
    case 3:
        if (no < 4) {
            car->wheel[1].split = car->wheel[0].split = 0.225f;
            car->wheel[3].split = car->wheel[2].split = 0.275f;
        } else {
            car->wheel[1].split = car->wheel[0].split = 0.2f;
            car->wheel[3].split = car->wheel[2].split = 0.3f;
        }
        break;
    }
}

void carWheelSlip(CAR *car)
{
    nlPushMatrix(0);
    nlRotateAY(car->pos[0].a.y - car->dir);
    nlRotateAX(car->pos[0].a.x);
    nlRotateAZ(car->pos[0].a.z);
    D_0c1ebec8.y = D_0c1ebec8.x = 0.0f;
    D_0c1ebec8.z = car->rev;
    nlCalcVector(&D_0c1ebec8, &D_0c1ebed4);
    nlPopMatrix(1);
    if (car->wheel[1].hit != -1 || car->wheel[0].hit != -1)
        car->sf = carSlipRatio(car->vf, D_0c1ebed4.z);
    else
        car->sf = 0.0f;
    if (car->wheel[3].hit != -1 || car->wheel[2].hit != -1)
        car->sr = carSlipRatio(car->vr, D_0c1ebed4.z);
    else
        car->sr = 0.0f;
    car->gf = carGripCurve(car->sf);
    car->gr = carGripCurve(car->sr);
}

void carFlipTravelDir(CAR *car)
{
    int d = (unsigned short)(car->dir - car->pos[0].a.y);

    if (d > 0x4000 && d < 0xc000) {
        car->dir += 0x8000;
        car->rev = -car->rev;
        car->speed = -car->speed;
    }
}

void carCalcInertia(CAR *car)
{
    car->iy = 1.0f / (car->mass * (car->h * car->h + car->w * car->w) / 12.0f);
    car->ix = 1.0f / (car->mass * (car->len * car->len + car->w * car->w) / 12.0f);
    car->iz = 1.0f / (car->mass * (car->len * car->len + car->h * car->h) / 12.0f);
}

void carAngularMotion(CAR *car)
{
    WHEEL *w = car->wheel;
    WHEEL *p2 = w + 2, *p1 = w + 1, *p3 = w + 3;
    float t2, u2;
    ANG *a = &car->pos[0].a;
    float f, t, u, slip;

    t = (p1->force.x + w[0].force.x) * (car->front + car->shift), u = (p3->force.x + w[2].force.x) * (car->rear - car->shift); t = t - u;
    f = t * car->iy;
    f = f / 6.28318f * 65535.0f;
    car->yaw += f;
    if (car->type == 4) {
        slip = (1.0f - car->slip) * 0.1f;
        if (slip > 0.05f)
            slip = 0.05f;
        if (slip < 0.0f)
            slip = 0.0f;
        car->yaw *= slip + 0.83f;
    } else {
        slip = (1.0f - car->slip) * 0.1f;
        if (slip > 0.08f)
            slip = 0.08f;
        if (slip < 0.0f)
            slip = 0.0f;
        car->yaw *= slip + 0.73f;
    }
    car->f76 = car->yaw * 0.0000958738f;
    if (D_0c1ebf54 == 1 && (car->state == 0 || car->state == 3))
        car->turn.y = car->yaw = 0;
    a->y += car->turn.y + car->yaw;
    a->x += car->turn.x + car->pitch;
    a->z += car->turn.z + car->roll;
    car->turn = D_0c08a49c;
    if ((short)a->x > 0x2100) {
        a->x = 0x2100;
        car->pitch = (int)-(_builtin_fabsf(car->pitch) * 0.7f) - 8;
        car->turn.x = (int)-(_builtin_fabsf(car->turn.x) * 0.7f) + 0xfff8;
    } else if ((short)a->x < -0x2100) {
        a->x = 0xdf00;
        car->pitch = (int)(_builtin_fabsf(car->pitch) * 0.7f) + 8;
        car->turn.x = (int)(_builtin_fabsf(car->turn.x) * 0.7f) + 8;
    }
    if ((short)a->z > 0x2700) {
        a->z = 0x2700;
        car->roll = (int)-(_builtin_fabsf(car->roll) * 0.65f) - 8;
        car->turn.z = (int)-(_builtin_fabsf(car->turn.z) * 0.65f) + 0xfff8;
    } else if ((short)a->z < -0x2700) {
        a->z = 0xd900;
        car->roll = (int)(_builtin_fabsf(car->roll) * 0.65f) + 8;
        car->turn.z = (int)(_builtin_fabsf(car->turn.z) * 0.65f) + 8;
    }
    if (D_0c1ebf54 != 0) {
        if ((short)a->z > 0x2000)
            car->turn.z -= 8;
        else if ((short)a->z < -0x2000)
            car->turn.z += 8;
        if ((short)a->x > 0x1c00)
            car->turn.x -= 8;
        else if ((short)a->x < -0x1c00)
            car->turn.x += 8;
    }
    if (car->type == 4) {
        t = (p1->force2.x + w[0].force2.x) * 0.78f;
        u = (p3->force2.x + w[2].force2.x) * 0.78f;
    } else {
        t = p1->force2.x + w[0].force2.x;
        u = p3->force2.x + w[2].force2.x;
    }
    t += u; f = t;
    if (f != 0.0f) {
        f = car->speed * car->speed * car->mass * 2.15f / f;
        if (f >= 0.0f && f < 75.0f)
            f = 75.0f;
        if (f < 0.0f && f > -75.0f)
            f = -75.0f;
        car->dir += (int)(car->speed / (f * 6.28318f) * 65535.0f);
    }
}

void carWheelCollision(CAR *car)
{
    WHEEL *w;
    VEC to, dir, dir2, tilt, push, spare;
    VEC *box;
    COL *col;
    int i, flags;
    float drop, down, max, sum, len, d, damp, k1, k2, y0;

    drop = 0.0f;
    down = 0.0f;
    max = 0.0f;
    sum = 0.0f;
    nlPushMatrix(0);
    nlRotateAY(car->pos[0].a.y);
    nlRotateAX(car->pos[0].a.x);
    nlRotateAZ(car->pos[0].a.z);
    D_0c1ebec8.x = D_0c1ebec8.z = 0.0f;
    D_0c1ebec8.y = -0.11f;
    nlCalcVector(&D_0c1ebec8, &tilt);
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlSetTranslate(&car->pos[1].p);
    nlRotateAY(car->pos[1].a.y);
    nlRotateAX(car->pos[1].a.x);
    nlRotateAZ(car->pos[1].a.z);
    box = car->box;
    w = car->wheel;
    i = 0;
    do {
        nlCalcPoint(box, &w->pt);
        i++;
        w++;
        box++;
    } while (i < 4);
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlAddVector3op(&D_0c1ebec8, &car->pos[0].p, &car->vel);
    nlSetTranslate(&D_0c1ebec8);
    nlRotateAY(car->pos[0].a.y);
    nlRotateAX(car->pos[0].a.x);
    nlRotateAZ(car->pos[0].a.z);
    w = car->wheel;
    push = D_0c08a484;
    box = car->box;
    i = 0;
    do {
        nlCalcPoint(box, &D_0c1ebed4);
        nlSubVector3op(&dir, &D_0c1ebed4, &w->pt);
        to = w->pt;
        dir2 = dir;
        w->old = w->hit;
        col = GetCollision(&to, &dir, 1.0f, 4.0f);
        flags = col->flags;
        if (col->dist < 0.0f && (flags & 0x54) == 0) {
            to = w->pt;
            dir = dir2;
            col = GetCollision(&to, &dir, 1.0f, 0.0f);
            col->flags |= flags;
        }
        if (col->flags & 0x3c57)
            PutCollisionEffect(&to, &car->vel, 0);
        else if (col->flags & 0x3a8)
            PutCollisionEffect(&to, &car->vel, 1);
        if (dir2.y < 0.0f && dir.y >= 0.0f)
            sum += _builtin_fabsf(car->vel.y) * 0.05f;
        nlPushUnitMatrix();
        nlRotateAZ(-car->pos[0].a.z);
        nlRotateAX(-car->pos[0].a.x);
        nlRotateAY(-car->pos[0].a.y);
        nlSubVector3op(&D_0c1ebec8, &D_0c1ebed4, &to);
        nlCalcVector(&D_0c1ebec8, &w->up);
        nlPopMatrix(1);
        len = nlScalor(&w->up);
        if (len >= max && len < 20.0f) {
            nlSubVector3op(&push, &to, &w->pt);
            max = len;
        }
        w++;
        i++;
        box++;
    } while (i < 4);
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlAddVector3op(&D_0c1ebec8, &car->pos[0].p, &push);
    nlSetTranslate(&D_0c1ebec8);
    nlRotateAY(car->pos[0].a.y);
    nlRotateAX(car->pos[0].a.x);
    nlRotateAZ(car->pos[0].a.z);
    w = car->wheel;
    i = 0;
    do {
        w->y += w->vy;
        w->push = 0.0f;
        d = D_0c177240;
        if (w->y > d) {
            w->y = d;
            w->vy *= -0.05f;
        } else if (w->y < D_0c177248) {
            if (i < 2)
                w->push += (D_0c177248 - w->y) * D_0c177230 * 0.1f;
            else
                w->push += (D_0c177248 - w->y) * D_0c177234 * 0.1f;
            w->vy *= -0.1f;
            w->y = D_0c177248;
        }
        D_0c1ebec8.x = car->axle[i].x;
        D_0c1ebec8.y = car->radius + 3.3f;
        D_0c1ebec8.z = car->axle[i].z;
        nlCalcPoint(&D_0c1ebec8, &to);
        nlPushUnitMatrix();
        nlRotateAY(car->pos[0].a.y);
        nlRotateAX(car->pos[0].a.x);
        nlRotateAZ(car->pos[0].a.z);
        D_0c1ebec8.x = 0.0f;
        D_0c1ebec8.y = -w->y - car->radius - 5.0f;
        D_0c1ebec8.z = 0.0f;
        nlCalcVector(&D_0c1ebec8, &dir);
        nlPopMatrix(1);
        col = GetCollisionFirst(&to, &dir, 0.0f);
        if (col->hit != -1) {
            w->lift = (w->y + car->radius + 5.0f) * col->dist - car->radius - w->y - 4.0f;
            w->hit = col->hit;
        } else {
            w->lift = 0.0f;
            w->hit = -1;
        }
        i++;
        w++;
    } while (i < 4);
    nlPopMatrix(1);
    w = car->wheel;
    for (i = 0; i < 4; w++, i++) {
        w->y += w->lift;
        if (w->y < D_0c177248) {
            if (i < 2)
                w->push -= w->lift * D_0c177230 * 0.5f;
            else
                w->push -= w->lift * D_0c177234 * 0.5f;
            d = D_0c177248 - w->y;
            down += d;
            sum += d * 0.25f;
            w->up.y += d * 1.0f;
            w->y = D_0c177248;
            w->vy = _builtin_fabsf(w->vy) * 0.1f;
        }
        k1 = D_0c177230;
        y0 = D_0c177244;
        k2 = D_0c177234;
        if (i < 2) {
            if (w->hit != -1)
                w->vy -= (w->load + (w->y - y0) * k1) / k1;
            else
                w->vy -= (w->y - y0) * k1 / k1;
            {
                float q = D_0c177238;

                if (w->vy >= 0.0f)
                    q *= 0.8f;
                w->vy *= q;
            }
        } else {
            if (w->hit != -1)
                w->vy -= (w->load + (w->y - y0) * k2) / k2;
            else
                w->vy -= (w->y - y0) * k2 / k2;
            {
                float q = D_0c17723c;

                if (w->vy >= 0.0f)
                    q *= 0.8f;
                w->vy *= q;
            }
        }
        if (w->hit != -1) {
            if (i < 2)
                w->push += w->vy * D_0c177230;
            else
                w->push += w->vy * D_0c177234;
            sum += w->vy * 0.25f;
        } else {
            drop -= 0.0275f;
            w->vy -= tilt.y * 0.9f;
            if (i < 2)
                w->push += tilt.y * car->mass * 0.3125f;
            else
                w->push += tilt.y * car->mass * 0.25f;
        }
    }
    nlPushMatrix(0);
    nlRotateAY(car->pos[0].a.y);
    nlRotateAX(car->pos[0].a.x);
    nlRotateAZ(car->pos[0].a.z);
    D_0c1ebec8.x = D_0c1ebec8.z = 0.0f;
    D_0c1ebec8.y = sum;
    nlCalcVector(&D_0c1ebec8, &dir);
    car->vel.y += dir.y;
    D_0c1ebec8.y += down;
    nlCalcVector(&D_0c1ebec8, &dir);
    nlPopMatrix(1);
    car->vel.y += drop;
    car->pos[0].p.x += push.x + dir.x;
    car->pos[0].p.z += push.z + dir.z;
    car->pos[0].p.y += push.y + dir.y;
    w = car->wheel;
    car->pitch = car->pitch - (w[1].push + w[0].push - (w[3].push + w[2].push)) * (car->axle[1].z - car->axle[3].z) * car->ix / 6.28318f * 65535.0f;
    car->pitch = car->pitch * 0.73f;
    car->roll = car->roll - (w[1].push + w[3].push - (w[0].push + w[2].push)) * (car->axle[0].x - car->axle[1].x) * car->iz / 6.28318f * 65535.0f;
    car->roll = car->roll * 0.76f;
}
