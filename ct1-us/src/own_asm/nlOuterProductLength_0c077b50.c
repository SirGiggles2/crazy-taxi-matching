/* @unit 0C077B50-0C077B84 +r32 */
/* ASM: this file holds inline assembly, copied from our own listing of the game, with our own names. The original was most likely inline assembly too:
   it ends like every inline assembly function (an aligned RTS with an empty slot; see tools/shcmatch/asmhint.py). */
#pragma inline_asm(cross_product_length)
static float cross_product_length(const float *a, const float *b)
{
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR5
    FMOV.S @R4,FR6
    FMOV.S @R5+,FR8
    FMOV.S @R5+,FR9
    FMOV.S @R5,FR10
    FMOV FR5,FR3
    FMUL FR8,FR3
    FMOV FR0,FR2
    FMUL FR10,FR2
    FMOV FR6,FR1
    FMUL FR9,FR1
    FNEG FR3
    FMAC FR0,FR9,FR3
    FNEG FR2
    FMOV FR6,FR0
    FMAC FR0,FR8,FR2
    FNEG FR1
    FMOV FR5,FR0
    FMAC FR0,FR10,FR1
    FLDI0 FR0
    FIPR FV0,FV0
    FMOV FR3,FR0
    FSQRT FR0
}

/* the length of a x b */
float nlOuterProductLength(const float *a, const float *b)
{
    return cross_product_length(a, b);
}
