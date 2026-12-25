/* @unit 0C080930-0C080DD4 +r13 -align16 +pool00 -macsave=1 */
/* The lights of the NAOMI library: 16 lights and the ambient light. */

typedef struct {
    short on;
    short group;
    int pad04[4];
    float color[4];                 /* 14 a, r, g, b */
    int pad24[4];
    float v34[3];
    float v40[3];                   /* made one long */
    float v4c, v50, v54;
    float inner;                    /* 58 cosines of the spot's inner and outer edge */
    float v5c[3];                   /* 5C and 68: 74 and 80 through the current matrix */
    float v68[3];
    float v74[3];
    float v80[3];
    int pad8c;
    float inv_range;                /* 90 */
    int pad94;
    float range2;                   /* 98 */
    float inv_inner;                /* 9C */
    float range;                    /* A0 */
    float outer;                    /* A4 */
    int pada8[2];
} LIGHT;

extern LIGHT D_0c2c23a8[16];
extern LIGHT D_0c145830;            /* a light as it starts */
extern int D_0c145828;              /* one bit for each light that is on */
extern int D_0c14582c;
extern float D_0c2c2ea8[4];         /* ambient light: brightness, r, g, b */
extern int D_0c2c2eb8[16];          /* kept while the lights are off */
extern float D_0c2c2ef8[16][4];
extern float D_0c1458e0[3], D_0c1458ec[4], D_0c0917c0[];

void FUN_0c073e10(float *v);
float FUN_0c070a10(int angle);
float nlSin(int angle);
float FUN_0c070a60(float angle);
float nlSinf(float angle);
void nlPushMatrix(const void *m);
void nlPopMatrix(int n);
void nlTransposeMatrix(void);
void FUN_0c0723a0(void);
void FUN_0c072230(float *to, const float *from);
void FUN_0c072290(float *to, const float *from);

void US_0c080930(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        D_0c2c23a8[i] = D_0c145830;
    }
    D_0c145828 = 0;
}

void FUN_0c080260(int n)
{
    D_0c14582c = n;
}

void FUN_0c080270(int n, float x, float y, float z)
{
    LIGHT *l;

    l = &D_0c2c23a8[n];
    l->v40[0] = x;
    l->v40[1] = y;
    l->v40[2] = z;
    FUN_0c073e10(l->v40);
}

void FUN_0c0802a0(int n, float x, float y, float z)
{
    LIGHT *l;

    l = &D_0c2c23a8[n];
    l->v34[0] = x;
    l->v34[1] = y;
    l->v34[2] = z;
}

void FUN_0c0802c0(int n, float x, float y, float z)
{
    LIGHT *l;

    l = &D_0c2c23a8[n];
    l->v4c = x;
    l->v50 = y;
    l->v54 = z;
}

void FUN_0c0802e0(int n, float range)
{
    LIGHT *l;

    l = &D_0c2c23a8[n];
    l->range = range;
    l->range2 = range * range;
    l->inv_range = 1.0f / range;
}

void FUN_0c080324(int n, float outer, float inner);

void FUN_0c080310(int n, float c)
{
    FUN_0c080324(n, _builtin_sqrtf(1.0f - c * c), c);
}

void FUN_0c080324(int n, float outer, float inner)
{
    LIGHT *l;

    l = &D_0c2c23a8[n];
    l->outer = outer;
    l->inner = inner;
    l->inv_inner = 1.0f / (1.0f - inner);
}

void FUN_0c080370(int n, int angle)
{
    FUN_0c080324(n, nlSin(angle), FUN_0c070a10(angle));
}

void FUN_0c0803a0(int n, float angle)
{
    FUN_0c080324(n, nlSinf(angle), FUN_0c070a60(angle));
}

void FUN_0c0803d0(int n, int group)
{
    LIGHT *l;

    l = &D_0c2c23a8[n];
    l->group = group;
}

void FUN_0c0803f0(const float *c)
{
    D_0c2c2ea8[0] = *c++;
    D_0c2c2ea8[1] = *c++;
    D_0c2c2ea8[2] = *c++;
    D_0c2c2ea8[3] = *c;
    D_0c2c2ea8[0] = D_0c2c2ea8[1] * 0.3f + D_0c2c2ea8[2] * 0.59f + D_0c2c2ea8[3] * 0.11f;
}

void FUN_0c080440(int n, const float *c)
{
    LIGHT *l;

    l = &D_0c2c23a8[n];
    l->color[0] = *c++;
    l->color[1] = *c++;
    l->color[2] = *c++;
    l->color[3] = *c;
}

void US_0c080b90(void)
{
    LIGHT *l;
    int i;

    nlPushMatrix(0);
    FUN_0c0723a0();
    l = D_0c2c23a8;
    i = 0;
    do {
        if (l->on) {
            FUN_0c072290(l->v68, l->v80);
            FUN_0c072230(l->v5c, l->v74);
        }
        l++;
        i++;
    } while (i < 16);
    nlPopMatrix(1);
}

void FUN_0c0804f0(void)
{
    nlTransposeMatrix();
    FUN_0c072290(D_0c2c23a8[0].v68, D_0c2c23a8[0].v80);
    FUN_0c072290(D_0c1458e0, D_0c0917c0);
    nlTransposeMatrix();
}

void FUN_0c080520(int n, int on)
{
    D_0c2c23a8[n].on = on;
    n = 1 << n;
    D_0c145828 |= n;
    if (on == 0) {
        D_0c145828 ^= n;
    }
}

/* All lights off; what they were is kept */
void FUN_0c080580(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        D_0c2c2eb8[i] = D_0c2c23a8[i].on;
        D_0c2c2ef8[i][0] = D_0c2c23a8[i].color[0];
        D_0c2c2ef8[i][1] = D_0c2c23a8[i].color[1];
        D_0c2c2ef8[i][2] = D_0c2c23a8[i].color[2];
        D_0c2c2ef8[i][3] = D_0c2c23a8[i].color[3];
        FUN_0c080440(i, D_0c1458ec);
        D_0c2c23a8[i].on = 0;
    }
    D_0c145828 = 0;
}

void FUN_0c080600(void)
{
    int bit;
    int i;

    D_0c145828 = 0;
    bit = 1;
    for (i = 0; i < 16; i++, bit <<= 1) {
        D_0c2c23a8[i].color[0] = D_0c2c2ef8[i][0];
        D_0c2c23a8[i].color[1] = D_0c2c2ef8[i][1];
        D_0c2c23a8[i].color[2] = D_0c2c2ef8[i][2];
        D_0c2c23a8[i].color[3] = D_0c2c2ef8[i][3];
        D_0c2c23a8[i].on = D_0c2c2eb8[i];
        if (D_0c2c23a8[i].on == 1) {
            D_0c145828 |= bit;
        }
    }
}

void FUN_0c080680(float *c)
{
    *c++ = D_0c2c2ea8[0];
    *c++ = D_0c2c2ea8[1];
    *c++ = D_0c2c2ea8[2];
    *c = D_0c2c2ea8[3];
}

void FUN_0c0806a0(const float *c)
{
    D_0c2c2ea8[0] = *c++;
    D_0c2c2ea8[1] = *c++;
    D_0c2c2ea8[2] = *c++;
    D_0c2c2ea8[3] = *c;
}
