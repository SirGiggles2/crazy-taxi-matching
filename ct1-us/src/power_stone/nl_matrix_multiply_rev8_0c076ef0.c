/* @unit 0C076EF0-0C076F24 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_matrix_multiply_rev8.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* Preserve callee-saved scalar registers across double loads and the two bank changes. */
#pragma inline_asm(matrix_packed_bank_compose)
static void matrix_packed_bank_compose(const float *matrix)
{
    FMOV.S FR15,@-R15
    FMOV.S FR14,@-R15
    FMOV.S FR13,@-R15
    FMOV.S FR12,@-R15
    FSCHG
    FMOV @R4+,DR0
    FMOV @R4+,DR2
    FMOV @R4+,DR4
    FMOV @R4+,DR6
    FMOV @R4+,DR8
    FMOV @R4+,DR10
    FMOV @R4+,DR12
    FMOV @R4+,DR14
    FRCHG
    FSCHG
    FTRV XMTRX,FV0
    FTRV XMTRX,FV4
    FTRV XMTRX,FV8
    FTRV XMTRX,FV12
    FRCHG
    FMOV.S @R15+,FR12
    FMOV.S @R15+,FR13
    FMOV.S @R15+,FR14
    FMOV.S @R15+,FR15
}
void nlMultiMatrixRevOrder8(const float *matrix)
{
    matrix_packed_bank_compose(matrix);
}
