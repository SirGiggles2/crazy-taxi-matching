/* @unit 0C073BD0-0C073BF8 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_rotate_x_sc.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* Transform two rotation columns and write their double-register pairs to XMTRX. */
#pragma inline_asm(matrix_yz_pair_bank_transform)
static void matrix_yz_pair_bank_transform(float sine, float cosine)
{
    FMOV FR5,FR1
    FMOV FR4,FR2
    FLDI0 FR0
    FLDI0 FR3
    FMOV FR5,FR6
    FMOV FR4,FR5
    FNEG FR5
    FTRV XMTRX,FV0
    FLDI0 FR4
    FLDI0 FR7
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD4
    FMOV DR2,XD6
    FMOV DR4,XD8
    FMOV DR6,XD10
    FSCHG
    NOP
}
void nlRotateXSC(float sine, float cosine)
{
    matrix_yz_pair_bank_transform(sine, cosine);
}
