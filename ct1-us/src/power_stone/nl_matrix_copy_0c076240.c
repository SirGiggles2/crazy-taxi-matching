/* @unit 0C076240-0C076328 +r32 -align16 +abs=_nl_matrix_stacks=0C2B067C */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/naomi/nl_matrix_copy.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
typedef struct { float x, y, z; } Vec3;
extern void nlCalcVector(const Vec3 *, Vec3 *);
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
extern void nlLoadMatrix(Matrix *src);
extern float nlLUDecomp(Matrix *m, char *pivot);
void nlClearMatrix(void);
void nlCopyMatrix(Matrix *dst, Matrix *src);
void nlDetMatrix(Matrix *src);

void nlCalcVectors(const Vec3 *src, Vec3 *dst, int count)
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
    nlCalcVector(args.src++, args.dst++);
test:
    if (--args.count >= 0)
        goto again;
}

void nlClearMatrix(void)
{
    nlGetMatrix(0);
    nl_matrix_stacks.current = nl_matrix_stacks.top;
    nl_matrix_stacks.depth = 0;
    nlLoadMatrix(0);
}

void nlCopyMatrix(Matrix *dst, Matrix *src)
{
    int i;
    float *d;
    float *s;
    if (dst == 0) {
        if (src != 0)
            nlLoadMatrix(src);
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
