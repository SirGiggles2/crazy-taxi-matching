/* @unit 0C072C20-0C072D00 +r13 -align16 +abs=_nl_matrix_stacks=0C2BDBA0 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/naomi/nl_matrix_get.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
typedef float Matrix[4][4];
typedef struct {
    float r[4][4];
} M;
typedef struct {
    float row0[4], row1[4], row2[4], row3[4];
} M4;
extern Matrix *nlGetMatrix(Matrix *);
extern void FUN_0c072b60(Matrix *);
extern void nlLoadMatrix8(Matrix *);
extern void nlCopyMatrix(Matrix *, Matrix *);
extern void nlOuterProduct(float *, float *, float *);
extern struct {
    short depth, capacity;
    Matrix *base, *next;
} nl_matrix_stacks[];

void nlGetNormalCalcMatrix(Matrix *matrix)
{
    M4 temp;
    void *original;
    M *source = (M *)matrix;
    if ((original = (void *)source) == 0) {
        source = (M *)nlGetMatrix(0);
        nlGetMatrix((Matrix *)&temp);
    } else {
        nlCopyMatrix((Matrix *)&temp, (Matrix *)source);
    }
    nlOuterProduct(&source->r[1][0], &source->r[2][0], &temp.row0[0]);
    nlOuterProduct(&source->r[2][0], &source->r[0][0], &temp.row1[0]);
    nlOuterProduct(&source->r[0][0], &source->r[1][0], &temp.row2[0]);
    if (original == 0)
        FUN_0c072b60((Matrix *)&temp);
    else
        nlCopyMatrix((Matrix *)source, (Matrix *)&temp);
}

void nlGetPushedMatrix(Matrix *out)
{
    Matrix *source = nl_matrix_stacks[0].next - 1;
    if (out == 0)
        nlLoadMatrix8(source);
    else
        nlCopyMatrix(out, source);
}
