/* @unit 0C04C328-0C04C5EC -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C04C328-0C04C5EC: small camera helpers: angles, a curve through four points, homing
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { short x, y, z; } SVEC;
extern char *D_0c1ebca6[8];
extern unsigned char D_0c2a4358[8];
extern VEC D_0c2a4760, D_0c2a4778;
extern char D_0c0c71a8[];
void nlLocate(int x, int y);
int nlPrintf(char *fmt, ...);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlUnitVector(VEC *v);
void nlScaleUnitVector(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
float nlAbsSqrt(float f);
int nlArcTan2(float x, float z);

void Set_AD(void)
{
    D_0c2a4358[0] = *D_0c1ebca6[0];
    D_0c2a4358[1] = *D_0c1ebca6[1];
    D_0c2a4358[2] = *D_0c1ebca6[2];
    D_0c2a4358[3] = *D_0c1ebca6[3];
    D_0c2a4358[4] = *D_0c1ebca6[4];
    D_0c2a4358[5] = *D_0c1ebca6[5];
    D_0c2a4358[6] = *D_0c1ebca6[6];
    D_0c2a4358[7] = *D_0c1ebca6[7];
    nlLocate(55, 52);
    nlPrintf(D_0c0c71a8, D_0c2a4358[0], D_0c2a4358[1], D_0c2a4358[2], D_0c2a4358[3]);
    nlLocate(55, 53);
    nlPrintf(D_0c0c71a8, D_0c2a4358[4], D_0c2a4358[5], D_0c2a4358[6], D_0c2a4358[7]);
}

SVEC AngleR_Set(short x, short y, short z)
{
    SVEC v;

    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

VEC general_spline_point(VEC *p, float t)
{
    VEC v;
    float w0, w1, w2, w3;

    w0 = -((t - 1.0f) * (t - 2.0f) * t) / 6.0f;
    w1 = (t + 1.0f) * (t - 1.0f) * (t - 2.0f) / (1.0f + 1.0f);
    w2 = -((t + 1.0f) * (t - 2.0f) * t * 1.0f) / (1.0f + 1.0f);
    w3 = (t + 1.0f) * (t - 1.0f) * t / 6.0f;
    v.x = w0 * p[0].x + w1 * p[1].x + w2 * p[2].x + w3 * p[3].x;
    v.y = w0 * p[0].y + w1 * p[1].y + w2 * p[2].y + w3 * p[3].y;
    v.z = w0 * p[0].z + w1 * p[1].z + w2 * p[2].z + w3 * p[3].z;
    return v;
}

int Current_to_Target_angleY(VEC a, VEC b)
{
    float x, z;

    x = a.x - b.x;
    z = a.z - b.z;
    if (a.x == 0.0f && a.z == 0.0f) {
        x = 0.0f;
        z = 0.0f;
    }
    return nlArcTan2(x, z);
}

int Current_to_Target_angleX(VEC a, VEC b)
{
    VEC v;

    nlSubVector3op(&v, &a, &b);
    nlUnitVector(&v);
    return -nlArcTan2(v.y, nlAbsSqrt(v.x * v.x + v.z * v.z));
}

void HomingPos1(float rate, VEC *p, VEC target)
{
    nlSubVector3op(&D_0c2a4760, &target, p);
    nlScaleUnitVector(&D_0c2a4778, &D_0c2a4760, rate);
    nlAddVector(p, &D_0c2a4778);
}

void HomingPosX(float *x, float rate, float to)
{
    float v = *x;

    to -= v;
    v += to * rate;
    *x = v;
}

void HomingPosXY(float *x, float *y, float rate, float tox, float toy)
{
    float v;

    v = *x;
    tox -= v;
    v += rate * tox;
    *x = v;
    v = *y;
    tox = toy - v;
    v += rate * tox;
    *y = v;
}
