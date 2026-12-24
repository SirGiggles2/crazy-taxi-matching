/* @unit 0C0721E0-0C072760 +res00 -align16 -macsave=1 +abs=_g_nl_matrix_stack_ready=0C2BDB9C,_g_nl_render_texture=0C2BDB80,_g_nl_render_texture_type=0C2BDB7C,_g_nl_screen=0C2BDB4C,_g_nl_texture_base_index=0C2BDB44,_g_nl_texture_refs=0C2B9648,_g_nl_texture_slots=0C2BD380,_g_nl_viewport_h=0C2BDE5C,_g_nl_viewport_w=0C2BDE58,_g_nl_viewport_x=0C2BDE60,_g_nl_viewport_y=0C2BDE64 */
/* The nl library, drawing into a texture: a table of render textures, each with one texture number and one texture slot. */
typedef unsigned int U32;
typedef struct { int texture, slot; short width, height, draw_width, draw_height; } RENDERTEX;
typedef struct { RENDERTEX *table; int num; int current; float wx, wy, ww, wh; } RENDERTEXES;
typedef struct { int used, slot; } TEXREF;
typedef struct { int pad[10]; } SURFACE;
typedef struct { SURFACE surface; int error; int loaded; int pad1[2]; int link; } TEXSLOT;
typedef struct { int pad; short width, height; } SCREEN;

extern RENDERTEXES g_nl_render_texture;
extern TEXREF *g_nl_texture_refs;
extern TEXSLOT *g_nl_texture_slots;
extern int g_nl_texture_base_index;
extern SCREEN g_nl_screen;
extern float g_nl_viewport_x, g_nl_viewport_y, g_nl_viewport_w, g_nl_viewport_h;
extern signed char g_nl_matrix_stack_ready;
extern int g_nl_render_texture_type;

/* names the other files of this repo use for these */
#define nlRenderTextureInit FUN_0c071ae0
#define nlRenderTextureSet FUN_0c071b20
#define nlRenderTextureSet_Stride FUN_0c071b30
#define nlRenderTextureSet_Sub FUN_0c071b40
#define nlRenderTextureFreeAll FUN_0c071db0
#define nl_render_texture_set_type FUN_0c071f70

int nlCommonTextureGetNextTextureIndex(void);
void nlCommonTextureClearTextureIndex(int slot);
void nlCreateTextureParam(int slot);
int kmCreateTextureSurface(SURFACE *s, int width, int height, int type);
int kmFreeTexture(SURFACE *s);
int kmRenderTexture(SURFACE *s);
void nlSetWindowSize(float x, float y, float w, float h);
void nlMatrixMode(int mode);
void nl_set_cnv_proj_pers(void);
int nlRenderTextureSet_Sub(U32 no, int texture, int width, int height, int twiddled);

void nlRenderTextureInit(void *work, int num)
{
    RENDERTEX *p = (RENDERTEX *)(((int)work + 31) & ~31);

    g_nl_render_texture.table = p;
    if (num < 0) num = 0;
    g_nl_render_texture.num = num;
    g_nl_render_texture.current = -1;
    while (num-- > 0) {
        p->texture = -1;
        p->slot = -1;
        p++;
    }
    g_nl_render_texture_type = 1;
}

int nlRenderTextureSet(U32 no, int texture, int width, int height)
{
    return nlRenderTextureSet_Sub(no, texture, width, height, 1);
}

int nlRenderTextureSet_Stride(U32 no, int texture, int width, int height)
{
    return nlRenderTextureSet_Sub(no, texture, width, height, 0);
}

/* makes the surface; the sizes are rounded up to a power of 2, from 32 up to 1024 wide and 512 high */
int nlRenderTextureSet_Sub(U32 no, int texture, int width, int height, int twiddled)
{
    int org = texture;
    RENDERTEX *p = g_nl_render_texture.table;
    TEXSLOT *s;
    int w, h, index, slot, error;

    if (no > g_nl_render_texture.num) return -1;
    if (texture < 0) return -1;
    p += no;
    if (p->texture >= 0) return -1;
    if (width <= 32) w = 32;
    else if (width <= 64) w = 64;
    else if (width <= 128) w = 128;
    else if (width <= 256) w = 256;
    else if (width <= 512) w = 512;
    else w = 1024;
    if (height <= 32) h = 32;
    else if (height <= 64) h = 64;
    else if (height <= 128) h = 128;
    else if (height <= 256) h = 256;
    else h = 512;
    texture += g_nl_texture_base_index;
    index = texture;
    if (g_nl_texture_refs[index].used != 0) return -1;
    g_nl_texture_refs[index].used = 1;
    g_nl_texture_refs[index].slot = nlCommonTextureGetNextTextureIndex();
    slot = g_nl_texture_refs[index].slot;
    s = &g_nl_texture_slots[slot];
    if (s->loaded != 0) return -1;
    error = kmCreateTextureSurface(&g_nl_texture_slots[slot].surface, w, h, g_nl_render_texture_type | 0x900);
    g_nl_texture_slots[slot].error = error;
    nlCreateTextureParam(slot);
    s->link = slot;
    s->loaded = 1;
    p = g_nl_render_texture.table;
    p = p + no;
    p->texture = org;
    p->slot = slot;
    p->width = w;
    p->height = h;
    if (w > g_nl_screen.width) w = g_nl_screen.width;
    if (h > g_nl_screen.height) h = g_nl_screen.height;
    p->draw_width = w;
    p->draw_height = h;
    return error;
}

void nlRenderTextureFree(U32 no)
{
    RENDERTEX *p = g_nl_render_texture.table;
    int index, slot;

    if (no > g_nl_render_texture.num) return;
    p += no;
    index = p->texture;
    if (index < 0) return;
    p->texture = -1;
    p->slot = -1;
    index += g_nl_texture_base_index;
    if (g_nl_texture_refs[index].used == 0) return;
    g_nl_texture_refs[index].used = 0;
    slot = g_nl_texture_refs[index].slot;
    g_nl_texture_refs[index].slot = -1;
    nlCommonTextureClearTextureIndex(slot);
    if (g_nl_texture_slots[slot].loaded != 0) {
        if (g_nl_texture_slots[slot].error == 0) kmFreeTexture(&g_nl_texture_slots[slot].surface);
        g_nl_texture_slots[slot].error = -1;
        g_nl_texture_slots[slot].loaded = 0;
        g_nl_texture_slots[slot].link = -1;
    }
}

void nlRenderTextureFreeAll(void)
{
    int i;

    for (i = 0; i < g_nl_render_texture.num; i++) nlRenderTextureFree(i);
}

/* from here on, draw into render texture no */
void nlRenderTextureBegin(U32 no)
{
    RENDERTEX *p = g_nl_render_texture.table;
    int mode;

    if (g_nl_render_texture.current >= 0) {
        g_nl_render_texture.current = -1;
        nlSetWindowSize(g_nl_render_texture.wx, g_nl_render_texture.wy, g_nl_render_texture.ww, g_nl_render_texture.wh);
    }
    if (no > g_nl_render_texture.num) return;
    p += no;
    if (p->texture < 0) return;
    if (p->slot < 0) return;
    g_nl_render_texture.current = no;
    g_nl_render_texture.wx = g_nl_viewport_x;
    g_nl_render_texture.wy = g_nl_viewport_y;
    g_nl_render_texture.ww = g_nl_viewport_w;
    g_nl_render_texture.wh = g_nl_viewport_h;
    nlSetWindowSize(0.0f, 0.0f, (float)p->draw_width, (float)p->draw_height);
    mode = g_nl_matrix_stack_ready;
    nlMatrixMode(3);
    nl_set_cnv_proj_pers();
    nlMatrixMode(mode);
}

/* render it, then put the window back */
void nlRenderTextureEnd(void)
{
    RENDERTEX *p = g_nl_render_texture.table;
    TEXSLOT *s;
    int mode, slot;

    if (g_nl_render_texture.current >= 0) {
        p += g_nl_render_texture.current;
        slot = p->slot;
        s = &g_nl_texture_slots[slot];
        if (s->error == 0) kmRenderTexture(&s->surface);
        *(int *)0xA05F8068 = (p->draw_width - 1) << 16;
        *(int *)0xA05F806C = (p->draw_height - 1) << 16;
        g_nl_render_texture.current = -1;
        nlSetWindowSize(g_nl_render_texture.wx, g_nl_render_texture.wy, g_nl_render_texture.ww, g_nl_render_texture.wh);
        mode = g_nl_matrix_stack_ready;
        nlMatrixMode(3);
        nl_set_cnv_proj_pers();
        nlMatrixMode(mode);
    }
}

void nl_render_texture_set_type(int type)
{
    g_nl_render_texture_type = type;
}

TEXSLOT *nl_render_texture_surface(int no)
{
    RENDERTEX *p = g_nl_render_texture.table;

    p += no;
    no = p->slot;
    return &g_nl_texture_slots[no];
}

TEXSLOT *nl_render_texture_current_surface(void)
{
    RENDERTEX *p = g_nl_render_texture.table;
    int no = g_nl_render_texture.current;

    if (no < 0) return 0;
    if ((U32)no > g_nl_render_texture.num) return 0;
    p += no;
    if (p->texture < 0) return 0;
    if (p->slot < 0) return 0;
    no = p->slot;
    return &g_nl_texture_slots[no];
}

void nl_render_texture_size(int no, int *width, int *height)
{
    RENDERTEX *p;

    p = g_nl_render_texture.table;
    p += no;
    *width = p->width;
    *height = p->height;
}

void nl_render_texture_current_size(int *width, int *height)
{
    RENDERTEX *p = g_nl_render_texture.table;

    p += g_nl_render_texture.current;
    *width = p->width;
    *height = p->height;
}
