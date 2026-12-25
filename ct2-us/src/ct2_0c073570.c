/* @unit 0C073570-0C073614 +r13 -align16 +abs=_g_nl_matrix_stack_ready=0C2BDB9C,_nl_matrix_stacks=0C2BDBA0 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_matrix_multiply.c, cut to the functions that are the same here. Credit: FrescoFlacko. The same file as ct1-us/src/power_stone/nl_matrix_multiply_0c076b90.c, but nlMatrixMode indexes the stacks plainly. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
typedef struct { float m[4][4]; } Matrix;
typedef struct { short depth, capacity; float *base; float *next; } MatrixStack;
extern Matrix *nlGetMatrix(Matrix *m);
extern void FUN_0c072b60(const void *m);       /* nlLoadMatrix */
extern signed char g_nl_matrix_stack_ready;
extern MatrixStack nl_matrix_stacks[];

/* Swap the current matrix stack for stack `n`; stack 0 is the working copy. */
void nlMatrixMode(int n)
{
    nlGetMatrix(0);
    nl_matrix_stacks[g_nl_matrix_stack_ready] = nl_matrix_stacks[0];
    g_nl_matrix_stack_ready = n;
    nl_matrix_stacks[0] = nl_matrix_stacks[g_nl_matrix_stack_ready];
    FUN_0c072b60(nl_matrix_stacks[0].next);
}

/* Transform the four rows by XMTRX and make the product the current matrix.
   The sizes keep the literal pool of this file behind the assembly. The second
   half goes on with R4 and the FPU registers of the first and returns. */
#pragma inline_asm(transform_rows(size=36), finish_rows(size=24))
static void transform_rows(const Matrix *m)
{
    FMOV.S FR15,@-R15
    FMOV.S FR14,@-R15
    FMOV.S FR13,@-R15
    FLDS FR12,FPUL
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FMOV.S @R4+,FR3
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FTRV XMTRX,FV0
    FMOV.S @R4+,FR7
    FMOV.S @R4+,FR8
    FMOV.S @R4+,FR9
    FMOV.S @R4+,FR10
    FTRV XMTRX,FV4
    FMOV.S @R4+,FR11
}
static void finish_rows(void)
{
    FMOV.S @R4+,FR12
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR14
    FTRV XMTRX,FV8
    FMOV.S @R4+,FR15
    FTRV XMTRX,FV12
    FRCHG
    FSTS FPUL,FR12
    FMOV.S @R15+,FR13
    FMOV.S @R15+,FR14
    RTS
    FMOV.S @R15+,FR15
}

void nlMultiMatrix(const Matrix *m)
{
    transform_rows(m);
    finish_rows();
}
