/* @unit 0C077B10-0C077B44 +r32 */
/* ASM: this file holds inline assembly, copied from our own listing of the game, with our own names. The original was most likely inline assembly too:
   it ends like every inline assembly function (an aligned RTS with an empty slot; see tools/shcmatch/asmhint.py). */
#pragma inline_asm(cross_product)
static void cross_product(const float *a, const float *b, float *out)
{
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR5
    FMOV.S @R4,FR6
    FMOV.S @R5+,FR8
    FMOV.S @R5+,FR9
    FMOV.S @R5,FR10
    ADD #12,R6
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
    FMOV.S FR3,@-R6
    FMOV FR5,FR0
    FMAC FR0,FR10,FR1
    FMOV.S FR2,@-R6
    FMOV.S FR1,@-R6
}

/* out = a x b */
void nlOuterProduct(const float *a, const float *b, float *out)
{
    cross_product(a, b, out);
}
