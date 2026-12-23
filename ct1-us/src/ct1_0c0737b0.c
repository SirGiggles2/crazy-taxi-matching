/* @unit 0C0737B0-0C073904 +r32 -align16 -macsave=1 -round=zero */
/* The nl library, the background context and the vertex buffer. */

typedef struct {
    int flag, f4, f8, f12, f16, f20, f24, f28, f32, f36, f40, f44, f48, f52, f56, f60, f64, f68, f72, f76, f80, f84, f88, f92, f96, f100, f104, f108;
    float f112, f116, f120, f124, f128, f132, f136, f140;
} CONTEXT;

extern int D_0c2ac1d8, D_0c2ac25c;
extern int D_0c2ac800[], D_0c2ac1e4[], D_0c2ac20c[];
void kmProcessVertexRenderState(CONTEXT *c);
void kmSetBackGroundRenderState(CONTEXT *c);
void nlSetBackColorZ(int a, int b, int c, float z);
void kmCreateVertexBuffer(int *buf, int a, int b, int c, int d);
void kmCreateFrameBufferSurface(int *s, int a, int b, int c, int d);
void kmActivateFrameBuffer(int *a, int *b, int c, int d);
void nlLoadDummyTexture(void);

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
    if (D_0c2ac1d8 == 2) kmCreateVertexBuffer(D_0c2ac800, a, b, c, d);
    else kmCreateVertexBuffer(D_0c2ac800, a, b, c, d);
    kmCreateFrameBufferSurface(D_0c2ac1e4, 0, 0, 0, 0);
    kmCreateFrameBufferSurface(D_0c2ac20c, 0, 0, 0, 0);
    kmActivateFrameBuffer(D_0c2ac1e4, D_0c2ac20c, 0, 1);
    if (D_0c2ac25c == 0) {
        nlLoadDummyTexture();
        D_0c2ac25c = 1;
    }
    return 1;
}
