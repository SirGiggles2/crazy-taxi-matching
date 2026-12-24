/* @unit 0C0769A0-0C076D90 +r32 -align16 +res00 +abs=_g_6ac4=0C1454BC,_g_6ac8=0C1454C0,_g_cc80=0C2BDB10,_g_cca4=0C2BDB34,_g_cf68=0C2BDE50,_g_cf80=0C2BDE68,_g_cull_range=0C145600,_g_d648=0C2C3028,_g_dbg_screen_x=0C1454C4,_g_dbg_screen_y=0C1454C8,_g_kamui_list_write_ptrs=0C2CEE9C,_g_light_dir=0C1455B0,_g_light_half=0C1455C0,_g_light_view=0C1455D0,_g_light_work=0C2BDB10,_g_nl_list_counter_snapshot=0C2B978C,_g_nl_vtxcol_draw_func=0C145608,_g_strip_slot=0C076E28,_g_strip_slot_trnsl=0C076E98,_nl_objasm_draw_obj_spd=0C0830E0,_nl_objasm_draw_obj_spd_ofst=0C083C8A,_nl_strip_far=0C081F70,_nl_strip_near=0C080E80 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_model_visible.c, adapted to the version used here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: nl_set_cull_range is inline assembly, copied instruction by instruction from our own listing of the game, with our own names. It is not from the source above. The one C version we tried gave other code. */
typedef struct { float x, y, z; } Vec3;
typedef struct { int a, b, c, d; } Quad;
typedef struct { float pad[9]; float near_z; float far_z; } ViewClip;
typedef struct { int type; int val; int pad[17]; int size; } Mesh;
extern Quad *g_kamui_list_write_ptrs;
extern Quad g_nl_list_counter_snapshot;
extern float g_d648;
extern void *g_cf80;
extern float g_cca4;
extern float g_cf68;
extern float g_dbg_screen_x;
extern float g_dbg_screen_y;
extern float g_6ac4;
extern float g_6ac8;
extern ViewClip g_cc80;
extern void nl_objasm_draw_obj_spd_ofst(void);
extern int nl_objasm_draw_obj_spd(void);
extern void *g_nl_vtxcol_draw_func;
extern void nlPushMatrix(void *);
extern void nlMultiMatrixRevOrder8(void *);
extern void FUN_0c072230(const void *, Vec3 *);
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
    else if (mode == 2) g_nl_vtxcol_draw_func = (void *)nl_objasm_draw_obj_spd_ofst;
}

void nl_vertex_usage_begin(void)
{
    g_nl_list_counter_snapshot.a = g_kamui_list_write_ptrs->a;
    g_nl_list_counter_snapshot.b = g_kamui_list_write_ptrs->b;
    g_nl_list_counter_snapshot.c = g_kamui_list_write_ptrs->c;
    g_nl_list_counter_snapshot.d = g_kamui_list_write_ptrs->d;
}

void nl_vertex_usage_get(int *p0, int *p1, int *p2, int *p3)
{
    *p0 = g_kamui_list_write_ptrs->a - g_nl_list_counter_snapshot.a;
    *p1 = g_kamui_list_write_ptrs->b - g_nl_list_counter_snapshot.b;
    *p2 = g_kamui_list_write_ptrs->c - g_nl_list_counter_snapshot.c;
    *p3 = g_kamui_list_write_ptrs->d - g_nl_list_counter_snapshot.d;
}

int nl_model_is_visible(void *obj)
{
    Vec3 pt;
    float r;
    float ky;
    float kz;

    r = *(float *)((char *)obj + 20) * g_d648;
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8(&g_cf80);
    FUN_0c072230((char *)obj + 8, &pt);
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

int nl_model_is_visible_near_far(void *obj)
{
    Vec3 pt;
    register float k, x, z;
    float r;
    r = *(float *)((char *)obj + 20) * g_d648;
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8(&g_cf80);
    FUN_0c072230((char *)obj + 8, &pt);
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

int nl_model_get_trailer_value(int *p)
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
extern void FUN_0c072290(const Vec4 *, Vec4 *);
extern void nlScaleUnitVector(const Vec4 *, Vec4 *, float);

void nlInvLightVector(void)
{
    nlTransposeMatrix();
    FUN_0c072290(&g_light_dir, &g_light_work.view);
    FUN_0c072290(&g_light_half, &g_light_work.light);
    nlScaleUnitVector(&g_light_work.light, &g_light_work.light, 436.5f);
    nlTransposeMatrix();
}

void nlInvLightVectorUseViewMatrix(void)
{
    nlMatrixMode(2);
    nlTransposeMatrix();
    FUN_0c072290(&g_light_view, &g_light_work.light);
    nlTransposeMatrix();
    nlMatrixMode(1);
    nlTransposeMatrix();
    FUN_0c072290(&g_light_dir, &g_light_work.view);
    g_light_work.light.x += g_light_dir.x;
    g_light_work.light.y += g_light_dir.y;
    g_light_work.light.z += g_light_dir.z;
    FUN_0c072290(&g_light_work.light, &g_light_work.light);
    nlScaleUnitVector(&g_light_work.light, &g_light_work.light, 436.5f);
    nlTransposeMatrix();
}
