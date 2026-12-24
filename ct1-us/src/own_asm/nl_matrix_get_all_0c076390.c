/* @unit 0C076390-0C076474 +r32 -align16 +abs=_nl_matrix_stacks=0C2B067C */
/* ASM: this file holds inline assembly, copied from our own listing of the game, with our own names. The original was most likely inline assembly too:
   it ends like most inline assembly functions (an aligned RTS with an empty slot). That is not proven. */
/* store_4x4 has a size hint and store_3x3 has none: that puts the pool word into the gap of nlGetMatrix33. */
typedef struct { int unknown[2]; float *top; } MatrixStack;
extern MatrixStack nl_matrix_stacks;

#pragma inline_asm(store_4x4(size=40))
static float *store_4x4(float *out)
{
    ADD #64,R4
    FRCHG
    FMOV.S FR15,@-R4
    FMOV.S FR14,@-R4
    FMOV.S FR13,@-R4
    FMOV.S FR12,@-R4
    FMOV.S FR11,@-R4
    FMOV.S FR10,@-R4
    FMOV.S FR9,@-R4
    FMOV.S FR8,@-R4
    FMOV.S FR7,@-R4
    FMOV.S FR6,@-R4
    FMOV.S FR5,@-R4
    FMOV.S FR4,@-R4
    FMOV.S FR3,@-R4
    FMOV.S FR2,@-R4
    FMOV.S FR1,@-R4
    FMOV.S FR0,@-R4
    FRCHG
    MOV R4,R0
}

#pragma inline_asm(store_3x3)
static float *store_3x3(float *out)
{
    ADD #36,R4
    FRCHG
    FMOV.S FR10,@-R4
    FMOV.S FR9,@-R4
    FMOV.S FR8,@-R4
    FMOV.S FR6,@-R4
    FMOV.S FR5,@-R4
    FMOV.S FR4,@-R4
    FMOV.S FR2,@-R4
    FMOV.S FR1,@-R4
    FMOV.S FR0,@-R4
    FRCHG
    MOV R4,R0
}

#pragma inline_asm(store_3x3_in_4x4)
static float *store_3x3_in_4x4(float *out)
{
    ADD #44,R4
    FRCHG
    FMOV.S FR10,@-R4
    FMOV.S FR9,@-R4
    FMOV.S FR8,@-R4
    ADD #-4,R4
    FMOV.S FR6,@-R4
    FMOV.S FR5,@-R4
    FMOV.S FR4,@-R4
    ADD #-4,R4
    FMOV.S FR2,@-R4
    FMOV.S FR1,@-R4
    FMOV.S FR0,@-R4
    FRCHG
    MOV R4,R0
}

#pragma inline_asm(store_3x4)
static float *store_3x4(float *out)
{
    ADD #48,R4
    FRCHG
    FMOV.S FR14,@-R4
    FMOV.S FR13,@-R4
    FMOV.S FR12,@-R4
    FMOV.S FR10,@-R4
    FMOV.S FR9,@-R4
    FMOV.S FR8,@-R4
    FMOV.S FR6,@-R4
    FMOV.S FR5,@-R4
    FMOV.S FR4,@-R4
    FMOV.S FR2,@-R4
    FMOV.S FR1,@-R4
    FMOV.S FR0,@-R4
    FRCHG
    MOV R4,R0
}

/* out = the current matrix; no address: write it on the matrix stack */
float *nlGetMatrix(float *out)
{
    MatrixStack *stack;

    if (!out) {
        stack = &nl_matrix_stacks;
        out = stack->top;
        if (0U)             /* dead code, but it counts for the register choice */
            stack = 0;
    }
    return store_4x4(out);
}

float *nlGetMatrix33(float *out)
{
    if (!out)
        return 0;
    return store_3x3(out);
}

float *nlGetMatrix33on44(float *out)
{
    if (!out)
        return 0;
    return store_3x3_in_4x4(out);
}

float *nlGetMatrix34(float *out)
{
    if (!out)
        return 0;
    return store_3x4(out);
}
