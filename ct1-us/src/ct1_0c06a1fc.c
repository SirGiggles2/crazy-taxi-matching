/* @unit 0C06A1FC-0C06A394 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C06A1FC-0C06A394: view clipping, random numbers and Bezier curves for the water levels
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
extern float D_0c13dbc8, D_0c13dbcc;    /* 1 / sine and 1 / tangent of the view angle */
extern int D_0c13dbd0;                  /* random seed */
float nlSin(int a);
float nlTan(int a);
void nlProjectScreen3D(VEC *in, VEC *out);
void nlScaleVector(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);

#define ANGLE(deg) (((int)((deg) * 32768.0f / 360.0f + 0.5f) & 0xFFFF) - 1)

void SetNewClippingAngle(float deg)
{
    D_0c13dbc8 = 1.0f / nlSin(ANGLE(deg));
    D_0c13dbcc = 1.0f / nlTan(ANGLE(deg));
}

int CheckClipping(VEC *p, float r)
{
    VEC v;

    nlProjectScreen3D(p, &v);
    return -(v.z - r * D_0c13dbc8) > _builtin_fabsf(v.x) * D_0c13dbcc;
}

int CheckClippingProject3D(VEC *p, float r)
{
    if (-(p->z - r * D_0c13dbc8) > _builtin_fabsf(p->x) * D_0c13dbcc) return 1;
    return 0;
}

void rinRandomSeed(int seed)
{
    D_0c13dbd0 = seed;
}

int rinRand(void)
{
    D_0c13dbd0 = D_0c13dbd0 * 0x41C64E6D + 12345;
    return ((unsigned int)D_0c13dbd0 >> 16) & 0x7FFFF;
}

int rinRandGetSeed(void)
{
    return D_0c13dbd0;
}

void Bezier(float t, VEC *p, VEC *out)
{
    VEC v;
    float u = 1.0f - t;
    float uu = u * u;
    float tt = t * t;

    nlScaleVector(out, p++, u * uu);
    nlScaleVector(&v, p++, t * uu * 3.0f);
    nlAddVector(out, &v);
    nlScaleVector(&v, p++, u * tt * 3.0f);
    nlAddVector(out, &v);
    nlScaleVector(&v, p, t * tt);
    nlAddVector(out, &v);
}
