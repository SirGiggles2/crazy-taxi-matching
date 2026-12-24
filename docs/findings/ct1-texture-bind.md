# CT1 texture bind (0C079720-0C079D7C) and visibility (0C079250-0C0795C0)

Both come from FrescoFlacko's [Power Stone](https://github.com/FrescoFlacko/power-stone/tree/cdc9f53), adapted to Crazy Taxi. **Credit: FrescoFlacko.** No open license: see `ct1-us/src/power_stone/ORIGIN.md`.
Neither is in the build. Compile with SHC 5.0 R32 (5.1 gives the same) and `-align16 -macsave=1 -speed`.

## Texture bind: 8 of 11 functions have the same bytes

| Address | Function | Still different |
|---|---|---|
| 0C079730 | `nlObjPutLoadTextureOnce_Sub` | r10 and r11 are swapped (18 words) |
| 0C079A90 | `nlObjPutSetGarbagedTexture_Sub` | registers; see below |
| 0C079B80 | `nlObjPutFreeTextureOnce_Sub` | two address loads before the loop are swapped (2 words) |

- Compared with Power Stone, the three big functions have one more argument: with 1, the texture number is first looked up in the table the caller gives (`remap`).
- **No effect on the bytes:** order of declarations, order of the `extern` lines, compiler release, loop form (`do`, `for`, `while`).
- `nlObjPutSetGarbagedTexture_Sub` got closest with the mask in its own variable and a dead branch `if (0U) { missing++; none++; mask++; }` in front of `saved = p->tsp & mask;` (`none` is -1). Then `saved` is on the stack as in the game, and only r8, r10, r11 and a few r1/r2/r3 are different.

```c
/* @unit 0c0dd310-0c0dd880 @fill 00 @shc 5.0r32 -align16 -macsave=1 -speed */
/* NAOMI nl material walk: bind, rebind and release the textures and palettes
   of a model's material records. */
typedef unsigned int U32;

typedef struct {
    U32 command[3];
    U32 tsp;
    U32 color[4];
    int texture;
    U32 unused[6];
    int palette;
    U32 tail[3];
    int extra_bytes;
} MaterialRecord;

typedef struct {
    U32 used;
    int surface;
} TextureRef;

typedef struct {
    U32 head[10];
    int bound;
    int loaded;
    U32 tsp;
    U32 tcw;
    int link;
} TextureSurface;

typedef struct {
    short width;
    short height;
    int type;
    void *data;
    int remap;
} TextureDesc;

typedef struct {
    short value;
    signed char kind;
    signed char blocks;
    short refs;
    short index;
} PaletteEntry;

typedef struct {
    short pad;
    union {
        short half;
        signed char byte;
    } kind;
    int source;
    int size;
} PaletteSource;

typedef struct {
    short pad0;
    short pad2;
    short palette_count;
    short pad6;
    U32 pad8[4];
    PaletteEntry *palettes;
} ViewState;

extern int g_nl_texture_base_index;            /* texture slot base */
extern PaletteSource *nl_material_palette_source;
extern TextureRef *g_nl_texture_refs;    /* texture slots */
extern TextureSurface *g_nl_texture_slots; /* texture surfaces */
extern U32 k_nl_clip_mode_bits;            /* clip mode bits */
extern int g_nl_texture_load_enabled;            /* direct palette banks */
extern ViewState g_w620;

extern int nl_texture_slot_alloc(void);
extern int nl_texture_slot_load(TextureDesc *desc, int index, void *data);
extern void nl_texture_slot_finish(int index);
extern void nl_texture_slot_free(int index);
extern void nl_mesh_set_texture(void *material, int index);
extern void nl_mesh_bind_default_texture(void *material);
extern int nl_palette_find_free_blocks(int kind, int size);
extern void nl_palette_mark_blocks_used(int bank, int size);
extern void nl_palette_store_entries(int entry, int source, int size);
extern void nl_model_bind_step_noop_hook(void *material);
extern void res_texture_slot_tick_release(int palette);
extern int kmFreeTexture(void *surface);

void nl_texture_state_reset(void)
{
    g_nl_texture_base_index = 0;
    nl_material_palette_source = 0;
}

/* q and cmd alias p, and the two dead branches keep them live: SHC colours the registers by those uses. */
int nl_model_bind_step(int *object, TextureDesc *textures, char *cursor, char **next, int use_remap)
{
    MaterialRecord *p;
    MaterialRecord *q;
    U32 *cmd;
    char *walk;
    char **out;
    TextureSurface *surface;
    PaletteEntry *texture;
    PaletteSource *source;
    int first, mode, palette, handle, index, original_index;
    int offset;
    int created;
    int result;
    TextureDesc *def;

    created = 0;
    result = 0;
    out = next;
    *out = 0;
    if (!cursor) {
        if (object[0] < 0 || !object[6]) {
            return 0;
        }
        walk = (char *)((int *)object + 6);
    } else {
        walk = cursor;
    }
material_loop:
    p = (MaterialRecord *)(cmd = (U32 *)walk);
    original_index = p->texture;
    index = original_index;
    walk = (char *)((MaterialRecord *)walk + 1);
    if (index >= 0) {
        if (use_remap == 1) {
            index = textures[index].remap;
        }
        index = g_nl_texture_base_index + index;
        if (!g_nl_texture_refs[index].used) {
            g_nl_texture_refs[index].surface = nl_texture_slot_alloc();
        }
        g_nl_texture_refs[index].used++;
        index = g_nl_texture_refs[index].surface;
        surface = &g_nl_texture_slots[index];
        if (!surface->loaded) {
            def = &textures[original_index];
            result |= nl_texture_slot_load(def, index, def->data);
            nl_texture_slot_finish(index);
            surface->link = index;
            created = 1;
        }
        surface->loaded++;
    }
    q = p;
    if (original_index < 0) {
        q->command[0] |= 1;
        p->command[1] |= 0x00400000;
    }
    cmd[0] = (p->command[0] & 0xfffcffff) | ((int)(k_nl_clip_mode_bits << 16) | 0x008c0000);
    if (index >= 0) {
        nl_mesh_set_texture(p, index);
    } else {
        nl_mesh_bind_default_texture(p);
    }
    q = p;
    if (g_nl_texture_load_enabled == 0) {
        mode = (q->tsp >> 27) & 7;
        if (nl_material_palette_source && (mode == 5 || mode == 6)) {
            palette = p->palette;
            if (palette < g_w620.palette_count) {
                texture = g_w620.palettes;
                source = nl_material_palette_source + palette;
                texture += palette;
                if (texture->refs) {
                    texture->refs++;
                    handle = texture->value;
                } else {
                    texture->kind = source->kind.byte;
                    texture->blocks = (source->size + 15) >> 4;
                    texture->refs = 1;
                    texture->index = palette;
                    offset = source->size;
                    handle = nl_palette_find_free_blocks(source->kind.half, offset);
                    if (handle >= 0) {
                        texture->value = handle;
                        nl_palette_mark_blocks_used(handle, offset);
                        nl_palette_store_entries(handle * 16, source->source, offset);
                    } else {
                        handle = 0;
                    }
                }
                p->tsp = (q->tsp & 0xf81fffff) | (handle << 21);
            }
        }
    } else {
        mode = (p->tsp >> 27) & 7;
        if (mode == 5 || mode == 6) {
            if (0U) {
                nl_mesh_set_texture(p, index);
            }
            palette = q->palette;
            q->tsp = (p->tsp & 0xf81fffff) | (palette << 21);
        }
    }
    nl_model_bind_step_noop_hook(q);
    if (0U) {
        nl_mesh_bind_default_texture(q);
    }
    walk += q->extra_bytes;
    first = *(int *)walk;
    if (!*(int *)walk) {
        *out = 0;
        goto done;
    } else if (created) {
        *out = walk;
        goto done;
    }
    goto material_loop;
done:
    return result;
}

int nl_model_bind_step_plain(int *object, TextureDesc *textures, char *cursor, char **next)
{
    return nl_model_bind_step(object, textures, cursor, next, 0);
}

int nl_model_bind_textures(int *object, TextureDesc *textures)
{
    char *cursor = 0;
    int result = 0;

    do {
        result |= nl_model_bind_step(object, textures, cursor, &cursor, 0);
    } while (cursor);
    return result;
}

int nl_model_bind_step_remap(int *object, TextureDesc *textures, char *cursor, char **next)
{
    return nl_model_bind_step(object, textures, cursor, next, 1);
}

int nl_model_bind_textures_remap(int *object, TextureDesc *textures)
{
    char *cursor = 0;
    int result = 0;

    do {
        result |= nl_model_bind_step(object, textures, cursor, &cursor, 1);
    } while (cursor);
    return result;
}

int nl_model_rebind_textures_sub(int *model, TextureDesc *textures, int use_remap)
{
    MaterialRecord *cursor;
    MaterialRecord *p;
    TextureRef *entry;
    int missing = 0;
    int has_textures;
    int index;
    int first;
    U32 saved;
    int none;

    if (model[0] < 0 || model[6] == 0) {
        return 0;
    }
    has_textures = textures != 0;
    cursor = (MaterialRecord *)(model + 6);
    none = -1;
    do {
        p = cursor;
        cursor++;
        index = p->texture;
        if (index < 0) {
        } else {
            if (use_remap && has_textures) {
                index = textures[index].remap;
            }
            index += g_nl_texture_base_index;
            entry = g_nl_texture_refs + index;
            if (!entry->used) {
                missing = 1;
                index = -1;
            } else {
                index = entry->surface;
            }
        }
        saved = p->tsp & 0x07e00000;
        if (index >= 0) {
            nl_mesh_set_texture(p, index);
        } else {
            nl_mesh_bind_default_texture(p);
        }
        p->tsp |= saved;
        cursor = (MaterialRecord *)((char *)cursor + p->extra_bytes);
        first = cursor->command[0];
    } while (first);
    {
        int status = missing;
        return status;
    }
}

int nl_model_rebind_textures(int *model)
{
    return nl_model_rebind_textures_sub(model, 0, 0);
}

int nl_model_rebind_textures_remap(int *model, TextureDesc *textures)
{
    return nl_model_rebind_textures_sub(model, textures, 1);
}

int nl_model_release_textures_sub(int *model, TextureDesc *textures, int use_remap)
{
    MaterialRecord *cursor;
    MaterialRecord *p;
    int index, slot, error = 0, first;
    int has_textures;
    int kind;

    if (model[0] < 0 || model[6] == 0) {
        return 0;
    }
    has_textures = textures != 0;
    cursor = (MaterialRecord *)(model + 6);
    do {
        p = cursor;
        index = p->texture;
        cursor = p + 1;
        if (index < 0) {
        } else {
            if (use_remap && has_textures) {
                index = textures[index].remap;
            }
            index = g_nl_texture_base_index + index;
            if (g_nl_texture_refs[index].used > 0U) {
                g_nl_texture_refs[index].used--;
                if (g_nl_texture_refs[index].used == 0) {
                    slot = g_nl_texture_refs[index].surface;
                    if (g_nl_texture_slots[slot].bound == 0) {
                        int status = kmFreeTexture(&g_nl_texture_slots[slot]);
                        if (status != 0) {
                            error = 1;
                        }
                    }
                    g_nl_texture_slots[slot].loaded = 0;
                    g_nl_texture_slots[slot].link = -1;
                    nl_texture_slot_free(slot);
                    g_nl_texture_refs[index].surface = -1;
                }
            }
        }
        if (g_nl_texture_load_enabled == 0) {
            kind = (p->tsp >> 27) & 7;
            if (nl_material_palette_source && (kind == 5 || kind == 6)) {
                int res = p->palette;
                res_texture_slot_tick_release(res);
            }
        }
        cursor = (MaterialRecord *)((char *)cursor + p->extra_bytes);
        first = cursor->command[0];
    } while (first);
    return error;
}

int nl_model_release_textures(int *model)
{
    return nl_model_release_textures_sub(model, 0, 0);
}

int nl_model_release_textures_remap(int *model, TextureDesc *textures)
{
    return nl_model_release_textures_sub(model, textures, 1);
}

void nl_set_palette_source(PaletteSource *source)
{
    nl_material_palette_source = source;
}

void nl_model_offset_palettes(int *model, int offset)
{
    MaterialRecord *cursor;
    MaterialRecord *p;
    int mode;
    int first;

    if (g_nl_texture_load_enabled == 1 && model[0] >= 0 && model[6]) {
        cursor = (MaterialRecord *)(model + 6);
        do {
            p = cursor++;
            mode = (p->tsp >> 27) & 7;
            if (mode == 5 || mode == 6) {
                int palette = p->palette + offset;
                p->tsp = (p->tsp & 0xf81fffff) | (palette << 21);
            }
            cursor = (MaterialRecord *)((char *)cursor + p->extra_bytes);
            first = cursor->command[0];
        } while (first);
    }
}
```

## Visibility and light vectors (0C079250-0C0795C0, 880 bytes): solved, but needs an owner decision

All 8 functions below are right. Alone, only the place of the constant pool is wrong. In the game a hand-written assembly function (0C0791D0, it rewrites the addresses at 0C079658 and 0C0796C8) is in the same file, right before them.
SHC counts the declared size of an `inline_asm` function when it decides where to put a pool. With an empty `#pragma inline_asm(patch_code(size=32))` function in front, all 8 functions have 0 differences; with 64 or more the pool moves again.
`AGENTS.md` does not allow asm in place of C, so this is not in the build.

```c
/* @unit 0c0dce80-0c0dd0d0 @fill 00:0009 -align16 */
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
extern void nlCalcPoint(const void *, Vec3 *);
extern void nlPopMatrix(int);

void nl_select_vtxcol_draw_mode(int mode)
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

int nl_model_is_visible_near_far(void *obj)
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
```
