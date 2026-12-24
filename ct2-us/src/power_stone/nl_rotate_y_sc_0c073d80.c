/* @unit 0C073D80-0C073DD8 +r32 -align16 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_rotate_y_sc.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* Transform two rotation columns and write their double-register pairs to XMTRX. */
#pragma inline_asm(matrix_xz_pair_bank_transform)
static void matrix_xz_pair_bank_transform(float sine, float cosine)
{
    FMOV FR5,FR0
    FMOV FR4,FR2
    FNEG FR2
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
void nlRotateYSC(float sine, float cosine)
{
    matrix_xz_pair_bank_transform(sine, cosine);
}

#pragma inline_asm(rotate_y_by_angle)
static void rotate_y_by_angle(int angle)
{
    LDS R4,FPUL
    .DATA.W H'F4FD
    FLDI0 FR1
    FLDI0 FR3
    FLDI0 FR7
    FMOV FR5,FR0
    FMOV FR4,FR2
    FNEG FR4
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

void nl_matrix_rotate_xz_by_angle(int angle)
{
    rotate_y_by_angle(angle);
}
