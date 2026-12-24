/* @unit 0C077930-0C077990 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_matrix_subtract.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
#pragma inline_asm(set_matrix_translation_vec)
static void set_matrix_translation_vec(const float *vec)
{
    FRCHG
    FMOV.S @R4+,FR12
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR14
    FRCHG
}

void nlSetTranslate(const float *vec)
{
    set_matrix_translation_vec(vec);
}

#pragma inline_asm(sub_matrix_begin)
static void sub_matrix_begin(const float *mat)
{
    FRCHG
    FLDS FR15,FPUL
    FMOV.S @R4+,FR15
    FSUB FR15,FR0
    FMOV.S @R4+,FR15
    FSUB FR15,FR1
    FMOV.S @R4+,FR15
    FSUB FR15,FR2
    FMOV.S @R4+,FR15
    FSUB FR15,FR3
    FMOV.S @R4+,FR15
    FSUB FR15,FR4
    FMOV.S @R4+,FR15
    FSUB FR15,FR5
    FMOV.S @R4+,FR15
    FSUB FR15,FR6
    FMOV.S @R4+,FR15
    FSUB FR15,FR7
}

#pragma inline_asm(sub_matrix_finish)
static void sub_matrix_finish(void)
{
    FMOV.S @R4+,FR15
    FSUB FR15,FR8
    FMOV.S @R4+,FR15
    FSUB FR15,FR9
    FMOV.S @R4+,FR15
    FSUB FR15,FR10
    FMOV.S @R4+,FR15
    FSUB FR15,FR11
    FMOV.S @R4+,FR15
    FSUB FR15,FR12
    FMOV.S @R4+,FR15
    FSUB FR15,FR13
    FMOV.S @R4+,FR15
    FSUB FR15,FR14
    FSTS FPUL,FR15
    FLDS FR0,FPUL
    FMOV.S @R4+,FR0
    FSUB FR0,FR15
    FSTS FPUL,FR0
    FRCHG
}

void nlSubMatrix(const float *mat)
{
    sub_matrix_begin(mat);
    sub_matrix_finish();
}
