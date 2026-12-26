/* @unit 0C030EC0-0C0311C0 -macsave=1 +res00 */
/* Motion blur: draws the last frame, kept as a texture, over the new one through the graphics chip's store queue, with a set strength and colour; and puts up the landmark picture in screenshot mode. */

typedef struct {
    int texid;
    float x, y, pri;
    float sx, sy;
    float u0, v0, u1, v1;
    int ang;
    float alpha;
    int color;
    int flag;
    int pad[6];
} SPRITE;

typedef struct {
    int pad[2];
    int adr;                    /* 8: where the display list goes on, in video memory */
} LIST;

#define QACR ((unsigned int *)0xFF000038)       /* store queue targets */
extern void _builtin_prefetch(void *);

extern int D_0c127f6c[8];       /* polygon header */
extern int D_0c127f8c[];        /* four corners, picture of 512 by 480 with border */
extern int D_0c127fdc[];
extern int D_0c12802c[];
extern int D_0c12807c;          /* state */
extern float D_0c128080;        /* strength */
extern float D_0c128084, D_0c128088, D_0c12808c;    /* red, green, blue */
extern int D_0c128090;          /* packed colour */
extern LIST *D_0c2cee9c;

extern void nlRenderTextureBegin(int);
extern void nlRenderTextureEnd(void);
extern void FUN_0c018d1e(float);
extern void FUN_0c07ada0(SPRITE *s);

void FUN_0c030eb4(void)
{
    if (D_0c12807c > 0) D_0c12807c = -1;
}

void SetMotionBlurStrength(float strength)
{
    if (strength <= 0.0f) {
        strength = 0.0f;
        if (D_0c12807c) D_0c12807c = -1;
    } else if (strength > 1.0f) {
        strength = 1.0f;
        if (D_0c12807c) D_0c12807c = -1;
    }
    D_0c128080 = strength;
}

void FUN_0c030eee(float r, float g, float b)
{
    D_0c128084 = r < 0.0f ? 0.0f : r > 1.0f ? 1.0f : r;
    D_0c128088 = g < 0.0f ? 0.0f : g > 1.0f ? 1.0f : g;
    D_0c12808c = b < 0.0f ? 0.0f : b > 1.0f ? 1.0f : b;
    D_0c128090 = ((int)(D_0c128084 * 255.0f) << 16) | ((int)(D_0c128088 * 255.0f) << 8) | (int)(D_0c12808c * 255.0f);
}

void FUN_0c030f66(int mode)
{
    unsigned int adr, color;
    int i, *p, *q, *sq;
    int *vtx = D_0c127f8c;
    int *head = D_0c127f6c;
    int *list = &D_0c2cee9c->adr;
    int *tsp = head;

    tsp += 2;
    if (mode) {
        adr = *list;
        color = (unsigned int)(D_0c128080 * 255.0f) << 24 | 0xFFFFFF;
        *tsp = 0x949184F6;
        vtx = D_0c127f8c;
        if (mode == 2) {
            vtx = D_0c127fdc;
        } else if (mode == 3) {
            color = D_0c128090 | 0xFF000000;
            D_0c127f6c[2] = 0x208984F6;
            vtx = D_0c12802c;
        }
    } else {
        color = D_0c128090 | 0xFF000000;
        adr = *list;
        *tsp = 0x208984F6;
    }
    QACR[1] = QACR[0] = adr >> 24;
    sq = (int *)((adr & 0x3FFFFFF) | 0xE0000000);
    q = sq;
    p = D_0c127f6c;
    for (i = 8; i; i--) *q++ = *p++;
    _builtin_prefetch(sq);
    sq += 8;
    i = 4;
    for (; i; i--) {
        if (i == 1) *sq++ = 0xF0000000;
        else *sq++ = 0xE0000000;
        *sq++ = *vtx++;
        *sq++ = *vtx++;
        *sq++ = *vtx++;
        *sq++ = *vtx++;
        *sq++ = *vtx++;
        *sq++ = color;
        *sq = 0;
        _builtin_prefetch(sq);
        sq++;
    }
    if (mode) {}                /* something left out here; the test is still in the game */
    list = &D_0c2cee9c->adr;
    if (0) {}                   /* no code, but it moves the choice of registers */
    *list = (*list & 0xFC000000) | ((int)sq & 0x3FFFFFF);
}

void ExecRenderTexture1st(void)
{
    if (D_0c12807c) {
        nlRenderTextureBegin(0);
        FUN_0c018d1e(1.0666667f);
    }
}

void FUN_0c0310f4(void)
{
    if (D_0c12807c) {
        switch (D_0c12807c) {
        case 2:
            FUN_0c030f66(2);
            break;
        case 1:
            D_0c12807c = 2;
            break;
        case -1:
            D_0c12807c = 0;
            break;
        default:
            break;
        }
        nlRenderTextureEnd();
        FUN_0c030f66(0);
    }
}

void FUN_0c031134(void)
{
}

void FUN_0c031138(void)
{
}

void PutShotLandmark(void)
{
    SPRITE s;

    FUN_0c031138();
    s.texid = 106;
    s.x = 500.0f;
    s.y = 128.0f;
    s.pri = 0.3f;
    s.sx = s.sy = 1.0f;
    s.u0 = s.v0 = 0.0f;
    s.u1 = s.v1 = 1.0f;
    s.ang = 0;
    s.alpha = 1.0f;
    s.flag = 0x725;
    s.color = 0;
    FUN_0c07ada0(&s);
}
