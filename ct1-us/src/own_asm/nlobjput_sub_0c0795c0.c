/* @unit 0C0795C0-0C0796D8 +r32 -align16 +abs=_g_cc80=0C2B05E8,_nl_strip_near=0C080E20,_nl_strip_near_t=0C080E22 */
/* ASM: this file holds inline assembly, copied from our own listing of the game, with our own names. The original was inline assembly too:
   each table inside the code is followed by one more aligned RTS and NOP, which the compiler adds after the body of an inline assembly function. */

/* the matrix goes to the back bank (XMTRX); each row goes in as w, x, y, -w and z is left out */
#pragma inline_asm(load_matrix_wxyw)
static void load_matrix_wxyw(const float *m)
{
    FRCHG
    FMOV.S @R4+,FR1
    FMOV.S @R4,FR2
    ADD #8,R4
    FMOV.S @R4,FR3
    FMOV.S @R4+,FR0
    FNEG FR3
    FMOV.S @R4+,FR5
    FMOV.S @R4,FR6
    ADD #8,R4
    FMOV.S @R4,FR7
    FMOV.S @R4+,FR4
    FNEG FR7
    FMOV.S @R4+,FR9
    FMOV.S @R4,FR10
    ADD #8,R4
    FMOV.S @R4,FR11
    FMOV.S @R4+,FR8
    FNEG FR11
    FMOV.S @R4+,FR13
    FMOV.S @R4,FR14
    ADD #8,R4
    FMOV.S @R4,FR15
    FMOV.S @R4+,FR12
    FNEG FR15
    FRCHG
}

void nl_load_matrix_wxyw(const float *m)
{
    load_matrix_wxyw(m);
}

/* Looks at the first word of the model: 0 and 1 have a draw routine each, other models draw nothing. Then nlPopMatrix(1).
   The two routine addresses in the table are written while the game runs (see nl_model_visible). */
#pragma inline_asm(put_model)
static void put_model(int *model)
{
    MOVA ?TAB,R0
    MOV.L R14,@-R15
    MOV R0,R14
    MOV.L @R4,R0
    STS.L PR,@-R15
    CMP/EQ #0,R0
    MOV.L @(20,R14),R5
    BF/S ?ONE
    CMP/EQ #1,R0
    MOV.L @(24,R14),R3
    JSR @R3
    MOV.L @(32,R14),R14
    JSR @R14
    MOV #1,R4
    LDS.L @R15+,PR
    RTS
    MOV.L @R15+,R14
?ONE:
    BF ?NONE
    MOV.L @(28,R14),R3
    JSR @R3
    MOV.L @(32,R14),R14
    JSR @R14
    MOV #1,R4
    LDS.L @R15+,PR
    RTS
    MOV.L @R15+,R14
?NONE:
    MOV.L @(32,R14),R14
    JSR @R14
    MOV #1,R4
    LDS.L @R15+,PR
    RTS
    MOV.L @R15+,R14
    .IMPORT _nlPopMatrix
    .ALIGN 4
?TAB:
    .DATA.L 0,0,0,0,0
    .DATA.L _g_cc80
    .DATA.L _nl_strip_near
    .DATA.L _nl_strip_near
    .DATA.L _nlPopMatrix
}

void nlobjput_sub(int *model)
{
    put_model(model);
}

/* the same for see-through models */
#pragma inline_asm(put_model_trnsl)
static void put_model_trnsl(int *model)
{
    MOVA ?TAB,R0
    MOV.L R14,@-R15
    STS.L PR,@-R15
    MOV R0,R14
    MOV.L @R4,R0
    CMP/EQ #0,R0
    MOV.L @(20,R14),R5
    BF/S ?ONE
    CMP/EQ #1,R0
    MOV.L @(24,R14),R3
    JSR @R3
    MOV.L @(32,R14),R14
    JSR @R14
    MOV #1,R4
    LDS.L @R15+,PR
    RTS
    MOV.L @R15+,R14
?ONE:
    BF ?NONE
    MOV.L @(28,R14),R3
    JSR @R3
    MOV.L @(32,R14),R14
    JSR @R14
    MOV #1,R4
    LDS.L @R15+,PR
    RTS
    MOV.L @R15+,R14
?NONE:
    MOV.L @(32,R14),R14
    JSR @R14
    MOV #1,R4
    LDS.L @R15+,PR
    RTS
    MOV.L @R15+,R14
    .IMPORT _nlPopMatrix
    .ALIGN 4
?TAB:
    .DATA.L 0,0,0,0,0
    .DATA.L _g_cc80
    .DATA.L _nl_strip_near_t
    .DATA.L _nl_strip_near_t
    .DATA.L _nlPopMatrix
}

void nlobjput_sub_trnsl(int *model)
{
    put_model_trnsl(model);
}
