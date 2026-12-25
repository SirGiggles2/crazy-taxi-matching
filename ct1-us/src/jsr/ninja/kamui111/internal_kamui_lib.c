/* @unit 0C156160-0C1565E8 +r13 +jsrkamuiflags +asmfunc=kmiInitializeDriver,thunk_kmiWriteRegister +csym=0C1739C4 +dsym=0C175FE8 +abs=_driver_notice=0C175D78 +bsym=0C2E7B1C +inc=sdk_jsr/sdk/sofdec +inc=sdk_jsr/sdk/shinobi +inc=sdk_jsr/sdk +inc=sdk_jsr/sdk/include */
/* reshaped Jet Set Radio, see sdk_jsr/ORIGIN.md. */
#define CT1_KAMUI
#define kmiVerifyWriteRegister thunk_kmiWriteRegister   /* its name in functions.txt and in the benchmark */
#include "ninja/kamui111/internal_kamui_lib.c"
