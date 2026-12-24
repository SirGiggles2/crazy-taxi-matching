/* @unit 0C074100-0C07412C +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_matrix_transpose.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* Swap the six off-diagonal pairs in the alternate bank through FPUL. */
#pragma inline_asm(transpose_matrix_bank)
static void transpose_matrix_bank(void)
{
    FRCHG
    FLDS FR1,FPUL
    FMOV FR4,FR1
    FSTS FPUL,FR4
    FLDS FR2,FPUL
    FMOV FR8,FR2
    FSTS FPUL,FR8
    FLDS FR3,FPUL
    FMOV FR12,FR3
    FSTS FPUL,FR12
    FLDS FR6,FPUL
    FMOV FR9,FR6
    FSTS FPUL,FR9
    FLDS FR7,FPUL
    FMOV FR13,FR7
    FSTS FPUL,FR13
    FLDS FR11,FPUL
    FMOV FR14,FR11
    FSTS FPUL,FR14
    FRCHG
}

void nlTransposeMatrix(void)
{
    transpose_matrix_bank();
}
