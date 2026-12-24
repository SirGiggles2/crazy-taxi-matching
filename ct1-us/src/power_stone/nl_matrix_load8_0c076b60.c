/* @unit 0C076B60-0C076B88 +r32 +abs=_nl_matrix_stacks=0C2B067C */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_matrix_load8.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. Most likely the original was assembly too. That is not proven: the compiler's builtins can make some of these instructions. */
extern struct MatrixStack {
    short depth, capacity;
    float *base, *next;
} nl_matrix_stacks;

/* Select the packed stack matrix when no explicit source is supplied. */
#pragma inline_asm(load_packed_matrix_bank)
static void load_packed_matrix_bank(const float *source)
{
    TST R4,R4
    BF L901
    MOV.L L902,R4
    MOV.L @(8,R4),R4
L901:  BRA L903
    NOP
L902:  .DATA.L _nl_matrix_stacks
L903:
    FSCHG
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR3
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR7
    FMOV.S @R4+,FR9
    FMOV.S @R4+,FR11
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR15
    FSCHG
}

void nlLoadMatrix8(float *source)
{
    load_packed_matrix_bank(source);
}
