/* @unit 0C074340-0C07435C +r32 */
/* ASM: this file holds inline assembly, copied from our own listing of the game, with our own names. The original was most likely inline assembly too:
   it uses FR0 first and leaves the slot of the RTS empty, and five C versions we tried never did that. That is not proven. */

#pragma inline_asm(scale_vector)
static void scale_vector(float *out, const float *v, float scale)
{
    FMOV.S @R5+,FR0
    MOV #-4,R0
    FMOV.S @R5+,FR1
    ADD #4,R4
    FMOV.S @R5,FR2
    FMUL FR4,FR0
    FMUL FR4,FR1
    FMUL FR4,FR2
    FMOV.S FR0,@(R0,R4)
    FMOV.S FR1,@R4
    ADD #4,R4
    FMOV.S FR2,@R4
}

/* out = v * scale (nlScaleVector in CT1) */
void FUN_0c073c40(float *out, const float *v, float scale)
{
    scale_vector(out, v, scale);
}
