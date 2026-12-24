/* ASM: the inline assembly here is in the source this comes from: sdk/shinobi/syCache_jgr.c by reshaped (https://github.com/reshaped/jet-set-radio, commit fed6789) */
/* syCache 2.01: syCache.c with these three walks for index mode. each ORs an
 * entry's tag with the low 13 bits of its offset to find its line. in index
 * mode the offset's bit 13 marks only the half, which address bit 25 picks */
#include <sg_xpt.h>

/* clang-format off */
#pragma inline_asm(ocbi_high_entries_ix)
static void ocbi_high_entries_ix(Uint32 first, Uint32 last, Bool ram)
{
        MOV.L       R11,@-R15
        MOV.L       R10,@-R15
        MOV.L       R9,@-R15
        MOV.L       R8,@-R15
        MOV.L       ?literal1,R0
        MOV.L       ?literal2,R8
        MOV.L       ?literal3,R9
        MOV.L       ?literal4,R10
        MOV.L       ?literal5,R2
        MOV.L       ?literal6,R3
        MOV.L       ?literal7,R7
        AND         R4,R7
        NOT         R7,R7
        AND         R7,R4
        NOT         R7,R7
        BRA         ?test
        NOP
        .DATA.W     0
?literal1:
        .DATA.L     H'00002000
?literal2:
        .DATA.L     H'F4000000
?literal3:
        .DATA.L     H'1FFFFC00
?literal4:
        .DATA.L     H'00001FFF
?literal5:
        .DATA.L     H'00004000
?literal6:
        .DATA.L     H'00002FE0
?literal7:
        .DATA.L     H'80000000
?entry:
        MOV         R0,R1
        OR          R8,R1
        MOV.L       @R1,R1
        AND         R9,R1
        MOV         R0,R11
        AND         R10,R11
        OR          R11,R1
        CMP/HI      R1,R4
        BT          ?next
        CMP/HI      R5,R1
        BT          ?next
        OR          R7,R1
        OCBI        @R1
?next:
        TST         R6,R6
        BT          ?step
        CMP/EQ      R0,R3
        BT          ?done
?step:
        ADD         #32,R0
?test:
        CMP/HI      R0,R2
        BT          ?entry
?done:
        MOV.L       @R15+,R8
        MOV.L       @R15+,R9
        MOV.L       @R15+,R10
        MOV.L       @R15+,R11
}

#pragma inline_asm(ocbp_high_entries_ix)
static void ocbp_high_entries_ix(Uint32 first, Uint32 last, Bool ram)
{
        MOV.L       R11,@-R15
        MOV.L       R10,@-R15
        MOV.L       R9,@-R15
        MOV.L       R8,@-R15
        MOV.L       ?literal1,R0
        MOV.L       ?literal2,R8
        MOV.L       ?literal3,R9
        MOV.L       ?literal4,R10
        MOV.L       ?literal5,R2
        MOV.L       ?literal6,R3
        MOV.L       ?literal7,R7
        AND         R4,R7
        NOT         R7,R7
        AND         R7,R4
        NOT         R7,R7
        BRA         ?test
        NOP
        .DATA.W     0
?literal1:
        .DATA.L     H'00002000
?literal2:
        .DATA.L     H'F4000000
?literal3:
        .DATA.L     H'1FFFFC00
?literal4:
        .DATA.L     H'00001FFF
?literal5:
        .DATA.L     H'00004000
?literal6:
        .DATA.L     H'00002FE0
?literal7:
        .DATA.L     H'80000000
?entry:
        MOV         R0,R1
        OR          R8,R1
        MOV.L       @R1,R1
        AND         R9,R1
        MOV         R0,R11
        AND         R10,R11
        OR          R11,R1
        CMP/HI      R1,R4
        BT          ?next
        CMP/HI      R5,R1
        BT          ?next
        OR          R7,R1
        OCBP        @R1
?next:
        TST         R6,R6
        BT          ?step
        CMP/EQ      R0,R3
        BT          ?done
?step:
        ADD         #32,R0
?test:
        CMP/HI      R0,R2
        BT          ?entry
?done:
        MOV.L       @R15+,R8
        MOV.L       @R15+,R9
        MOV.L       @R15+,R10
        MOV.L       @R15+,R11
}

#pragma inline_asm(ocbwb_high_entries_ix)
static void ocbwb_high_entries_ix(Uint32 first, Uint32 last, Bool ram)
{
        MOV.L       R11,@-R15
        MOV.L       R10,@-R15
        MOV.L       R9,@-R15
        MOV.L       R8,@-R15
        MOV.L       ?literal1,R0
        MOV.L       ?literal2,R8
        MOV.L       ?literal3,R9
        MOV.L       ?literal4,R10
        MOV.L       ?literal5,R2
        MOV.L       ?literal6,R3
        MOV.L       ?literal7,R7
        AND         R4,R7
        NOT         R7,R7
        AND         R7,R4
        NOT         R7,R7
        BRA         ?test
        NOP
        .DATA.W     0
?literal1:
        .DATA.L     H'00002000
?literal2:
        .DATA.L     H'F4000000
?literal3:
        .DATA.L     H'1FFFFC00
?literal4:
        .DATA.L     H'00001FFF
?literal5:
        .DATA.L     H'00004000
?literal6:
        .DATA.L     H'00002FE0
?literal7:
        .DATA.L     H'80000000
?entry:
        MOV         R0,R1
        OR          R8,R1
        MOV.L       @R1,R1
        AND         R9,R1
        MOV         R0,R11
        AND         R10,R11
        OR          R11,R1
        CMP/HI      R1,R4
        BT          ?next
        CMP/HI      R5,R1
        BT          ?next
        OR          R7,R1
        OCBWB       @R1
?next:
        TST         R6,R6
        BT          ?step
        CMP/EQ      R0,R3
        BT          ?done
?step:
        ADD         #32,R0
?test:
        CMP/HI      R0,R2
        BT          ?entry
?done:
        MOV.L       @R15+,R8
        MOV.L       @R15+,R9
        MOV.L       @R15+,R10
        MOV.L       @R15+,R11
}

/* clang-format on */

#define SYCACHE_201
#include <shinobi/syCache.c>
