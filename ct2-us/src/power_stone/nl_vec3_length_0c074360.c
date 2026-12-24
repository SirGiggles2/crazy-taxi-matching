/* @unit 0C074360-0C074390 +r32 -align16 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_vec3_length.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
#pragma inline_asm(vector_length_inner)
static float vector_length_inner(float *v) {
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FLDI0 FR3
    FIPR FV0,FV0
    FMOV FR3,FR0
    FSQRT FR0
    NOP
}
float FUN_0c073c60(float *v) { return vector_length_inner(v); }

#pragma inline_asm(vector_length_squared_inner)
static float vector_length_squared_inner(float *v)
{
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FLDI0 FR3
    FIPR FV0,FV0
    FMOV FR3,FR0
}

float FUN_0c073c80(float *v)
{
    return vector_length_squared_inner(v);
}
