/* PARTIAL, not linked. To score or link it, make line 1 exactly:  @unit 0C0745B0-0C074EA4 -align16  (in a comment) */
/* Crazy Taxi 2 US 0C0745B0-0C074EA4: nl projection setup (frustum, perspective, combined matrices)
   Not linked yet: nlPerspective, nlPerspectiveX and nlPerspective_L still differ in register choice. */

typedef struct { float m[4][4]; } MTX;

/* a matrix stack: cur is the top matrix */
typedef struct { int size; MTX *base; MTX *cur; } MSTACK;

typedef struct { float x, y, z, w; } PLANE;

typedef struct {
    int pad[7];
    float n;                    /* 1C near */
    float f;                    /* 20 far */
    float inv_n;                /* 24 1 / near */
} KMVIEW;

typedef struct {
    int pad0[3];
    float neg_n;                /* 0C */
    int pad1[4];
    float inv_n;                /* 20 */
    float n;                    /* 24 */
    float f;                    /* 28 */
} NLVIEW;

extern MSTACK D_0c2bdbc4[];       /* projection stack */
extern MSTACK D_0c2bdbb8[];       /* view stack */
extern MTX D_0c2bdd90;
extern MTX D_0c2bdd50;
extern KMVIEW D_0c2c3000;
extern NLVIEW D_0c2bdb10;
extern PLANE D_0c2bde10[4];     /* view volume side planes */
extern float D_0c1454c0, D_0c1454bc, D_0c1454b8, D_0c1454b4, D_0c1454b0, D_0c1454ac, D_0c1454a8;
extern float D_0c2bde50, D_0c2bde54;

extern float _builtin_fabsf(float x);
extern float nlTan(int ang);
extern float nlSin(int ang);
extern int FUN_0c070890(float x);       /* arc tangent */
extern float FUN_0c070a10(int ang);     /* cosine */
extern void nlPushMatrix(MTX *m);
extern void nlPopMatrix(int n);
extern void nlMultiMatrix(MTX *m);
extern void FUN_0c073a30(float x, float y, float z);   /* translate */
extern void nlGetMatrix(MTX *m);
extern void nlGetMatrix8(MTX *m);
extern void FUN_0c072fe0(void);
extern void nl_set_cnv_proj_pers(void);

void US_0c0745b0(float l, float r, float b, float t, float n, float f)
{
    MTX m;

    m.m[0][0] = n * 2.0f / (r - l);
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = n * 2.0f / (t - b);
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = (l + r) / (r - l);
    m.m[2][1] = (b + t) / (t - b);
    m.m[2][2] = (-n - f) / (f - n);
    m.m[2][3] = -1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = -(n * f * 2.0f) / (f - n);
    m.m[3][3] = 0.0f;
    D_0c2c3000.n = n;
    D_0c2c3000.f = f;
    D_0c2c3000.inv_n = 1.0f / n;
    D_0c2bdb10.n = n;
    D_0c2bdb10.neg_n = -n;
    D_0c2bdb10.f = f;
    D_0c2bdb10.inv_n = 1.0f / n;
    nlMultiMatrix(&m);
    nl_set_cnv_proj_pers();
}

void nlFrustum_L(float l, float r, float b, float t, float n, float f)
{
    MTX m;

    m.m[0][0] = n * 2.0f / (r - l);
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = n * 2.0f / (t - b);
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = (l + r) / (r - l);
    m.m[2][1] = (b + t) / (t - b);
    m.m[2][2] = (-n - f) / (f - n);
    m.m[2][3] = 1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = n * f * 2.0f / (f - n);
    m.m[3][3] = 0.0f;
    D_0c2c3000.n = n;
    D_0c2c3000.f = f;
    D_0c2c3000.inv_n = 1.0f / n;
    D_0c2bdb10.n = n;
    D_0c2bdb10.neg_n = -n;
    D_0c2bdb10.f = f;
    D_0c2bdb10.inv_n = 1.0f / n;
    nlMultiMatrix(&m);
    nl_set_cnv_proj_pers();
}

void FUN_0c074020(void)
{
    nlPushMatrix(D_0c2bdbc4[0].cur);
    FUN_0c072fe0();
    nlGetMatrix8(&D_0c2bdd90);
    nlPopMatrix(1);
}

void nlMakeModelViewProjectMatrix(void)
{
    nlPushMatrix(D_0c2bdbc4[0].cur);
    nlMultiMatrix(D_0c2bdbb8[0].cur);
    FUN_0c072fe0();
    nlGetMatrix8(&D_0c2bdd90);
    nlPopMatrix(1);
}

void FUN_0c074070(void)
{
    nlPushMatrix(D_0c2bdbb8[0].cur);
    FUN_0c072fe0();
    nlGetMatrix(&D_0c2bdd50);
    nlPopMatrix(1);
}

void US_0c074790(float x, float y)
{
    D_0c1454b4 = _builtin_fabsf(x);
    D_0c1454b8 = _builtin_fabsf(y);
    FUN_0c073a30(x, y, 0.0f);
}

void nlPerspective(int ang, float aspect, float n, float f)
{
    MTX m;
    int i;
    float t, ys, cx, cy, fov;

    t = nlTan(ang >> 1);
    ys = 1.0f / t;
    if (D_0c1454b4 != 0.0f) {
        i = FUN_0c070890(aspect / ys);
        cx = 1.0f / FUN_0c070a10(FUN_0c070890(nlTan(i) * (D_0c1454b4 + 1.0f)));
    } else {
        cx = 1.0f / FUN_0c070a10(FUN_0c070890(aspect / ys));
    }
    if (D_0c1454b8 != 0.0f)
        i = FUN_0c070890(nlTan(ang >> 1) * (D_0c1454b8 + 1.0f));
    else
        i = ang >> 1;
    cy = 1.0f / FUN_0c070a10(i);
    D_0c1454b4 = 0.0f;
    D_0c1454b8 = 0.0f;
    D_0c1454a8 = ys / aspect * cx * 0.5f;
    D_0c1454ac = ys * cy * 0.5f;
    D_0c2bde50 = D_0c1454a8 * D_0c1454bc;
    D_0c2bde54 = D_0c1454ac * D_0c1454c0;
    if (D_0c2bde50 > D_0c2bde54)
        D_0c1454b0 = D_0c2bde50;
    else
        D_0c1454b0 = D_0c2bde54;
    fov = (float)FUN_0c070890(nlTan(ang >> 1) * aspect);
    D_0c2bde10[0].y = D_0c2bde10[1].y = 0.0f;
    D_0c2bde10[2].x = D_0c2bde10[3].x = 0.0f;
    D_0c2bde10[1].x = -(D_0c2bde10[0].x = FUN_0c070a10((int)fov));
    D_0c2bde10[0].z = D_0c2bde10[1].z = nlSin((int)fov);
    D_0c2bde10[3].y = -(D_0c2bde10[2].y = FUN_0c070a10(ang >> 1));
    D_0c2bde10[2].z = D_0c2bde10[3].z = nlSin(ang >> 1);
    D_0c2bde10[0].w = D_0c2bde10[1].w = 0.0f;
    D_0c2bde10[2].w = D_0c2bde10[3].w = 0.0f;
    m.m[0][0] = ys / aspect;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = ys;
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f;
    m.m[2][1] = 0.0f;
    m.m[2][2] = (n + f) / (n - f);
    m.m[2][3] = -1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = n * f * 2.0f / (n - f);
    m.m[3][3] = 0.0f;
    D_0c2c3000.n = n;
    D_0c2c3000.f = f;
    D_0c2c3000.inv_n = 1.0f / n;
    D_0c2bdb10.n = n;
    D_0c2bdb10.neg_n = -n;
    D_0c2bdb10.f = f;
    D_0c2bdb10.inv_n = 1.0f / n;
    nlMultiMatrix(&m);
    nl_set_cnv_proj_pers();
}

void nlPerspectiveX(int ang, float aspect, float n, float f)
{
    MTX m;
    int i;
    float xs, cx, cy, fov;

    xs = 1.0f / nlTan(ang >> 1);
    if (D_0c1454b4 != 0.0f)
        cx = 1.0f / FUN_0c070a10(FUN_0c070890(nlTan(ang >> 1) * (D_0c1454b4 + 1.0f)));
    else
        cx = 1.0f / FUN_0c070a10(ang >> 1);
    if (D_0c1454b8 != 0.0f) {
        i = FUN_0c070890(1.0f / (aspect * xs));
        i = FUN_0c070890(nlTan(i) * (D_0c1454b8 + 1.0f));
    } else {
        i = FUN_0c070890(1.0f / (aspect * xs));
    }
    cy = FUN_0c070a10(i);
    cy = 1.0f / cy;
    D_0c1454b4 = 0.0f;
    D_0c1454b8 = 0.0f;
    D_0c1454a8 = xs * cx * 0.5f;
    D_0c1454ac = aspect * xs * cy * 0.5f;
    D_0c2bde50 = D_0c1454a8 * D_0c1454bc;
    D_0c2bde54 = D_0c1454ac * D_0c1454c0;
    if (D_0c2bde50 > D_0c2bde54)
        D_0c1454b0 = D_0c2bde50;
    else
        D_0c1454b0 = D_0c2bde54;
    fov = (float)FUN_0c070890(nlTan(ang >> 1) / aspect);
    D_0c2bde10[0].y = D_0c2bde10[1].y = 0.0f;
    D_0c2bde10[2].x = D_0c2bde10[3].x = 0.0f;
    D_0c2bde10[1].x = -(D_0c2bde10[0].x = FUN_0c070a10(ang >> 1));
    D_0c2bde10[0].z = D_0c2bde10[1].z = nlSin(ang >> 1);
    D_0c2bde10[3].y = -(D_0c2bde10[2].y = FUN_0c070a10((int)fov));
    D_0c2bde10[2].z = D_0c2bde10[3].z = nlSin((int)fov);
    D_0c2bde10[0].w = D_0c2bde10[1].w = 0.0f;
    D_0c2bde10[2].w = D_0c2bde10[3].w = 0.0f;
    m.m[0][0] = xs;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = aspect * xs;
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f;
    m.m[2][1] = 0.0f;
    m.m[2][2] = (n + f) / (n - f);
    m.m[2][3] = -1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = n * f * 2.0f / (n - f);
    m.m[3][3] = 0.0f;
    D_0c2c3000.n = n;
    D_0c2c3000.f = f;
    D_0c2c3000.inv_n = 1.0f / n;
    D_0c2bdb10.n = n;
    D_0c2bdb10.neg_n = -n;
    D_0c2bdb10.f = f;
    D_0c2bdb10.inv_n = 1.0f / n;
    nlMultiMatrix(&m);
    nl_set_cnv_proj_pers();
}
void nlPerspective_L(int ang, float aspect, float n, float f)
{
    MTX m;
    int i;
    float ys, cx, cy;

    ys = 1.0f / nlTan(ang >> 1);
    if (D_0c1454b4 != 0.0f) {
        i = FUN_0c070890(aspect / ys);
        cx = 1.0f / FUN_0c070a10(FUN_0c070890(nlTan(i) * (D_0c1454b4 + 1.0f)));
    } else {
        cx = 1.0f / FUN_0c070a10(FUN_0c070890(aspect / ys));
    }
    if (D_0c1454b8 != 0.0f)
        i = FUN_0c070890(nlTan(ang >> 1) * (D_0c1454b8 + 1.0f));
    else
        i = ang >> 1;
    cy = FUN_0c070a10(i);
    cy = 1.0f / cy;
    D_0c1454b4 = 0.0f;
    D_0c1454b8 = 0.0f;
    D_0c1454a8 = ys / aspect * cx * 0.5f;
    D_0c1454ac = ys * cy * 0.5f;
    D_0c2bde50 = D_0c1454bc * D_0c1454a8;
    D_0c2bde54 = D_0c1454c0 * D_0c1454ac;
    if (D_0c2bde50 > D_0c2bde54)
        D_0c1454b0 = D_0c2bde50;
    else
        D_0c1454b0 = D_0c2bde54;
    m.m[0][0] = ys / aspect;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = ys;
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f;
    m.m[2][1] = 0.0f;
    m.m[2][2] = (n + f) / (n - f);
    m.m[2][3] = 1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = -(n * f * 2.0f) / (n - f);
    m.m[3][3] = 0.0f;
    D_0c2c3000.n = n;
    D_0c2c3000.f = f;
    D_0c2c3000.inv_n = 1.0f / n;
    D_0c2bdb10.n = n;
    D_0c2bdb10.neg_n = -n;
    D_0c2bdb10.f = f;
    D_0c2bdb10.inv_n = 1.0f / n;
    nlMultiMatrix(&m);
    nl_set_cnv_proj_pers();
}
