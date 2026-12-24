/* @unit 0C0740A0-0C0740B0 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_matrix_subtract.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
#pragma inline_asm(set_matrix_translation_vec)
static void set_matrix_translation_vec(const float *vec)
{
    FRCHG
    FMOV.S @R4+,FR12
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR14
    FRCHG
}

void FUN_0c0739a0(const float *vec)
{
    set_matrix_translation_vec(vec);
}
