/* @unit 0C073D50-0C073D78 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_rotate_ay.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* Legacy asmsh lacks FSCA, whose FPUL,DR4 encoding is F4FD. */
#pragma inline_asm(rotate_xz_from_angle)
static void rotate_xz_from_angle(int angle)
{
    LDS R4,FPUL
    .DATA.W 62717
    FLDI0 FR1
    FLDI0 FR3
    FLDI0 FR7
    FMOV FR5,FR0
    FMOV FR4,FR2
    FNEG FR2
    FMOV FR0,FR6
    FTRV XMTRX,FV0
    FLDI0 FR5
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD0
    FMOV DR2,XD2
    FMOV DR4,XD8
    FMOV DR6,XD10
    FSCHG
}

void nlRotateAY(int angle)
{
    rotate_xz_from_angle(angle);
}
