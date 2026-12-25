/* @unit 0C027F10-0C028930 -macsave=1 +res00 +asmfunc=FUN_0c028280,FUN_0c02842e,FUN_0c0284f6 */
/*
 * Crazy Taxi 2 US 0C027F10-0C028930, from ct1_0c03022c.c (Crazy Taxi 1).
 * Proportional text printing, the whole Sega file: font choice, position, size, colour, the string buffer, and drawing through
 * the store queues.
 * FUN_0c028280, FUN_0c02842e and FUN_0c0284f6 (the two letter printers) stay Sega's bytes: one register differs in the C.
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

extern float D_0c1265bc;       /* x */
extern float D_0c1265c0;       /* y */
extern GLYPH *D_0c26ee14;      /* glyphs of the current font */
extern int D_0c26ee18;         /* current font */
extern int D_0c26ee1c;         /* half height mode */
extern float D_0c26ee20;       /* width scale * aspect ratio */
extern float D_0c26ee24;       /* height scale */
extern float D_0c26ee28;       /* width scale */
extern float D_0c26ee2c;       /* aspect ratio */
extern float D_0c26ee30;       /* character height on screen */
extern float D_0c26ee34;       /* character height of the font */
extern float D_0c26ee38;       /* texture u for one pixel */
extern char D_0c26ee3c[];      /* string buffer */
extern char *D_0c26ef3c;       /* end of the string in the buffer */
extern int D_0c26ef40[];       /* digits */
extern int D_0c12652c[8];      /* polygon header */
extern int D_0c126534;
extern FONTVERTEX D_0c12654c[4];
extern int D_0c12659c[4];      /* colours */
extern int D_0c1265ac[4];      /* offset colours */
extern int D_0c1265c4[8];
extern int D_0c1265e4[8];
extern GLYPH *D_0c126604[8];
extern float D_0c126624[8];
extern float D_0c126644[8];
extern float D_0c09e128[18];    /* rows of the letters, top and bottom */
extern float D_0c09e170[18];
extern float D_0c09e1b8[18];    /* the same for the second printer */
extern float D_0c09e200[18];
extern int D_0c2bdb44;
extern TEXENTRY *D_0c2b9648;
extern TEXINFO *D_0c2bd380;
extern int *D_0c2cee9c;        /* vertex buffer, [2]: next free address */

#define QACR0 (*(unsigned int *)0xFF000038)
#define QACR1 (*(unsigned int *)0xFF00003C)

extern void _builtin_prefetch(void *);
void FUN_0c027f28(int font);
void pfSize(float w, float h);
void FUN_0c02802a(float ratio);

void FUN_0c027ed8(int half)
{
    int n;
    TEXINFO *info;

    D_0c26ee1c = half;
    n = D_0c2bdb44 + 77;
    n = D_0c2b9648[n].no;
    info = &D_0c2bd380[n];
    D_0c12652c[3] = info->tcw;
    D_0c26ef3c = D_0c26ee3c;
    *D_0c26ef3c = 0;
    FUN_0c027f28(0);
    FUN_0c02802a(1.0f);
    pfSize(1.0f, 1.0f);
}

void FUN_0c027f28(int font)
{
    int no;
    int *p;
    TEXINFO *info;

    if (font < 0 || font >= 8)
        font = 0;
    D_0c26ee18 = font;
    no = D_0c2b9648[D_0c1265c4[font] + D_0c2bdb44].no;
    D_0c26ee14 = D_0c126604[font];
    D_0c26ee38 = D_0c126624[font];
    D_0c26ee34 = D_0c126644[font];
    D_0c26ee30 = D_0c26ee24 * D_0c26ee34;
    *((p = D_0c12652c) + 2) &= ~0x3F;
    *(p + 2) |= D_0c1265e4[font];
    if (D_0c26ee1c)
        D_0c26ee30 *= 0.5f;
    info = &D_0c2bd380[no];
    p[3] = info->tcw;
}

void FUN_0c027fbe(float x, float y)
{
    D_0c1265bc = D_0c26ee2c * x;
    if (D_0c26ee1c)
        D_0c1265c0 = y * 0.5f;
    else
        D_0c1265c0 = y;
}

void FUN_0c027fdc(float z)
{
    int i;

    if (!(z > 0.0f))
        return;
    z = 1.0f / z;
    for (i = 0; i < 4; i++)
        D_0c12654c[i].z = z;
}

void pfSize(float w, float h)
{
    D_0c26ee28 = w;
    D_0c26ee20 = D_0c26ee2c * w;
    D_0c26ee24 = h;
    if (D_0c26ee1c)
        D_0c26ee30 = D_0c26ee34 * h * 0.5f;
    else
        D_0c26ee30 = D_0c26ee34 * h;
}

void FUN_0c02802a(float ratio)
{
    D_0c26ee2c = ratio;
    D_0c26ee20 = D_0c26ee28 * ratio;
}

void FUN_0c02803a(int c0, int c1, int c2, int c3)
{
    D_0c12659c[0] = c0;
    D_0c12659c[1] = c1;
    D_0c12659c[2] = c2;
    D_0c12659c[3] = c3;
}

void FUN_0c02807e(int c0, int c1, int c2, int c3)
{
    D_0c1265ac[0] = c0;
    D_0c1265ac[1] = c1;
    D_0c1265ac[2] = c2;
    D_0c1265ac[3] = c3;
    D_0c12652c[0] = 0x8200000E;
}

void FUN_0c028058(void)
{
    D_0c1265ac[0] = D_0c1265ac[1] = D_0c1265ac[2] = D_0c1265ac[3] = 0;
    D_0c12652c[0] = 0x8200000A;
}

float FUN_0c02806c(char *s)
{
    float len;

    len = 0.0f;
    for (; *s; s++) {
        if (*s >= 32 && *s <= 127) {
            if (*s == '\\') {
                GLYPH *save = D_0c26ee14;
                char c;

                switch (D_0c26ee18) {   /* a backslash: the next letter from the second page */
                case 5:
                    D_0c26ee14 += 96;
                    s++;
                    break;
                case 6:
                    D_0c26ee14 += 192;
                    s++;
                    break;
                case 7:
                    D_0c26ee14 += 288;
                    s++;
                    break;
                }
                c = *s - 32;
                len += (D_0c26ee14[c].width - 1.0f) * D_0c26ee28;
                D_0c26ee14 = save;
            } else {
                char c = *s - 32;

                len += (D_0c26ee14[c].width - 1.0f) * D_0c26ee28;
            }
        }
    }
    return len + D_0c26ee28 * 1.0f;
}

void FUN_0c028196(void)
{
    D_0c26ef3c = D_0c26ee3c;
    *D_0c26ef3c = 0;
}

void FUN_0c0281a4(char c)
{
    *D_0c26ef3c++ = c;
    *D_0c26ef3c = 0;
}

void FUN_0c0281b6(char *s)
{
    while (*s != 0)
        *D_0c26ef3c++ = *s++;
    *D_0c26ef3c = 0;
}

void FUN_0c0281d4(int n, int width)
{
    int i;

    if (n < 0) {
        n = -n;
        *D_0c26ef3c++ = '-';
    }
    for (i = 0;;) {
        if (n < 10) {
            D_0c26ef40[i++] = n;
            break;
        }
        D_0c26ef40[i] = n % 10;
        n /= 10;
        i++;
    }
    if (width - i > 0) {
        for (width -= i; width; width--)
            *D_0c26ef3c++ = '0';
    }
    while (1) {
        *D_0c26ef3c++ = D_0c26ef40[--i] + '0';
        if (!i)
            break;
    }
    *D_0c26ef3c = 0;
}

void FUN_0c028280(char c)
{
    unsigned int dst = D_0c2cee9c[2];
    int *vp = (int *)D_0c12654c;
    int *col = D_0c12659c;
    int *ofs = D_0c1265ac;
    int *sq;
    int *p;
    int *q;
    int i;

    if (c < 32 || c > 127)
        return;
    c -= 32;
    if (D_0c26ee14[c].u < 0.0f) {
        D_0c1265bc += (D_0c26ee14[c].width - 1.0f) * D_0c26ee20;
        return;
    }
    D_0c12654c[0].x = D_0c12654c[1].x = D_0c1265bc;
    D_0c12654c[2].x = D_0c12654c[3].x = D_0c1265bc + D_0c26ee14[c].width * D_0c26ee20;
    D_0c12654c[0].y = D_0c12654c[2].y = D_0c1265c0;
    D_0c12654c[1].y = D_0c12654c[3].y = D_0c1265c0 + D_0c26ee30;
    D_0c12654c[0].u = D_0c12654c[1].u = D_0c26ee14[c].u * D_0c26ee38;
    D_0c12654c[2].u = D_0c12654c[3].u = (D_0c26ee14[c].u + D_0c26ee14[c].width) * D_0c26ee38;
    D_0c12654c[0].v = D_0c12654c[2].v = D_0c09e128[D_0c26ee14[c].row];
    D_0c12654c[1].v = D_0c12654c[3].v = D_0c09e170[D_0c26ee14[c].row];
    D_0c1265bc += (D_0c26ee14[c].width - 1.0f) * D_0c26ee20;

    QACR1 = QACR0 = dst >> 24;
    sq = (int *)((dst & 0x03FFFFFF) | 0xE0000000);
    D_0c126534 |= 0x18000;
    p = D_0c12652c;
    q = sq;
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
    *(D_0c2cee9c + 2) = (*(D_0c2cee9c + 2) & 0xFC000000) | ((int)sq & 0x03FFFFFF);
}

void FUN_0c02842e(char *s)
{
    while (*s) {
        if (*s == '\\') {
            GLYPH *save = D_0c26ee14;

            switch (D_0c26ee18) {   /* a backslash: the next letter from the second page */
            case 5:
                D_0c26ee14 += 96;
                s++;
                break;
            case 6:
                D_0c26ee14 += 192;
                s++;
                break;
            case 7:
                D_0c26ee14 += 288;
                s++;
                break;
            }
            FUN_0c028280(*s++);
            D_0c26ee14 = save;
        } else {
            FUN_0c028280(*s++);
        }
    }
}

/* the same printer with other rows */
void FUN_0c0284f6(char c)
{
    unsigned int dst = D_0c2cee9c[2];
    int *vp = (int *)D_0c12654c;
    int *col = D_0c12659c;
    int *ofs = D_0c1265ac;
    int *sq;
    int *p;
    int *q;
    int i;

    if (c < 32 || c > 127)
        return;
    c -= 32;
    if (D_0c26ee14[c].u < 0.0f) {
        D_0c1265bc += (D_0c26ee14[c].width - 1.0f) * D_0c26ee20;
        return;
    }
    D_0c12654c[0].x = D_0c12654c[1].x = D_0c1265bc;
    D_0c12654c[2].x = D_0c12654c[3].x = D_0c1265bc + D_0c26ee14[c].width * D_0c26ee20;
    D_0c12654c[0].y = D_0c12654c[2].y = D_0c1265c0;
    D_0c12654c[1].y = D_0c12654c[3].y = D_0c1265c0 + D_0c26ee30;
    D_0c12654c[0].u = D_0c12654c[1].u = D_0c26ee14[c].u * D_0c26ee38;
    D_0c12654c[2].u = D_0c12654c[3].u = (D_0c26ee14[c].u + D_0c26ee14[c].width) * D_0c26ee38;
    D_0c12654c[0].v = D_0c12654c[2].v = D_0c09e1b8[D_0c26ee14[c].row];
    D_0c12654c[1].v = D_0c12654c[3].v = D_0c09e200[D_0c26ee14[c].row];
    D_0c1265bc += (D_0c26ee14[c].width - 1.0f) * D_0c26ee20;

    QACR1 = QACR0 = dst >> 24;
    sq = (int *)((dst & 0x03FFFFFF) | 0xE0000000);
    D_0c126534 |= 0x18000;
    p = D_0c12652c;
    q = sq;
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
    *(D_0c2cee9c + 2) = (*(D_0c2cee9c + 2) & 0xFC000000) | ((int)sq & 0x03FFFFFF);
}

void FUN_0c0286c6(char *s)
{
    while (*s) {
        if (*s == '\\') {
            GLYPH *save = D_0c26ee14;

            switch (D_0c26ee18) {   /* a backslash: the next letter from the second page */
            case 5:
                D_0c26ee14 += 96;
                s++;
                break;
            case 6:
                D_0c26ee14 += 192;
                s++;
                break;
            case 7:
                D_0c26ee14 += 288;
                s++;
                break;
            }
            FUN_0c0284f6(*s++);
            D_0c26ee14 = save;
        } else {
            FUN_0c0284f6(*s++);
        }
    }
}

void FUN_0c02877a(int mode)
{
    if (mode)
        D_0c12652c[2] |= 0x2000;
    else
        D_0c12652c[2] &= ~0x6000;
}

void pfPutSEGALogo(void)
{
    int font = D_0c26ee18;

    FUN_0c027f28(1);
    D_0c26ee34 = 64.0f;
    if (D_0c26ee1c)
        D_0c26ee30 = D_0c26ee24 * D_0c26ee34 * 0.5f;
    else
        D_0c26ee30 = D_0c26ee24 * D_0c26ee34;
    FUN_0c028280(127);
    FUN_0c027f28(font);
}

typedef struct {
    int tex;
    float x, y, z;
    float w, h;
    float u0, v0, u1, v1;
    int unk28;
    float alpha;
    int mode;
    int flags;
    int unk38[6];
} SPRITE;

extern void FUN_0c07ada0(SPRITE *s);

/* the title picture in two halves */
void FUN_0c0287ce(int x, int y)
{
    SPRITE s;

    s.tex = 280;
    s.x = (float)x;
    s.y = y;
    s.z = 0.3f;
    s.w = 1.0f;
    s.h = 0.5f;
    s.u0 = s.v0 = 0.0f;
    s.u1 = 1.0f;
    s.v1 = 0.5f;
    s.unk28 = 0;
    s.alpha = 1.0f;
    s.flags = 0x705;
    s.mode = 2;
    FUN_0c07ada0(&s);
    s.x = (float)x + 128.0f;
    s.v0 = 0.5f;
    s.v1 = 1.0f;
    FUN_0c07ada0(&s);
}

void FUN_0c02888c(int x, int y)
{
    SPRITE s;

    s.tex = 348;
    s.x = (float)x;
    s.y = y;
    s.z = 0.3f;
    s.w = 1.0f;
    s.h = 0.5f;
    s.u0 = s.v0 = 0.0f;
    s.u1 = 1.0f;
    s.v1 = 0.5f;
    s.unk28 = 0;
    s.alpha = 1.0f;
    s.flags = 0x705;
    s.mode = 2;
    FUN_0c07ada0(&s);
    s.x = (float)x + 128.0f;
    s.v0 = 0.5f;
    s.v1 = 1.0f;
    FUN_0c07ada0(&s);
}
