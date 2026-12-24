/* @unit 0C07C690-0C07DB1C -optimize=0 -pic=1 -macsave=1 +csym=0C0D5690 +abs=_nl_blend=0C148448,_nl_const_color=0C148678,_nl_global_index_base=0C2B0620,_nl_list=0C2B615C,_nl_palette=0C2B4A48,_nl_palette_direct=0C148440,_nl_palette_map=0C2B5078,_nl_palette_max=0C2B5064,_nl_param_or=0C2B4DF8,_nl_screen_h=0C148630,_nl_screen_w=0C14862C,_nl_spr_version=0C0D98C2,_nl_texture_index=0C2AC120,_nl_texture_surface=0C2AFE58,_nl_tsp_or=0C2B4DFC,_spr_context=0C2B4B70,_spr_context_index=0C2B4B60,_spr_context_max=0C2B4B68,_spr_context_use=0C2B4B6C,_spr_error=0C2B4B5C,_spr_max=0C2B4B64,_spr_screen=0C2B4B74 */
/* The sprites of the NAOMI library: 2D pictures from a texture list. Built without the optimiser.
   A picture is found by its global index. Each loaded index gets a context: a ready polygon header.
   Names we made up: the variables, the types, nlSpritePut, nlSpriteLoadTexture (after its GI twin), and the ...Once and ...OnceGI functions (GI: by global index). */

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef int Sint32;
typedef unsigned int Uint32;

typedef union {
    float f;
    Uint32 u;
} WORD;

/* one line of a sprite texture list; type is -1 at the end */
typedef struct {
    Sint16 width, height;
    Sint32 type;
    void *data;
    Sint32 global_index;
} TEXLIST;

/* a global index: how many use it, and its surface */
typedef struct {
    Uint32 count;
    Sint32 texture;
} TEXINDEX;

typedef struct {
    Uint8 unknown_00[40];
    Sint32 error;                                   /* what kmCreateTextureSurface returned */
    Sint32 count;
    Uint8 unknown_30[8];
    Sint32 index;
} TEXSURFACE;

/* the polygon header of one texture, and its size */
typedef struct {
    Uint32 param[4];
    Uint32 color;
    Sint16 has_alpha;
    Uint16 palette;
    float width, height;
} CONTEXT;

typedef struct {
    Sint16 id;
    Sint8 format;
    Uint8 banks;
    Sint16 count;
    Sint16 palette;
} PALMAP;

typedef struct {
    Sint16 unknown_0;
    Sint16 format;
    void *data;
    Sint32 size;
} PALETTE;

typedef struct {
    Sint32 num;
    float x, y, z;
    float scale_x, scale_y;
    float u0, v0, u1, v1;
    Sint32 angle;
    float alpha;
    Sint32 list;
    Sint32 flag;
} SPRITE;

extern char nl_spr_version[];                       /* "Jun 11 1999 20:22:57" */

extern Sint32 spr_error;                            /* -1 none, 2 freeing a texture failed, 3 no free context */
extern Sint16 *spr_context_index;                   /* the context of each global index, -1 for none */
extern Sint32 spr_max;
extern Sint32 spr_context_max;
extern Uint32 *spr_context_use;                     /* one bit for each context */
extern CONTEXT *spr_context;
extern float spr_screen[4];                         /* 1 / width, 1 / height, width, height */
extern Sint32 nl_global_index_base;
extern TEXINDEX *nl_texture_index;
extern TEXSURFACE *nl_texture_surface;
extern Sint32 nl_palette_direct;
extern Sint32 nl_blend;
extern PALETTE *nl_palette;
extern Sint16 nl_palette_max;
extern PALMAP *nl_palette_map;
extern float nl_screen_w, nl_screen_h;
extern float nl_const_color[3];
extern Uint32 *nl_list;
extern Uint32 nl_param_or, nl_tsp_or;

extern Sint32 nlCommonTextureGetNextTextureIndex(void);
extern void nlCommonTextureClearTextureIndex(Sint32 index);
extern Sint32 nlLoadTextureMem(TEXLIST *list, Sint32 index, void *data);
extern void nlCreateTextureParam(Sint32 index);
extern void nlSetTextureParameter(Uint32 *param, Sint32 index);
extern Sint32 nlSearchPalette(Sint32 format, Sint32 size);
extern void nlSetPaletteMap(Sint32 id, Sint32 size);
extern void nlSetPaletteData(Sint32 entry, void *data, Sint32 size);
extern void nlFreePalette(Sint32 palette);
extern Sint32 kmFreeTexture(TEXSURFACE *surface);
extern float nlSin(Sint32 angle);
extern float nlCos(Sint32 angle);

void nlSpriteSetImaginaryScreenSize(float width, float height);
void nlSprPutPosSet(SPRITE *sprite, float *px, float *py, float width, float height, float sin, float cos);
Uint32 nlSpriteF2ARGB(float a, float r, float g, float b);
void nlSpriteSetVtxContext(CONTEXT *context, Sint32 index);
Sint32 nlSpriteGetNextSpriteIndex(void);
void nlSpriteClearSpriteIndex(Sint32 index);

/* the size field of a header as a length */
const float texture_size[8] = { 8.0f, 16.0f, 32.0f, 64.0f, 128.0f, 256.0f, 512.0f, 1024.0f };

char *__nl_sprver_include__(void)
{
    return nl_spr_version;
}

/* work: room for the index, the use bits and the contexts */
void nlInitSprite(char *work, Sint32 context_max, Sint32 max)
{
    Sint32 i;

    spr_error = -1;
    nlSpriteSetImaginaryScreenSize(640.0f, 480.0f);
    spr_max = max;
    spr_context_max = context_max;
    spr_context_index = (Sint16 *)work;
    work = (char *)(((Uint32)work + max * sizeof(Sint16) + 3) & ~3);
    spr_context_use = (Uint32 *)work;
    work = (char *)(((Uint32)work + (context_max + 31) / 32 * sizeof(Uint32) + 3) & ~3);
    spr_context = (CONTEXT *)work;
    for (i = 0; i < max; i++) {
        spr_context_index[i] = -1;
    }
    for (i = 0; i < (spr_context_max + 31) / 32; i++) {
        spr_context_use[i] = 0;
    }
}

Sint32 nlSpriteLoadTextureOnce_Sub(TEXLIST *list, Sint32 *palettes, Sint32 index, Sint32 global)
{
    Sint32 num;
    Sint32 line;
    Sint32 slot;
    Sint32 unused;
    TEXLIST *entry;
    TEXSURFACE *surface;
    CONTEXT *context;
    Sint32 format;
    Sint32 palette;
    Sint32 result;

    result = 0;
    line = index;
    entry = &list[line];
    if (global == 1) {
        index = entry->global_index;
    }
    index += nl_global_index_base;
    num = index;
    if (nl_texture_index[index].count == 0) {
        nl_texture_index[index].texture = nlCommonTextureGetNextTextureIndex();
    }
    nl_texture_index[index].count++;
    index = nl_texture_index[index].texture;
    surface = &nl_texture_surface[index];
    if (spr_context_index[num] == -1) {
        slot = nlSpriteGetNextSpriteIndex();
        if (slot != -1) {
            spr_context_index[num] = slot;
        } else {
            spr_error = 3;
            return result | 2;
        }
    } else {
        slot = spr_context_index[num];
    }
    if (surface->count == 0) {
        result |= nlLoadTextureMem(entry, index, entry->data);
        nlCreateTextureParam(index);
        surface->index = index;
    } else {
    }
    surface->count++;
    nlSpriteSetVtxContext(&spr_context[slot], index);
    if (palettes != 0) {
        palette = palettes[line];
        context = &spr_context[slot];
        format = (context->param[3] >> 27) & 7;
        context->palette = 0xFFFF;
        if (nl_palette_direct == 0) {
            if (nl_palette != 0 && (format == 5 || format == 6) && palette < nl_palette_max) {
                PALMAP *map;
                PALETTE *source;
                Sint32 id;
                Sint32 size;

                context->palette = palette;
                map = nl_palette_map;
                source = &nl_palette[palette];
                map += palette;
                if (map->count != 0) {
                    map->count++;
                    id = map->id;
                } else {
                    map->format = source->format;
                    map->banks = (source->size + 15) >> 4;
                    map->count = 1;
                    map->palette = palette;
                    size = source->size;
                    id = nlSearchPalette(source->format, size);
                    if (id >= 0) {
                        map->id = id;
                        nlSetPaletteMap(id, size);
                        nlSetPaletteData(id * 16, source->data, size);
                    } else {
                        id = 0;
                    }
                }
                context->param[3] = (context->param[3] & 0xF81FFFFF) | (id << 21);
            }
        } else {
            if (format == 5 || format == 6) {
                Sint32 bank;

                bank = palette;
                context->param[3] = (context->param[3] & 0xF81FFFFF) | (bank << 21);
            }
        }
    }
    return 0;
}

Sint32 nlSpriteLoadTextureOnce(TEXLIST *list, Sint32 *palettes, Sint32 index)
{
    return nlSpriteLoadTextureOnce_Sub(list, palettes, index, 0);
}

Sint32 nlSpriteLoadTextureOnceGI(TEXLIST *list, Sint32 *palettes, Sint32 index)
{
    return nlSpriteLoadTextureOnce_Sub(list, palettes, index, 1);
}

Sint32 nlSpriteLoadTexture(TEXLIST *list, Sint32 *palettes)
{
    TEXLIST *entry;
    Sint32 result;
    Sint32 i;

    result = 0;
    i = 0;
    entry = list;
    while (entry->type != -1) {
        result |= nlSpriteLoadTextureOnce_Sub(list, palettes, i, 0);
        entry++;
        i++;
    }
    return result;
}

Sint32 nlSpriteLoadTextureGI(TEXLIST *list, Sint32 *palettes)
{
    TEXLIST *entry;
    Sint32 result;
    Sint32 i;

    result = 0;
    i = 0;
    entry = list;
    while (entry->type != -1) {
        result |= nlSpriteLoadTextureOnce_Sub(list, palettes, i, 1);
        entry++;
        i++;
    }
    return result;
}

Sint32 nlSpriteSetGarbagedTextureOnce_Sub(TEXLIST *list, Sint32 index, Sint32 global)
{
    TEXLIST *entry;                                 /* never set: a bug of the original, so the GI version reads anywhere */
    Uint32 palette;
    Sint32 result;
    Sint32 num;
    Sint32 slot;

    result = 0;
    if (global == 1) {
        index = entry->global_index;
    }
    index += nl_global_index_base;
    num = index;
    if (nl_texture_index[index].count == 0) {
        result = -1;
    } else {
        index = nl_texture_index[index].texture;
        slot = spr_context_index[num];
        palette = spr_context[slot].param[3] & 0x07E00000;
        nlSetTextureParameter(spr_context[slot].param, index);
        spr_context[slot].param[3] |= palette;
    }
    return result;
}

Sint32 nlSpriteSetGarbagedTexture(TEXLIST *list)
{
    TEXLIST *entry;
    Sint32 result;
    Sint32 i;

    result = 0;
    i = 0;
    entry = list;
    while (entry->type != -1) {
        result |= nlSpriteSetGarbagedTextureOnce_Sub(list, i, 0);
        entry++;
        i++;
    }
    return result;
}

Sint32 nlSpriteSetGarbagedTextureGI(TEXLIST *list)
{
    TEXLIST *entry;
    Sint32 result;
    Sint32 i;

    result = 0;
    i = 0;
    entry = list;
    while (entry->type != -1) {
        result |= nlSpriteSetGarbagedTextureOnce_Sub(list, i, 1);
        entry++;
        i++;
    }
    return result;
}

Sint32 nlSpriteSetGarbagedTextureOnce(TEXLIST *list, Sint32 index)
{
    return nlSpriteSetGarbagedTextureOnce_Sub(list, index, 0);
}

Sint32 nlSpriteSetGarbagedTextureOnceGI(TEXLIST *list, Sint32 index)
{
    return nlSpriteSetGarbagedTextureOnce_Sub(list, index, 1);
}

Sint32 nlSpriteFreeTextureOnce_Sub(TEXLIST *list, Sint32 *palettes, Sint32 index, Sint32 global)
{
    Sint32 num;
    Sint32 line;
    Sint32 texture;
    Sint32 slot;
    Sint32 unused;
    TEXLIST *entry;
    Sint32 unused2;

    line = index;
    entry = &list[line];
    if (global == 1) {
        index = entry->global_index;
    }
    index += nl_global_index_base;
    num = index;
    if (nl_texture_index[index].count > 0) {
        nl_texture_index[index].count--;
        if (nl_texture_index[index].count == 0) {
            Sint32 error;

            texture = nl_texture_index[index].texture;
            if (nl_texture_surface[texture].error == 0) {
                error = kmFreeTexture(&nl_texture_surface[texture]);
                if (error != 0) {
                    spr_error = 2;
                    return error;
                }
            }
            nl_texture_surface[texture].count = 0;
            nl_texture_surface[texture].index = -1;
            slot = spr_context_index[num];
            nlCommonTextureClearTextureIndex(texture);
            nlSpriteClearSpriteIndex(slot);
            nl_texture_index[index].texture = -1;
            spr_context_index[num] = -1;
            if (nl_palette_direct == 0) {
                CONTEXT *context;
                Sint32 format;
                Sint32 palette;

                context = &spr_context[slot];
                format = (context->param[3] >> 27) & 7;
                palette = context->palette;
                if (nl_palette != 0 && (format == 5 || format == 6) && palette < nl_palette_max) {
                    nlFreePalette(palette);
                }
            }
        }
    }
    return 0;
}

void nlSpriteFreeTextureOnce(TEXLIST *list, Sint32 *palettes, Sint32 index)
{
    nlSpriteFreeTextureOnce_Sub(list, palettes, index, 0);
}

void nlSpriteFreeTextureOnceGI(TEXLIST *list, Sint32 *palettes, Sint32 index)
{
    nlSpriteFreeTextureOnce_Sub(list, palettes, index, 1);
}

Sint32 nlSpriteFreeTexture(TEXLIST *list, Sint32 *palettes)
{
    TEXLIST *entry;
    Sint32 result;
    Sint32 i;

    result = 0;
    i = 0;
    entry = list;
    while (entry->type != -1) {
        result |= nlSpriteFreeTextureOnce_Sub(list, palettes, i, 0);
        entry++;
        i++;
    }
    return result;
}

Sint32 nlSpriteFreeTextureGI(TEXLIST *list, Sint32 *palettes)
{
    TEXLIST *entry;
    Sint32 result;
    Sint32 i;

    result = 0;
    i = 0;
    entry = list;
    while (entry->type != -1) {
        result |= nlSpriteFreeTextureOnce_Sub(list, palettes, i, 1);
        entry++;
        i++;
    }
    return result;
}

void nlSpriteSetImaginaryScreenSize(float width, float height)
{
    spr_screen[0] = 1.0f / width;
    spr_screen[1] = 1.0f / height;
    spr_screen[2] = width;
    spr_screen[3] = height;
}

void nlSpriteGetImaginaryScreenSize(float *width, float *height)
{
    *width = spr_screen[2];
    *height = spr_screen[3];
}

/* -1: no such index; 0: drawn, or not loaded */
Sint32 nlSpritePut(SPRITE *sprite)
{
    float z;
    float width, height;
    CONTEXT *context;
    WORD x[4], y[4];
    float sin, cos;
    Sint32 shade;
    float u0, u1, v0, v1;
    Sint32 translucent;
    float alpha;
    Sint32 slot;
    Uint32 left, right, top, bottom;
    WORD word;

    if (sprite->num >= spr_max) {
        return -1;
    }
    if ((slot = spr_context_index[sprite->num]) == -1) {
        return 0;
    }
    context = &spr_context[slot];
    switch (sprite->list) {
    default:
        alpha = sprite->alpha;
        translucent = 0;
        if (alpha < 1.0f || context->has_alpha) {
            translucent = 1;
        }
        break;
    case 0:
        translucent = 0;
        break;
    case 2:
    case 4:
        alpha = sprite->alpha;
        translucent = 1;
        break;
    }
    width = context->width * sprite->scale_x * 0.5f;
    height = context->height * sprite->scale_y * 0.5f;
    z = 1.0f / sprite->z;
    sin = nlSin(sprite->angle);
    cos = nlCos(sprite->angle);
    nlSprPutPosSet(sprite, &x[0].f, &y[0].f, width, height, sin, cos);
    {
        float scale_x, scale_y;
        Sint32 i;

        scale_x = spr_screen[0] * nl_screen_w;
        scale_y = spr_screen[1] * nl_screen_h;
        for (i = 0; i < 4; i++) {
            x[i].f *= scale_x;
            y[i].f *= scale_y;
        }
    }
    context->param[0] &= 0xF8FCFFFF;
    context->param[1] &= 0x1FFFFFFF;
    context->param[2] &= 0x03278FFF;
    if (sprite->flag & 0x800) {
    } else {
        context->param[2] |= 0x00800000;
    }
    if (sprite->flag & 0x1000) {
        context->param[2] |= 0x2000;
    }
    if (sprite->flag & 0x10000) {
        context->param[2] |= 0x1000;
    }
    shade = (sprite->flag >> 8) & 7;
    if (shade == 0) {
        shade = 4;
    }
    context->param[1] |= shade << 29;
    if (translucent) {
        if (sprite->list == 4) {
            context->param[2] |= 0x94100000;
            context->param[0] |= 0x04000000;
        } else {
            context->param[2] |= ((nl_blend ^ 0xFC) << 24) | 0x00100000;
            context->param[0] |= 0x02000000;
        }
    } else {
        context->param[2] |= 0x20080000;
        alpha = 1.0f;
    }
    if (sprite->flag & 0x2000) {
        context->color = nlSpriteF2ARGB(alpha, nl_const_color[0], nl_const_color[1], nl_const_color[2]);
    } else {
        context->color = nlSpriteF2ARGB(alpha, 1.0f, 1.0f, 1.0f);
    }
    {
        Sint32 flip;

        flip = sprite->flag & 0x30;
        u0 = sprite->u0;
        u1 = sprite->u1;
        if (flip & 0x10) {
            u0 = 1.0f - u0;
            u1 = 1.0f - u1;
        }
        v0 = sprite->v0;
        v1 = sprite->v1;
        if (flip & 0x20) {
        } else {
            v0 = 1.0f - v0;
            v1 = 1.0f - v1;
        }
    }
    switch (sprite->flag & 0xC000) {
    case 0x8000:
        context->param[0] |= 0x20000;
        break;
    case 0xC000:
        context->param[0] |= 0x30000;
        break;
    }
    word.f = u0;
    left = word.u & 0xFFFF0000;
    word.f = u1;
    right = word.u & 0xFFFF0000;
    word.f = v0;
    top = word.u >> 16;
    word.f = v1;
    bottom = word.u >> 16;
    {
        Uint32 *out;
        Sint32 list;
        Uint32 *queue;

        list = sprite->list;
        if (list == -1) {
            list = translucent ? 2 : 0;
        }
        out = (Uint32 *)nl_list[list];
        queue = (Uint32 *)0xFF000038;
        queue[1] = queue[0] = (Uint32)out >> 24;
        out = (Uint32 *)(((Uint32)out & 0x03FFFFFF) | 0xE0000000);
        out[0] = context->param[0] | nl_param_or;
        out[1] = context->param[1];
        out[2] = context->param[2] | nl_tsp_or;
        out[3] = context->param[3];
        out[4] = context->color;
        _builtin_prefetch(out);
        out += 8;
        out[0] = 0xFFFFFFFF;
        out[1] = x[0].u;
        out[2] = y[0].u;
        ((float *)out)[3] = z;
        out[4] = x[1].u;
        out[5] = y[1].u;
        ((float *)out)[6] = z;
        out[7] = x[2].u;
        out[8] = y[2].u;
        ((float *)out)[9] = z;
        out[10] = x[3].u;
        out[11] = y[3].u;
        out[12] = slot | 0x53500000;
        out[13] = left | top;
        out[14] = right | top;
        out[15] = right | bottom;
        _builtin_prefetch(out);
        out += 8;
        _builtin_prefetch(out);
        out += 8;
        nl_list[list] = (nl_list[list] & 0xFC000000) | ((Uint32)out & 0x03FFFFFF);
    }
    return 0;
}

Sint32 nlSetPalette(Sint32 index, Sint32 number)
{
    Sint32 line;
    Sint32 num;
    Sint32 slot;
    Sint32 palette;
    Sint32 format;
    Sint32 old;
    CONTEXT *context;

    line = index;
    num = index + nl_global_index_base;
    index = num;
    slot = spr_context_index[num];
    context = &spr_context[slot];
    format = (context->param[3] >> 27) & 7;
    if (nl_palette_direct != 0) {
        if (format == 5 || format == 6) {
            old = (context->param[3] >> 21) & 0x3F;
            context->param[3] = (context->param[3] & 0xF81FFFFF) | (number << 21);
        }
        return old;
    }
    if (nl_palette != 0 && (format == 5 || format == 6)) {
        palette = context->palette;
        old = palette;
        nlFreePalette(palette);
        context->palette = 0xFFFF;
        palette = number;
        if (palette < nl_palette_max) {
            PALMAP *map;
            PALETTE *source;
            Sint32 id;
            Sint32 size;

            context->palette = palette;
            map = nl_palette_map;
            source = &nl_palette[palette];
            map += palette;
            if (map->count != 0) {
                map->count++;
                id = map->id;
            } else {
                map->format = source->format;
                map->banks = (source->size + 15) >> 4;
                map->count = 1;
                map->palette = palette;
                size = source->size;
                id = nlSearchPalette(source->format, size);
                if (id >= 0) {
                    map->id = id;
                    nlSetPaletteMap(id, size);
                    nlSetPaletteData(id * 16, source->data, size);
                } else {
                    id = 0;
                }
            }
            context->param[3] = (context->param[3] & 0xF81FFFFF) | (id << 21);
        }
    }
    return old;
}

/* the four corners, turned around the anchor in the low four bits of flag */
void nlSprPutPosSet(SPRITE *sprite, float *px, float *py, float width, float height, float sin, float cos)
{
    register float wc = width * cos;
    register float hs = height * sin;
    register float ws = width * sin;
    register float hc = height * cos;
    float corner[4][2] = { { 1.0f, 1.0f }, { 3.0f, 1.0f }, { 3.0f, 3.0f }, { 1.0f, 3.0f } };
    register Sint32 i;
    register float *p = corner[0];
    register float cx, cy;
    register float u, v, x, y;

    if ((sprite->flag & 15) == 0) {
        cx = 1.0f;
        cy = 1.0f;
    } else {
        cx = sprite->flag & 3;
        cy = (sprite->flag >> 2) & 3;
    }
    for (i = 0; i < 4; i++) {
        u = *p++;
        v = *p++;
        u -= cx;
        v -= cy;
        x = sprite->x;
        y = sprite->y;
        if (u != 0.0f) {
            x += u * wc;
            y += -(ws * u);
        }
        if (v != 0.0f) {
            x += v * hs;
            y += v * hc;
        }
        *px++ = x;
        *py++ = y;
    }
}

Uint32 nlSpriteF2ARGB(float a, float r, float g, float b)
{
    register Uint32 ia, ir, ig, ib;

    a *= 255.0f;
    r *= 255.0f;
    g *= 255.0f;
    b *= 255.0f;
    ia = a;
    ir = r;
    ig = g;
    ib = b;
    if (ia < 0) ia = 0;
    if (ia > 255) ia = 255;
    if (ir < 0) ir = 0;
    if (ir > 255) ir = 255;
    if (ig < 0) ig = 0;
    if (ig > 255) ig = 255;
    if (ib < 0) ib = 0;
    if (ib > 255) ib = 255;
    ia <<= 8;
    ia |= ir;
    ia <<= 8;
    ia |= ig;
    ia <<= 8;
    ia |= ib;
    return ia;
}

void nlSpriteSetVtxContext(CONTEXT *context, Sint32 index)
{
    Sint32 format;

    context->param[0] = 0xA0000009;
    context->param[1] = 0;
    context->param[2] = 0x04C0;
    context->param[3] = 0;
    nlSetTextureParameter(context->param, index);
    format = (context->param[3] >> 27) & 7;
    context->has_alpha = 0;
    switch (format) {
    case 0:
    case 2:
    case 5:
    case 6:
        context->has_alpha = 1;
    }
    context->width = texture_size[(context->param[2] >> 3) & 7];
    context->height = texture_size[context->param[2] & 7];
}

Sint32 nlSpriteGetNextSpriteIndex(void)
{
    Sint32 i;
    Sint32 bit;
    Uint32 use;
    Uint32 mask;

    for (i = 0; i < (spr_context_max + 31) / 32; i++) {
        use = spr_context_use[i];
        if (use != 0xFFFFFFFF) {
            bit = 0;
            mask = 1;
            while (1) {
                if (!(use & mask)) {
                    spr_context_use[i] |= mask;
                    return i * 32 + bit;
                }
                mask <<= 1;
                bit++;
            }
        }
    }
    return -1;
}

void nlSpriteClearSpriteIndex(Sint32 index)
{
    Sint32 word;
    Uint32 mask;

    mask = 1 << (index & 31);
    word = index >> 5;
    spr_context_use[word] &= ~mask;
}
