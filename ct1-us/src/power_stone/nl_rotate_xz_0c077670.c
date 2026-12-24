/* @unit 0C077670-0C077694 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_rotate_xz.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* Transform the two basis vectors before replacing columns X and Z. */
#pragma inline_asm(transform_xz_basis)
static void transform_xz_basis(float sine, float cosine)
{
    FMOV FR5,FR0
    FMOV FR4,FR2
    FNEG FR4
    FMOV FR0,FR6
    FLDI0 FR1
    FLDI0 FR3
    FTRV XMTRX,FV0
    FLDI0 FR5
    FLDI0 FR7
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD0
    FMOV DR2,XD2
    FMOV DR4,XD8
    FMOV DR6,XD10
    FSCHG
}

void nlRotateYSC_L(float sine, float cosine)
{
    transform_xz_basis(sine, cosine);
}
