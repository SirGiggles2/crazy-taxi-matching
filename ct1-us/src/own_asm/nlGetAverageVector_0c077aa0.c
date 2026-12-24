/* @unit 0C077AA0-0C077ACC +r32 */
/* ASM: this file holds inline assembly, copied from our own listing of the game, with our own names. The original was most likely inline assembly too:
   it ends like every inline assembly function (an aligned RTS with an empty slot; see tools/shcmatch/asmhint.py). */
#pragma inline_asm(blend_vectors)
static void blend_vectors(const float *a, const float *b, float *out, float wa, float wb)
{
    FMOV FR5,FR0
    FMOV.S @R4+,FR1
    MOV #-4,R0
    FMOV.S @R4+,FR2
    FMOV.S @R4,FR3
    FMUL FR4,FR1
    FMOV.S @R5+,FR5
    FMUL FR4,FR2
    FMOV.S @R5+,FR6
    FMUL FR4,FR3
    FMOV.S @R5,FR7
    FMAC FR0,FR5,FR1
    ADD #4,R6
    FMAC FR0,FR6,FR2
    FMOV.S FR1,@(R0,R6)
    FMAC FR0,FR7,FR3
    FMOV.S FR2,@R6
    ADD #4,R6
    FMOV.S FR3,@R6
}

/* out = a * wa + b * wb */
void nlGetAverageVector(const float *a, const float *b, float *out, float wa, float wb)
{
    blend_vectors(a, b, out, wa, wb);
}
