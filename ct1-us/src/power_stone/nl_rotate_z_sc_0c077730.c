/* @unit 0C077730-0C077754 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_rotate_z_sc.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* Negate the first basis vector's sine to rotate in the inverse sense. */
#pragma inline_asm(transform_inverse_xy_basis)
static void transform_inverse_xy_basis(float sine, float cosine)
{
    FMOV FR4,FR1
    FNEG FR1
    FMOV FR5,FR0
    FLDI0 FR2
    FLDI0 FR3
    FTRV XMTRX,FV0
    FLDI0 FR6
    FLDI0 FR7
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD0
    FMOV DR2,XD2
    FMOV DR4,XD4
    FMOV DR6,XD6
    FSCHG
    NOP
}

void nlRotateZSC_L(float sine, float cosine)
{
    transform_inverse_xy_basis(sine, cosine);
}
