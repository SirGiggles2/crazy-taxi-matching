/* @unit 0C074390-0C0743D0 +r32 */
/* ASM: this file holds inline assembly, copied from our own listing of the game, with our own names. The original was most likely inline assembly too:
   it uses FR0 first and leaves the slot of the RTS empty, and five C versions we tried never did that. That is not proven. */

#pragma inline_asm(sub_to)
static void sub_to(float *v, const float *w)
{
    FMOV.S @R4+,FR0
    MOV #-8,R0
    FMOV.S @R5+,FR4
    FMOV.S @R4+,FR1
    FMOV.S @R5+,FR5
    FSUB FR4,FR0
    FMOV.S @R4,FR2
    FMOV.S @R5,FR6
    FSUB FR5,FR1
    FMOV.S FR0,@(R0,R4)
    MOV #-4,R0
    FSUB FR6,FR2
    FMOV.S FR1,@(R0,R4)
    FMOV.S FR2,@R4
}

/* v = v - w */
void nlSubVector(float *v, const float *w)
{
    sub_to(v, w);
}

#pragma inline_asm(sub_vectors)
static void sub_vectors(float *out, const float *v, const float *w)
{
    FMOV.S @R5+,FR0
    FMOV.S @R6+,FR4
    FMOV.S @R5+,FR1
    FMOV.S @R6+,FR5
    FSUB FR4,FR0
    FMOV.S @R5,FR2
    FMOV.S @R6,FR6
    FSUB FR5,FR1
    FMOV.S FR0,@R4
    ADD #4,R4
    FSUB FR6,FR2
    FMOV.S FR1,@R4
    ADD #4,R4
    FMOV.S FR2,@R4
}

/* out = v - w */
void nlSubVector3op(float *out, const float *v, const float *w)
{
    sub_vectors(out, v, w);
}
