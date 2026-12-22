/* Partial, not a build unit yet: 0C078760-0C078D50, options -align16 +r04 (fcmp; SDK_R04_PATH = SHC 5.0r32, which this file needs) or +r32 (build). */
/* Exact except nlPerspective_L_0c079730 (pointer registers and one merged tail). The last call must be a bra into the hand-written assembly that follows. */
typedef struct { float x, y, z; } NLVEC;
typedef struct { float x, y, z, w; } NLVEC4;
typedef struct { float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33; } NLMATRIX;
typedef struct { int w0; int w4; float *cur; } NLSTACK;                /* matrix stack: cur is the top matrix */
typedef struct { char p0[0x0C]; float f0c; char p10[0x10]; float f20; float f24; float f28; } NLVIEW;
typedef struct { char p0[0x1C]; float f1c; float f20; float f24; float scale; } NLDRAW;
typedef struct { int w0; short width; short height; short s8; short sa; } NLSCREEN;

extern float D_0c14862c, D_0c148630, D_0c148634, D_0c148638, D_0c148618, D_0c14861c, D_0c148620, D_0c148624, D_0c148628;
extern float D_0c2b0930, D_0c2b0934, D_0c2b0938, D_0c2b093c, D_0c2b0940, D_0c2b0944;
extern float D_0c2b0830[16], D_0c2b0870[16], D_0c2b08b0[16];
extern NLVIEW D_0c2b05e8;
extern NLSCREEN D_0c2b0628;
extern NLSTACK D_0c2b06a0[];
extern NLDRAW D_0c2b5060;
extern int D_0c2ac254;

float nlTan(int ang);
float nlCos(int ang);                    /* nlCos */
int nlArcTan(float x);                      /* nlArcTan */
void nlPushMatrix(float *m);
void nlPopMatrix(int n);
void nlMultiMatrix(float *m);
void nlCalcPoint4(void *in, NLVEC4 *out);       /* nlCalcPoint4 */
void nlCalcPoint(float *in, float *out);
void nlLoadMatrix(float *m);                    /* nlLoadMatrix */
void nl_set_cnv_proj_pers(void);
void kmSetPixelClipping(int x0, int y0, int x1, int y1);

void nlMakeProjConvMat(float *m);
void US_0c078b3a(float x, float y, float w, float h);
void US_0c078d50(float *a, float *b);           /* hand-written assembly right after this code: fschg pair loads, pref between ftrv */

#pragma inline(acot)
static int acot(float x)
{
    return nlArcTan(1.0f / x);
}

void nlPerspective_L_0c079730(int ang, float aspect, float n, float f)
{
    NLMATRIX m;
    float sx, sy, cx, cy;

    sx = 1.0f / nlTan(ang >> 1);
    if (D_0c148624 != 0.0f) {
        cx = 1.0f / nlCos(nlArcTan(nlTan(ang >> 1) * (D_0c148624 + 1.0f)));
    } else {
        cx = 1.0f / nlCos(ang >> 1);
    }
    sy = aspect * sx;
    if (D_0c148628 != 0.0f) {
        ang = nlArcTan(1.0f / sy);
        cy = 1.0f / nlCos(nlArcTan(nlTan(ang) * (D_0c148628 + 1.0f)));
    } else {
        cy = 1.0f / nlCos(acot(sy));
    }
    D_0c148624 = 0.0f;
    D_0c148628 = 0.0f;
    D_0c148618 = sx * cx * 0.5f;
    D_0c14861c = sy * cy * 0.5f;
    D_0c2b0930 = D_0c148618 * D_0c14862c;
    D_0c2b0934 = D_0c14861c * D_0c148630;
    if (D_0c2b0930 > D_0c2b0934) {
        D_0c148620 = D_0c2b0930;
    } else {
        D_0c148620 = D_0c2b0934;
    }
    m.m00 = sx;
    m.m01 = 0.0f;
    m.m02 = 0.0f;
    m.m03 = 0.0f;
    m.m10 = 0.0f;
    m.m11 = sy;
    m.m12 = 0.0f;
    m.m13 = 0.0f;
    m.m20 = 0.0f;
    m.m21 = 0.0f;
    m.m22 = (n + f) / (n - f);
    m.m23 = 1.0f;
    m.m30 = 0.0f;
    m.m31 = 0.0f;
    m.m32 = -(n * f * 2.0f) / (n - f);
    m.m33 = 0.0f;
    D_0c2b5060.f1c = n;
    D_0c2b5060.f20 = f;
    D_0c2b5060.f24 = 1.0f / n;
    D_0c2b05e8.f24 = n;
    D_0c2b05e8.f0c = -n;
    D_0c2b05e8.f28 = f;
    D_0c2b05e8.f20 = 1.0f / n;
    nlMultiMatrix((float *)&m);
    nl_set_cnv_proj_pers();
}

void nlProjectScreen(float *in, float *out)
{
    NLVEC4 v;
    float w;

    nlPushMatrix(D_0c2b0870);
    nlCalcPoint4(in, &v);
    w = 1.0f / v.w;
    v.x *= w;
    v.y *= w;
    ((NLVEC *)out)->x = (v.x + 1.0f) * D_0c14862c * 0.5f + D_0c148638;     /* x and y centre swapped in Crazy Taxi 1; fixed in 2 */
    ((NLVEC *)out)->y = (-v.y + 1.0f) * D_0c148630 * 0.5f + D_0c148634;
    nlPopMatrix(1);
}

void nlProjectScreen3D(float *in, float *out)
{
    nlPushMatrix(D_0c2b0830);
    nlCalcPoint(in, out);
    nlPopMatrix(1);
}

void nlMakeProjConvMat(float *m)
{
    m[0] = D_0c14862c * 0.5f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = -(D_0c148630 * 0.5f);
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = -0.5f;
    m[11] = 0.0f;
    m[12] = D_0c14862c * 0.5f + D_0c148634;
    m[13] = D_0c148630 * 0.5f + D_0c148638;
    m[14] = 0.5f;
    m[15] = 1.0f;
}

void nlSetWindowSize(float x, float y, float w, float h)
{
    float y2 = y;
    float h2 = h;

    if (D_0c2b0628.sa != 0 && D_0c2b0628.height * 2 <= 480) {
        y2 *= 2.0f;
        h2 *= 2.0f;
    }
    D_0c2b0940 = x;
    D_0c2b0944 = y;
    D_0c2b0938 = w;
    D_0c2b093c = h;
    D_0c148638 = y2;
    D_0c148630 = h2;
    if (D_0c2b0628.sa != 0) {
        D_0c148634 = x * 2.0f;
        D_0c14862c = w * 2.0f;
    } else {
        D_0c148634 = x;
        D_0c14862c = w;
    }
    D_0c2b0930 = D_0c148618 * D_0c14862c;
    D_0c2b0934 = D_0c14861c * D_0c148630;
    if (D_0c2b0930 > D_0c2b0934) {
        D_0c148620 = D_0c2b0930;
    } else {
        D_0c148620 = D_0c2b0934;
    }
    nlMakeProjConvMat(D_0c2b08b0);
    US_0c078b3a(x, y, w, h);
}

void US_0c078b3a(float x, float y, float w, float h)
{
    int x0 = (int)x;
    int y0 = (int)y;
    int x1 = (int)(x + w);
    int y1 = (int)(y + h);

    if (x0 < 0) x0 = 0; else if (x0 >= D_0c2b0628.width) x0 = D_0c2b0628.width;
    if (x1 < 0) x1 = 0; else if (x1 >= D_0c2b0628.width) x1 = D_0c2b0628.width;
    if (y0 < 0) y0 = 0; else if (y0 >= D_0c2b0628.height) y0 = D_0c2b0628.height;
    if (y1 < 0) y1 = 0; else if (y1 >= D_0c2b0628.height) y1 = D_0c2b0628.height;
    if (D_0c2ac254 == 4) {
        kmSetPixelClipping(x0, y0, x1, y1);
    } else {
        kmSetPixelClipping(x0, y0, x1 - 1, y1 - 1);
    }
}

void nlScreenPoint(float x, float y, float z, float *ox, float *oy, float *oz)
{
    NLVEC in;
    NLVEC4 v;
    float w;

    nlPushMatrix(D_0c2b08b0);
    nlMultiMatrix(D_0c2b0870);
    in.x = x;
    in.y = y;
    in.z = z;
    nlCalcPoint4(&in, &v);
    w = 1.0f / v.w;
    *ox = v.x * w;
    *oy = v.y * w;
    *oz = w;
    nlPopMatrix(1);
}

void nlChangeFastProjectMatrix(void)
{
    nlLoadMatrix(D_0c2b08b0);
    nlMultiMatrix(D_0c2b0870);
}

void nlFastScreenPoint(float *in, float *out)
{
    NLVEC4 v;
    float w;

    nlCalcPoint4(in, &v);
    w = 1.0f / v.w;
    out[0] = v.x * w;
    out[1] = v.y * w;
    out[2] = w;
}

void nlMakeFastModelProjectMatrix(void)
{
    US_0c078d50(D_0c2b06a0[0].cur, D_0c2b08b0);
}
