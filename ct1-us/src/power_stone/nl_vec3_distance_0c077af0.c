/* @unit 0C077AF0-0C077B10 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_vec3_distance.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* Form the difference in FV0, with W zero for the inner product. */
#pragma inline_asm(distance_using_fv0)
static float distance_using_fv0(const float *left, const float *right)
{
    FMOV.S @R4+,FR0
    FMOV.S @R5+,FR4
    FMOV.S @R4+,FR1
    FMOV.S @R5+,FR5
    FSUB FR4,FR0
    FMOV.S @R4,FR2
    FMOV.S @R5,FR6
    FSUB FR5,FR1
    FLDI0 FR3
    FSUB FR6,FR2
    FIPR FV0,FV0
    FMOV FR3,FR0
    FSQRT FR0
    NOP
}

float nlLength(const float *left, const float *right)
{
    return distance_using_fv0(left, right);
}
