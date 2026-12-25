/* @unit 0C073300-0C073568 +r13 -align16 +tail=nlMatrixMode */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_matrix_multiply.c, cut to the functions that are the same here. Credit: FrescoFlacko. The same file as ct1-us/src/power_stone/nl_matrix_multiply_0c076b90.c, but nlMatrixMode indexes the stacks plainly. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
typedef struct { float m[4][4]; } Matrix;
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 point, normal; } Plane;
extern Matrix *nlGetMatrix(Matrix *m);
extern void FUN_0c072b60(const void *m);       /* nlLoadMatrix */
extern float FUN_0c073b40(const Vec3 *a, const Vec3 *b);     /* nlInnerProduct */
void nlMultiMatrix(const Matrix *m);

/* Factor a matrix in place into lower and upper triangles, with scaled partial
   pivoting. `order` receives the row permutation; the determinant is returned.
   A null matrix works on the current one and loads the result back. */
float nlLUDecomp(Matrix *m, signed char *order)
{
    Matrix *supplied = m;
    float scale[4];
    float det, largest, v, pivot, f;
    int i, j, k, n, r;

    if (!m)
        m = nlGetMatrix(0);
    det = 0.0f;
    for (j = 0; j < 4; j++) {
        order[j] = j;
        largest = 0.0f;
        for (n = 0; n < 4; n++) {
            v = _builtin_fabsf(m->m[j][n]);
            if (v > largest)
                largest = v;
        }
        if (largest == 0.0f)
            goto end;
        scale[j] = 1.0f / largest;
    }
    det = 1.0f;
    for (j = 0; j < 4; j++) {
        largest = -1.0f;
        for (i = j; i < 4; i++) {
            r = order[i];
            v = _builtin_fabsf(m->m[r][j]) * scale[r];
            if (v > largest) {
                largest = v;
                n = i;
            }
        }
        k = order[n];
        if (n != j) {
            order[n] = order[j];
            order[j] = k;
            det = -det;
        }
        pivot = m->m[k][j];
        det *= pivot;
        if (pivot == 0.0f)
            goto end;
        for (i = j + 1; i < 4; i++) {
            r = order[i];
            f = m->m[r][j] /= pivot;
            for (n = j + 1; n < 4; n++)
                m->m[r][n] -= f * m->m[k][n];
        }
    }
    if (!supplied)
        FUN_0c072b60(m);
end:
    return det;
}

/* Multiply the current matrix by the reflection in a plane. */
void nlMirrorDouble(const Plane *p)
{
    Matrix m;
    float d;
    m.m[0][0] = 1.0f - p->normal.x * p->normal.x * 2.0f;
    m.m[1][1] = 1.0f - p->normal.y * p->normal.y * 2.0f;
    m.m[2][2] = 1.0f - p->normal.z * p->normal.z * 2.0f;
    m.m[0][1] = m.m[1][0] = -(p->normal.x * p->normal.y * 2.0f);
    m.m[0][2] = m.m[2][0] = -(p->normal.x * p->normal.z * 2.0f);
    m.m[1][2] = m.m[2][1] = -(p->normal.y * p->normal.z * 2.0f);
    d = FUN_0c073b40(&p->point, &p->normal);
    d += d;
    m.m[3][0] = d * p->normal.x;
    m.m[3][1] = d * p->normal.y;
    m.m[3][2] = d * p->normal.z;
    m.m[0][3] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][3] = 0.0f;
    m.m[3][3] = 1.0f;
    nlMultiMatrix(&m);
}

/* A stand-in: the next functions of Sega's file (ct2_0c073570.c). Its size makes the compiler put the words out here. */
#define Z8 _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep();
#define Z64 Z8 Z8 Z8 Z8 Z8 Z8 Z8 Z8
void nlMatrixMode(int n)
{
    Z64 Z64 Z64 Z64 Z64
}

void nlMultiMatrix(const Matrix *m)
{
    FUN_0c072b60(m);
}
