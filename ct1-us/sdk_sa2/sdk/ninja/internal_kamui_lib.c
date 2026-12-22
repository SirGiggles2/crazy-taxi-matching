/* Two CT1 functions adapted from reshaped Sonic Adventure 2. */
#include <kamui.h>
#include <kamui_buffer.h>
#include <kamui_internal.h>
#include <kamui_texture.h>
#include <string.h>

#define PASSES_PER_SECOND 2000.0F

void kmiWaitAccurate(KMFLOAT seconds)
{
    volatile KMDWORD tick;
    for (tick = 0; tick < (KMDWORD)(KMINT32)(seconds * PASSES_PER_SECOND);
         tick++) {
    }
}

void kmiFatalErrorEntry(KMDWORD code)
{
    kmiDeviceExtension.callback[FATAL_ERROR_CALLBACK].function((void *)code);
}
