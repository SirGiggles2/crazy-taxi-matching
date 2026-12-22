/* CT2 US nlLocate pool proof. The neighboring functions provide compiler context. */

struct o0_uint { unsigned int v; };
struct o10_float { char p[0x10]; float v; };
struct o10_uint { char p[0x10]; unsigned int v; };
struct o14_float { char p[0x14]; float v; };
struct o14_uint { char p[0x14]; unsigned int v; };
struct o18_float { char p[0x18]; float v; };
struct o1C_float { char p[0x1C]; float v; };
struct o1C_uint { char p[0x1C]; unsigned int v; };
struct o20_float { char p[0x20]; float v; };
struct o4_float { char p[0x4]; float v; };
struct o4_uint { char p[0x4]; unsigned int v; };
struct o8_float { char p[0x8]; float v; };
struct o8_uint { char p[0x8]; unsigned int v; };
struct oC_float { char p[0xC]; float v; };
struct oC_uint { char p[0xC]; unsigned int v; };
struct o18_uint { char p[0x18]; unsigned int v; };
int nlCharacter();
void ETD_EntryRecvFunc();
void FUN_0c071920();
void FUN_0c071730();
void nlLocate();
int vsprintf(int, int, int);
int FUN_0c071700(void);
int nlPrintf(int fmt, ...);

int nlPrintSetGarbagedTexture(void)
{
    int t0;
    register int t4;
    register int t5;

    t0 = (((struct o18_uint *)0x0C2B9AF4)->v);
    t4 = ((0x1 & t0) & 0x1);
    t5 = (((struct o1C_uint *)0x0C2B9AF4)->v);
    (((struct oC_uint *)0x0C2B9ADC)->v) = (((((((int)(((unsigned int)t4 >> 1) | ((unsigned int)t4 << 31))) | ((0x8 & t0) << 27)) | (((((struct o8_uint *)0x0C2B9AF4)->v)) & 0x38000000)) | ((((~t0) & 0x4) << 16) << 8)) | ((0x10 & t0) << 21)) | ((unsigned int)((unsigned int)t5 >> 2) >> 1));
    return ((unsigned int)((unsigned int)t5 >> 2) >> 1);
}

int nlPrintInitFontTexture(void)
{
    register int t0;

    (((struct o0_uint *)0x0C2B9ADC)->v) = 0xA2000009;
    (((struct o4_uint *)0x0C2B9ADC)->v) = 0x80000000;
    (((struct o8_uint *)0x0C2B9ADC)->v) = 0x949004C7;
    t0 = nlPrintSetGarbagedTexture();
    (((struct o10_uint *)0x0C2B9ADC)->v) = 0xFFFFFFFF;
    (((struct o14_uint *)0x0C2B9ADC)->v) = 0x0;
    return t0;
}

extern int nlLocX;      /* 0C2B9A84 */
extern int nlLocY;      /* 0C2B9A88 */
extern int nlLocW;      /* 0C2B9A8C */
extern int nlLocH;      /* 0C2B9A90 */
extern int nlLocX0;     /* 0C2B9A94 */
extern int nlLocMode;   /* 0C145450 */
extern float nlLocF8;   /* 0C1454C4 */
extern float nlLocF0;   /* 0C1454BC */
extern float nlLocFC;   /* 0C1454C8 */
extern short nlLocS;    /* 0C2BDB50 */

int nlCharacter(a4, a5, a6, a7)
int a4;
int a5;
int a6;
int a7;
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;
    register float u0;

    t0 = nlLocW;
    u0 = (*(float *)0x0C145454);
    t1 = nlLocH;
    if ((nlLocMode) == 0) {
        t2 = *(short *)(((((signed char)a6 << 1) + 0x0C2B9B1C) + 0x2));
        t3 = *(short *)(((((signed char)a6 << 1) + 0x0C2B9B1C) + 0x0));
        *(unsigned int *)((a7 + 0x0)) = 0xF0000000;
        (((struct o4_float *)(a7))->v) = (float)a4;
        (((struct o8_float *)(a7))->v) = (float)a5;
        (((struct oC_float *)(a7))->v) = u0;
        (((struct o10_float *)(a7))->v) = ((float)a4 + (float)t0);
        (((struct o14_float *)(a7))->v) = (float)a5;
        (((struct o18_float *)(a7))->v) = u0;
        (((struct o1C_float *)(a7))->v) = ((float)a4 + (float)t0);
        _builtin_prefetch((void *)a7);
        (((struct o20_float *)(a7))->v) = ((float)a5 + (float)t1);
        (((struct o4_float *)((a7 + 0x20)))->v) = u0;
        (((struct o8_float *)((a7 + 0x20)))->v) = (float)a4;
        (((struct oC_float *)((a7 + 0x20)))->v) = ((float)a5 + (float)t1);
        *(unsigned int *)(((a7 + 0x20) + 0x10)) = ((((((signed char)a6 << 16) << 8) | ((signed char)a6 << 16)) | ((signed char)a6 << 8)) | (signed char)a6);
        *(unsigned int *)(((a7 + 0x20) + 0x14)) = t3;
        *(unsigned int *)(((a7 + 0x20) + 0x18)) = (t3 | 0x3F800000);
        *(unsigned int *)(((a7 + 0x20) + 0x1C)) = (t2 | 0x3F800000);
    } else {
        t2 = nlLocS;
        t3 = *(short *)(((((signed char)a6 << 1) + 0x0C2B9B1C) + 0x0));
        t4 = *(short *)(((((signed char)a6 << 1) + 0x0C2B9B1C) + 0x2));
        *(unsigned int *)((a7 + 0x0)) = 0xF0000000;
        (((struct o4_float *)(a7))->v) = (float)(((-a5) - t1) + t2);
        (((struct o8_float *)(a7))->v) = (float)a4;
        (((struct oC_float *)(a7))->v) = u0;
        (((struct o10_float *)(a7))->v) = ((float)(((-a5) - t1) + t2) + (float)t1);
        (((struct o14_float *)(a7))->v) = (float)a4;
        (((struct o18_float *)(a7))->v) = u0;
        (((struct o1C_float *)(a7))->v) = ((float)(((-a5) - t1) + t2) + (float)t1);
        _builtin_prefetch((void *)a7);
        (((struct o20_float *)(a7))->v) = ((float)a4 + (float)t0);
        (((struct o4_float *)((a7 + 0x20)))->v) = u0;
        (((struct o8_float *)((a7 + 0x20)))->v) = (float)(((-a5) - t1) + t2);
        (((struct oC_float *)((a7 + 0x20)))->v) = ((float)a4 + (float)t0);
        *(unsigned int *)(((a7 + 0x20) + 0x10)) = ((((((signed char)a6 << 16) << 8) | ((signed char)a6 << 16)) | ((signed char)a6 << 8)) | (signed char)a6);
        *(unsigned int *)(((a7 + 0x20) + 0x14)) = t4;
        *(unsigned int *)(((a7 + 0x20) + 0x18)) = t3;
        *(unsigned int *)(((a7 + 0x20) + 0x1C)) = (t3 | 0x3F800000);
    }
    _builtin_prefetch((void *)(a7 + 0x20));
    return ((a7 + 0x20) + 0x20);
}

int FUN_0c071700(void)
{
    register int t0;

    t0 = *(int *)0xC2B9A80;
    *(unsigned int *)0xC2B9A80 = (t0 | 0x1);
    return (t0 | 0x1);
}

void ETD_EntryRecvFunc(a4, a5)
int a4;
int a5;
{
    (((struct o0_uint *)0xC2BB82C)->v) = a4;
    (((struct o4_uint *)0xC2BB82C)->v) = a5;
}

/* @hack pool: make SHC split the pool before the text loop while keeping direct calls. */
#pragma inline_asm(pool_marker(size=148))
static void pool_marker(void)
{
    ; flush
}

typedef struct {
    unsigned int words[5];
    int use_first_buffer;
} PrintHeader;

void FUN_0c071730(const signed char *text)
{
    PrintHeader *header = (PrintHeader *)0x0C2B9ADC;
    int index;
    unsigned int address;
    int reset, x, y;
    unsigned int *queue;
    unsigned int *entry;

    if (header->use_first_buffer)
        index = 0;
    else
        index = 2;
    address = (*(unsigned int **)0x0C2CEE9C)[index];
    reset = *(unsigned int *)0x0C2B9A80 & 1;
    x = nlLocX;
    y = nlLocY;
    *(volatile unsigned int *)0xFF000038 = address >> 24;
    *(volatile unsigned int *)0xFF00003C = address >> 24;
    queue = (unsigned int *)((address & 0x03FFFFFF) | 0xE0000000);
    queue[0] = header->words[0];
    queue[1] = header->words[1];
    queue[2] = header->words[2];
    queue[3] = header->words[3];
    queue[4] = header->words[4];
    _builtin_prefetch((void *)queue);
    queue += 8;
    pool_marker();
    goto test;
body:
    if (*text != ' ') {
        int x0 = *(volatile int *)&nlLocX0;
        if (*text == '\n') {
            x = 0;
            if (reset)
                x = x0;
            y += *(volatile int *)&nlLocH;
            goto advance;
        }
        if (*text == '\r') {
            x = 0;
            if (reset)
                x = x0;
            goto advance;
        }
        queue = (unsigned int *)nlCharacter(x, y, *text, (int)queue);
    }
    x += *(volatile int *)&nlLocW;
advance:
    ++text;
test:
    if (*text)
        goto body;
    nlLocX = x;
    nlLocY = y;
    entry = &(*(unsigned int **)0x0C2CEE9C)[index];
    *entry = (*entry & 0xFC000000) | ((unsigned int)queue & 0x03FFFFFF);
}

void nlLocate(int a4, int a5)
{
    if (nlLocMode == 0) {
        nlLocX0 = nlLocX = (int)((float)(nlLocW * a4) + nlLocF8);
        nlLocY = (int)((float)(nlLocH * a5) + nlLocFC);
    } else {
        nlLocX0 = nlLocX = (int)((float)(nlLocW * a4) + nlLocFC);
        nlLocY = (int)((float)(nlLocH * a5 + nlLocS) - nlLocF8 - nlLocF0);
    }
}

void FUN_0c071920(a4)
int a4;
{
    *(unsigned int *)0xC2B9AEC = a4;
}

int nlPrintf(int fmt, ...)
{
    vsprintf(0x0C2B9880, fmt,
             (int)(((unsigned)(&fmt + 1) & 3) ? &fmt + 2 : &fmt + 1));
    FUN_0c071730((const signed char *)0x0C2B9880);
    return 0;
}
