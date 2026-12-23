/* @unit 0C0734E0-0C073654 +r32 -align16 -macsave=1 -round=zero */
/* The nl library, start-up, the frame flip and the vertex modes. */

typedef struct { int a, b, c, d, e; } VMODE;
typedef struct { int flag, f4, f8, f12, f16, f20, f24, f28, f32, f36, f40, f44, f48, f52, f56, f60, f64, f68; char pad[76]; int f148; } CONTEXT;

extern char D_0c0d5819[];
extern int D_0c2ac7fc;
extern CONTEXT *D_0c2b0460;
extern int D_0c0d51fc[16][5];
extern VMODE D_0c2ac240;
int kmRender(void);
void kmFlipFrameBuffer(void);
void kmProcessVertexRenderState(CONTEXT *c);

#define SAR2 (*(volatile int *)0xffa00020)
#define CHCR2 (*(volatile int *)0xffa0002c)
#define DMAOR (*(volatile int *)0xffa00040)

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
