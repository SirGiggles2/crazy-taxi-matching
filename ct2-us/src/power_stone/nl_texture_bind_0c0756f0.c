/* @unit 0C0756F0-0C075E00 +r32 +res00 -speed -macsave=1 -align16 +abs=_g_nl_texture_base_index=0C2BDB44,_g_nl_texture_load_enabled=0C145420,_g_nl_texture_refs=0C2B9648,_g_nl_texture_slots=0C2BD380,_g_w620=0C2C3000,_k_nl_clip_mode_bits=0C145428,_nl_material_palette_source=0C2BDF28,_nl_mesh_bind_default_texture=0C06F5A0,_nl_model_bind_step_noop_hook=0C080E70,_nl_palette_mark_blocks_used=0C06F7D0,_nl_palette_store_entries=0C07285C */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_model_bind.c, rewritten for the version used here. Credit: FrescoFlacko. See ORIGIN.md. */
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

extern int nlCommonTextureGetNextTextureIndex(void);
extern int nlLoadTextureMem(TextureDesc *desc, int index, void *data);
extern void nlCreateTextureParam(int index);
extern void nlCommonTextureClearTextureIndex(int index);
extern void nlSetTextureParameter(void *material, int index);
extern void nl_mesh_bind_default_texture(void *material);
extern int nlSearchPalette(int kind, int size);
extern void nl_palette_mark_blocks_used(int bank, int size);
extern void nl_palette_store_entries(int entry, int source, int size);
extern void nl_model_bind_step_noop_hook(void *material);
extern void nlFreePalette(int palette);
extern int kmFreeTexture(void *surface);

void nl_texture_state_reset(void)
{
    g_nl_texture_base_index = 0;
    nl_material_palette_source = 0;
}

/* q and cmd alias p, and the two dead branches keep them live: SHC colours the registers by those uses. */
int FUN_0c075000(int *object, TextureDesc *textures, char *cursor, char **next, int use_remap)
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
            g_nl_texture_refs[index].surface = nlCommonTextureGetNextTextureIndex();
        }
        g_nl_texture_refs[index].used++;
        index = g_nl_texture_refs[index].surface;
        surface = &g_nl_texture_slots[index];
        if (!surface->loaded) {
            def = &textures[original_index];
            result |= nlLoadTextureMem(def, index, def->data);
            nlCreateTextureParam(index);
            surface->link = index;
            created = 1;
        }
        if (0U) {   /* dead code; SHC counts these uses when it gives out registers */
            surface++;
            surface++;
            surface++;
            original_index++;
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
        nlSetTextureParameter(p, index);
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
                    handle = nlSearchPalette(source->kind.half, offset);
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
                nlSetTextureParameter(p, index);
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

int FUN_0c0752c0(int *object, TextureDesc *textures, char *cursor, char **next)
{
    return FUN_0c075000(object, textures, cursor, next, 0);
}

int nlObjPutLoadTexture(int *object, TextureDesc *textures)
{
    char *cursor = 0;
    int result = 0;

    do {
        result |= FUN_0c075000(object, textures, cursor, &cursor, 0);
    } while (cursor);
    return result;
}

int FUN_0c075310(int *object, TextureDesc *textures, char *cursor, char **next)
{
    return FUN_0c075000(object, textures, cursor, next, 1);
}

int FUN_0c075320(int *object, TextureDesc *textures)
{
    char *cursor = 0;
    int result = 0;

    do {
        result |= FUN_0c075000(object, textures, cursor, &cursor, 1);
    } while (cursor);
    return result;
}

int nlObjPutSetGarbagedTexture_Sub(int *model, TextureDesc *textures, int use_remap)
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
    int one;
    U32 mask;

    if (model[0] < 0 || model[6] == 0) {
        return 0;
    }
    cursor = (MaterialRecord *)(model + 6);
    one = 1;
    mask = 0x07e00000;
    none = -1;
    has_textures = textures != 0;
    do {
        if (0U) {   /* dead code; SHC counts these uses when it gives out registers */
            missing++;
            missing++;
        }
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
                missing = one;
                index = none;
            } else {
                index = entry->surface;
            }
        }
        saved = p->tsp & mask;
        if (0U) {   /* dead code; SHC counts these uses when it gives out registers */
            none++;
            none++;
            mask++;
            one++;
            textures++;
        }
        if (index >= 0) {
            nlSetTextureParameter(p, index);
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
    return nlObjPutSetGarbagedTexture_Sub(model, 0, 0);
}

int nl_model_rebind_textures_remap(int *model, TextureDesc *textures)
{
    return nlObjPutSetGarbagedTexture_Sub(model, textures, 1);
}

/* lowers the use count of the textures; stops after each texture that was freed and hands back where to go on */
int FUN_0c075450(int *object, TextureDesc *textures, char *cursor, char **next, int use_remap)
{
    MaterialRecord *p;
    char *walk;
    int index, slot, kind, first;
    int freed = 0;
    int error = 0;

    if (!cursor) {
        if (object[0] < 0 || !object[6]) {
            return 0;
        }
        walk = (char *)((int *)object + 6);
    } else {
        walk = cursor;
    }
material_loop:
    p = (MaterialRecord *)walk;
    index = p->texture;
    walk = (char *)((MaterialRecord *)walk + 1);
    if (index >= 0) {
        if (0U)     /* dead code; SHC counts this use when it gives out registers */
            p++;
        if (use_remap && textures) {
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
                nlCommonTextureClearTextureIndex(slot);
                g_nl_texture_refs[index].surface = -1;
                freed = 1;
            }
        }
    }
    if (g_nl_texture_load_enabled == 0) {
        kind = (p->tsp >> 27) & 7;
        if (nl_material_palette_source && (kind == 5 || kind == 6)) {
            nlFreePalette(p->palette);
        }
    }
    walk += p->extra_bytes;
    first = *(int *)walk;
    if (!*(int *)walk) {
        *next = 0;
    } else if (freed) {
        *next = walk;
    } else
        goto material_loop;
done:
    return error;
}

int FUN_0c0755c0(int *object, char *cursor, char **next)
{
    return FUN_0c075450(object, 0, cursor, next, 0);
}

int FUN_0c0755e0(int *object, TextureDesc *textures, char *cursor, char **next)
{
    return FUN_0c075450(object, textures, cursor, next, 1);
}

int FUN_0c0755f0(int *object)
{
    char *cursor = 0;
    int result = 0;

    do {
        result |= FUN_0c075450(object, 0, cursor, &cursor, 0);
    } while (cursor);
    return result;
}

int FUN_0c075630(int *object, TextureDesc *textures)
{
    char *cursor = 0;
    int result = 0;

    do {
        result |= FUN_0c075450(object, textures, cursor, &cursor, 1);
    } while (cursor);
    return result;
}

void FUN_0c075670(PaletteSource *source)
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
