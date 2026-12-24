/* @unit 0C076220-0C076238 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_calc_vector.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
#pragma inline_asm(transform_zero_extended)
static void transform_zero_extended(const float *vector, float *result)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI0 FR7
    FTRV XMTRX,FV4
    ADD #12,R5
    FMOV.S FR6,@-R5
    FMOV.S FR5,@-R5
    FMOV.S FR4,@-R5
    NOP
}
void nlCalcVector(const float *vector, float *result)
{
    transform_zero_extended(vector, result);
}
