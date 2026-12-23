/* @unit 0C15661E-0C15662E +r13 +sa2kamuiflags +inc=sdk_sa2/sdk/include +inc=sdk_sa2/sdk */
/* C portion of reshaped's Sonic Adventure 2 sdk/ninja/kmcopy_kamui_lib.c. */
#include <kamui.h>
#include "ninja/copy_elements.h"

void kmiMemCopy4(void *dst, const void *src, KMDWORD size)
{
    size >>= 2;
    COPY_ELEMENTS(KMDWORD, dst, src, size);
}
