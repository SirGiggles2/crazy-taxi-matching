/* @unit 0C073BA0-0C073BCC +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_rotate_ax.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* Legacy asmsh has no FSCA mnemonic. F4FD is FSCA FPUL,DR4. */
#pragma inline_asm(rotate_matrix_x_columns)
static void rotate_matrix_x_columns(int angle)
{
    LDS R4,FPUL
    .DATA.W 62717
    FLDI0 FR0
    FLDI0 FR3
    FLDI0 FR7
    FMOV FR5,FR1
    FMOV FR4,FR2
    FMOV FR2,FR5
    FNEG FR5
    FMOV FR1,FR6
    FTRV XMTRX,FV0
    FLDI0 FR4
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD4
    FMOV DR2,XD6
    FMOV DR4,XD8
    FMOV DR6,XD10
    FSCHG
    NOP
}

void nlRotateAX(int angle)
{
    rotate_matrix_x_columns(angle);
}
