/* @unit 0C075E00-0C076250 -align16 +res00 +abs=__bfslu=0C0801B4 */
/* Crazy Taxi 2 US 0C075E00-0C076250: triangle strips: set the texture, the drawing mode, the colours and the clip box. Same source as Crazy Taxi 1 0C079D80. */
struct bits { char p[0x50]; unsigned int :25; unsigned int gouraud:1; unsigned int :1; unsigned int strip:1; unsigned int list:1;
              unsigned int :1; unsigned int f:2; int num; };
struct bf1e { char p[0x50]; unsigned int :30; unsigned int f:2; };
struct bf19 { char p[0x50]; unsigned int :25; unsigned int f:1; };
struct K { unsigned int w0; unsigned int w4; unsigned int w8; int pad[8]; int i44; };
struct T { int w[54]; };
struct P { int pad[21]; int *pal; };
struct COL { int a, r, g, b; };
struct A { unsigned int w0, w4, w8; int pad[6]; int mode; float z; struct COL face, offs; int size; int bits, num; int qq[1]; };
extern int D_0c1454cc[54];
void nlObjPutLoadTexture(int *p, int a5);

void nlTriPutTextureInit(struct T *t, int tex, int a6)
{
    int *p = (int *)t;
    int i;

    for (i = 0; i < sizeof(struct T) / sizeof(int); i++) p[i] = D_0c1454cc[i];
    p[14] = tex;
    nlObjPutLoadTexture(p, a6);
}

void nlTriPutSetPaletteIndex(int a4, int a5)
{
    int *q = ((struct P *)a4)->pal;

    *q = a5;
}

void FUN_0c075740(int a4, int src, int gouraud, int a7, float z, float a, float r, float g, float b, float or, float og, float ob,
                       int trans, int s1, int s2, int s3, int list, int n)
{
    struct A *p = (struct A *)(a4 + 24);

    if (!list) {
        p->num = n;
        ((struct bits *)p)->strip = 1;
        ((struct bits *)p)->list = 0;
    } else {
        p->num = n / 3;
        ((struct bits *)p)->strip = 0;
        ((struct bits *)p)->list = 1;
    }
    *(p->qq + n * 32 / 4) = 0;
    *(p->qq + n * 32 / 4 + 1) = n;
    p->size = n * 32 + 8;
    ((struct bf19 *)p)->f = gouraud;
    ((struct bf1e *)p)->f = src;
    p->z = z;
    p->mode = a7;
    *(float *)&p->face.a = a;
    *(float *)&p->face.r = r;
    *(float *)&p->face.g = g;
    *(float *)&p->face.b = b;
    *(float *)&p->offs.r = or;
    *(float *)&p->offs.g = og;
    *(float *)&p->offs.b = ob;
    p->w8 &= 0x1fffffff;
    p->w8 |= 0x20000000;
    p->w8 &= 0xe3ffffff;
    p->w0 &= 0xf8ffffff;
    p->w8 &= 0xffefffff;
    p->w8 |= 0x80000;
    if (a < 1.0f || trans) {
        p->w0 |= 0x02000000;
        p->w8 &= 0x1fffffff;
        p->w8 |= 0x80000000;
        p->w8 |= 0x14000000;
        p->w8 |= 0xC0;
    }
    if (a < 1.0f) p->w8 |= 0x00100000;
    if (trans) p->w8 &= 0xfff7ffff;
    p->w8 &= 0xffff9fff;
    if (s3) p->w8 |= 0x2000;
    p->w8 &= 0xfff9ffff;
    if (s1) p->w8 |= 0x40000;
    if (s2) p->w8 |= 0x20000;
}

void nlTriPutSetAttribBlendingMode(int a4, int a5, int a6)
{
    struct A *p = (struct A *)(a4 + 24);

    p->w8 &= 0x03ffffff;
    p->w8 |= ((a5 & 7) << 29) | ((a6 & 7) << 26);
}

void nlTriPutSetAttribPointNum(int a4, int list, int n)
{
    struct A *p = (struct A *)(a4 + 24);

    if (!list) {
        p->num = n;
        ((struct bits *)p)->strip = 1;
        ((struct bits *)p)->list = 0;
    } else {
        p->num = n / 3;
        ((struct bits *)p)->strip = 0;
        ((struct bits *)p)->list = 1;
    }
}

void nlTriPutSetAttribBiliner(int a4, int a5)
{
    struct A *p = (struct A *)(a4 + 24);

    p->w8 &= 0xffff9fff;
    if (a5) p->w8 |= 0x2000;
}

void nlTriPutSetAttribUV(int a4, int a5, int a6)
{
    struct A *p = (struct A *)(a4 + 24);

    p->w8 &= 0xfff9ffff;
    if (a5) p->w8 |= 0x40000;
    if (a6) p->w8 |= 0x20000;
}

void nlTriPutSetAttribOffsetColor(int a4, float r, float g, float b)
{
    struct A *p = (struct A *)(a4 + 24);

    *(float *)&p->offs.r = r;
    *(float *)&p->offs.g = g;
    *(float *)&p->offs.b = b;
}

void FUN_0c075a00(int a4, float r, float g, float b)
{
    struct A *p = (struct A *)(a4 + 24);

    *(float *)&p->face.r = r;
    *(float *)&p->face.g = g;
    *(float *)&p->face.b = b;
}

void US_0c076130(int a4, int a5)
{
    struct K *p = (struct K *)(a4 + 24);

    p->w8 |= 0x80000;
    if (a5) {
        p->w0 |= 0x02000000;
        p->w8 &= 0x1fffffff;
        p->w8 |= 0x80000000;
        p->w8 |= 0x14000000;
        p->w8 |= 0xC0;
        p->w8 &= 0xfff7ffff;
    }
}

void US_0c076160(int a4, float f4)
{
    struct K *p = (struct K *)(a4 + 24);

    *(float *)&p->i44 = f4;
    p->w8 &= 0xffefffff;
    if (f4 < 1.0f) {
        p->w0 |= 0x02000000;
        p->w8 &= 0x1fffffff;
        p->w8 |= 0x80000000;
        p->w8 |= 0x14000000;
        p->w8 |= 0xC0;
        p->w8 |= 0x00100000;
    }
}

void US_0c0761a0(int a4, float f4)
{
    int *p = (int *)(a4 + 24);

    ((float *)p)[10] = f4;
}

void US_0c0761b0(int a4, int a5)
{
    int *p = (int *)(a4 + 24);

    ((struct bf1e *)p)->f = a5;
}

void nlTriPutSetAttribGouraud(int a4, int a5)
{
    int *p = (int *)(a4 + 24);

    ((struct bf19 *)p)->f = a5;
}

void US_0c0761f0(int a4, int a5)
{
    int *p = (int *)(a4 + 24);

    p[9] = a5;
}

void nlTriPutSetClipping(char *p, float x0, float y0, float x1, float y1)
{
    float *q = (float *)(p + 24);

    q[4] = x0;
    q[5] = y0;
    q[6] = x1;
    q[7] = y1;
    ((float *)p)[2] = x0;
    ((float *)p)[3] = y0;
    ((float *)p)[4] = x1;
    ((float *)p)[5] = y1;
}
