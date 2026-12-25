/* @unit 0C038610-0C0389B8 -macsave=1 -extra=a=400 -round=zero +r01 +asmfunc=PutRenderTexture,ShotLandmarkStub2 */
/* Crazy Taxi 1 US 0C038610-0C0389B8: draw the game into a texture for motion blur and for the photo of a landmark
 * PutRenderTexture keeps its original instructions (+asmfunc): its C has a few instructions in another order. ShotLandmarkStub2 is empty C, but
 * the pool of PutRenderTexture lies behind it.
 * First drafts from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct {
    int tex;
    float x, y, z;
    float w, h;                     /* 10 */
    float u0, v0, u1, v1;           /* 18 */
    int turn;                       /* 28 */
    float alpha;                    /* 2C */
    int fade;                       /* 30 */
    int attr;                       /* 34 */
} SPR;
typedef struct { float x, y, z, u, v; } VERT;
typedef struct { int i0, tex; } TEXNO;
typedef struct { int i0[13], tcw, i38; } TEXINFO;               /* 60 bytes */
typedef struct { int i0, i4, adr; } LIST;
extern int D_0c284128[];
extern int D_0c2b0620;
extern TEXNO *D_0c2ac120;
extern TEXINFO *D_0c2afe58;
extern LIST *D_0c2b615c;            /* where the display list goes on */
extern int D_0c0ed5c8[8];           /* polygon head */
extern VERT D_0c0ed5e8[4], D_0c0ed638[4], D_0c0ed688[4];
extern int D_0c0ed6d8;              /* blur: 0 off, 1 starts, 2 on, -1 stops */
extern float D_0c0ed6dc;            /* strength */
extern float D_0c0ed6e0, D_0c0ed6e4, D_0c0ed6e8;        /* red, green, blue */
extern int D_0c0ed6ec;              /* the colour as one word */
void nlRenderTextureInit(int *work, int n);
void nlRenderTextureSet(int no, int tex, int w, int h);
void nlRenderTextureBegin(int no);
void nlRenderTextureEnd(void);
void SetScreenRatio(float ratio);
void D_0c07d018(SPR *s);
void PutRenderTexture(int mode);
void ShotLandmarkStub(void);
void ShotLandmarkStub2(void);
#define pref(p) _builtin_prefetch(p)
extern void _builtin_prefetch(void *p);
#define QACR ((unsigned int *)0xff000038)

void InitRenderTexture1st(void)
{
    nlRenderTextureInit(D_0c284128, 2);
    nlRenderTextureSet(0, 120, 512, 512);
}

void InitRenderTexture2nd(int half)
{
    int i, n;
    TEXNO *p;
    TEXINFO *q;

    n = D_0c2b0620 + 120;
    p = &D_0c2ac120[n];
    n = p->tex;
    q = &D_0c2afe58[n];
    D_0c0ed5c8[3] = q->tcw;
    if (half) {
        for (i = 0; i < 4; i++) {
            ((float *)D_0c0ed5e8)[i * 5 + 1] *= 0.5f;
            ((float *)D_0c0ed5e8)[i * 5 + 4] *= 0.5f;
        }
    }
}

void MotionBlurOn(void)
{
    if (D_0c0ed6d8 != 2) D_0c0ed6d8 = 1;
}

void MotionBlurOff(void)
{
    if (D_0c0ed6d8 > 0) D_0c0ed6d8 = -1;
}

void SetMotionBlurStrength(float power)
{
    if (power <= 0.0f) {
        power = 0.0f;
        if (D_0c0ed6d8) D_0c0ed6d8 = -1;
    } else if (power > 1.0f) {
        power = 1.0f;
        if (D_0c0ed6d8) D_0c0ed6d8 = -1;
    }
    D_0c0ed6dc = power;
}

void SetMotionBlurColor(float r, float g, float b)
{
    D_0c0ed6e0 = r < 0.0f ? 0.0f : r > 1.0f ? 1.0f : r;
    D_0c0ed6e4 = g < 0.0f ? 0.0f : g > 1.0f ? 1.0f : g;
    D_0c0ed6e8 = b < 0.0f ? 0.0f : b > 1.0f ? 1.0f : b;
    D_0c0ed6ec = (int)(D_0c0ed6e0 * 255.0f) << 16 | (int)(D_0c0ed6e4 * 255.0f) << 8 | (int)(D_0c0ed6e8 * 255.0f);
}

void PutRenderTexture(int mode)
{
    unsigned int adr, col;
    int i, *q, *p;
    int *v = (int *)D_0c0ed5e8;
    int *list = &D_0c2b615c->adr;
    int *tsp = &D_0c0ed5c8[2];

    if (mode) {
        adr = *list;
        col = (unsigned int)(D_0c0ed6dc * 255.0f) << 24 | 0xffffff;
        *tsp = 0x941184f6;
        v = (int *)0x0c0ed5e8;
        if (mode == 2) v = (int *)D_0c0ed638;
        else if (mode == 3) {
            v = (int *)D_0c0ed688;
            col = D_0c0ed6ec | 0xff000000;
            D_0c0ed5c8[2] = 0x200984f6;
        }
    } else {
        adr = *list;
        col = D_0c0ed6ec | 0xff000000;
        *tsp = 0x200984f6;
    }
    QACR[0] = QACR[1] = adr >> 24;
    adr = adr & 0x3ffffff | 0xe0000000;
    q = (int *)adr;
    p = D_0c0ed5c8;
    for (i = 8; i; i--) *q++ = *p++;
    pref((void *)adr);
    adr += 32;
    i = 4;
    for (; i; i--) {
        if (i == 1) *(int *)adr = 0xf0000000;
        else *(int *)adr = 0xe0000000;
        adr += 4;
        *(int *)adr = *v++;
        adr += 4;
        *(int *)adr = *v++;
        adr += 4;
        *(int *)adr = *v++;
        adr += 4;
        *(int *)adr = *v++;
        adr += 4;
        *(int *)adr = *v++;
        adr += 4;
        *(int *)adr = col;
        adr += 4;
        *(int *)adr = 0;
        pref((void *)adr);
        adr += 4;
    }
    if (mode) {}
    list = &D_0c2b615c->adr;
    i = 0;
    if (i) {}
    *list = *list & 0xfc000000 | adr & 0x3ffffff;
}

void ExecRenderTexture1st(void)
{
    if (D_0c0ed6d8) {
        nlRenderTextureBegin(0);
        SetScreenRatio(1.0666667f);
    }
}

void ExecRenderTexture2nd(void)
{
    if (D_0c0ed6d8 == 0) return;
    switch (D_0c0ed6d8) {
    case 2:
        PutRenderTexture(2);
        break;
    case 1:
        D_0c0ed6d8 = 2;
        break;
    case -1:
        D_0c0ed6d8 = 0;
        break;
    default:
        break;
    }
    nlRenderTextureEnd();
    PutRenderTexture(0);
}

void ShotLandmarkStub(void)
{
}

void ShotLandmarkStub2(void)
{
}

void PutShotLandmark(void)
{
    SPR s;

    ShotLandmarkStub2();
    s.tex = 122;
    s.x = 500.0f;
    s.y = 128.0f;
    s.z = 0.3f;
    s.w = s.h = 1.0f;
    s.u0 = s.v0 = 0.0f;
    s.u1 = s.v1 = 1.0f;
    s.turn = 0;
    s.alpha = 1.0f;
    s.attr = 0x725;
    s.fade = 0;
    D_0c07d018(&s);
}
