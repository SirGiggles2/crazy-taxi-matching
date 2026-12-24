/* @unit 0C0734E0-0C074860 +r32 -align16 -macsave=1 -round=zero */
/* The nl library: start-up, the shading and texture bits, the screen, the vertex buffer, timers and fatal errors. */

typedef struct { int a, b, c, d, e; } VMODE;
typedef union { unsigned int argb; } COLOR;
typedef struct { int a, b, c; } BACK;
typedef struct { short f0, f2, w, h, f8, wide; } SCREEN;
typedef struct { int device, mode; short w, h; } DISPLAY;
typedef struct { char pad[40]; float f40; char pad2[24]; int f68; } WORK;
typedef struct { int flag; float x, y, z; int color, f20, color2, f28; } VERTEX;

typedef struct {
    int flag, f4, f8, f12, f16, f20, f24, f28, f32, f36, f40, f44, f48, f52, f56, f60, f64, f68, f72, f76, f80, f84, f88, f92, f96, f100, f104, f108;
    float f112, f116, f120, f124, f128, f132, f136, f140;
    int f144, f148, f152;
} CONTEXT;

typedef struct {
    int size, flag;
    int **surface;
    int num, width, f20, f24, texture;
    int *buffer;
    int f36, f40;
    float f44, f48, f52, f56, f60;
    int pad[7];
    int f92;
} CONFIG;

extern void _builtin_set_imask(int);
extern void _builtin_set_gbr(void *);
extern int _builtin_trapa(int);

extern char D_0c0d5819[];
extern DISPLAY D_0c0d50e8[21];
extern int D_0c0d51e4[];
extern int D_0c0d51fc[16][5];
extern int D_0c0d55cc[4];
extern int D_0c0d55dc[];
extern int D_0c148448, D_0c14844c;
extern BACK D_0c148450;
extern float D_0c14859c[5];
extern CONFIG D_0c2ac170;
extern int D_0c2ac194, D_0c2ac1cc;
extern int *D_0c2ac1d0[2];
extern int D_0c2ac1d8, D_0c2ac1dc, D_0c2ac1e0;
extern int D_0c2ac1e4[], D_0c2ac20c[];
extern int D_0c2ac238, D_0c2ac23c;
extern VMODE D_0c2ac240;
extern int D_0c2ac254;
extern float D_0c2ac258;            /* microseconds for each tick */
extern int D_0c2ac25c;
extern int D_0c2ac260[5];
extern int D_0c2ac274[];
extern int D_0c2ac2bc, D_0c2ac2c0;
extern unsigned int D_0c2ac31c, D_0c2ac320;
extern int D_0c2ac344;
extern int D_0c2ac7fc;
extern int D_0c2ac800;
extern int *D_0c2ac804;
extern CONTEXT D_0c2ac820, D_0c2afe60;
extern CONTEXT *D_0c2b0460;
extern int D_0c2b0464, D_0c2b0618, D_0c2b061c, D_0c2b0624;
extern SCREEN D_0c2b0628;
extern int D_0c2b0634;
extern struct { int x, y, z, w; } D_0c2b0638;
extern struct { float x, y, z, w; } D_0c2b0648;
extern float D_0c2b0938, D_0c2b093c, D_0c2b0940, D_0c2b0944;
extern WORK D_0c2b5060;
extern int *D_0c2b615c;

int kmRender(void);
void kmFlipFrameBuffer(void);
void kmProcessVertexRenderState(CONTEXT *c);
void kmSetVertexRenderState(CONTEXT *c);
void kmSetBackGroundRenderState(CONTEXT *c);
void kmCreateVertexBuffer(int *buf, int a, int b, int c, int d);
void kmCreateFrameBufferSurface(int *s, int a, int b, int c, int d);
void kmActivateFrameBuffer(int *a, int *b, int c, int d);
void kmInitDevice(int no);
void kmSetDisplayMode(int mode, int bpp, int f8, int wide);
void kmSetCullingRegister(float v);
void kmSetWaitVsyncCount(int n);
void kmSetFogTableColor(COLOR c);
void kmSetFogVertexColor(COLOR c);
void kmSetFogTable(void *t);
void kmSetBorderColor(COLOR c);
void kmSetUserClipping(int *buf, int list, int a, int b, int c, int d);
void kmChangeDisplayFilterMode(int f8, int wide);
void kmGetCurrentScanline(int *line);
void kmSetEORCallback(void *f, void *arg);
void kmSetEndOfVertexCallback(void *f, void *arg);
void kmSetVSyncCallback(void *f, void *arg);
void kmSetHSyncCallback(void *f, void *arg);
void kmSetHSyncLine(int line);
void kmSetTexOverflowCallback(void *f, void *arg);
void kmSetStripOverRunCallback(void *f, void *arg);
void kmChangeLatencyModel(int on, int type);
void kmfSetTimeOutCount(int a, int b);
void kmfSetVertexBufferBaseAddress(int adr, int no);
int kmSetSystemConfiguration(CONFIG *c);
int kmfGetInternalSystemMetrics(int *m);
void kmSetColorClampValue(COLOR hi, COLOR lo);
void kmfSetFatalErrorCallback(void (*f)());
void kmUseAnotherModifier(int a);
void kmDiscardVertexBuffer(int *buf);
void kmSetBackGroundPlane(VERTEX **v, int a, int size);
void kmSetAutoSortMode(int a);

void nlLoadDummyTexture(void);
void nlSetWindowSize(float x, float y, float w, float h);
void nl_system_config_init(int texture);
void nlSetFatalErrorMode(int mode);
void nlSetBackColorZ(int a, int b, int c, float z);

#define SAR2 (*(volatile int *)0xffa00020)
#define CHCR2 (*(volatile int *)0xffa0002c)
#define DMAOR (*(volatile int *)0xffa00040)
#define TOCR (*(char *)0xffd80000)
#define TSTR (*(char *)0xffd80004)
#define TCOR0 (*(int *)0xffd80008)
#define TCNT0 (*(int *)0xffd8000c)
#define TCR0 (*(short *)0xffd80010)

char *__nl_sysver_include__(void)
{
    return D_0c0d5819;
}

void sys_init(void)
{
    volatile int i;
    volatile int v;

    SAR2 = 0;
    CHCR2 = 0x1201;
    DMAOR = 0x8201;
    while ((v = DMAOR) != 0x8201) {
        for (i = 0; i < 0x10000; i++) ;
        DMAOR = 0x8201;
    }
}

void frameFlip(void)
{
    D_0c2ac7fc = 1;
    kmRender();
    D_0c2ac7fc = 0;
    kmFlipFrameBuffer();
}

void nlSetVertexMode(int mode)
{
    D_0c2b0460->flag = 0x600608;
    D_0c2b0460->f8 = D_0c0d51fc[mode][0];
    D_0c2b0460->f12 = D_0c0d51fc[mode][1];
    D_0c2b0460->f32 = D_0c0d51fc[mode][2];
    D_0c2b0460->f68 = D_0c0d51fc[mode][3];
    D_0c2b0460->f64 = D_0c0d51fc[mode][4];
    D_0c2ac240.a = D_0c0d51fc[mode][0];
    D_0c2ac240.b = D_0c0d51fc[mode][1];
    D_0c2ac240.c = D_0c0d51fc[mode][2];
    D_0c2ac240.d = D_0c0d51fc[mode][3];
    D_0c2ac240.e = D_0c0d51fc[mode][4];
    kmProcessVertexRenderState(D_0c2b0460);
}

void FUN_0c0735e0(int mode)
{
    int v;

    v = D_0c2b0460->f148;
    D_0c2b0460->f32 = D_0c0d51fc[mode][2];
    v = (v & 0xfcffffff) | (D_0c2b0460->f32 << 24);
    D_0c2b0460->f148 = v;
}

void FUN_0c073660(int on)
{
    int v;

    v = D_0c2b0460->f152;
    D_0c2b0460->f84 = on;
    v = (v & 0xffdfffff) | ((unsigned int)D_0c2b0460->f64 << 21);
    D_0c2b0460->f152 = v;
}

void FUN_0c073690(int on)
{
    int v;

    v = D_0c2b0460->f152;
    D_0c2b0460->f84 = on;
    v = (v & 0xffefffff) | (D_0c2b0460->f68 << 20);
    D_0c2b0460->f152 = v;
}

void FUN_0c0736c0(int mode)
{
    int v;

    v = D_0c2b0460->f152;
    D_0c2b0460->f84 = D_0c0d55cc[mode];
    v = (v & 0xffff9fff) | ((unsigned int)D_0c2b0460->f84 << 13);
    D_0c2b0460->f152 = v;
}

void nlSysInitStripContextVtx(CONTEXT *c)
{
    c->flag = 0x3f3ffff;
    c->f4 = 0;
    c->f8 = 0;
    c->f12 = 1;
    c->f64 = 0;
    c->f16 = 0;
    c->f20 = 4;
    c->f24 = 0;
    c->f28 = 0;
    c->f32 = 1;
    c->f36 = 0;
    c->f40 = 0;
    c->f44 = 8;
    c->f48 = 6;
    c->f52 = 0;
    c->f56 = 0;
    c->f60 = 2;
    c->f64 = 0;
    c->f68 = 0;
    c->f72 = 0;
    c->f76 = 0;
    c->f80 = 0;
    c->f84 = 0;
    c->f88 = 0;
    c->f92 = 4;
    c->f96 = 3;
    c->f108 = 0;
    c->f100 = 0;
    c->f104 = 0;
    c->f112 = 1.0f;
    c->f116 = 1.0f;
    c->f120 = 1.0f;
    c->f124 = 1.0f;
    c->f128 = 1.0f;
    c->f132 = 1.0f;
    c->f136 = 1.0f;
    c->f140 = 1.0f;
    kmProcessVertexRenderState(c);
    kmSetVertexRenderState(c);
}

void nlSysInitStripContextBG(CONTEXT *c)
{
    c->flag = 0x3f3ffff;
    c->f4 = 0;
    c->f8 = 0;
    c->f12 = 0;
    c->f64 = 0;
    c->f16 = 0;
    c->f20 = 4;
    c->f24 = 0;
    c->f28 = 0;
    c->f32 = 1;
    c->f36 = 0;
    c->f40 = 0;
    c->f44 = 10;
    c->f48 = 11;
    c->f52 = 0;
    c->f56 = 0;
    c->f60 = 2;
    c->f64 = 0;
    c->f68 = 0;
    c->f72 = 1;
    c->f76 = 0;
    c->f80 = 0;
    c->f84 = 0;
    c->f88 = 0;
    c->f92 = 4;
    c->f96 = 1;
    c->f108 = 0;
    c->f100 = 0;
    c->f104 = 0;
    c->f112 = 1.0f;
    c->f116 = 1.0f;
    c->f120 = 1.0f;
    c->f124 = 1.0f;
    c->f128 = 1.0f;
    c->f132 = 1.0f;
    c->f136 = 1.0f;
    c->f140 = 1.0f;
    kmProcessVertexRenderState(c);
    kmSetBackGroundRenderState(c);
}

void nlSetBackColor(int a, int b, int c)
{
    nlSetBackColorZ(a, b, c, 100000.0f);
}

int nlCreateVertexBuffer_clx16(unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    if (D_0c2ac1d8 == 2) kmCreateVertexBuffer(&D_0c2ac800, a, b, c, d);
    else kmCreateVertexBuffer(&D_0c2ac800, a, b, c, d);
    kmCreateFrameBufferSurface(D_0c2ac1e4, 0, 0, 0, 0);
    kmCreateFrameBufferSurface(D_0c2ac20c, 0, 0, 0, 0);
    kmActivateFrameBuffer(D_0c2ac1e4, D_0c2ac20c, 0, 1);
    if (D_0c2ac25c == 0) {
        nlLoadDummyTexture();
        D_0c2ac25c = 1;
    }
    return 1;
}

void nlInitLibrary0(int mode, int flags, int vsync, int kind)
{
    DISPLAY *d;
    void *c;
    short h;
    int f = flags;
    int hh;
    float w;

    D_0c2ac238 = 0;
    if (mode == 0) D_0c2ac238 = 1;
    _builtin_set_imask(14);
    if (*(int *)0xa05f689c >= 8) D_0c2ac1e0 = 1;
    else D_0c2ac1e0 = 0;
    _builtin_set_gbr(&D_0c2b5060);
    sys_init();
    D_0c2b0628.f8 = 0;
    D_0c2b0628.wide = 0;
    if (f & 0x80) D_0c2b0628.f8 = 1;
    if (f & 0x8000) D_0c2b0628.wide = 1;
    D_0c2ac254 = D_0c0d51e4[f & 15];
    d = &D_0c0d50e8[mode];
    kmInitDevice(d->device);
    kmSetDisplayMode(d->mode, D_0c2ac254, D_0c2b0628.f8, D_0c2b0628.wide);
    D_0c2b0628.w = d->w;
    D_0c2b0628.h = d->h;
    nlSysInitStripContextBG(&D_0c2ac820);
    nlSysInitStripContextVtx(c = &D_0c2afe60);
    D_0c2b0460 = c;
    D_0c2b0464 = 0;
    D_0c2b061c = -1;
    D_0c2b0624 = 0;
    D_0c2b0634 = 0;
    D_0c2b0618 = 0;
    D_0c2b0648.x = 0.0f;
    D_0c2b0648.y = 0.0f;
    D_0c2b0648.z = 0.0f;
    D_0c2b0648.w = 0.0f;
    D_0c2b0638.x = 0;
    D_0c2b0638.y = 0;
    D_0c2b0638.z = 0;
    D_0c2b0638.w = 0;
    D_0c2b5060.f40 = 1.0f;
    D_0c2b5060.f68 = 0;
    h = D_0c2b0628.h;
    w = D_0c2b0628.w;
    /* '=' on purpose: Sega's bytes hold the assignment, so this branch never runs. */
    if (kind = 0) {
        hh = h;
        if (D_0c2b0628.wide == 1) {
            hh += hh;
            if (hh > 480) hh = 480;
        }
        nlSetWindowSize(0.0f, 0.0f, w, hh);
    } else {
        nlSetWindowSize(0.0f, 0.0f, w, h);
    }
    kmSetCullingRegister(0.2f);
    *(int *)0xff000038 = 12;
    *(int *)0xff00003c = 12;
    D_0c2ac23c = vsync;
    kmSetWaitVsyncCount(vsync);
    nl_system_config_init(0x200000);
    nlSetFatalErrorMode(0);
    D_0c2ac25c = 0;
    _builtin_set_imask(0);
}

void FUN_0c073b00(int mode, int flags, int vsync)
{
    nlInitLibrary0(mode, flags, vsync, 1);
}

void nlInitLibraryDC(int mode, int flags, int vsync)
{
    nlInitLibrary0(mode, flags, vsync, 0);
}

void FUN_0c073b20(int vsync)
{
    D_0c2ac23c = vsync;
    kmSetWaitVsyncCount(vsync);
}

void FUN_0c073b30(int argb)
{
    COLOR c;

    c.argb = argb;
    kmSetFogTableColor(c);
}

void nlSetFogVertexColor(int argb)
{
    COLOR c;

    c.argb = argb;
    kmSetFogVertexColor(c);
}

void thunk_kmSetFogTable(void *t)
{
    kmSetFogTable(t);
}

void FUN_0c073b80(int mode)
{
    int v;

    v = D_0c2b0460->f148;
    D_0c2b0460->f148 = (v & 0xe7ffffff) | D_0c0d55dc[mode];
}

void FUN_0c073ba0(float v)
{
    kmSetCullingRegister(v);
}

void setBorderColor(int argb)
{
    COLOR c;

    c.argb = argb | 0xff000000;
    kmSetBorderColor(c);
}

void FUN_0c073c20(void)
{
    int i;
    int *s, *d;

    i = 5;
    s = D_0c2b615c;
    d = D_0c2ac260;
    do {
        *d++ = *s++;
        i--;
    } while (i);
}

void FUN_0c073c40(int *out)
{
    int i;
    int *s, *d;

    s = D_0c2b615c;
    d = D_0c2ac260;
    for (i = 0; i < 5; i++) *out++ = *s++ - *d++;
}

void nlSetUserTileClip(int a, int b, int c, int d, int mask)
{
    register int m;
    int i;

    m = mask;
    for (i = 0; i < 5; i++) {
        if (m & 1) kmSetUserClipping(&D_0c2ac800, i, a, b, c, d);
        m >>= 1;
    }
}

void nlSetUserTileClipMode(int mode)
{
    mode &= 3;
    if (mode == 1) mode = 0;
    D_0c14844c = mode;
}

void nlFlushTileClip(int list, int a)
{
    *D_0c2ac804 = (a << 16) | 0x800000;
}

void nlSetDisplayConfig(int flags)
{
    D_0c2b0628.f8 = 0;
    if (flags & 0x80) D_0c2b0628.f8 = 1;
    D_0c2b0628.wide = 0;
    if (flags & 0x8000) D_0c2b0628.wide = 1;
    kmChangeDisplayFilterMode(D_0c2b0628.f8, D_0c2b0628.wide);
    nlSetBackColor(D_0c148450.a, D_0c148450.b, D_0c148450.c);
    nlSetWindowSize(D_0c2b0940, D_0c2b0944, D_0c2b0938, D_0c2b093c);
}

int nlGetCurrentScanLine(void)
{
    int line;

    kmGetCurrentScanline(&line);
    return line;
}

void FUN_0c073d70(void *f)
{
    kmSetEORCallback(f, 0);
}

void FUN_0c073d80(void *f)
{
    kmSetEndOfVertexCallback(f, 0);
}

void FUN_0c073d90(void *f)
{
    kmSetVSyncCallback(f, 0);
}

void FUN_0c073da0(void *f)
{
    kmSetHSyncCallback(f, 0);
}

void FUN_0c073db0(int line)
{
    kmSetHSyncLine(line);
}

void FUN_0c073dc0(void *f)
{
    kmSetTexOverflowCallback(f, 0);
}

void FUN_0c073dd0(void *f)
{
    kmSetStripOverRunCallback(f, 0);
}

void nl_system_config_init(int texture)
{
    D_0c2ac170.size = 96;
    D_0c2ac170.flag = 0;
    D_0c2ac1d0[0] = D_0c2ac1e4;
    D_0c2ac1d0[1] = D_0c2ac20c;
    D_0c2ac170.surface = D_0c2ac1d0;
    D_0c2ac170.num = 2;
    D_0c2ac170.width = 640;
    D_0c2ac170.f20 = 0;
    D_0c2ac170.f24 = 0;
    D_0c2ac170.texture = texture;
    D_0c2ac170.buffer = &D_0c2ac800;
    D_0c2ac170.f36 = 0xacc00000;
    D_0c2ac170.f40 = 0x100000;
    D_0c2ac170.f44 = 70.0f;
    D_0c2ac170.f48 = 5.0f;
    D_0c2ac170.f52 = 25.0f;
    D_0c2ac170.f56 = 0.0f;
    D_0c2ac170.f60 = 0.0f;
    D_0c2ac170.f92 = 0;
    D_0c2ac1d8 = 3;
    D_0c2ac1dc = 0;
}

void nlSysSetTextureSize(int size)
{
    D_0c2ac170.texture = size;
}

void nlSysUseLatency2V(void)
{
    if (D_0c2ac1e0 == 1) {
        D_0c2ac170.f92 = 32;
        D_0c2ac170.flag |= 16;
        D_0c2ac1d8 = 2;
    } else {
        kmChangeLatencyModel(1, 32);
    }
}

void FUN_0c073f00(void)
{
    if (D_0c2ac1e0 == 1) {
        D_0c2ac170.f92 = 0;
        D_0c2ac170.flag &= ~16;
        D_0c2ac1d8 = 3;
    } else {
        kmChangeLatencyModel(0, 0);
    }
}

void nlSysSetDirectListTypeLatency2V(int mode)
{
    int type;

    type = 32;
    switch (mode) {
    case 0:
        type = 32;
        break;
    case 2:
        type = 34;
        break;
    case 4:
        type = 36;
        break;
    }
    if (D_0c2ac1e0 == 1) D_0c2ac1cc = type;
    else kmChangeLatencyModel(1, type);
}

void FUN_0c073ff0(int a)
{
    D_0c2ac170.flag |= 2;
    D_0c2ac170.width = 640;
    D_0c2ac170.f20 = a;
    D_0c2ac170.f24 = D_0c2ac254;
}

void FUN_0c074010(void)
{
    D_0c2ac170.flag &= ~2;
}

void FUN_0c074020(void)
{
    kmfSetTimeOutCount(10, 0);
}

void FUN_0c074030(void)
{
    kmfSetTimeOutCount(10, 10);
}

void nlSysCreatePunchBuffer(int size)
{
    D_0c2ac1dc = size;
}

void nlSysSetVertexBufferBaseAddress(int adr)
{
    unsigned int p;

    p = adr | 0xa0000000;
    if (D_0c2ac1e0 == 1) D_0c2ac194 = p;
    else kmfSetVertexBufferBaseAddress(p, 0);
}

#pragma inline(setVertexSize)
static void setVertexSize(CONFIG *p, int a, int b, int c, int d, int e, int n)
{
    float fa, fb, fc, fd;

    fa = a * 100.0f;
    fb = b * 100.0f;
    fc = c * 100.0f;
    fd = d * 100.0f;
    if (D_0c2ac1d8 == 3) {
        n /= 2;
        p->f44 = fa / n;
        p->f48 = fb / n;
        p->f52 = fc / n;
        p->f56 = fd / n;
        p->f60 = e * 100.0f / n;
    } else if (p->f92 == 32) {
        p->f44 = 0.0f;
        p->f48 = fb / n;
        p->f52 = fc / n;
        p->f56 = fd / n;
        p->f60 = e * 100.0f / n;
    } else if (p->f92 == 34) {
        p->f44 = fa / n;
        p->f48 = fb / n;
        p->f52 = 0.0f;
        p->f56 = fd / n;
        p->f60 = e * 100.0f / n;
    } else if (p->f92 == 36) {
        p->f44 = fa / n;
        p->f48 = fb / n;
        p->f52 = fc / n;
        p->f56 = fd / n;
        p->f60 = 0.0f;
    }
}

int nlCreateVertexBuffer_clx22(unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    CONFIG *p;
    int n;
    int r;
    int e;

    p = &D_0c2ac170;
    e = D_0c2ac1dc;
    if (D_0c2ac1d8 == 3) {
        n = a + b + c;
        n += d;
        n += e;
        n += n;
    } else if (p->f92 == 32) {
        n = b + c;
        n += d;
        n += e;
    } else if (p->f92 == 34) {
        n = a + b;
        n += d;
        n += e;
    } else if (p->f92 == 36) {
        n = a + b;
        n += c;
        n += d;
    }
    p->f40 = n;
    setVertexSize(p, a, b, c, d, e, n);
    r = kmSetSystemConfiguration(&D_0c2ac170);
    if (r != 0) _builtin_trapa(65);
    *D_0c2ac804 = 0x800000;
    if (D_0c2ac25c == 0) {
        nlLoadDummyTexture();
        D_0c2ac25c = 1;
    }
    return r;
}

int nlCreateVertexBuffer(unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    int r;

    if (D_0c2ac1e0 == 1) r = nlCreateVertexBuffer_clx22(a, b, c, d);
    else r = nlCreateVertexBuffer_clx16(a, b, c, d);
    return r;
}

void nlSysTextureWaitDMA(void)
{
    D_0c2ac170.flag &= 0xffefffff;
}

void nlSysTextureNoWaitDMA(void)
{
    D_0c2ac170.flag |= 0x100000;
}

void nlSysMetricsInit(void)
{
    char v;

    _builtin_set_imask(14);
    v = TSTR;
    TSTR = v & ~1;
    TOCR = 1;
    TCR0 = 2;
    TCOR0 = -1;
    TCNT0 = -1;
    TSTR = v | 1;
    D_0c2ac258 = 1.28f;
    _builtin_set_imask(0);
}

void nlSysMetricsInitSetClock(int n)
{
    char v;

    _builtin_set_imask(14);
    if (n < 0 || n > 4) n = 2;
    v = TSTR;
    TSTR = v & ~1;
    TOCR = 1;
    TCR0 = n;
    TCOR0 = -1;
    TCNT0 = -1;
    TSTR = v | 1;
    D_0c2ac258 = D_0c14859c[n];
    _builtin_set_imask(0);
}

int getSystemMetrics(void)
{
    return kmfGetInternalSystemMetrics(D_0c2ac274);
}

int FUN_0c074370(void)
{
    return (float)D_0c2ac31c * D_0c2ac258;
}

int FUN_0c074390(void)
{
    return (float)D_0c2ac320 * D_0c2ac258;
}

void nlSysMetricsGetFrameBuffer(int *p)
{
    int *dst;
    int *src;
    int fmt, w, x, y;

    dst = p;
    w = D_0c2b0628.w;
    src = (int *)(D_0c2ac274[12] + 0xa5000000);
    fmt = D_0c2ac254;
    if (fmt <= 3) w = w + w;
    else if (fmt <= 4) w *= 3;
    else if (fmt <= 5) w *= 4;
    else for (;;) ;
    w /= 4;
    for (y = 0; y < D_0c2b0628.h; y++) {
        for (x = 0; x < w; x++) *dst++ = *src++;
    }
}

void nlSysMetricsGetFrameBufferUser(short *p)
{
    short *dst;
    short *src;
    int fmt, w, x, y;

    dst = p;
    w = D_0c2b0628.w;
    src = (short *)(D_0c2ac274[12] + 0xa5000000);
    fmt = D_0c2ac254;
    if (fmt <= 3) w *= 2;
    else if (fmt <= 4) w *= 3;
    else if (fmt <= 5) w *= 4;
    else while (1) ;
    w /= 2;
    dst += 0x800;
    for (y = 0; y < D_0c2b0628.h; y += 5) {
        for (x = 0; x < w; x += 5) {
            *dst++ = *src;
            src += 5;
        }
        src += 0xa00;
    }
}

int nlSysMetricsReadTimer(void)
{
    return *(int *)0xffd8000c;
}

int nlSysMetricsScaleTime(int t)
{
    return (float)t * D_0c2ac258;
}

int nlSysMetricsDiffTime(int a, int b)
{
    return a - b;
}

void nlSysMetricsCpuPowerStart(void)
{
    D_0c2ac344 = nlSysMetricsReadTimer();
}

int nlSysMetricsCpuPowerGet(void)
{
    return nlSysMetricsScaleTime(nlSysMetricsDiffTime(D_0c2ac344, nlSysMetricsReadTimer()));
}

int nlSysMetricsCpuPowerEnd(void)
{
    return nlSysMetricsScaleTime(nlSysMetricsDiffTime(D_0c2ac344, nlSysMetricsReadTimer()));
}

void nlSetColorClampValue(int hi, int lo)
{
    COLOR a, b;

    a.argb = hi;
    b.argb = lo;
    kmSetColorClampValue(a, b);
}

void nlSetTrnslMode(int src, int dst)
{
    D_0c148448 = ((~src & 7) << 5) + ((~dst & 7) << 2);
}

void nlFatalErrorTrap(int no)
{
    volatile int e;
    COLOR c;

    e = no;
    switch (no) {
    case 1: c.argb = 0xff0000ff; break;
    case 2: c.argb = 0xffff0000; break;
    case 3: c.argb = 0xff00ff00; break;
    case 4: c.argb = 0xffff00ff; break;
    }
    kmSetBorderColor(c);
    while (1) { if (0) break; }
}

void FUN_0c0746b0(void)
{
    while (1) ;
}

void nlFatalErrorReturn(void)
{
}

void nlSetFatalErrorMode(int mode)
{
    if (mode == 0) kmfSetFatalErrorCallback(nlFatalErrorTrap);
    else kmfSetFatalErrorCallback(nlFatalErrorReturn);
}

void FUN_0c0746f0(void)
{
    kmUseAnotherModifier(1);
}

void FUN_0c074700(int v)
{
    *(volatile int *)0xa05f811c = v;
}

int FUN_0c074710(void)
{
    return D_0c2ac170.f40 << 2;
}

int nlSysMetricsGetRenderTimeOutCount(void)
{
    return D_0c2ac2bc;
}

int nlSysMetricsGetVertexTimeOutCount(void)
{
    return D_0c2ac2c0;
}

void nlSysSetTimeOutCount(unsigned int a, unsigned int b)
{
    kmfSetTimeOutCount(a, b);
}

void discardVertexBuffer(void)
{
    kmDiscardVertexBuffer(&D_0c2ac800);
}

void nlSetBackColorZ(int a, int b, int c, float z)
{
    VERTEX v[3];
    VERTEX *p[3];
    short w;

    z = 1.0f / z;
    D_0c148450.a = a;
    D_0c148450.b = b;
    D_0c148450.c = c;
    v[0].flag = 0xe0000000;
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = z;
    v[0].color = a;
    v[0].color2 = a;
    v[1].flag = 0xe0000000;
    w = D_0c2b0628.w;
    if (D_0c2b0628.wide != 0) v[1].x = w * 2;
    else v[1].x = w;
    v[1].y = 0.0f;
    v[1].z = z;
    v[1].color = b;
    v[1].color2 = b;
    v[2].flag = 0xf0000000;
    v[2].x = 0.0f;
    v[2].y = D_0c2b0628.h;
    v[2].z = z;
    v[2].color = c;
    v[2].color2 = c;
    p[0] = &v[0];
    p[1] = &v[1];
    p[2] = &v[2];
    kmSetBackGroundPlane(p, 0, 32);
}

void FUN_0c074800(int mode)
{
    kmSetAutoSortMode(mode);
}
