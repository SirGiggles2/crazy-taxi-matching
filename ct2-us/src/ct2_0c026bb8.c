/* @unit 0C026BB8-0C02735C -macsave=1 +res00 +tail=FUN_0c0273b6 */
/* The light of the scene: keeps the current direction and colours, picks a light from a table
   per course and area, and blends from the old light to the new one. */

typedef struct { float x, y, z; } VEC;

typedef struct {
    int ax, ay;             /* direction */
    float r, g, b;          /* light colour */
    float ar, ag, ab;       /* ambient colour */
    float power;
} LIGHT;

extern float D_0c26ec04;    /* blend factor per frame */
extern float D_0c26ec08;    /* frames left to blend */
extern LIGHT *D_0c26ec0c;   /* light to blend to */
extern int D_0c26ec10;      /* area light wanted */
extern LIGHT D_0c26ec14;    /* the course's normal light */
extern LIGHT D_0c26ec38;    /* light in use */
extern VEC D_0c26ec5c;      /* direction as a vector */
extern int D_0c26ec68;      /* area light in use, 0x101 while blending */
extern int D_0c26ec6c;      /* 1: use the fixed light */
extern LIGHT D_0c26ec70;    /* the fixed light */
extern LIGHT D_0c26ec94;    /* light of the last frame */
extern int D_0c26ecb8;      /* area light asked for */
extern int D_0c26ee04;

extern LIGHT D_0c09dd74[];
extern LIGHT D_0c09ddbc[];
extern LIGHT D_0c09dedc[];

extern int D_0c173d84;
extern int D_0c1ea81c;      /* course */
extern int D_0c2abfb8;

float FUN_0c072148(int ang);        /* cosine */
float FUN_0c072140(int ang);        /* sine */
void nlObjPutSetLightDirectionV(VEC *v);
void FUN_0c076130(float power);
void FUN_0c076250(float r, float g, float b);
void FUN_0c076260(float r, float g, float b);

void FUN_0c02708a(void);
void FUN_0c027096(void);
void FUN_0c027228(void);
void FUN_0c0272a6(LIGHT *p);
void FUN_0c0273b6(void);
void kmDbgCloseLog(void);

/* set the light's direction from two angles */
void FUN_0c026b80(int ax, int ay)
{
    D_0c26ec38.ax = ax;
    D_0c26ec38.ay = ay;
    D_0c26ec5c.x = FUN_0c072148(ax) * FUN_0c072140(ay);
    D_0c26ec5c.y = FUN_0c072140(ax);
    D_0c26ec5c.z = FUN_0c072148(ax) * FUN_0c072148(ay);
    nlObjPutSetLightDirectionV(&D_0c26ec5c);
}

void FUN_0c026bd6(VEC *v)
{
    *v = D_0c26ec5c;
}

void FUN_0c026be8(int *ax, int *ay)
{
    *ax = D_0c26ec38.ax;
    *ay = D_0c26ec38.ay;
}

void FUN_0c026bf4(float power)
{
    D_0c26ec38.power = power;
    FUN_0c076130(power);
}

float FUN_0c026bfc(void)
{
    return D_0c26ec38.power;
}

void FUN_0c026c02(void)
{
    FUN_0c026b80(D_0c26ec38.ax, D_0c26ec38.ay);
    FUN_0c076130(D_0c26ec38.power);
}

void FUN_0c026c1a(float r, float g, float b)
{
    D_0c26ec38.r = r;
    D_0c26ec38.g = g;
    D_0c26ec38.b = b;
}

void FUN_0c026c2a(float r, float g, float b)
{
    D_0c26ec38.ar = r;
    D_0c26ec38.ag = g;
    D_0c26ec38.ab = b;
}

/* send both colours, scaled */
void FUN_0c026c3a(float r, float g, float b)
{
    FUN_0c076250(D_0c26ec38.r * r, D_0c26ec38.g * g, D_0c26ec38.b * b);
    FUN_0c076260(D_0c26ec38.ar * r, D_0c26ec38.ag * g, D_0c26ec38.ab * b);
}

void FUN_0c026c82(float r, float g, float b)
{
    FUN_0c076250(D_0c26ec38.r * r, D_0c26ec38.g * g, D_0c26ec38.b * b);
}

void FUN_0c026cb4(float r, float g, float b)
{
    FUN_0c076260(D_0c26ec38.ar * r, D_0c26ec38.ag * g, D_0c26ec38.ab * b);
}

void FUN_0c026ce6(void)
{
    FUN_0c076250(D_0c26ec38.r, D_0c26ec38.g, D_0c26ec38.b);
    FUN_0c076260(D_0c26ec38.ar, D_0c26ec38.ag, D_0c26ec38.ab);
}

/* choose the first light of the course */
void FUN_0c026d10(void)
{
    int i;

    switch (D_0c1ea81c) {
    case 0:
        if (D_0c173d84 == 1) {
            D_0c26ec68 = 0;
            D_0c26ec10 = 0;
            D_0c26ecb8 = 0;
        } else {
            D_0c26ec68 = 1;
            D_0c26ec10 = 1;
            D_0c26ecb8 = 1;
        }
        FUN_0c0272a6(&D_0c09dd74[D_0c26ec68]);
        D_0c26ec70 = D_0c09dd74[D_0c26ec68];
        break;
    case 1:
        if (D_0c173d84 == 1) {
            D_0c26ec68 = 5;
            D_0c26ec10 = 5;
            D_0c26ecb8 = 5;
            FUN_0c0272a6(&D_0c09ddbc[D_0c26ec68]);
        } else {
            D_0c26ec68 = 0;
            D_0c26ec10 = 0;
            D_0c26ecb8 = 0;
            FUN_0c0272a6(&D_0c09ddbc[D_0c26ec68]);
        }
        D_0c26ec70 = D_0c09ddbc[D_0c26ec68];
        break;
    case 2:
        switch (D_0c2abfb8) {
        default:
            D_0c26ec68 = 0;
            D_0c26ec10 = 0;
            D_0c26ecb8 = 0;
        }
        FUN_0c0272a6(&D_0c09dedc[D_0c26ec68]);
        D_0c26ec70 = D_0c09dedc[D_0c26ec68];
    }
    D_0c26ec94 = D_0c26ec38;
    D_0c26ec04 = 1.0f;
    D_0c26ec08 = 0.0f;
    if (0) {                /* switched off, no code comes out; needed for the zero in r13 */
        i = 0;
        D_0c26ec68 = i;
    }
}

void FUN_0c026e56(void)
{
    D_0c26ec38.ax = 0x2200;
    D_0c26ec38.ay = 0x2900;
    D_0c26ec38.r = 1.0f;
    D_0c26ec38.g = 1.0f;
    D_0c26ec38.b = 1.0f;
    D_0c26ec38.ar = 1.0f;
    D_0c26ec38.ag = 1.0f;
    D_0c26ec38.ab = 1.0f;
    D_0c26ec38.power = 0.4f;
    D_0c26ecb8 = 0;
}

/* every frame: pick the area's light, blend towards it and send it */
void FUN_0c026e8a(void)
{
    D_0c26ec38 = D_0c26ec94;
    switch (D_0c1ea81c) {
    case 0:
        FUN_0c02708a();
        break;
    case 1:
        FUN_0c027096();
        break;
    case 2:
        FUN_0c027228();
        break;
    }
    if (D_0c26ec08 > 0.0f) {
        D_0c26ec38.ax += ((unsigned short)(D_0c26ec0c->ax - D_0c26ec38.ax + 0x8000) - 0x8000) * D_0c26ec04;
        D_0c26ec38.ay += ((unsigned short)(D_0c26ec0c->ay - D_0c26ec38.ay + 0x8000) - 0x8000) * D_0c26ec04;
        D_0c26ec38.r += (D_0c26ec0c->r - D_0c26ec38.r) * D_0c26ec04;
        D_0c26ec38.g += (D_0c26ec0c->g - D_0c26ec38.g) * D_0c26ec04;
        D_0c26ec38.b += (D_0c26ec0c->b - D_0c26ec38.b) * D_0c26ec04;
        D_0c26ec38.ar += (D_0c26ec0c->ar - D_0c26ec38.ar) * D_0c26ec04;
        D_0c26ec38.ag += (D_0c26ec0c->ag - D_0c26ec38.ag) * D_0c26ec04;
        D_0c26ec38.ab += (D_0c26ec0c->ab - D_0c26ec38.ab) * D_0c26ec04;
        D_0c26ec38.power += (D_0c26ec0c->power - D_0c26ec38.power) * D_0c26ec04;
        D_0c26ec08--;
    } else if (D_0c26ec68 == 0x101) {
        FUN_0c0272a6(D_0c26ec0c);
        D_0c26ec68 = D_0c26ec10;
    }
    if (D_0c26ec68 == 0 && D_0c1ea81c == 1) D_0c26ec38 = D_0c26ec14;
    D_0c26ec94 = D_0c26ec38;
    if (D_0c26ec6c) {
        FUN_0c0272a6(&D_0c26ec70);
    } else {
        FUN_0c026c02();
        FUN_0c026ce6();
    }
    FUN_0c026c02();
    FUN_0c026ce6();
}

void FUN_0c02708a(void)
{
    switch (D_0c26ecb8) {
    case 0:
        break;
    }
    D_0c26ecb8 = 0;
}

void FUN_0c027096(void)
{
    switch (D_0c26ecb8) {
    case 1:
        if (D_0c26ec10 != 1) {
            D_0c26ec08 = 60.0f;
            D_0c26ec04 = 0.2f;
            D_0c26ec10 = 1;
        }
        break;
    case 0:
        if (D_0c26ec10 != 0) {
            if (D_0c26ec68 == 1) {
                D_0c26ec08 = 60.0f;
                D_0c26ec04 = 0.2f;
            } else {
                D_0c26ec08 = 0.0f;
            }
            D_0c26ec10 = 0;
        }
        break;
    case 5:
        if (D_0c26ec10 != 5) {
            if (D_0c26ec68 == 1) {
                D_0c26ec08 = 60.0f;
                D_0c26ec04 = 0.2f;
            } else {
                D_0c26ec08 = 0.0f;
            }
            D_0c26ec10 = 5;
        }
        break;
    case 2:
    case 3:
    case 6:
    case 7:
        if (D_0c26ec10 != D_0c26ecb8) {
            D_0c26ec10 = D_0c26ecb8;
            D_0c26ec08 = 0.0f;
        }
        break;
    default:
        D_0c26ec10 = 0;
    }
    if (D_0c26ec10 != D_0c26ec68) {
        D_0c26ec68 = 0x101;
        if (D_0c26ec10 == 0) D_0c26ec0c = &D_0c26ec14;
        else D_0c26ec0c = &D_0c09ddbc[D_0c26ec10];
    }
    D_0c26ecb8 = 0;
    D_0c26ec14 = D_0c09ddbc[0];
}

/* send a light without keeping it */
void FUN_0c0271a6(LIGHT *p)
{
    FUN_0c076130(p->power);
    FUN_0c076250(p->r, p->g, p->b);
    FUN_0c076260(p->ar, p->ag, p->ab);
}

void FUN_0c0271d8(int on)
{
    if (on) {
        if (D_0c173d84 == 1) FUN_0c0271a6(&D_0c09ddbc[5]);
        else FUN_0c0271a6(&D_0c26ec14);
    } else {
        FUN_0c026c02();
        FUN_0c026ce6();
    }
}

void FUN_0c027228(void)
{
    switch (D_0c26ecb8) {
    case 1:
        if (D_0c26ec10 != 1) {
            D_0c26ec10 = 1;
            D_0c26ec0c = &D_0c09dedc[1];
            D_0c26ec68 = 0x101;
            D_0c26ec08 = 0.0f;
        }
        break;
    case 2:
        if (D_0c26ec10 != 2) {
            D_0c26ec10 = 2;
            D_0c26ec0c = &D_0c09dedc[2];
            D_0c26ec68 = 0x101;
            D_0c26ec08 = 0.0f;
        }
        break;
    case 0:
    default:
        if (D_0c26ec10 != 0) {
            D_0c26ec10 = 0;
            D_0c26ec0c = &D_0c09dedc[0];
            D_0c26ec68 = 0x101;
            D_0c26ec08 = 0.0f;
        }
        break;
    }
    D_0c26ecb8 = 0;
}

void FUN_0c027280(int n)
{
    D_0c26ecb8 = n;
}

/* back to the normal light */
int FUN_0c027286(void)
{
    D_0c26ec6c = 0;
    D_0c26ec38 = D_0c26ec14;
    FUN_0c026c02();
    FUN_0c026ce6();
    return 1;
}

/* take over a light and send it */
void FUN_0c0272a6(LIGHT *p)
{
    FUN_0c026b80(p->ax, p->ay);
    FUN_0c026bf4(p->power);
    FUN_0c026c02();
    FUN_0c026c1a(p->r, p->g, p->b);
    FUN_0c026c2a(p->ar, p->ag, p->ab);
    FUN_0c026ce6();
}

void FUN_0c0272de(void)
{
}

/* switch to the fixed light */
void FUN_0c0272e2(void)
{
    D_0c26ec6c = 1;
    D_0c26ee04 = 0;
    FUN_0c0273b6();
    kmDbgCloseLog();
}

/* Not in this unit: stand-ins for functions further on in the same source file, so that the calls above are bsr and bra. The first
   one has a size, so that the constants above come before it. */
#define Z10 _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep();
#define Z50 Z10 Z10 Z10 Z10 Z10
void FUN_0c0273b6(void)
{
    Z50 Z50 Z50 Z50 Z50
}

void kmDbgCloseLog(void)
{
}
