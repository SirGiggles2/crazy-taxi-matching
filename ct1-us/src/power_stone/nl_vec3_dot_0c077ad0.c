/* @unit 0C077AD0-0C077AE8 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_vec3_dot.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
#pragma inline_asm(dot_zero_extended)
static float dot_zero_extended(const float *left, const float *right)
{
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FLDI0 FR3
    FMOV.S @R5+,FR4
    FMOV.S @R5+,FR5
    FMOV.S @R5+,FR6
    FLDI0 FR7
    FIPR FV0,FV4
    FMOV.S FR7,FR0
}
float nlInnerProduct(const float *left, const float *right)
{
    return dot_zero_extended(left, right);
}
