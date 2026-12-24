/* @unit 0C074130-0C074140 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_translate.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
#pragma inline_asm(set_matrix_translation)
static void set_matrix_translation(float x, float y, float z) {
    FLDI1 FR7
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR4,XD12
    FMOV DR6,XD14
    FSCHG
}
void FUN_0c073a30(float x, float y, float z) { set_matrix_translation(x, y, z); }
