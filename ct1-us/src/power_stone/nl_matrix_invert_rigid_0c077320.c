/* @unit 0C077320-0C0773F0 +r32 -align16 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_matrix_invert_rigid.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* In-place inverse of the current rigid transform, and the row negations of
   XMTRX used for mirrored views. The matrix stays in the extension bank. */

/* The two halves share the switched bank and FPUL. */
#pragma inline_asm(invert_rigid_begin)
static void invert_rigid_begin(void)
{
    FRCHG
    FLDI0 FR3
    FSUB FR11,FR11
    FLDI0 FR7
    FLDI1 FR15
    FLDS FR1,FPUL
    FIPR FV12,FV0
    FMOV FR4,FR1
    FIPR FV12,FV4
    FSTS FPUL,FR4
    FIPR FV12,FV8
    FLDI0 FR12
    FSUB FR14,FR14
    FSUB FR3,FR12
    FLDI0 FR13
    FSUB FR7,FR13
}

#pragma inline_asm(invert_rigid_finish)
static void invert_rigid_finish(void)
{
    FLDS FR2,FPUL
    FSUB FR11,FR14
    FMOV FR8,FR2
    FSUB FR3,FR3
    FSTS FPUL,FR8
    FSUB FR7,FR7
    FLDS FR6,FPUL
    FSUB FR11,FR11
    FMOV FR9,FR6
    FSTS FPUL,FR9
    FRCHG
    NOP
}

void nlQuickInvertMatrix(void)
{
    invert_rigid_begin();
    invert_rigid_finish();
}

#pragma inline_asm(negate_y_z_columns)
static void negate_y_z_columns(void)
{
    FRCHG
    FNEG FR4
    FNEG FR5
    FNEG FR6
    FNEG FR7
    FNEG FR8
    FNEG FR9
    FNEG FR10
    FNEG FR11
    FRCHG
}

void nlReverseX(void)
{
    negate_y_z_columns();
}

#pragma inline_asm(negate_z_columns)
static void negate_z_columns(void)
{
    FRCHG
    FNEG FR8
    FNEG FR9
    FNEG FR10
    FNEG FR11
    FRCHG
}

void nlReverseXY(void)
{
    negate_z_columns();
}

#pragma inline_asm(negate_x_z_columns)
static void negate_x_z_columns(void)
{
    FRCHG
    FNEG FR0
    FNEG FR1
    FNEG FR2
    FNEG FR3
    FNEG FR8
    FNEG FR9
    FNEG FR10
    FNEG FR11
    FRCHG
}

void nlReverseY(void)
{
    negate_x_z_columns();
}

#pragma inline_asm(negate_x_columns)
static void negate_x_columns(void)
{
    FRCHG
    FNEG FR0
    FNEG FR1
    FNEG FR2
    FNEG FR3
    FRCHG
}

void nlReverseYZ(void)
{
    negate_x_columns();
}

#pragma inline_asm(negate_x_y_columns)
static void negate_x_y_columns(void)
{
    FRCHG
    FNEG FR0
    FNEG FR1
    FNEG FR2
    FNEG FR3
    FNEG FR4
    FNEG FR5
    FNEG FR6
    FNEG FR7
    FRCHG
}

void nlReverseZ(void)
{
    negate_x_y_columns();
}

#pragma inline_asm(negate_y_columns)
static void negate_y_columns(void)
{
    FRCHG
    FNEG FR4
    FNEG FR5
    FNEG FR6
    FNEG FR7
    FRCHG
}

void nlReverseZX(void)
{
    negate_y_columns();
}
