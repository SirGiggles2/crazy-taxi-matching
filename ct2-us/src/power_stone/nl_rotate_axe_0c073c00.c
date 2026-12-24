/* @unit 0C073C00-0C073CE4 +r32 -align16 +abs=_math_sin_angle16=0C071690 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/naomi/nl_rotate_axe.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
typedef struct { float x, y, z; } Vec3;
typedef struct Matrix {
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
} Matrix;
extern float FUN_0c070a10(int), math_sin_angle16(int);
extern void nlMultiMatrix(Matrix *);
void FUN_0c073520(Vec3 *, float, float);
void nlRotateAxe(Vec3 *axis, int angle)
{
    FUN_0c073520(axis, math_sin_angle16(angle), FUN_0c070a10(angle));
}
void FUN_0c073520(Vec3 *axis, float s, float c)
{
    Matrix m;
    float one = 1.0f, t = one - c;
    float x, y, z;
    float yz, sx, tx, xy, xz, sy, sz;
    x = axis->x;
    y = axis->y;
    z = axis->z;
    if (0U) {
        axis->x = z;
        axis->x = z;
        axis->x = y;
        axis->x = x;
        axis->x = one;
        axis->x = t;
        axis->x = t;
        axis->x = t;
    }
    tx = t;
    tx *= x;
    t *= y;
    xy = tx;
    xy *= y;
    yz = t * z;
    sx = s * x;
    x *= x;
    xz = tx;
    sy = s * y;
    xz *= z;
    sz = s * z;
    y *= y;
    z *= z;
    m.m00 = x + c * (one - x);
    m.m01 = sz;
    m.m01 += xy;
    m.m02 = xz - sy;
    sy += xz;
    xy -= sz;
    m.m10 = xy;
    m.m11 = y + c * (one - y);
    m.m12 = sx;
    m.m12 += yz;
    m.m20 = sy;
    m.m21 = yz - sx;
    m.m22 = z + c * (one - z);
    {
        Matrix *out = &m;
        out->m03 = out->m13 = out->m23 = out->m30 = out->m31 = out->m32 = 0.0f;
    }
    m.m33 = one;
    nlMultiMatrix(&m);
}
