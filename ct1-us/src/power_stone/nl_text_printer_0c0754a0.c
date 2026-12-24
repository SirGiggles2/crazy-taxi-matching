/* @unit 0C0754A0-0C075ACC +r32 +jsrflags -division=cpu -round=nearest -pic=0 -optimize=1 -string=const -align16 -macsave=1 +abs=_g_dbg_cell_h=0C2AC568,_g_dbg_cell_w=0C2AC564,_g_dbg_cursor_x=0C2AC55C,_g_dbg_cursor_y=0C2AC560,_g_dbg_line_start_x=0C2AC56C,_g_dbg_screen_h=0C14862C,_g_dbg_screen_x=0C148634,_g_dbg_screen_y=0C148638,_g_dbg_text_argb=0C2AC5A4,_g_dbg_text_cell_w=0C2AC5A0,_g_dbg_text_color=0C2AC5C4,_g_dbg_text_depth=0C2AC5AC,_g_dbg_text_flags=0C2AC558,_g_dbg_text_glyphs=0C1485C0,_g_dbg_text_header=0C2AC5B4,_g_dbg_text_origin=0C2AC5A8,_g_dbg_text_surface=0C2AC5CC,_g_dbg_text_uv_scale=0C2AC5B0,_g_dbg_text_uv_table=0C2AC5F4,_g_dbg_text_z=0C1485BC,_g_dbg_vsprintf_buf=0C2AC358,_g_nl_screen_h=0C2B062C,_k_dbg_text_rotated=0C1485B8 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/naomi/nl_text_printer.c, adapted to the version used here. Credit: FrescoFlacko. See ORIGIN.md. */
/* NAOMI library debug text printer: glyph table, cursor, number formatting and packed
   sprite packets. */
typedef char *va_list;
#define va_start(ap, param)                                                     \
    ((ap) = ((unsigned int)((char *)&(param) + sizeof(param)) % 4u              \
                 ? (char *)&(param) + sizeof(param) + (4u - sizeof(param) % 4u) \
                 : (char *)&(param) + sizeof(param)))
#define va_arg(ap, type)                                                        \
    ((ap) = ((unsigned int)((ap) + sizeof(type)) % 4u                           \
                 ? (ap) + sizeof(type) + (4u - sizeof(type) % 4u)               \
                 : (ap) + sizeof(type)),                                        \
     *(type *)((unsigned int)((ap) - sizeof(type)) % 4u                         \
                   ? (ap) - sizeof(type) - (4u - sizeof(type) % 4u)             \
                   : (ap) - sizeof(type)))

typedef struct {
    unsigned int control, mode, param, texture, color, list;
} TextHeader;
typedef struct {
    unsigned int unused0[2];
    unsigned int param;
    unsigned int unused1[3];
    unsigned int format;
    unsigned int address;
} TextSurface;

extern void _builtin_prefetch(void *);
extern int kmCreateTextureSurface(void *, int, int, int);
extern int kmLoadTexture(void *, int, int, int);
extern int vsprintf(char *, const char *, va_list);

extern int k_dbg_text_rotated;
extern float g_dbg_text_z;
extern float g_dbg_screen_x;
extern float g_dbg_screen_y;
extern float g_dbg_screen_h;
extern int g_dbg_text_glyphs;
extern unsigned int g_dbg_text_flags;
extern int g_dbg_cursor_x;
extern int g_dbg_cursor_y;
extern int g_dbg_cell_w;
extern int g_dbg_cell_h;
extern int g_dbg_line_start_x;
extern short g_dbg_text_cell_w;
extern int g_dbg_text_argb;
extern float g_dbg_text_origin;
extern float g_dbg_text_depth;
extern float g_dbg_text_uv_scale;
extern TextHeader g_dbg_text_header;
extern int g_dbg_text_color;
extern TextSurface g_dbg_text_surface;
extern short g_dbg_text_uv_table[];
extern short g_nl_screen_h;
extern unsigned int *D_0c2b615c;
extern char g_dbg_vsprintf_buf[];

#define HEADER g_dbg_text_header
#define SURFACE g_dbg_text_surface
#define UV_TABLE g_dbg_text_uv_table
#define UV_SCALE g_dbg_text_uv_scale
#define ROTATED k_dbg_text_rotated
#define SCREEN_H g_nl_screen_h
#define RENDER_COUNTERS D_0c2b615c

void nlPrintInitFontTexture(void);
void nlPuts(signed char *text);

void nlInitFont(int glyphs)
{
    g_dbg_text_glyphs = glyphs;
}

void nlPrintSetZ(float z)
{
    g_dbg_text_z = 1.0f / z;
}

void nlPrintTileClipMode(int mode)
{
    HEADER.control &= 0xfffcffff;
    HEADER.control |= mode << 16;
}

void nlInitPrint(void)
{
    int i;
    float f;
    g_dbg_cursor_x = 0;
    g_dbg_cursor_y = 0;
    g_dbg_line_start_x = 0;
    g_dbg_text_argb = -1;
    g_dbg_text_cell_w = 8;
    g_dbg_cell_w = 8;
    g_dbg_cell_h = 8;
    g_dbg_text_flags = 0;
    g_dbg_text_origin = 0.0f;
    g_dbg_text_depth = 1.0f;
    UV_SCALE = 0.0078125f;
    for (i = 0; i < 257; i++) {
        f = (float)i * UV_SCALE;
        UV_TABLE[i] = ((short *)&f)[1];
    }
    kmCreateTextureSurface(&SURFACE, 8, 0x400, 0x902);
    kmLoadTexture(&SURFACE, g_dbg_text_glyphs, 0, 0);
    nlPrintInitFontTexture();
}

void nlPrintMonitorMode(int rotated)
{
    ROTATED = rotated;
}

void nlPrintSetOpaqueMode(int list)
{
    HEADER.list = list;
    HEADER.control &= 0xf8ffffff;
    HEADER.param &= 0x03ffffff;
    if (list) {
        HEADER.param |= 0x20000000;
    } else {
        HEADER.control |= 0x02000000;
        HEADER.param |= 0x94000000;
    }
}

void nlPrintSetGarbagedTexture(void)
{
    TextHeader *h = &HEADER;
    unsigned int f = SURFACE.format;
    h->texture = (((f & 1) << 31) | ((f & 8) << 27)) | (SURFACE.param & 0x38000000) |
                 ((~f & 4) << 24) | ((f & 16) << 21) | (SURFACE.address >> 3);
}

void nlPrintInitFontTexture(void)
{
    HEADER.control = 0xa2000009;
    HEADER.mode = 0x80000000;
    HEADER.param = 0x949004c7;
    nlPrintSetGarbagedTexture();
    HEADER.color = -1;
    HEADER.list = 0;
}

unsigned int *nlCharacter(int x, int y, signed char glyph, unsigned int *packet)
{
    float y1;
    float y0;
    float x0;
    float x1;
    float z = g_dbg_text_z;
    int u, v, t;
    if (!ROTATED) {
        x1 = (x0 = (float)x) + (float)g_dbg_cell_w;
        y1 = (y0 = (float)y) + (float)g_dbg_cell_h;
        u = UV_TABLE[glyph];
        v = (&UV_TABLE[glyph])[1];
        packet[0] = -1;
        ((float *)packet)[1] = x0;
        ((float *)packet)[2] = y0;
        ((float *)packet)[3] = z;
        ((float *)packet)[4] = x1;
        ((float *)packet)[5] = y0;
        ((float *)packet)[6] = z;
        ((float *)packet)[7] = x1;
        _builtin_prefetch(packet);
        packet += 8;
        ((float *)packet)[0] = y1;
        ((float *)packet)[1] = z;
        ((float *)packet)[2] = x0;
        ((float *)packet)[3] = y1;
        packet[4] = (glyph << 24) | (glyph << 16) | (glyph << 8) | glyph;
        packet[5] = u;
        packet[6] = u | 0x3f800000;
        packet[7] = v | 0x3f800000;
    } else {
        t = x;
        x = (unsigned int)(-y) - g_dbg_cell_h + SCREEN_H;
        y = t;
        x0 = (x1 = (float)x) + (float)g_dbg_cell_h;
        y1 = (y0 = (float)y) + (float)g_dbg_cell_w;
        u = UV_TABLE[glyph];
        v = (&UV_TABLE[glyph])[1];
        packet[0] = -1;
        ((float *)packet)[1] = x1;
        ((float *)packet)[2] = y0;
        ((float *)packet)[3] = z;
        ((float *)packet)[4] = x0;
        ((float *)packet)[5] = y0;
        ((float *)packet)[6] = z;
        ((float *)packet)[7] = x0;
        _builtin_prefetch(packet);
        packet += 8;
        ((float *)packet)[0] = y1;
        ((float *)packet)[1] = z;
        ((float *)packet)[2] = x1;
        ((float *)packet)[3] = y1;
        packet[4] = (glyph << 24) | (glyph << 16) | (glyph << 8) | glyph;
        packet[5] = v;
        packet[6] = u;
        packet[7] = u | 0x3f800000;
    }
    _builtin_prefetch(packet);
    packet += 8;
    return packet;
}

void nlPrnIndentOn(void)
{
    g_dbg_text_flags |= 1;
}

void nlPrnIndentOff(void)
{
    g_dbg_text_flags &= ~1;
}

void nlSetFontSize(int width, int height)
{
    g_dbg_cell_w = width;
    g_dbg_cell_h = height;
}

void nlPuts(signed char *text)
{
    unsigned int slot = HEADER.list ? 0 : 2;
    unsigned int address = RENDER_COUNTERS[slot];
    unsigned int *packet;
    int x = g_dbg_cursor_x, y = g_dbg_cursor_y, origin = g_dbg_text_flags & 1;
    *(unsigned int *)0xff00003c = *(unsigned int *)0xff000038 = address >> 24;
    packet = (unsigned int *)((address & 0x03ffffff) | 0xe0000000);
    packet[0] = HEADER.control;
    packet[1] = HEADER.mode;
    packet[2] = HEADER.param;
    packet[3] = HEADER.texture;
    packet[4] = HEADER.color;
    _builtin_prefetch(packet);
    packet += 8;
    while (*text) { if (*text != ' ') { if (*text == '\n') { x = 0; if (origin) x = g_dbg_line_start_x; y += g_dbg_cell_h; goto next; } else if (*text == '\r') { x = 0; if (origin) x = g_dbg_line_start_x; goto next; } else { packet = nlCharacter(x, y, *text, packet); } } x += g_dbg_cell_w; next: text++; }
    g_dbg_cursor_x = x;
    g_dbg_cursor_y = y;
    RENDER_COUNTERS[slot] =
        (RENDER_COUNTERS[slot] & 0xfc000000) | ((unsigned int)packet & 0x03ffffff);
}

void nlLocate(int column, int row)
{
    if (!ROTATED) {
        g_dbg_line_start_x = g_dbg_cursor_x = (int)((float)(g_dbg_cell_w * column) + g_dbg_screen_x);
        g_dbg_cursor_y = (int)((float)(g_dbg_cell_h * row) + g_dbg_screen_y);
    } else {
        g_dbg_line_start_x = g_dbg_cursor_x = (int)((float)(g_dbg_cell_w * column) + g_dbg_screen_y);
        g_dbg_cursor_y = (int)((float)(g_dbg_cell_h * row + SCREEN_H) - g_dbg_screen_x - g_dbg_screen_h);
    }
}

void nlPrintColor(int color)
{
    g_dbg_text_color = color;
}

int nlPrintf(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    vsprintf(g_dbg_vsprintf_buf, format, arguments);
    nlPuts((signed char *)g_dbg_vsprintf_buf);
    return 0;
}
