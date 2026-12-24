/* @unit 0C06EF10-0C06F5E4 +jsrflags -division=cpu -round=nearest -pic=0 -optimize=1 -size -string=const -align16 -macsave=1 +res00 +abs=_g_nl_default_texture_surface=0C2B9650,_g_nl_texture_base_index=0C2BDB44,_g_nl_texture_load_callback=0C14541C,_g_nl_texture_load_count=0C2BDB3C,_g_nl_texture_refs=0C2B9648,_g_nl_texture_slot_count=0C145414,_g_nl_texture_slot_mask=0C2B964C,_g_nl_texture_slot_mask_words=0C145418,_g_nl_texture_slots=0C2BD380,_g_nl_texture_surface_count=0C2BD384,_k_nl_default_texture_desc=0C112B88 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_texture_manager.c, adapted to the version used here. Credit: FrescoFlacko. See ORIGIN.md. */
/* NAOMI nl texture slot manager: surface table, slot bitmap and TSP/TCW words. */
typedef struct {
    unsigned int size;
    unsigned int category;
    unsigned int type;
    unsigned int width;
    unsigned int height;
    unsigned int texture_size;
    unsigned int flags;
    unsigned int addr;
    unsigned int pad20[2];
    int bound;
    int loaded;
    unsigned int tsp;
    unsigned int tcw;
    int link;
} TexSurface;

typedef struct {
    int used;
    int surface;
} TexSlot;

typedef struct {
    unsigned int head[2];
    unsigned int tsp;
    unsigned int tcw;
} TexContext;

typedef struct {
    short width;
    short height;
    int type;
    void *data;
} TexDesc;

typedef struct {
    unsigned int pad[2];
    void *data;
    unsigned int pad2;
} TexRef;

extern int g_nl_texture_base_index;
extern TexSlot *g_nl_texture_refs;
extern unsigned int *g_nl_texture_slot_mask;
extern TexSurface *g_nl_texture_slots;
extern int g_nl_texture_surface_count;
extern int g_nl_texture_load_count;
extern int g_nl_texture_slot_mask_words;
extern int g_nl_texture_slot_count;
extern TexSurface g_nl_default_texture_surface;
extern TexDesc k_nl_default_texture_desc;

extern void *(*g_nl_texture_load_callback)(TexDesc *);

extern int kmCreateTextureSurface(TexSurface *, int, int, int);
extern int kmLoadTexture(TexSurface *, void *, int, int);
extern int kmFreeTexture(TexSurface *);
extern int kmGetFreeTextureMem(int *, int *);
extern void kmGarbageCollectTexture(void);

int FUN_0c06ec30(int n);
void nlInitTextureSurface(TexSurface *s, int count);
void nlFreeTextureAll(void);
void nlCreateTextureParamA(TexSurface *s);

int nlLoadTextureMem(TexDesc *desc, int index, void *data)
{
    TexSurface *s;
    void *t;
    int r;
    TexSurface *q;

    s = &g_nl_texture_slots[index];
    g_nl_texture_load_count++;
    r = kmCreateTextureSurface(s, desc->width, desc->height, desc->type);
    s->bound = r;
    if (!r) {
        if (g_nl_texture_load_callback) {
            t = g_nl_texture_load_callback(desc);
            if (t)
                data = t;
        }
        q = &g_nl_texture_slots[index];
        t = data;
        if (0U) {
            q = 0;
        }
        kmLoadTexture(q, t, 0, 0);
        return 0;
    }
    return 1;
}

void nlInitCommonTexture(TexSurface *buf, int count, int nslots)
{
    int i;
    TexSlot *slots;

    count++;
    nslots++;
    nlInitTextureSurface(buf, count);
    slots = (TexSlot *)&buf[count] + 1;
    g_nl_texture_refs = slots;
    g_nl_texture_slot_mask = (unsigned int *)(slots + nslots);
    g_nl_texture_slot_mask_words = (nslots + 31) / 32;
    g_nl_texture_slot_count = --nslots;
    for (i = -1; i < g_nl_texture_slot_count; i++) {
        g_nl_texture_refs[i].used = 0;
        g_nl_texture_refs[i].surface = -1;
    }
    for (i = 0; i < g_nl_texture_slot_mask_words; i++)
        g_nl_texture_slot_mask[i] = 0;
    g_nl_texture_base_index = 0;
}

void nlFreeCommonTextureAll(void)
{
    int i;

    nlFreeTextureAll();
    if (g_nl_texture_slot_count) {
        for (i = -1; i < g_nl_texture_slot_count; i++) {
            g_nl_texture_refs[i].used = 0;
            g_nl_texture_refs[i].surface = -1;
        }
        for (i = 0; i < g_nl_texture_slot_mask_words; i++)
            g_nl_texture_slot_mask[i] = 0;
    }
}

void FUN_0c06e990(int base)
{
    g_nl_texture_base_index = base;
}

int texLoadIndexed(int slot, void *data)
{
    TexSurface *s;

    if (slot >= 0)
        slot += g_nl_texture_base_index;
    if (!g_nl_texture_refs[slot].used)
        return 0;
    slot = g_nl_texture_refs[slot].surface;
    s = &g_nl_texture_slots[slot];
    if (s->bound)
        return 0;
    slot = kmLoadTexture(s, data, 0, 0);
    if (slot)
        return 0;
    return 1;
}

void FUN_0c06ea00(int slot, TexRef *list, int index)
{
    texLoadIndexed(slot, list[index].data);
}

int nl_texture_slot_read_back(int slot, unsigned int *dst)
{
    TexSurface *s;
    unsigned int *src;
    int n, i;

    if (slot >= 0)
        slot += g_nl_texture_base_index;
    if (!g_nl_texture_refs[slot].used)
        return 0;
    slot = g_nl_texture_refs[slot].surface;
    if (g_nl_texture_slots[slot].bound)
        return 0;
    s = &g_nl_texture_slots[slot];
    {
        unsigned int *d = dst;
        src = (unsigned int *)(s->addr + 0xa4000000);
        n = s->height * s->width;
        for (i = 0; i < n; i += 2)
            *d++ = *src++;
    }
    return 1;
}

int FUN_0c06eab0(void)
{
    int size, block;

    kmGetFreeTextureMem(&size, &block);
    return size;
}

int FUN_0c06ead0(void)
{
    int size, block;

    kmGetFreeTextureMem(&block, &size);
    return size;
}

int nlCommonTextureGetNextTextureIndex(void)
{
    int i, j;
    unsigned int bit;
    int word;

    for (i = 0; i < g_nl_texture_slot_mask_words; i++) {
        word = g_nl_texture_slot_mask[i];
        if (word != 0xffffffff) {
            for (j = 0, bit = 1;; bit <<= 1, j++) {
                if (!(word & bit)) {
                    g_nl_texture_slot_mask[i] |= bit;
                    return i * 32 + j;
                    break;
                }
            }
        }
    }
    return -1;
}

void nlCommonTextureClearTextureIndex(int n)
{
    unsigned int bit;

    if (n >= 0) {
        bit = 1 << (n & 31);
        n >>= 5;
        g_nl_texture_slot_mask[n] &= ~bit;
    }
}

void nl_texture_slot_apply_params(TexContext *c, int slot)
{
    TexSurface *s;
    int index;
    unsigned int tsp, tcw;

    index = g_nl_texture_refs[slot].surface;
    tsp = c->tsp;
    tsp &= ~63;
    tcw = 0;
    s = &g_nl_texture_slots[index];
    tsp |= s->tsp;
    tcw |= s->tcw;
    c->tsp = tsp;
    c->tcw = tcw;
}

void nlCommonTextureGarbageCollection(void)
{
    TexSurface *s;
    int i;

    kmGarbageCollectTexture();
    s = g_nl_texture_slots;
    for (i = 0; i < g_nl_texture_surface_count; i++, s++) {
        if (!s->bound)
            nlCreateTextureParamA(s);
    }
}

void FUN_0c06ec20(void *(*callback)(TexDesc *))
{
    g_nl_texture_load_callback = callback;
}

int FUN_0c06ec30(int n)
{
    if (n == 8)
        n = 0;
    else if (n == 16)
        n = 1;
    else if (n == 32)
        n = 2;
    else if (n == 64)
        n = 3;
    else if (n == 128)
        n = 4;
    else if (n == 256)
        n = 5;
    else if (n == 512)
        n = 6;
    else if (n == 1024)
        n = 7;
    return n;
}

void nlSetTextureParameter(TexContext *c, int index)
{
    TexSurface *s;
    unsigned int tsp, tcw;

    tsp = c->tsp;
    tsp &= ~63;
    tcw = 0;
    s = &g_nl_texture_slots[index];
    tsp |= s->tsp;
    tcw |= s->tcw;
    c->tsp = tsp;
    c->tcw = tcw;
}

void nlInitTextureSurface(TexSurface *s, int count)
{
    int i;

    g_nl_texture_slots = s;
    g_nl_texture_surface_count = count;
    g_nl_texture_load_count = 0;
    g_nl_texture_base_index = 0;
    for (i = 0; i < count; i++, s++) {
        s->bound = -1;
        s->loaded = 0;
        s->link = -1;
    }
}

void nlCreateTextureParamA(TexSurface *s)
{
    TexSurface *d = s;
    unsigned int uv;

    uv = FUN_0c06ec30(d->width) << 3;
    uv = (uv & ~7) | FUN_0c06ec30(d->height);
    s->tsp = uv;
    uv = ((d->flags & 1) << 31) | ((d->flags & 8) << 27) |
         (d->type & 0x38000000) | ((~d->flags & 4) << 24) |
         ((d->flags & 16) << 21) | (d->addr >> 3);
    s->tcw = uv;
}

void nlCreateTextureParam(int index)
{
    TexSurface *s = &g_nl_texture_slots[index];

    if (!s->bound) {
        nlCreateTextureParamA(s);
    } else {
        s->tsp = g_nl_default_texture_surface.tsp;
        s->tcw = g_nl_default_texture_surface.tcw;
    }
}

void nlFreeTextureAll(void)
{
    TexSurface *s;
    int i;

    s = g_nl_texture_slots;
    for (i = 0; i < g_nl_texture_surface_count; s++, i++) {
        if (s->loaded && !s->bound)
            kmFreeTexture(s);
    }
    s = g_nl_texture_slots;
    for (i = 0; i < g_nl_texture_surface_count; i++, s++) {
        s->bound = -1;
        s->loaded = 0;
        s->link = -1;
    }
    g_nl_texture_base_index = 0;
    g_nl_texture_load_count = 0;
}

void nlLoadDummyTexture(void)
{
    kmCreateTextureSurface(&g_nl_default_texture_surface, k_nl_default_texture_desc.width,
                           k_nl_default_texture_desc.height, k_nl_default_texture_desc.type);
    kmLoadTexture(&g_nl_default_texture_surface, k_nl_default_texture_desc.data, 0, 0);
    nlCreateTextureParamA(&g_nl_default_texture_surface);
}

void FUN_0c06eea0(TexContext *c)
{
    unsigned int tsp, tcw;

    tsp = c->tsp;
    tsp &= ~63;
    tcw = c->tcw;
    tcw &= 0xf8000000;
    tsp |= g_nl_default_texture_surface.tsp;
    tcw |= g_nl_default_texture_surface.tcw;
    c->tsp = tsp;
    c->tcw = tcw;
}
