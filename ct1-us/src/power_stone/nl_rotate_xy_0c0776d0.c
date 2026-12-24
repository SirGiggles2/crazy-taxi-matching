/* @unit 0C0776D0-0C077728 +r32 -align16 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_rotate_xy.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* Rotate columns X and Y by the supplied sine and cosine. */
#pragma inline_asm(transform_xy_basis)
static void transform_xy_basis(float sine, float cosine)
{
    FMOV FR4,FR1
    FNEG FR4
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

void nlRotateZSC(float sine, float cosine)
{
    transform_xy_basis(sine, cosine);
}

#pragma inline_asm(rotate_z_by_angle)
static void rotate_z_by_angle(int angle)
{
    LDS R4,FPUL
    .DATA.W H'F4FD
    FLDI0 FR2
    FLDI0 FR3
    FLDI0 FR6
    FMOV FR5,FR0
    FMOV FR4,FR1
    FNEG FR1
    FTRV XMTRX,FV0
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

void nlRotateAZ_L(int angle)
{
    rotate_z_by_angle(angle);
}
