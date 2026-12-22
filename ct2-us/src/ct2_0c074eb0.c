/* Partial, not a build unit yet: 0C074EB0-0C075580, options -align16 +res00. */
/* Exact except nlPerspective_L_0c079730 (pointer registers and one merged tail). The last call must be a bra into the hand-written assembly that follows. */
typedef struct { float x, y, z; } NLVEC;
typedef struct { float x, y, z, w; } NLVEC4;
typedef struct { float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33; } NLMATRIX;
typedef struct { int w0; int w4; float *cur; } NLSTACK;                /* matrix stack: cur is the top matrix */
typedef struct { char p0[0x0C]; float f0c; char p10[0x10]; float f20; float f24; float f28; } NLVIEW;
typedef struct { char p0[0x1C]; float f1c; float f20; float f24; float scale; } NLDRAW;
typedef struct { int w0; short width; short height; short s8; short sa; } NLSCREEN;

extern float D_0c1454bc, D_0c1454c0, D_0c1454c4, D_0c1454c8, D_0c1454a8, D_0c1454ac, D_0c1454b0, D_0c1454b4, D_0c1454b8;
extern float D_0c2bde50, D_0c2bde54, D_0c2bde58, D_0c2bde5c, D_0c2bde60, D_0c2bde64;
extern float D_0c2bdd50[16], D_0c2bdd90[16], D_0c2bddd0[16];
extern NLVIEW D_0c2bdb10;
extern NLSCREEN D_0c2bdb4c;
extern NLSTACK D_0c2bdbc4[];
extern NLDRAW D_0c2c3000;
extern int D_0c2b9764, D_0c2b9780, D_0c145424;

float nlTan(int ang);
float FUN_0c070a10(int ang);                    /* nlCos */
int FUN_0c070890(float x);                      /* nlArcTan */
void nlPushMatrix(float *m);
void nlPopMatrix(int n);
void nlMultiMatrix(float *m);
void FUN_0c0721f0(void *in, NLVEC4 *out);       /* nlCalcPoint4 */
void FUN_0c072230(float *in, float *out);
void FUN_0c072b60(float *m);                    /* nlLoadMatrix */
void nl_set_cnv_proj_pers(void);
void kmSetPixelClipping(int x0, int y0, int x1, int y1);

void nlMakeProjConvMat(float *m);
void US_0c07528a(float x, float y, float w, float h);
void US_0c075580(float *a, float *b);           /* hand-written assembly right after this code: fschg pair loads, pref between ftrv */

#pragma inline(acot)
static int acot(float x)
{
    return FUN_0c070890(1.0f / x);
}

void nlPerspective_L_0c079730(int ang, float aspect, float n, float f)
{
    NLMATRIX m;
    float sx, sy, cx, cy;

    sx = 1.0f / nlTan(ang >> 1);
    if (D_0c1454b4 != 0.0f) {
        cx = 1.0f / FUN_0c070a10(FUN_0c070890(nlTan(ang >> 1) * (D_0c1454b4 + 1.0f)));
    } else {
        cx = 1.0f / FUN_0c070a10(ang >> 1);
    }
    sy = aspect * sx;
    if (D_0c1454b8 != 0.0f) {
        ang = FUN_0c070890(1.0f / sy);
        cy = 1.0f / FUN_0c070a10(FUN_0c070890(nlTan(ang) * (D_0c1454b8 + 1.0f)));
    } else {
        cy = 1.0f / FUN_0c070a10(acot(sy));
    }
    D_0c1454b4 = 0.0f;
    D_0c1454b8 = 0.0f;
    D_0c1454a8 = sx * cx * 0.5f;
    D_0c1454ac = sy * cy * 0.5f;
    D_0c2bde50 = D_0c1454a8 * D_0c1454bc;
    D_0c2bde54 = D_0c1454ac * D_0c1454c0;
    if (D_0c2bde50 > D_0c2bde54) {
        D_0c1454b0 = D_0c2bde50;
    } else {
        D_0c1454b0 = D_0c2bde54;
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
    D_0c2c3000.f1c = n;
    D_0c2c3000.f20 = f;
    D_0c2c3000.f24 = 1.0f / n;
    D_0c2bdb10.f24 = n;
    D_0c2bdb10.f0c = -n;
    D_0c2bdb10.f28 = f;
    D_0c2bdb10.f20 = 1.0f / n;
    nlMultiMatrix((float *)&m);
    nl_set_cnv_proj_pers();
}

void nlProjectScreen(float *in, float *out)
{
    NLVEC4 v;
    float w;

    nlPushMatrix(D_0c2bdd90);
    FUN_0c0721f0(in, &v);
    w = 1.0f / v.w;
    v.x *= w;
    v.y *= w;
    ((NLVEC *)out)->x = (v.x + 1.0f) * D_0c1454bc * 0.5f + D_0c1454c4;
    ((NLVEC *)out)->y = (-v.y + 1.0f) * D_0c1454c0 * 0.5f + D_0c1454c8;
    nlPopMatrix(1);
}

void nlProjectScreen3D(float *in, float *out)
{
    nlPushMatrix(D_0c2bdd50);
    FUN_0c072230(in, out);
    nlPopMatrix(1);
}

void nlMakeProjConvMat(float *m)
{
    m[0] = D_0c1454bc * 0.5f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = -(D_0c1454c0 * 0.5f);
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = -0.5f;
    m[11] = 0.0f;
    m[12] = D_0c1454bc * 0.5f + D_0c1454c4;
    m[13] = D_0c1454c0 * 0.5f + D_0c1454c8;
    m[14] = 0.5f;
    m[15] = 1.0f;
}

void nlSetWindowSize(float x, float y, float w, float h)
{
    float y2 = y;
    float h2 = h;

    if (D_0c2bdb4c.sa != 0 && D_0c2bdb4c.height * 2 <= 480) {
        y2 *= 2.0f;
        h2 *= 2.0f;
    }
    D_0c2bde60 = x;
    D_0c2bde64 = y;
    D_0c2bde58 = w;
    D_0c2bde5c = h;
    D_0c1454c8 = y2;
    D_0c1454c0 = h2;
    if (D_0c2bdb4c.sa != 0) {
        D_0c1454c4 = x * 2.0f;
        D_0c1454bc = w * 2.0f;
    } else {
        D_0c1454c4 = x;
        D_0c1454bc = w;
    }
    D_0c2bde50 = D_0c1454a8 * D_0c1454bc;
    D_0c2bde54 = D_0c1454ac * D_0c1454c0;
    if (D_0c2bde50 > D_0c2bde54) {
        D_0c1454b0 = D_0c2bde50;
    } else {
        D_0c1454b0 = D_0c2bde54;
    }
    nlMakeProjConvMat(D_0c2bddd0);
    US_0c07528a(x, y, w, h);
}

void US_0c07528a(float x, float y, float w, float h)
{
    int x0 = (int)x;
    int y0 = (int)y;
    int x1 = (int)(x + w);
    int y1 = (int)(y + h);
    float s;

    if (x0 < 0) x0 = 0; else if (x0 >= D_0c2bdb4c.width) x0 = D_0c2bdb4c.width;
    if (x1 < 0) x1 = 0; else if (x1 >= D_0c2bdb4c.width) x1 = D_0c2bdb4c.width;
    if (y0 < 0) y0 = 0; else if (y0 >= D_0c2bdb4c.height) y0 = D_0c2bdb4c.height;
    if (y1 < 0) y1 = 0; else if (y1 >= D_0c2bdb4c.height) y1 = D_0c2bdb4c.height;
    s = 1.0f;
    if (D_0c2b9764 == 1) {
        switch (D_0c145424) {
        case 0: s = 1.033f; break;
        case 1: s = 1.066f; break;
        case 2: s = 1.1f; break;
        case 3: s = 1.133f; break;
        case 4: s = 1.166f; break;
        }
        if (D_0c2b9780 == 4) {
            kmSetPixelClipping(x0, (int)((float)y0 * s), x1, (int)((float)y1 * s));
        } else {
            kmSetPixelClipping(x0, (int)((float)y0 * s), x1 - 1, (int)((float)(y1 - 1) * s));
        }
    } else {
        if (D_0c2b9780 == 4) {
            kmSetPixelClipping(x0, y0, x1, y1);
        } else {
            kmSetPixelClipping(x0, y0, x1 - 1, y1 - 1);
        }
    }
}

void nlScreenPoint(float x, float y, float z, float *ox, float *oy, float *oz)
{
    NLVEC in;
    NLVEC4 v;
    float w;

    nlPushMatrix(D_0c2bddd0);
    nlMultiMatrix(D_0c2bdd90);
    in.x = x;
    in.y = y;
    in.z = z;
    FUN_0c0721f0(&in, &v);
    w = 1.0f / v.w;
    *ox = v.x * w;
    *oy = v.y * w;
    *oz = w;
    nlPopMatrix(1);
}

void FUN_0c074dc0(void)
{
    FUN_0c072b60(D_0c2bddd0);
    nlMultiMatrix(D_0c2bdd90);
}

void nlFastScreenPoint(float *in, float *out)
{
    NLVEC4 v;
    float w;

    FUN_0c0721f0(in, &v);
    w = 1.0f / v.w;
    out[0] = v.x * w;
    out[1] = v.y * w;
    out[2] = w;
}

void FUN_0c074e20(void)
{
    US_0c075580(D_0c2bdbc4[0].cur, D_0c2bddd0);
}
