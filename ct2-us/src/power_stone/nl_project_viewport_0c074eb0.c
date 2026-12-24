/* @unit 0C074EB0-0C0755E8 +r13 -align16 +res00 +abs=_g_6ac4=0C1454BC,_g_6ac8=0C1454C0,_g_cc80=0C2BDB10,_g_cf68=0C2BDE50,_g_nl_display_format=0C2B9780,_g_nl_pal_ext=0C145424,_g_nl_proj_abs_shift_x=0C1454B4,_g_nl_proj_abs_shift_y=0C1454B8,_g_nl_proj_half_scale_y=0C2BDE54,_g_nl_proj_max_scale=0C1454B0,_g_nl_proj_scale_x=0C1454A8,_g_nl_proj_scale_y=0C1454AC,_g_nl_scale_mode=0C2B9764,_g_nl_screen=0C2BDB4C,_g_nl_screen_center_x=0C1454C4,_g_nl_screen_center_y=0C1454C8,_g_nl_screen_h=0C2BDB52,_g_nl_screen_w=0C2BDB50,_g_nl_view_proj_screen_matrix=0C2BDD90,_g_nl_view_screen_matrix=0C2BDD50,_g_nl_viewport_h=0C2BDE5C,_g_nl_viewport_w=0C2BDE58,_g_nl_viewport_x=0C2BDE60,_g_nl_viewport_y=0C2BDE64 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_project_viewport.c, adapted to the version used here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
typedef struct { float x, y; } Vec2;
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct { float m[4][4]; } Matrix44;
typedef float Matrix[4][4];

typedef struct {
    float v;
} F1;

typedef struct {
    unsigned int pad[7];
    float near_z;
    float far_z;
    float inv_near;
} RenderViewState;

typedef struct {
    unsigned int pad0[3];
    float neg_near;
    unsigned int pad1[4];
    float inv_near;
    float near_z;
    float far_z;
} RenderSharedScratch;

extern float g_nl_proj_scale_x;
extern float g_nl_proj_scale_y;
extern float g_nl_proj_max_scale;
extern float g_nl_proj_abs_shift_x;
extern float g_nl_proj_abs_shift_y;
extern F1 g_6ac4;
extern F1 g_6ac8;
extern float g_nl_screen_center_y;
extern float g_nl_screen_center_x;
extern float g_cf68;
extern float g_nl_proj_half_scale_y;
extern RenderViewState D_0c2c3000;
extern RenderSharedScratch g_cc80;
extern Matrix g_nl_view_proj_screen_matrix;
extern Matrix g_nl_view_screen_matrix;

typedef struct {
    short pad[3];
    short height;
    short pad2;
    short double_width;
} NlScreenInfo;

extern NlScreenInfo g_nl_screen;
extern short g_nl_screen_w;
extern short g_nl_screen_h;
extern int g_nl_scale_mode;
extern int g_nl_pal_ext;

extern float nlTan(int);
extern float FUN_0c070a10(int);
extern int FUN_0c070890(float);
extern void nlMultiMatrix(const Matrix44 *m);
extern void nlPushMatrix(Matrix m);
extern void nlPopMatrix(int n);
extern void nl_set_cnv_proj_pers(void);
extern void FUN_0c0721f0(Vec3 *in, Vec4 *out);
extern void FUN_0c072230(Vec3 *in, Vec3 *out);

void nlPerspective_L_0c079730(int angle, float aspect, float near_z, float far_z)
{
    Matrix44 m;
    float cot, y, sx, sy;
    int a;

    cot = 1.0f / nlTan(angle >> 1);
    if (g_nl_proj_abs_shift_x != 0.0f) {
        a = FUN_0c070890(nlTan(angle >> 1) * (g_nl_proj_abs_shift_x + 1.0f));
        sx = 1.0f / FUN_0c070a10(a);
    } else {
        sx = 1.0f / FUN_0c070a10(angle >> 1);
    }
    if ((y = aspect * cot, g_nl_proj_abs_shift_y != 0.0f)) {
        angle = FUN_0c070890(1.0f / y);
        a = FUN_0c070890(nlTan(angle) * (g_nl_proj_abs_shift_y + 1.0f));
        sy = 1.0f / FUN_0c070a10(a);
    } else {
        sy = 1.0f / FUN_0c070a10(FUN_0c070890(1.0f / y));
    }
    g_nl_proj_abs_shift_x = 0.0f;
    g_nl_proj_abs_shift_y = 0.0f;
    g_nl_proj_scale_x = cot * sx * 0.5f;
    g_nl_proj_scale_y = y * sy * 0.5f;
    g_cf68 = g_6ac4.v * g_nl_proj_scale_x;
    g_nl_proj_half_scale_y = g_6ac8.v * g_nl_proj_scale_y;
    if (g_cf68 > g_nl_proj_half_scale_y) {
        g_nl_proj_max_scale = g_cf68;
    } else {
        g_nl_proj_max_scale = g_nl_proj_half_scale_y;
    }
    m.m[0][0] = cot;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = y;
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f;
    m.m[2][1] = 0.0f;
    m.m[2][2] = (near_z + far_z) / (near_z - far_z);
    m.m[2][3] = 1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = -(near_z * far_z * 2.0f) / (near_z - far_z);
    m.m[3][3] = 0.0f;
    D_0c2c3000.near_z = near_z;
    D_0c2c3000.far_z = far_z;
    D_0c2c3000.inv_near = 1.0f / near_z;
    g_cc80.near_z = near_z;
    g_cc80.neg_near = -near_z;
    g_cc80.far_z = far_z;
    g_cc80.inv_near = 1.0f / near_z;
    nlMultiMatrix(&m);
    nl_set_cnv_proj_pers();
}

void nlProjectScreen(Vec3 *in, Vec2 *screen)
{
    Vec4 out;
    float inv;

    nlPushMatrix(g_nl_view_proj_screen_matrix);
    FUN_0c0721f0(in, &out);
    inv = 1.0f / out.w;
    out.x = out.x * inv;
    out.y = out.y * inv;
    screen->x = g_nl_screen_center_x + 0.5f * ((out.x + 1.0f) * g_6ac4.v);
    screen->y = g_nl_screen_center_y + 0.5f * ((-out.y + 1.0f) * g_6ac8.v);
    nlPopMatrix(1);
}

void nlProjectScreen3D(Vec3 *in, Vec3 *out)
{
    nlPushMatrix(g_nl_view_screen_matrix);
    FUN_0c072230(in, out);
    nlPopMatrix(1);
}

void nlMakeProjConvMat(float *m)
{
    m[0] = g_6ac4.v * 0.5f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = -(g_6ac8.v * 0.5f);
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = -0.5f;
    m[11] = 0.0f;
    m[12] = g_nl_screen_center_x + 0.5f * g_6ac4.v;
    m[13] = g_nl_screen_center_y + 0.5f * g_6ac8.v;
    m[14] = 0.5f;
    m[15] = 1.0f;
}

extern float g_nl_viewport_w;
extern float g_nl_viewport_h;
extern float g_nl_viewport_x;
extern float g_nl_viewport_y;
extern int g_nl_display_format;
extern Matrix D_0c2bddd0;
extern void kmSetPixelClipping(int left, int top, int right, int bottom);
extern void FUN_0c072b60(Matrix m);

/* Set the view window, rebuild the screen scale and clip to it. The clip
   rectangle's right and bottom edges are exclusive in display mode 4. */
void US_0c07528a(float x, float y, float width, float height);

void nlSetWindowSize(float x, float y, float width, float height)
{
    float cy = y;
    float ch = height;

    if (g_nl_screen.double_width && g_nl_screen.height * 2 <= 480) {
        cy *= 2.0f;
        ch *= 2.0f;
    }
    g_nl_viewport_x = x;
    g_nl_viewport_y = y;
    g_nl_viewport_w = width;
    g_nl_viewport_h = height;
    g_nl_screen_center_y = cy;
    g_6ac8.v = ch;
    if (g_nl_screen.double_width) {
        g_nl_screen_center_x = x * 2.0f;
        g_6ac4.v = width * 2.0f;
    } else {
        g_nl_screen_center_x = x;
        g_6ac4.v = width;
    }
    g_cf68 = g_6ac4.v * g_nl_proj_scale_x;
    g_nl_proj_half_scale_y = g_6ac8.v * g_nl_proj_scale_y;
    if (g_cf68 > g_nl_proj_half_scale_y) {
        g_nl_proj_max_scale = g_cf68;
    } else {
        g_nl_proj_max_scale = g_nl_proj_half_scale_y;
    }
    nlMakeProjConvMat(&D_0c2bddd0[0][0]);
    US_0c07528a(x, y, width, height);
}

void US_0c07528a(float x, float y, float width, float height)
{
    int x0 = (int)x;
    int y0 = (int)y;
    int x1 = (int)(x + width);
    int y1 = (int)(y + height);
    float scale;

    if (x0 < 0)
        x0 = 0;
    else if (x0 >= g_nl_screen_w)
        x0 = g_nl_screen_w;
    if (x1 < 0)
        x1 = 0;
    else if (x1 >= g_nl_screen_w)
        x1 = g_nl_screen_w;
    if (y0 < 0)
        y0 = 0;
    else if (y0 >= g_nl_screen_h)
        y0 = g_nl_screen_h;
    if (y1 < 0)
        y1 = 0;
    else if (y1 >= g_nl_screen_h)
        y1 = g_nl_screen_h;
    scale = 1.0f;
    if (g_nl_scale_mode == 1) {
        switch (g_nl_pal_ext) {
        case 0:
            scale = 1.03299999f;
            break;
        case 1:
            scale = 1.06599998f;
            break;
        case 2:
            scale = 1.10000002f;
            break;
        case 3:
            scale = 1.13300002f;
            break;
        case 4:
            scale = 1.16600001f;
            break;
        }
        if (g_nl_display_format == 4) {
            kmSetPixelClipping(x0, (int)(y0 * scale), x1, (int)(y1 * scale));
        } else {
            kmSetPixelClipping(x0, (int)(y0 * scale), x1 - 1, (int)((y1 - 1) * scale));
        }
    } else if (g_nl_display_format == 4) {
        kmSetPixelClipping(x0, y0, x1, y1);
    } else {
        kmSetPixelClipping(x0, y0, x1 - 1, y1 - 1);
    }
}

void nlScreenPoint(float x, float y, float z, float *sx, float *sy, float *depth)
{
    Vec3 v;
    Vec4 out;
    float inv;

    nlPushMatrix(D_0c2bddd0);
    nlMultiMatrix((const Matrix44 *)g_nl_view_proj_screen_matrix);
    v.x = x;
    v.y = y;
    v.z = z;
    FUN_0c0721f0(&v, &out);
    inv = 1.0f / out.w;
    *sx = out.x * inv;
    *sy = out.y * inv;
    *depth = inv;
    nlPopMatrix(1);
}

void FUN_0c074dc0(void)
{
    FUN_0c072b60(D_0c2bddd0);
    nlMultiMatrix((const Matrix44 *)g_nl_view_proj_screen_matrix);
}

void nlFastScreenPoint(Vec3 *in, float *screen)
{
    Vec4 out;
    float inv;

    FUN_0c0721f0(in, &out);
    inv = 1.0f / out.w;
    screen[0] = out.x * inv;
    screen[1] = out.y * inv;
    screen[2] = inv;
}

/* A matrix stack: depth, capacity, base and the current matrix. */
typedef struct {
    unsigned int reserved[2];
    Matrix *matrix;
} MatrixSetup;
extern MatrixSetup D_0c2bdbc4[];

/* All three pieces share the incoming bank and the live R5 cursor. */
#pragma inline_asm(matrix_load_paired_columns)
static void matrix_load_paired_columns(const Matrix *matrix, Matrix work)
{
    FMOV.S FR15,@-R15
    FMOV.S FR14,@-R15
    FMOV.S FR13,@-R15
    FMOV.S FR12,@-R15
    FSCHG
    FMOV @R4+,DR0
    FMOV @R4+,DR2
    FMOV @R4+,DR4
    FMOV @R4+,DR6
    FMOV @R4+,DR8
    FMOV @R4+,DR10
    FMOV @R4+,DR12
    FMOV @R4+,DR14
    FSCHG
    FRCHG
    MOV R5,R4
}

#pragma inline_asm(matrix_load_work_columns)
static void matrix_load_work_columns(void)
{
    PREF @R4
    FTRV XMTRX,FV0
    ADD #32,R4
    FTRV XMTRX,FV4
    FTRV XMTRX,FV8
    FTRV XMTRX,FV12
    PREF @R4
    FRCHG
    FMOV.S @R5+,FR0
    FMOV.S @R5+,FR1
    FMOV.S @R5+,FR2
    FMOV.S @R5+,FR3
    FMOV.S @R5+,FR4
    FMOV.S @R5+,FR5
    FMOV.S @R5+,FR6
    FMOV.S @R5+,FR7
}

#pragma inline_asm(matrix_finish_work_product)
static void matrix_finish_work_product(void)
{
    FMOV.S @R5+,FR8
    FMOV.S @R5+,FR9
    FMOV.S @R5+,FR10
    FMOV.S @R5+,FR11
    FMOV.S @R5+,FR12
    FMOV.S @R5+,FR13
    FMOV.S @R5+,FR14
    FMOV.S @R5+,FR15
    FRCHG
    FTRV XMTRX,FV0
    FTRV XMTRX,FV4
    FTRV XMTRX,FV8
    FTRV XMTRX,FV12
    FRCHG
    FMOV.S @R15+,FR12
    FMOV.S @R15+,FR13
    FMOV.S @R15+,FR14
    FMOV.S @R15+,FR15
}

void nl_matrix_product(const Matrix *matrix, Matrix work);

void FUN_0c074e20(void)
{
    nl_matrix_product(D_0c2bdbc4[0].matrix, D_0c2bddd0);
}

void nl_matrix_product(const Matrix *matrix, Matrix work)
{
    matrix_load_paired_columns(matrix, work);
    matrix_load_work_columns();
    matrix_finish_work_product();
}
