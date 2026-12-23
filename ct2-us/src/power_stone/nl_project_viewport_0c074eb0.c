/* @unit 0C074EB0-0C0751D4 +r13 -align16 +abs=_g_6ac4=0C1454BC,_g_6ac8=0C1454C0,_g_cc80=0C2BDB10,_g_cf68=0C2BDE50,_g_nl_proj_abs_shift_x=0C1454B4,_g_nl_proj_abs_shift_y=0C1454B8,_g_nl_proj_half_scale_y=0C2BDE54,_g_nl_proj_max_scale=0C1454B0,_g_nl_proj_scale_x=0C1454A8,_g_nl_proj_scale_y=0C1454AC,_g_nl_screen_center_x=0C1454C4,_g_nl_screen_center_y=0C1454C8,_g_nl_view_proj_screen_matrix=0C2BDD90,_g_nl_view_screen_matrix=0C2BDD50 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_project_viewport.c, adapted to the version used here. Credit: FrescoFlacko. See ORIGIN.md. */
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
extern short g_nl_viewport_swap_flag;
extern int g_nl_display_format;
extern Matrix g_nl_proj_screen_matrix;
extern void kmSetPixelClipping(int left, int top, int right, int bottom);
extern void nlLoadMatrix(Matrix m);

/* Set the view window, rebuild the screen scale and clip to it. The clip
   rectangle's right and bottom edges are exclusive in display mode 4. */
