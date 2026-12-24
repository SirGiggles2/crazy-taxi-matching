/* @unit 0C0791D0-0C0795C0 +r32 -align16 +abs=_g_6ac4=0C14862C,_g_6ac8=0C148630,_g_cc80=0C2B05E8,_g_cca4=0C2B060C,_g_cf68=0C2B0930,_g_cf80=0C2B0948,_g_cull_range=0C148698,_g_d648=0C2B5088,_g_dbg_screen_x=0C148634,_g_dbg_screen_y=0C148638,_g_light_dir=0C148648,_g_light_half=0C148658,_g_light_view=0C148668,_g_light_work=0C2B05E8,_g_nl_vtxcol_draw_func=0C1486A0,_g_strip_slot=0C079658,_g_strip_slot_trnsl=0C0796C8,_nl_objasm_draw_obj_spd=0C0830C0,_nl_strip_far=0C081F40,_nl_strip_near=0C080E20 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_model_visible.c, adapted to the version used here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: nl_set_cull_range is inline assembly, copied instruction by instruction from our own listing of the game, with our own names. It is not from the source above. The one C version we tried gave other code. */
typedef struct { float x, y, z; } Vec3;
typedef struct { int a, b, c, d; } Quad;
typedef struct { float pad[9]; float near_z; float far_z; } ViewClip;
typedef struct { int type; int val; int pad[17]; int size; } Mesh;
extern Quad *D_0c2b615c;
extern Quad D_0c2ac260;
extern float g_d648;
extern void *g_cf80;
extern float g_cca4;
extern float g_cf68;
extern float g_dbg_screen_x;
extern float g_dbg_screen_y;
extern float g_6ac4;
extern float g_6ac8;
extern ViewClip g_cc80;
extern void nlObjPut_vtxcolbridge_spd_ofst_x(void);
extern int nl_objasm_draw_obj_spd(void);
extern void *g_nl_vtxcol_draw_func;
extern void nlPushMatrix(void *);
extern void nlMultiMatrixRevOrder8(void *);
extern void nlCalcPoint(const void *, Vec3 *);
extern void nlPopMatrix(int);

typedef struct { float x, y; } CullRange;
extern CullRange g_cull_range;
extern int g_strip_slot[2];
extern int g_strip_slot_trnsl[2];
extern void nl_strip_near(void);
extern void nl_strip_far(void);

/* Picks one of two strip routines and writes its address into two pointer tables that stand beside the code of nlobjput_sub
   and nlobjput_sub_trnsl. The address + 2 skips the first instruction of the routine. */
#pragma inline_asm(patch_strip_routines)
static void patch_strip_routines(float near_z, float far_z)
{
    MOV.L ?A_RANGE,R1
    FNEG FR4
    MOV #0,R0
    FMOV.S FR5,@(R0,R1)
    MOV #4,R0
    FMOV.S FR4,@(R0,R1)
    FLDI0 FR0
    FCMP/GT FR0,FR5
    FNEG FR4
    BF ?NEAR
    FCMP/GT FR4,FR0
    BT ?NEAR
    BRA ?FAR
    NOP
?NEAR:
    MOV.L ?A_SLOT,R0
    MOV.L ?A_NEAR,R1
    MOV.L ?A_NEAR2,R2
    MOV.L R1,@R0
    ADD #4,R0
    MOV.L R2,@R0
    MOV.L ?A_SLOT_T,R0
    MOV.L ?A_NEAR_T,R1
    MOV.L ?A_NEAR_T2,R2
    MOV.L R1,@R0
    ADD #4,R0
    RTS
    MOV.L R2,@R0
?FAR:
    MOV.L ?A_SLOT,R0
    MOV.L ?A_FAR,R1
    MOV.L R1,@R0
    ADD #4,R0
    MOV.L R1,@R0
    MOV.L ?A_SLOT_T,R0
    MOV.L ?A_FAR_T,R1
    MOV.L R1,@R0
    ADD #4,R0
    RTS
    MOV.L R1,@R0
    .ALIGN 4
?A_RANGE: .DATA.L _g_cull_range
?A_SLOT: .DATA.L _g_strip_slot
?A_SLOT_T: .DATA.L _g_strip_slot_trnsl
?A_NEAR: .DATA.L _nl_strip_near
?A_NEAR2: .DATA.L _nl_strip_near
?A_FAR: .DATA.L _nl_strip_far
?A_NEAR_T: .DATA.L _nl_strip_near + 2
?A_NEAR_T2: .DATA.L _nl_strip_near + 2
?A_FAR_T: .DATA.L _nl_strip_far + 2
}

void nl_set_cull_range(float near_z, float far_z)
{
    patch_strip_routines(near_z, far_z);
}

void nlObjPutSetVtxColorMode(int mode)
{
    if (mode == 0) g_nl_vtxcol_draw_func = 0;
    else if (mode == 1) g_nl_vtxcol_draw_func = (void *)((char *)nl_objasm_draw_obj_spd + 10); /* 0c0e94ca: the entry after ten bytes of lead-in */
    else if (mode == 2) g_nl_vtxcol_draw_func = (void *)nlObjPut_vtxcolbridge_spd_ofst_x;
}

void nlObjPutVtxBufScanInit(void)
{
    D_0c2ac260.a = D_0c2b615c->a;
    D_0c2ac260.b = D_0c2b615c->b;
    D_0c2ac260.c = D_0c2b615c->c;
    D_0c2ac260.d = D_0c2b615c->d;
}

void nlObjPutVtxBufScan(int *p0, int *p1, int *p2, int *p3)
{
    *p0 = D_0c2b615c->a - D_0c2ac260.a;
    *p1 = D_0c2b615c->b - D_0c2ac260.b;
    *p2 = D_0c2b615c->c - D_0c2ac260.c;
    *p3 = D_0c2b615c->d - D_0c2ac260.d;
}

int nlObjPutCheckSideCulling(void *obj)
{
    Vec3 pt;
    float r;
    float ky;
    float kz;

    r = *(float *)((char *)obj + 20) * g_d648;
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8(&g_cf80);
    nlCalcPoint((char *)obj + 8, &pt);
    nlPopMatrix(1);
    if (pt.x + r < g_cca4) return 0;
    pt.y -= g_dbg_screen_x * pt.x;
    ky = r * g_cf68;
    if (pt.y <= -ky) return 0;
    pt.z -= g_dbg_screen_y * pt.x;
    kz = r * g_cf68;
    if (pt.z <= -kz) return 0;
    if (g_6ac4 * pt.x + ky <= pt.y) return 0;
    if (g_6ac8 * pt.x + kz <= pt.z) return 0;
    return 1;
}

int nlObjPutCheckSideFarCulling(void *obj)
{
    Vec3 pt;
    register float k, x, z;
    float r;
    r = *(float *)((char *)obj + 20) * g_d648;
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8(&g_cf80);
    nlCalcPoint((char *)obj + 8, &pt);
    nlPopMatrix(1);
    x = pt.x;
    if (x + r < g_cc80.near_z) return 0;
    if (x - r > g_cc80.far_z) return 0;
    k = r * g_cf68;
    if (pt.y <= -k) return 0;
    z = pt.z;
    if (z <= -(r * g_cf68)) return 0;
    if (g_6ac4 * x + r * g_cf68 <= pt.y) return 0;
    if (g_6ac8 * x + r * g_cf68 <= z) return 0;
    return 1;
}

int nlObjPutGetNumOfVtx(int *p)
{
    int t;
    if (*p < 0 || p[6] == 0) return 0;
    p += 6;
    for (;;) {
        Mesh *q = (Mesh *)p;
        p = (int *)((char *)p + 80);
        p = (int *)((char *)p + q->size);
        t = *p;
        if (t == 0) break;
    }
    return p[1];
}

typedef struct { float x, y, z, w; } Vec4;
typedef struct { Vec4 light; Vec4 view; } LightWork;
extern Vec4 g_light_dir;
extern Vec4 g_light_half;
extern Vec4 g_light_view;
extern LightWork g_light_work;
extern void nlTransposeMatrix(void);
extern void nlMatrixMode(int);
extern void nlCalcVector(const Vec4 *, Vec4 *);
extern void nlScaleUnitVector(const Vec4 *, Vec4 *, float);

void nlInvLightVector(void)
{
    nlTransposeMatrix();
    nlCalcVector(&g_light_dir, &g_light_work.view);
    nlCalcVector(&g_light_half, &g_light_work.light);
    nlScaleUnitVector(&g_light_work.light, &g_light_work.light, 436.5f);
    nlTransposeMatrix();
}

void nlInvLightVectorUseViewMatrix(void)
{
    nlMatrixMode(2);
    nlTransposeMatrix();
    nlCalcVector(&g_light_view, &g_light_work.light);
    nlTransposeMatrix();
    nlMatrixMode(1);
    nlTransposeMatrix();
    nlCalcVector(&g_light_dir, &g_light_work.view);
    g_light_work.light.x += g_light_dir.x;
    g_light_work.light.y += g_light_dir.y;
    g_light_work.light.z += g_light_dir.z;
    nlCalcVector(&g_light_work.light, &g_light_work.light);
    nlScaleUnitVector(&g_light_work.light, &g_light_work.light, 436.5f);
    nlTransposeMatrix();
}
