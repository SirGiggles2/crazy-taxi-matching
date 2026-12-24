/* @unit 0C06F8C0-0C070CC0 +r01 +jsrflags -division=cpu -round=nearest -pic=0 -optimize=1 -size -string=const -align16 -macsave=1 +res00 +abs=_g8_obj_98=0C2B9D28,_g8_ptr_9c=0C2B9D2C,_g_kamui_list_write_ptrs=0C2CEE9C,_g_nl_back_buffer=0C2B9734,_g_nl_background_context=0C2B9D48,_g_nl_color_clamp_bits=0C2B9708,_g_nl_display_9708=0C2B9708,_g_nl_display_buffers=0C2B96F4,_g_nl_display_counters=0C2BDB5C,_g_nl_display_flag_a=0C2BDB48,_g_nl_display_flag_b=0C2BDB58,_g_nl_display_format=0C2B9780,_g_nl_display_init_flag=0C2BD98C,_g_nl_display_loads=0C2BDB6C,_g_nl_display_mode=0C2B9704,_g_nl_display_pending=0C2B9700,_g_nl_display_phase=0C2B96FC,_g_nl_display_state=0C2B9694,_g_nl_flip_in_progress=0C2B9D24,_g_nl_front_buffer=0C2B970C,_g_nl_list_counter_snapshot=0C2B978C,_g_nl_metrics_counter=0C2B9848,_g_nl_metrics_load=0C2B984C,_g_nl_metrics_param_hi=0C2B97EC,_g_nl_metrics_param_lo=0C2B97E8,_g_nl_metrics_record=0C2B97A0,_g_nl_metrics_vram=0C2B97D0,_g_nl_mode_is_pal=0C2B9764,_g_nl_mode_is_zero=0C2B9760,_g_nl_pal_ext=0C145424,_g_nl_passes_configured=0C2B9788,_g_nl_scene_context=0C2BD388,_g_nl_screen_info=0C2BDB4C,_g_nl_stopwatch_start=0C2B986C,_g_nl_strip_context=0C2BD988,_g_nl_strip_preset=0C2B976C,_g_nl_texture_current_slot=0C2BDB40,_g_nl_texture_load_count=0C2BDB3C,_g_nl_ticks_per_unit=0C2B9784,_g_nl_viewport_h=0C2BDE5C,_g_nl_viewport_w=0C2BDE58,_g_nl_viewport_x=0C2BDE60,_g_nl_viewport_y=0C2BDE64,_g_nl_wait_vsync=0C2B9768,_k_nl_background_colors=0C14542C,_k_nl_clip_mode_bits=0C145428,_k_nl_display_format_table=0C112CF8,_k_nl_display_mode_table=0C112BA8,_k_nl_fog_mode_bits=0C1130F0,_k_nl_strip_filter_modes=0C1130E0,_k_nl_strip_presets=0C112D10,_k_nl_tick_scales=0C145438,_k_nl_version=0C1134E5,_kmSetCullingRegister=0C145CDA */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/naomi/nl_display.c, adapted to the version used here. Credit: FrescoFlacko. See ORIGIN.md. */
/* NAOMI nl display system: strip context setup, Kamui start-up, pass layout,
   TMU timing, frame buffer read-back and the fatal error screen. */
extern void _builtin_set_imask(int);
extern void _builtin_set_gbr(void *);
extern int _builtin_trapa(int);

typedef struct {
    unsigned int color;
} RenderColor;

typedef struct {
    int value;
} RenderWord;

typedef struct {
    int reserved;
    short width, height;
    short wide, interlace;
} DisplayScreenInfo;

typedef struct {
    int flash;
    int mode;
    short width, height;
} DisplayModeEntry;

typedef struct {
    unsigned int ctrl;
    float x, y, z;
    unsigned int base;
    unsigned int reserved0;
    unsigned int offset;
    unsigned int reserved1;
} BackVertex;

typedef struct {
    int first, second, third;
} BackColors;

typedef struct {
    void *first, *second;
} DisplayBuffers;

/* Kamui system configuration (96 bytes). */
typedef struct {
    unsigned int size, flags;
    void *buffers;
    unsigned int count;
    unsigned int width, height, format;
    unsigned int pitch;
    void *lists;
    unsigned int vertex_buffer;
    unsigned int vertex_size;
    float percent[5];
    unsigned int reserved[7];
    int list;
} DisplayState;

typedef struct {
    unsigned int control;
    unsigned int pad04;
    unsigned int listType;
    unsigned int userClip;
    unsigned int pad10[4];
    unsigned int colorType;
    unsigned int pad24[7];
    unsigned int textureMode;
    unsigned int alphaMode;
    unsigned int pad48[3];
    unsigned int filterMode;
    unsigned int pad58[14];
    unsigned int state;
    unsigned int ispTsp;
    unsigned int tsp;
} RenderStripContext;

typedef struct {
    unsigned int listType;
    unsigned int userClip;
    unsigned int colorType;
    unsigned int alphaMode;
    unsigned int textureMode;
} RenderPreset;

typedef struct {
    unsigned int flags;
    int polygon, depthCompare, depthWrite, cull, shade, userClip, reserved;
    int filter, clamp, flip, srcBlend, dstBlend, srcAccum, dstAccum, textureMode;
    unsigned int texAddress;
    unsigned int texWidth;
    unsigned int texHeight;
    unsigned int texFlags;
    unsigned int texFormat;
    unsigned int texBase;
    unsigned int texPalette;
    unsigned int colorMode;
    unsigned int listType;
    unsigned int depthBias;
    unsigned int fog;
    unsigned int alpha;
    float diffuseR, diffuseG, diffuseB, diffuseA;
    float offsetR, offsetG, offsetB, offsetA;
} RenderContext;

typedef struct {
    char pad00[0x28];
    float bank_scale;
    char pad2c[0x44 - 0x2c];
    int bank_count;
} RenderViewState;

#define flip_in_progress g_nl_flip_in_progress
#define strip_context g_nl_strip_context
#define strip_presets k_nl_strip_presets
#define strip_preset g_nl_strip_preset
#define strip_filter_modes k_nl_strip_filter_modes
#define fog_mode_bits k_nl_fog_mode_bits
#define scene_context g_nl_scene_context
#define background_context g_nl_background_context
#define render_list g8_obj_98
#define user_clip_word g8_ptr_9c
#define front_buffer g_nl_front_buffer
#define back_buffer g_nl_back_buffer
#define display_buffers g_nl_display_buffers
#define display_state g_nl_display_state
#define display_phase g_nl_display_phase
#define display_pending g_nl_display_pending
#define display_mode g_nl_display_mode
#define display_format g_nl_display_format
#define display_format_table k_nl_display_format_table
#define display_mode_table k_nl_display_mode_table
#define screen_info g_nl_screen_info
#define view_state D_0c2c3000
#define passes_configured g_nl_passes_configured
#define list_counters g_kamui_list_write_ptrs
#define list_counter_snapshot g_nl_list_counter_snapshot
#define clip_mode_bits k_nl_clip_mode_bits
#define color_clamp_bits g_nl_color_clamp_bits
#define background_colors k_nl_background_colors
#define viewport_w g_nl_viewport_w
#define viewport_h g_nl_viewport_h
#define viewport_x g_nl_viewport_x
#define viewport_y g_nl_viewport_y
#define ticks_per_unit g_nl_ticks_per_unit
#define tick_scales k_nl_tick_scales
#define metrics_record g_nl_metrics_record
#define metrics_vram g_nl_metrics_vram
#define metrics_param_lo g_nl_metrics_param_lo
#define metrics_param_hi g_nl_metrics_param_hi
#define metrics_counter g_nl_metrics_counter
#define metrics_load g_nl_metrics_load
#define stopwatch_start g_nl_stopwatch_start

extern int flip_in_progress;
extern RenderStripContext *strip_context;
extern int strip_presets[][5];
extern RenderPreset strip_preset;
extern unsigned int strip_filter_modes[];
extern unsigned int fog_mode_bits[];
extern RenderContext scene_context, background_context;
extern unsigned int render_list;
extern unsigned int *user_clip_word;
extern char front_buffer[], back_buffer[];
extern DisplayBuffers display_buffers;
extern DisplayState display_state;
extern int display_phase, display_pending, display_mode;
extern int display_format;
extern int display_format_table[];
extern DisplayModeEntry display_mode_table[];
extern DisplayScreenInfo screen_info;
extern RenderViewState view_state;
extern int passes_configured;
extern int *list_counters;
extern int list_counter_snapshot[];
extern unsigned int clip_mode_bits;
extern unsigned int color_clamp_bits;
extern BackColors background_colors;
extern float viewport_x, viewport_y, viewport_w, viewport_h;
extern float ticks_per_unit;
extern float tick_scales[];
extern int metrics_record[];
extern unsigned int metrics_vram[];
extern int metrics_param_lo, metrics_param_hi;
extern unsigned int metrics_counter, metrics_load;
extern int stopwatch_start;
extern int g_nl_display_init_flag, g_nl_texture_current_slot, g_nl_display_flag_a, g_nl_display_flag_b, g_nl_texture_load_count;
extern float g_nl_display_loads[4];
extern int g_nl_display_counters[4];

extern int g_nl_mode_is_zero, g_nl_mode_is_pal, g_nl_wait_vsync, g_nl_display_9708;
extern int kmSetPALEXTCallback(void (*)(int *), int);
extern const char k_nl_version[];
extern int g_nl_pal_ext;
extern void kmRender(void);
extern void kmFlipFrameBuffer(void);
extern int kmProcessVertexRenderState(void *);
extern int kmSetVertexRenderState(RenderContext *);
extern int kmSetBackGroundRenderState(RenderContext *);
extern int kmCreateVertexBuffer(void *, unsigned int, unsigned int, unsigned int, unsigned int);
extern int kmCreateFrameBufferSurface(void *, int, int, int, int);
extern int kmActivateFrameBuffer(void *, void *, int, int);
extern void nlLoadDummyTexture(void);
extern int kmInitDevice(int);
extern int kmSetDisplayMode(int, int, int, int);
extern void nlSetWindowSize(float, float, float, float);
extern int kmSetCullingRegister(float);
extern int kmSetWaitVsyncCount(int);
extern int kmSetFogTableColor(RenderColor);
extern int kmSetFogVertexColor(RenderColor);
extern int kmSetFogTable(void *);
extern int kmSetBorderColor(RenderColor);
extern int kmSetColorClampValue(RenderWord, RenderWord);
extern int kmSetUserClipping(void *, int, int, int, int, int);
extern int kmChangeDisplayFilterMode(int, int);
extern void kmGetCurrentScanline(int *);
extern int kmSetEORCallback(int, int);
extern int kmSetEndOfVertexCallback(int, int);
extern int kmSetVSyncCallback(int, int);
extern int kmSetHSyncCallback(int, int);
extern int kmSetHSyncLine(int);
extern int kmSetTexOverflowCallback(int, int);
extern int kmSetStripOverRunCallback(int, int);
extern int kmChangeLatencyModel(int, int);
extern int kmSetSystemConfiguration(DisplayState *);
extern int kmfSetTimeOutCount(int, int);
extern int kmfSetVertexBufferBaseAddress(int, int);
extern int kmfGetInternalSystemMetrics(void *);
extern int kmfSetFatalErrorCallback(int (*)(int));
extern int kmUseAnotherModifier(int);
extern int kmDiscardVertexBuffer(void *);
extern int kmSetBackGroundPlane(void **, int, int);
extern int kmSetAutoSortMode(int);

void FUN_0c0704c0(float depth, int first, int second, int third);
void nl_system_config_init(int pitch);
void FUN_0c070430(int on);

const char *FUN_0c06f1c0(void)
{
    return k_nl_version;
}

void FUN_0c06f1d0(int value)
{
    g_nl_pal_ext = value;
}

void nl_pal_ext_callback(int *arg)
{
    arg[1] = g_nl_pal_ext;
}

void sys_init(void)
{
    volatile int count, status;

    *(volatile unsigned int *)0xffa00020 = 0;
    *(volatile unsigned int *)0xffa0002c = 0x1201;
    *(volatile unsigned int *)0xffa00040 = 0x8201;
    while ((status = *(volatile unsigned int *)0xffa00040) != 0x8201) {
        for (count = 0; count < 0x10000; count++)
            ;
        *(volatile unsigned int *)0xffa00040 = 0x8201;
    }
}

void FUN_0c06f240(void)
{
    flip_in_progress = 1;
    kmRender();
    flip_in_progress = 0;
    kmFlipFrameBuffer();
}

void nlSetVertexMode(int index)
{
    strip_context->control = 0x600608;
    strip_context->listType = strip_presets[index][0];
    strip_context->userClip = strip_presets[index][1];
    strip_context->colorType = strip_presets[index][2];
    strip_context->alphaMode = strip_presets[index][3];
    strip_context->textureMode = strip_presets[index][4];
    strip_preset.listType = strip_presets[index][0];
    strip_preset.userClip = strip_presets[index][1];
    strip_preset.colorType = strip_presets[index][2];
    strip_preset.alphaMode = strip_presets[index][3];
    strip_preset.textureMode = strip_presets[index][4];
    kmProcessVertexRenderState(strip_context);
}

void gfx_strip_set_color_type(int index)
{
    unsigned int word = strip_context->ispTsp;

    strip_context->colorType = strip_presets[index][2];
    word = (word & 0xfcffffff) | (strip_context->colorType << 24);
    strip_context->ispTsp = word;
}

void gfx_strip_set_texture_mode(int mode)
{
    unsigned int word = strip_context->tsp;

    strip_context->filterMode = mode;
    word = (word & 0xffdfffff) | (strip_context->textureMode << 21);
    strip_context->tsp = word;
}

void gfx_strip_set_alpha_mode(int mode)
{
    unsigned int word = strip_context->tsp;

    strip_context->filterMode = mode;
    word = (word & 0xffefffff) | (strip_context->alphaMode << 20);
    strip_context->tsp = word;
}

void gfx_strip_set_filter_mode(int index)
{
    unsigned int word = strip_context->tsp;

    strip_context->filterMode = strip_filter_modes[index];
    word = (word & 0xffff9fff) | (strip_context->filterMode << 13);
    strip_context->tsp = word;
}

void nlSysInitStripContextVtx(RenderContext *context)
{
    context->flags = 0x03f3ffff;
    context->polygon = 0;
    context->depthCompare = 0;
    context->depthWrite = 1;
    context->texAddress = 0;
    context->cull = 0;
    context->shade = 4;
    context->userClip = 0;
    context->reserved = 0;
    context->filter = 1;
    context->clamp = 0;
    context->flip = 0;
    context->srcBlend = 8;
    context->dstBlend = 6;
    context->srcAccum = 0;
    context->dstAccum = 0;
    context->textureMode = 2;
    context->texAddress = 0;
    context->texWidth = 0;
    context->texHeight = 0;
    context->texFlags = 0;
    context->texFormat = 0;
    context->texBase = 0;
    context->texPalette = 0;
    context->colorMode = 4;
    context->listType = 3;
    context->alpha = 0;
    context->depthBias = 0;
    context->fog = 0;
    context->diffuseR = 1.0f;
    context->diffuseG = 1.0f;
    context->diffuseB = 1.0f;
    context->diffuseA = 1.0f;
    context->offsetR = 1.0f;
    context->offsetG = 1.0f;
    context->offsetB = 1.0f;
    context->offsetA = 1.0f;
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
}

void nlSysInitStripContextBG(RenderContext *context)
{
    context->flags = 0x03f3ffff;
    context->polygon = 0;
    context->depthCompare = 0;
    context->depthWrite = 0;
    context->texAddress = 0;
    context->cull = 0;
    context->shade = 4;
    context->userClip = 0;
    context->reserved = 0;
    context->filter = 1;
    context->clamp = 0;
    context->flip = 0;
    context->srcBlend = 10;
    context->dstBlend = 11;
    context->srcAccum = 0;
    context->dstAccum = 0;
    context->textureMode = 2;
    context->texAddress = 0;
    context->texWidth = 0;
    context->texHeight = 1;
    context->texFlags = 0;
    context->texFormat = 0;
    context->texBase = 0;
    context->texPalette = 0;
    context->colorMode = 4;
    context->listType = 1;
    context->alpha = 0;
    context->depthBias = 0;
    context->fog = 0;
    context->diffuseR = 1.0f;
    context->diffuseG = 1.0f;
    context->diffuseB = 1.0f;
    context->diffuseA = 1.0f;
    context->offsetR = 1.0f;
    context->offsetG = 1.0f;
    context->offsetB = 1.0f;
    context->offsetA = 1.0f;
    kmProcessVertexRenderState(context);
    kmSetBackGroundRenderState(context);
}

void FUN_0c06f550(int first, int second, int third)
{
    FUN_0c0704c0(100000.0f, first, second, third);
}

int nlCreateVertexBuffer_clx16(int opaque, int trans, int punch, int size)
{
    /* Both arms make the same call: the original keeps the unused phase test. */
    if (display_phase == 2)
        kmCreateVertexBuffer(&render_list, opaque, trans, punch, size);
    else
        kmCreateVertexBuffer(&render_list, opaque, trans, punch, size);
    kmCreateFrameBufferSurface(front_buffer, 0, 0, 0, 0);
    kmCreateFrameBufferSurface(back_buffer, 0, 0, 0, 0);
    kmActivateFrameBuffer(front_buffer, back_buffer, 0, 1);
    if (passes_configured == 0) {
        nlLoadDummyTexture();
        passes_configured = 1;
    }
    return 1;
}

void FUN_0c06f610(int mode, unsigned int flags, int param, int unused)
{
    RenderContext *scene;
    short height;
    int lines, split;
    float width;

    g_nl_mode_is_zero = 0;
    if (mode == 0)
        g_nl_mode_is_zero = 1;
    g_nl_mode_is_pal = 0;
    if (mode == 25 || mode == 24 || mode == 26 || mode == 27)
        g_nl_mode_is_pal = 1;
    _builtin_set_imask(14);
    if (*(int *)0xa05f689c >= 8)
        display_mode = 1;
    else
        display_mode = 0;
    sys_init();
    screen_info.wide = 0;
    screen_info.interlace = 0;
    if (flags & 0x80)
        screen_info.wide = 1;
    if (flags & 0x8000)
        screen_info.interlace = 1;
    display_format = display_format_table[flags & 15];
    kmInitDevice(display_mode_table[mode].flash);
    if (g_nl_mode_is_pal == 1)
        kmSetPALEXTCallback(nl_pal_ext_callback, 0);
    kmSetDisplayMode(display_mode_table[mode].mode, display_format, screen_info.wide,
                         screen_info.interlace);
    screen_info.width = display_mode_table[mode].width;
    screen_info.height = display_mode_table[mode].height;
    nlSysInitStripContextBG(&background_context);
    nlSysInitStripContextVtx(scene = &scene_context);
    strip_context = (RenderStripContext *)scene;
    g_nl_display_init_flag = 0;
    g_nl_texture_current_slot = -1;
    g_nl_display_flag_a = 0;
    g_nl_display_flag_b = 0;
    g_nl_texture_load_count = 0;
    g_nl_display_loads[0] = 0.0f;
    g_nl_display_loads[1] = 0.0f;
    g_nl_display_loads[2] = 0.0f;
    g_nl_display_loads[3] = 0.0f;
    g_nl_display_counters[0] = 0;
    g_nl_display_counters[1] = 0;
    g_nl_display_counters[2] = 0;
    g_nl_display_counters[3] = 0;
    view_state.bank_scale = 1.0f;
    view_state.bank_count = 0;
    split = 0;
    height = screen_info.height;
    width = (float)screen_info.width;
    if (split) {
        lines = height;
        if (screen_info.interlace == 1) {
            lines *= 2;
            if (lines > 480)
                lines = 480;
        }
        nlSetWindowSize(0.0f, 0.0f, width, (float)lines);
    } else {
        nlSetWindowSize(0.0f, 0.0f, width, (float)height);
    }
    kmSetCullingRegister(0.2f);
    *(unsigned int *)0xff000038 = 12;
    *(unsigned int *)0xff00003c = 12;
    g_nl_wait_vsync = param;
    kmSetWaitVsyncCount(param);
    nl_system_config_init(0x200000);
    FUN_0c070430(0);
    passes_configured = 0;
    g_nl_display_9708 = 104;
    _builtin_set_imask(0);
}

void gfx_init_display_mode_1(int mode, unsigned int flags, int param)
{
    FUN_0c06f610(mode, flags, param, 1);
}

void FUN_0c06f840(int mode, unsigned int flags, int param)
{
    FUN_0c06f610(mode, flags, param, 0);
}

void gfx_set_wait_vsync_count(int count)
{
    g_nl_wait_vsync = count;
    kmSetWaitVsyncCount(count);
}

void FUN_0c06f860(unsigned int color)
{
    RenderColor arg;

    arg.color = color;
    kmSetFogTableColor(arg);
}

void FUN_0c06f880(unsigned int color)
{
    RenderColor arg;

    arg.color = color;
    kmSetFogVertexColor(arg);
}

void thunk_kmSetFogTable(void *table)
{
    kmSetFogTable(table);
}

void gfx_strip_set_fog_mode(int index)
{
    unsigned int word = strip_context->ispTsp;

    strip_context->ispTsp = fog_mode_bits[index] | (word & 0xe7ffffff);
}

void gfx_set_culling_register(float value)
{
    kmSetCullingRegister(value);
}

void FUN_0c06f920(int color)
{
    RenderColor arg;

    arg.color = color | 0xff000000;
    kmSetBorderColor(arg);
}

void FUN_0c06f940(void)
{
    int *live = list_counters;
    int *saved = list_counter_snapshot;
    int i;

    for (i = 0; i < 5; i++)
        *saved++ = *live++;
}

void FUN_0c06f960(int *delta)
{
    int *live = list_counters;
    int *saved = list_counter_snapshot;
    int i;

    for (i = 0; i < 5; i++)
        *delta++ = *live++ - *saved++;
}

void FUN_0c06f980(int x0, int y0, int x1, int y1, register int mask)
{
    int i;

    for (i = 0; i < 5; i++, mask >>= 1) {
        if (mask & 1)
            kmSetUserClipping(&render_list, i, x0, y0, x1, y1);
    }
}

void gfx_set_user_clip_mode(unsigned int mode)
{
    mode &= 3;
    if (mode == 1)
        mode = 0;
    clip_mode_bits = mode;
}

void gfx_write_user_clip_word(int unused, int value)
{
    *user_clip_word = (value << 16) | 0x800000;
}

void gfx_update_display_flags(unsigned int flags)
{
    screen_info.wide = 0;
    if (flags & 0x80)
        screen_info.wide = 1;
    screen_info.interlace = 0;
    if (flags & 0x8000)
        screen_info.interlace = 1;
    kmChangeDisplayFilterMode(screen_info.wide, screen_info.interlace);
    FUN_0c06f550(background_colors.first, background_colors.second,
                             background_colors.third);
    nlSetWindowSize(viewport_x, viewport_y, viewport_w, viewport_h);
}

int FUN_0c06fa70(void)
{
    int line;

    kmGetCurrentScanline(&line);
    return line;
}

void gfx_set_eor_callback(int callback)
{
    kmSetEORCallback(callback, 0);
}

void gfx_set_end_of_vertex_callback(int callback)
{
    kmSetEndOfVertexCallback(callback, 0);
}

void gfx_set_vsync_callback(int callback)
{
    kmSetVSyncCallback(callback, 0);
}

void gfx_set_hsync_callback(int callback)
{
    kmSetHSyncCallback(callback, 0);
}

void gfx_set_hsync_line(int line)
{
    kmSetHSyncLine(line);
}

void gfx_set_tex_overflow_callback(int callback)
{
    kmSetTexOverflowCallback(callback, 0);
}

void gfx_set_strip_overrun_callback(int callback)
{
    kmSetStripOverRunCallback(callback, 0);
}

void nl_system_config_init(int pitch)
{
    display_state.size = 96;
    display_state.flags = 0;
    {
        DisplayBuffers *buffers = &display_buffers;

        buffers->first = front_buffer;
        buffers->second = back_buffer;
        display_state.buffers = buffers;
    }
    display_state.count = 2;
    display_state.width = 640;
    display_state.height = 0;
    display_state.format = 0;
    display_state.pitch = pitch;
    display_state.lists = &render_list;
    display_state.vertex_buffer = 0xacc00000;
    display_state.vertex_size = 0x100000;
    display_state.percent[0] = 70.0f;
    display_state.percent[1] = 5.0f;
    display_state.percent[2] = 25.0f;
    display_state.percent[3] = 0.0f;
    display_state.percent[4] = 0.0f;
    display_state.list = 0;
    display_phase = 3;
    display_pending = 0;
}

void FUN_0c06fbd0(int pitch)
{
    display_state.pitch = pitch;
}

void nlSysUseLatency2V(void)
{
    if (display_mode == 1) {
        display_state.list = 32;
        display_state.flags |= 0x10;
        display_phase = 2;
    } else {
        kmChangeLatencyModel(1, 32);
    }
}

void gfx_set_low_latency_model(void)
{
    if (display_mode == 1) {
        display_state.list = 0;
        display_state.flags &= ~0x10;
        display_phase = 3;
    } else {
        kmChangeLatencyModel(0, 0);
    }
}

void nlSysSetDirectListTypeLatency2V(int type)
{
    int list = 32;

    switch (type) {
    case 0:
        list = 32;
        break;
    case 2:
        list = 34;
        break;
    case 4:
        list = 36;
        break;
    }
    if (display_mode == 1)
        display_state.list = list;
    else
        kmChangeLatencyModel(1, list);
}

void gfx_set_stride_display(int height)
{
    display_state.flags |= 2;
    display_state.width = 640;
    display_state.height = height;
    display_state.format = display_format;
}

void gfx_clear_stride_display(void)
{
    display_state.flags &= ~2;
}

void gfx_set_timeout_10_0(void)
{
    kmfSetTimeOutCount(10, 0);
}

void gfx_set_timeout_10_10(void)
{
    kmfSetTimeOutCount(10, 10);
}

void FUN_0c06fd60(int pending)
{
    display_pending = pending;
}

void FUN_0c06fd70(unsigned int buffer)
{
    unsigned int address = buffer | 0xa0000000;

    if (display_mode == 1)
        display_state.vertex_buffer = address;
    else
        kmfSetVertexBufferBaseAddress(address, 0);
}

int nlCreateVertexBuffer_clx22(int a, int b, int c, int d)
{
    int total;
    int result;
    DisplayState *cfg = &display_state;
    int pending = display_pending;

    if (display_phase == 3) {
        total = a + b + c + d + pending;
        total += total;
    } else if (cfg->list == 32) {
        total = b + c + d + pending;
    } else if (cfg->list == 34) {
        total = a + b + d + pending;
    } else if (cfg->list == 36) {
        total = a + b + c + d;
    }
    cfg->vertex_size = total;
    if (display_phase == 3) {
        total /= 2;
        cfg->percent[0] = (float)a * 100.0f / (float)total;
        cfg->percent[1] = (float)b * 100.0f / (float)total;
        cfg->percent[2] = (float)c * 100.0f / (float)total;
        cfg->percent[3] = (float)d * 100.0f / (float)total;
        cfg->percent[4] = (float)pending * 100.0f / (float)total;
    } else if (cfg->list == 32) {
        cfg->percent[0] = 0.0f;
        cfg->percent[1] = (float)b * 100.0f / (float)total;
        cfg->percent[2] = (float)c * 100.0f / (float)total;
        cfg->percent[3] = (float)d * 100.0f / (float)total;
        cfg->percent[4] = (float)pending * 100.0f / (float)total;
    } else if (cfg->list == 34) {
        cfg->percent[0] = (float)a * 100.0f / (float)total;
        cfg->percent[1] = (float)b * 100.0f / (float)total;
        cfg->percent[2] = 0.0f;
        cfg->percent[3] = (float)d * 100.0f / (float)total;
        cfg->percent[4] = (float)pending * 100.0f / (float)total;
    } else if (cfg->list == 36) {
        cfg->percent[0] = (float)a * 100.0f / (float)total;
        cfg->percent[1] = (float)b * 100.0f / (float)total;
        cfg->percent[2] = (float)c * 100.0f / (float)total;
        cfg->percent[3] = (float)d * 100.0f / (float)total;
        cfg->percent[4] = 0.0f;
    }
    result = kmSetSystemConfiguration(&display_state);
    if (result != 0)
        _builtin_trapa(65);
    *user_clip_word = 0x800000;
    if (passes_configured == 0) {
        nlLoadDummyTexture();
        passes_configured = 1;
    }
    return result;
}

int nlCreateVertexBuffer(int a, int b, int c, int d)
{
    int result;

    if (display_mode == 1)
        result = nlCreateVertexBuffer_clx22(a, b, c, d);
    else
        result = nlCreateVertexBuffer_clx16(a, b, c, d);
    return result;
}

void gfx_clear_display_flag20(void)
{
    display_state.flags &= ~0x100000;
}

void gfx_set_display_flag20(void)
{
    display_state.flags |= 0x100000;
}

void nlSysMetricsInit(void)
{
    int control;

    _builtin_set_imask(14);
    control = *(signed char *)0xffd80004;
    *(signed char *)0xffd80004 = control & -2;
    *(unsigned char *)0xffd80000 = 1;
    *(unsigned short *)0xffd80010 = 2;
    *(unsigned int *)0xffd80008 = ~0U;
    *(unsigned int *)0xffd8000c = ~0U;
    *(unsigned char *)0xffd80004 = control | 1;
    ticks_per_unit = 1.28f;
    _builtin_set_imask(0);
}

void sys_start_profile_timer_scaled(int mode)
{
    int control;

    _builtin_set_imask(14);
    if (mode < 0 || mode > 4)
        mode = 2;
    control = *(signed char *)0xffd80004;
    *(signed char *)0xffd80004 = control & -2;
    *(unsigned char *)0xffd80000 = 1;
    *(unsigned short *)0xffd80010 = mode;
    *(unsigned int *)0xffd80008 = ~0U;
    *(unsigned int *)0xffd8000c = ~0U;
    *(unsigned char *)0xffd80004 = control | 1;
    ticks_per_unit = tick_scales[mode];
    _builtin_set_imask(0);
}

void FUN_0c070080(void)
{
    kmfGetInternalSystemMetrics(metrics_record);
}

int gfx_get_metrics_time(void)
{
    return (int)((float)metrics_counter * ticks_per_unit);
}

int gfx_get_metrics_load_time(void)
{
    return (int)((float)metrics_load * ticks_per_unit);
}

int gfx_get_metrics_time_5(void)
{
    int time;

    time = metrics_record[0];
    time -= metrics_record[5];
    if (time < 0)
        time = -time;
    return time;
}

int gfx_get_metrics_time_3(void)
{
    int time;

    time = metrics_record[0];
    time -= metrics_record[3];
    if (time < 0)
        time = -time;
    return time;
}

void nlSysMetricsGetFrameBuffer(unsigned int *dst)
{
    unsigned int *out = dst;
    int width = screen_info.width;
    unsigned int *src = (unsigned int *)(metrics_vram[0] + 0xa5000000);
    int format = display_format;
    int x, y;

    if (format <= 3) {
        width += width;
    } else if (format <= 4) {
        width = width * 3;
    } else if (format <= 5) {
        width <<= 2;
    } else {
        for (;;) {
        }
    }
    width /= 4;
    for (y = 0; y < screen_info.height; ++y) {
        for (x = 0; x < width; ++x)
            *out++ = *src++;
    }
}

void nlSysMetricsGetFrameBufferUser(unsigned short *dst)
{
    unsigned short *out = dst;
    int width = screen_info.width;
    unsigned short *src = (unsigned short *)(metrics_vram[0] + 0xa5000000);
    int format = display_format;
    int x, y;

    if (format <= 3) {
        width *= 2;
    } else if (format <= 4) {
        width = width * 3;
    } else if (format <= 5) {
        width *= 4;
    } else {
        for (;;) {
        }
    }
    width /= 2;
    out += 2048;
    for (y = 0; y < screen_info.height; y += 5) {
        for (x = 0; x < width; x += 5) {
            *out++ = *src;
            src += 5;
        }
        src += 2560;
    }
}

int FUN_0c0702b0(void)
{
    return *(int *)0xffd8000c;
}

int FUN_0c0702c0(int ticks)
{
    return (int)((float)ticks * ticks_per_unit);
}

int FUN_0c0702d0(int start, int current)
{
    return start - current;
}

void FUN_0c0702e0(void)
{
    stopwatch_start = FUN_0c0702b0();
}

int FUN_0c0702f0(void)
{
    int now = FUN_0c0702b0();
    int ticks = FUN_0c0702d0(stopwatch_start, now);

    return FUN_0c0702c0(ticks);
}

int FUN_0c070310(void)
{
    int now = FUN_0c0702b0();
    int ticks = FUN_0c0702d0(stopwatch_start, now);

    return FUN_0c0702c0(ticks);
}

void FUN_0c070330(int first, int second)
{
    RenderWord a, b;

    a.value = first;
    b.value = second;
    kmSetColorClampValue(a, b);
}

void gfx_set_color_clamp_bits(unsigned int first, unsigned int second)
{
    color_clamp_bits = ((~first & 7u) << 5) + ((~second & 7u) << 2);
}

int nlFatalErrorTrap(int mode)
{
    RenderColor color;

    switch (mode) {
    case 1:
        color.color = 0xff0000ff;
        break;
    case 2:
        color.color = 0xffff0000;
        break;
    case 3:
        color.color = 0xff00ff00;
        break;
    case 4:
        color.color = 0xffff00ff;
        break;
    }
    kmSetBorderColor(color);
    /* hangs here; the second loop and the return are never reached, but the compiler keeps the loop */
    for (;;) {
    }
    for (;;) {
        if (0)
            break;
    }
    return mode;
}

void gfx_fatal_error_ignore(void)
{
}

void FUN_0c070430(int on)
{
    if (!on)
        kmfSetFatalErrorCallback(nlFatalErrorTrap);
    else
        kmfSetFatalErrorCallback((int (*)(int))gfx_fatal_error_ignore);
}

void gfx_use_another_modifier(void)
{
    kmUseAnotherModifier(1);
}

void US_0c070b60(unsigned int value)
{
    *(unsigned int *)0xa05f811c = value;
}

int gfx_get_vertex_buffer_bytes(void)
{
    return display_state.vertex_size << 2;
}

int FUN_0c070480(void)
{
    return metrics_param_lo;
}

int FUN_0c070490(void)
{
    return metrics_param_hi;
}

void FUN_0c0704a0(unsigned int a, unsigned int b)
{
    kmfSetTimeOutCount(a, b);
}

void FUN_0c0704b0(void)
{
    kmDiscardVertexBuffer(&render_list);
}

void FUN_0c0704c0(float depth, int first, int second, int third)
{
    BackVertex vertex[3];
    void *plane[3];
    float z;
    short w;
    DisplayScreenInfo *screen;

    z = 1.0f / depth;
    background_colors.first = first;
    background_colors.second = second;
    background_colors.third = third;
    vertex[0].ctrl = 0xe0000000;
    vertex[0].x = 0.0f;
    vertex[0].y = 0.0f;
    vertex[0].z = z;
    vertex[0].base = first;
    vertex[0].offset = first;
    vertex[1].ctrl = 0xe0000000;
    screen = &screen_info;
    w = screen->width;
    if (screen->interlace) {
        vertex[1].x = (float)(w * 2);
    } else {
        vertex[1].x = (float)w;
    }
    vertex[1].y = 0.0f;
    vertex[1].z = z;
    vertex[1].base = second;
    vertex[1].offset = second;
    vertex[2].ctrl = 0xf0000000;
    vertex[2].x = 0.0f;
    vertex[2].y = screen->height;
    vertex[2].z = z;
    vertex[2].base = third;
    vertex[2].offset = third;
    plane[0] = &vertex[0];
    plane[1] = &vertex[1];
    plane[2] = &vertex[2];
    kmSetBackGroundPlane(plane, 0, 32);
}

void gfx_set_auto_sort_mode(int mode)
{
    kmSetAutoSortMode(mode);
}
