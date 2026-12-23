/* Partial, not a build unit yet: 0C03022C-0C0307F0, options +r01 -macsave=1 -extra=a=400 -round=zero. */
/*
 * Proportional text printing, the whole Sega file. pfAddNumber to the end are still open: every function is at codediff 0, and
 * a link of the whole file differs from Sega only in the order of three pool words of pfPutc (header address, 0xE0000000, 0x03FFFFFF).
 * The functions in front are linked from ct1_0c03022c.c. They stay here because pfPutSEGALogo calls pfSetFont with bsr.
 */
typedef struct {
    int unk0;
    int no;
} TEXENTRY;

typedef struct {
    char unk0[52];
    int tcw;
    int unk38;
} TEXINFO;

typedef struct {
    float x, y, z, u, v;
} FONTVERTEX;

typedef struct {
    float u;     /* below 0: no picture, only move on */
    float width;
    int row;
    int unkC;
} GLYPH;

extern float D_0c0ec040;       /* x */
extern float D_0c0ec044;       /* y */
extern GLYPH *D_0c26bef0;      /* glyphs of the current font */
extern int D_0c26bef4;         /* current font */
extern int D_0c26bef8;         /* half height mode */
extern float D_0c26befc;       /* width scale * aspect ratio */
extern float D_0c26bf00;       /* height scale */
extern float D_0c26bf04;       /* width scale */
extern float D_0c26bf08;       /* aspect ratio */
extern float D_0c26bf0c;       /* character height on screen */
extern float D_0c26bf10;       /* character height of the font */
extern float D_0c26bf14;       /* texture u for one pixel */
extern char D_0c26bf18[];      /* string buffer */
extern char *D_0c26c018;       /* end of the string in the buffer */
extern int D_0c26c01c[];       /* digits */
extern int D_0c0ebfb0[8];      /* polygon header */
extern FONTVERTEX D_0c0ebfd0[4];
extern int D_0c0ec020[4];      /* colours */
extern int D_0c0ec030[4];      /* offset colours */
extern int D_0c0ec048[4];
extern int D_0c0ec058[4];
extern GLYPH *D_0c0ec068[4];
extern float D_0c0ec078[4];
extern float D_0c0ec088[4];
extern float D_0c08cbec[11];
extern float D_0c08cc18[11];
extern int D_0c2b0620;
extern TEXENTRY *D_0c2ac120;
extern TEXINFO *D_0c2afe58;
extern int *D_0c2b615c;        /* vertex buffer, [2]: next free address */

#define QACR0 (*(unsigned int *)0xFF000038)
#define QACR1 (*(unsigned int *)0xFF00003C)

extern void _builtin_prefetch(void *);
void pfSetFont(int font);
void pfSize(float w, float h);
void pfSetAspectRatio(float ratio);

void InitProportionalText(int half)
{
    int n;
    TEXINFO *info;

    D_0c26bef8 = half;
    n = D_0c2b0620 + 3;
    n = D_0c2ac120[n].no;
    info = &D_0c2afe58[n];
    D_0c0ebfb0[3] = info->tcw;
    D_0c26c018 = D_0c26bf18;
    *D_0c26c018 = 0;
    pfSetFont(0);
    pfSetAspectRatio(1.0f);
    pfSize(1.0f, 1.0f);
}

void pfSetFont(int font)
{
    int no;
    int *p;
    TEXINFO *info;

    if (font < 0 || font >= 4)
        font = 0;
    D_0c26bef4 = font;
    no = D_0c2ac120[D_0c0ec048[font] + D_0c2b0620].no;
    D_0c26bef0 = D_0c0ec068[font];
    D_0c26bf14 = D_0c0ec078[font];
    D_0c26bf10 = D_0c0ec088[font];
    D_0c26bf0c = D_0c26bf00 * D_0c26bf10;
    *((p = D_0c0ebfb0) + 2) &= ~0x3F;
    *(p + 2) |= D_0c0ec058[font];
    if (D_0c26bef8)
        D_0c26bf0c *= 0.5f;
    info = &D_0c2afe58[no];
    p[3] = info->tcw;
}

void pfLocate(float x, float y)
{
    D_0c0ec040 = D_0c26bf08 * x;
    if (D_0c26bef8)
        D_0c0ec044 = y * 0.5f;
    else
        D_0c0ec044 = y;
}

void pfSetZ(float z)
{
    int i;

    if (!(z > 0.0f))
        return;
    z = 1.0f / z;
    for (i = 0; i < 4; i++)
        D_0c0ebfd0[i].z = z;
}

void pfSize(float w, float h)
{
    D_0c26bf04 = w;
    D_0c26befc = D_0c26bf08 * w;
    D_0c26bf00 = h;
    if (D_0c26bef8)
        D_0c26bf0c = D_0c26bf10 * h * 0.5f;
    else
        D_0c26bf0c = D_0c26bf10 * h;
}

void pfSetAspectRatio(float ratio)
{
    D_0c26bf08 = ratio;
    D_0c26befc = D_0c26bf04 * ratio;
}

void pfColor(int c0, int c1, int c2, int c3)
{
    D_0c0ec020[0] = c0;
    D_0c0ec020[1] = c1;
    D_0c0ec020[2] = c2;
    D_0c0ec020[3] = c3;
}

void pfOffsetColor(int c0, int c1, int c2, int c3)
{
    D_0c0ec030[0] = c0;
    D_0c0ec030[1] = c1;
    D_0c0ec030[2] = c2;
    D_0c0ec030[3] = c3;
    D_0c0ebfb0[0] = 0x8200000E;
}

void pfOffsetOff(void)
{
    D_0c0ec030[0] = D_0c0ec030[1] = D_0c0ec030[2] = D_0c0ec030[3] = 0;
    D_0c0ebfb0[0] = 0x8200000A;
}

float pfLength(char *s)
{
    float len;
    float scale;

    len = 0.0f;
    for (scale = D_0c26bf04; *s; s++) {
        if (*s >= 32 && *s <= 127) {
            GLYPH *g = &D_0c26bef0[(char)(*s - 32)];
            len += (g->width - 1.0f) * scale;
        }
    }
    return len + scale * 1.0f;
}

void pfCleanString(void)
{
    D_0c26c018 = D_0c26bf18;
    *D_0c26c018 = 0;
}

void pfAddChar(char c)
{
    *D_0c26c018++ = c;
    *D_0c26c018 = 0;
}

void pfAddString(char *s)
{
    while (*s != 0)
        *D_0c26c018++ = *s++;
    *D_0c26c018 = 0;
}

void pfAddNumber(int n, int width)
{
    int i;

    if (n < 0) {
        n = -n;
        *D_0c26c018++ = '-';
    }
    for (i = 0;;) {
        if (n < 10) {
            D_0c26c01c[i++] = n;
            break;
        }
        D_0c26c01c[i] = n % 10;
        n /= 10;
        i++;
    }
    if (width - i > 0) {
        for (width -= i; width; width--)
            *D_0c26c018++ = '0';
    }
    while (1) {
        *D_0c26c018++ = D_0c26c01c[--i] + '0';
        if (!i)
            break;
    }
    *D_0c26c018 = 0;
}

void pfPutc(char c)
{
    unsigned int dst = D_0c2b615c[2];
    int *vp = (int *)D_0c0ebfd0;
    int *col = D_0c0ec020;
    int *ofs = D_0c0ec030;
    int *sq;
    int *p, *q;
    int i;
    int j;

    if (c < 32 || c > 127)
        return;
    c -= 32;
    if (D_0c26bef0[c].u < 0.0f) {
        D_0c0ec040 += (D_0c26bef0[c].width - 1.0f) * D_0c26befc;
        return;
    }
    D_0c0ebfd0[0].x = D_0c0ebfd0[1].x = D_0c0ec040;
    D_0c0ebfd0[2].x = D_0c0ebfd0[3].x = D_0c0ec040 + D_0c26bef0[c].width * D_0c26befc;
    D_0c0ebfd0[0].y = D_0c0ebfd0[2].y = D_0c0ec044;
    D_0c0ebfd0[1].y = D_0c0ebfd0[3].y = D_0c0ec044 + D_0c26bf0c;
    D_0c0ebfd0[0].u = D_0c0ebfd0[1].u = D_0c26bef0[c].u * D_0c26bf14;
    D_0c0ebfd0[2].u = D_0c0ebfd0[3].u = (D_0c26bef0[c].u + D_0c26bef0[c].width) * D_0c26bf14;
    D_0c0ebfd0[0].v = D_0c0ebfd0[2].v = D_0c08cbec[D_0c26bef0[c].row];
    D_0c0ebfd0[1].v = D_0c0ebfd0[3].v = D_0c08cc18[D_0c26bef0[c].row];
    D_0c0ec040 += (D_0c26bef0[c].width - 1.0f) * D_0c26befc;

    QACR1 = QACR0 = dst >> 24;
    p = D_0c0ebfb0;
    q = sq = (int *)((dst & 0x03FFFFFF) | 0xE0000000);
    for (i = 8; i; i--)
        *q++ = *p++;
    _builtin_prefetch(sq);
    sq += 8;
    for (i = 4; i; i--) {
        if (i == 1)
            *sq++ = 0xF0000000;
        else
            *sq++ = 0xE0000000;
        *sq++ = *vp++;
        *sq++ = *vp++;
        *sq++ = *vp++;
        *sq++ = *vp++;
        *sq++ = *vp++;
        *sq++ = *col++;
        *sq = *ofs++;
        _builtin_prefetch(sq);
        sq++;
    }
    *(D_0c2b615c + 2) = (*(D_0c2b615c + 2) & 0xFC000000) | ((int)sq & 0x03FFFFFF);
}

void pfPuts(char *s)
{
    while (*s)
        pfPutc(*s++);
}

void pfSetFilterMode(int mode)
{
    if (mode)
        D_0c0ebfb0[2] |= 0x2000;
    else
        D_0c0ebfb0[2] &= ~0x6000;
}

void pfPutSEGALogo(void)
{
    int font = D_0c26bef4;

    pfSetFont(1);
    D_0c26bf10 = 64.0f;
    if (D_0c26bef8)
        D_0c26bf0c = D_0c26bf00 * D_0c26bf10 * 0.5f;
    else
        D_0c26bf0c = D_0c26bf00 * D_0c26bf10;
    pfPutc(127);
    pfSetFont(font);
}
