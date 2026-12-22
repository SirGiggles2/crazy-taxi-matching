/* @unit 0C148960-0C148A3C +r13 +sa2sdkflags +inc=sdk_sa2/sdk/include +inc=sdk_sa2/sdk +csym=- +dsym=- +abs=__BSG_BGN=0C1728EC,__BSG_END=0C1728F8,__B_BGN=0C0896AC,__B_END=0C0896B8,__DSGLH_BGN=0C1728C4,__DSG_BGN=0C1728DC,__DSG_END=0C1728E8,__DSG_ROM=0C1728D4,__D_BGN=0C08969C,__D_END=0C0896A8,__D_ROM=0C089694,___0ShinobiVersion=0C172A60,_main=0C02A808,_ovMdlDeleteTbl=0C14AD46,_ovMdlEntryTbl=0C14ACEE */
/* From sdk/shinobi/strt2.c of reshaped's Sonic Adventure 2 decomp (sdk_sa2/ORIGIN.md), changed to Crazy Taxi 1's older
   library: _INIT reads the version text as if it were a pointer to text, and the constructor and destructor
   table functions are not there. */
/* the startup that START_SYS jumps to, and the calls of the constructor
 * and destructor tables */
#include <sg_ov.h>
/* the version text is an array, but _INIT reads its first word as a pointer (0C148960-0C148966) */
#define __0ShinobiVersion version_text_array
#include <sg_sysrt.h>
#undef __0ShinobiVersion
#include <sg_xpt.h>

/* the stack's lowest word, and the word past its top. _INIT fills the stack
 * with STACK_FILL, "SEGA" in memory order */
#define STACK_BOTTOM ((Uint32 *)0x8c00c000)
#define STACK_TOP ((Uint32 *)0x8c00f400)
#define STACK_FILL 0x41474553

extern const volatile char *__0ShinobiVersion;
extern void main(void);

/* the startup exports these names, though no header of the SDK declares
 * them */
/* NOLINTBEGIN(misc-use-internal-linkage) */
char *sygStartBuild = "\nsyStart Ver 1.17 Build:Dec 01 1999 12:17:57\n";
void _INIT(void);
void _INITLIBH(void);
void _FINISHLIBH(void);
void _INITSCT(void);
/* NOLINTEND(misc-use-internal-linkage) */

void _INIT(void)
{
    Uint32 *word;

    *__0ShinobiVersion;
    for (word = STACK_BOTTOM; word < STACK_TOP; word++) {
        *word = STACK_FILL;
    }
    _INITSCT();
    _INITLIBH();
    main();
    _FINISHLIBH();
}

void _INITLIBH(void)
{
    ovMdlEntryTbl(_DSGLH_BGN);
}

void _FINISHLIBH(void)
{
    ovMdlDeleteTbl(_DSGLH_BGN);
}

void _INITSCT(void)
{
    Uint32 *word;
    Uint8 *dst;
    Uint8 *src;

    for (word = _B_BGN; word < _B_END; word++) {
        *word = 0;
    }
    for (dst = _D_BGN, src = _D_ROM; dst < _D_END; dst++, src++) {
        *dst = *src;
    }
    for (dst = _BSG_BGN; dst < _BSG_END; dst++) {
        *dst = 0;
    }
    for (dst = _DSG_BGN, src = _DSG_ROM; dst < _DSG_END; dst++, src++) {
        *dst = *src;
    }
}

