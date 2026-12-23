/* @unit 0C074630-0C074860 +r32 -align16 -macsave=1 -round=zero */
/* The nl library, fatal errors, time-outs and the background colour. */

typedef union { unsigned int argb; } COLOR;
typedef struct { int flag; float x, y, z; int color, f20, color2, f28; } VERTEX;
typedef struct { short f0, f2, w, h, f8, wide; } SCREEN;
typedef struct { int a, b, c; } BACK;
typedef struct { char pad[40]; int f40; } CONFIG;

extern CONFIG D_0c2ac170;
extern int D_0c2ac2bc, D_0c2ac2c0;
extern int D_0c2ac800[];
extern BACK D_0c148450;
extern SCREEN D_0c2b0628;
void kmSetBorderColor(COLOR c);
void kmfSetFatalErrorCallback(void (*f)());
void kmUseAnotherModifier(int a);
void kmfSetTimeOutCount(int a, int b);
void kmDiscardVertexBuffer(int *buf);
void kmSetBackGroundPlane(VERTEX **v, int a, int size);
void kmSetAutoSortMode(int a);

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
    kmDiscardVertexBuffer(D_0c2ac800);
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
