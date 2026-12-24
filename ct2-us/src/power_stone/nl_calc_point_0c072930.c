/* @unit 0C072930-0C072948 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_calc_point.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
/* Keep the point in FV4 through the transform and all three stores. */
#pragma inline_asm(transform_point_in_fv4)
static void transform_point_in_fv4(const float *point, float *result)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI1 FR7
    FTRV XMTRX,FV4
    ADD #12,R5
    FMOV.S FR6,@-R5
    FMOV.S FR5,@-R5
    FMOV.S FR4,@-R5
    NOP
}

void FUN_0c072230(const float *point, float *result)
{
    transform_point_in_fv4(point, result);
}
