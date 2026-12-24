/* @unit 0C076590-0C0765A0 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_get_translate.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
#pragma inline_asm(store_matrix_translation)
static void store_matrix_translation(float *output) {
    ADD #12,R4
    FRCHG
    FMOV.S FR14,@-R4
    FMOV.S FR13,@-R4
    FMOV.S FR12,@-R4
    FRCHG
}
void nlGetTranslate(float *output) { store_matrix_translation(output); }
