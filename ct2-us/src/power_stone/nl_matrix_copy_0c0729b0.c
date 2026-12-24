/* @unit 0C0729B0-0C072A98 +r32 -align16 +res00 +abs=_nl_matrix_stacks=0C2BDBA0 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/naomi/nl_matrix_copy.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
typedef struct { float x, y, z; } Vec3;
extern void FUN_0c072290(const Vec3 *, Vec3 *);
typedef struct {
    float m[16];
} Matrix;
typedef struct {
    short depth;
    short pad;
    Matrix *top;
    Matrix *current;
} MatrixStack;
extern MatrixStack nl_matrix_stacks;
extern void nlGetMatrix(Matrix *dst);
extern void FUN_0c072b60(Matrix *src);
extern float nlLUDecomp(Matrix *m, char *pivot);
void FUN_0c0722f0(void);
void nlCopyMatrix(Matrix *dst, Matrix *src);
void nlDetMatrix(Matrix *src);

void FUN_0c0722b0(const Vec3 *src, Vec3 *dst, int count)
{
    struct {
        const Vec3 *src;
        Vec3 *dst;
        int count;
    } args;
    (void)&args;
    args.src = src;
    args.dst = dst;
    args.count = count;
    goto test;
again:
    FUN_0c072290(args.src++, args.dst++);
test:
    if (--args.count >= 0)
        goto again;
}

void FUN_0c0722f0(void)
{
    nlGetMatrix(0);
    nl_matrix_stacks.current = nl_matrix_stacks.top;
    nl_matrix_stacks.depth = 0;
    FUN_0c072b60(0);
}

void nlCopyMatrix(Matrix *dst, Matrix *src)
{
    int i;
    float *d;
    float *s;
    if (dst == 0) {
        if (src != 0)
            FUN_0c072b60(src);
        return;
    }
    if (src == 0) {
        nlGetMatrix(dst);
        return;
    }
    d = dst->m;
    s = src->m;
    i = 16;
    do {
        *(d++) = *(s++);
    } while (--i != 0);
}

void nlDetMatrix(Matrix *src)
{
    char pivot[4];
    Matrix m;
    nlCopyMatrix(&m, src);
    nlLUDecomp(&m, pivot);
}
