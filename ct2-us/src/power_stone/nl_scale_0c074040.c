/* @unit 0C074040-0C07409C +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_scale.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* Stage the three ABI float arguments so they are readable after FRCHG.
   FPUL temporarily holds the alternate bank's scratch register. */
#pragma inline_asm(scale_matrix_bank_values)
static void scale_matrix_bank_values(float x, float y, float z)
{
    FMOV.S FR6,@-R15
    FMOV.S FR5,@-R15
    FMOV.S FR4,@-R15
    FRCHG
    FLDS FR15,FPUL
    FMOV.S @R15+,FR15
    FMUL FR15,FR0
    FMUL FR15,FR1
    FMUL FR15,FR2
    FMUL FR15,FR3
    FMOV.S @R15+,FR15
    FMUL FR15,FR4
    FMUL FR15,FR5
    FMUL FR15,FR6
    FMUL FR15,FR7
    FMOV.S @R15+,FR15
    FMUL FR15,FR8
    FMUL FR15,FR9
    FMUL FR15,FR10
    FMUL FR15,FR11
    FSTS FPUL,FR15
    FRCHG
}

void nlScale(float x, float y, float z)
{
    scale_matrix_bank_values(x, y, z);
}

/* Read the scale vector directly while the target bank is selected. */
#pragma inline_asm(scale_matrix_bank_vector)
static void scale_matrix_bank_vector(const float *scale)
{
    FRCHG
    FLDS FR15,FPUL
    FMOV.S @R4+,FR15
    FMUL FR15,FR0
    FMUL FR15,FR1
    FMUL FR15,FR2
    FMUL FR15,FR3
    FMOV.S @R4+,FR15
    FMUL FR15,FR4
    FMUL FR15,FR5
    FMUL FR15,FR6
    FMUL FR15,FR7
    FMOV.S @R4+,FR15
    FMUL FR15,FR8
    FMUL FR15,FR9
    FMUL FR15,FR10
    FMUL FR15,FR11
    FSTS FPUL,FR15
    FRCHG
    NOP
}

void nlScaleV(float *scale)
{
    scale_matrix_bank_vector(scale);
}
