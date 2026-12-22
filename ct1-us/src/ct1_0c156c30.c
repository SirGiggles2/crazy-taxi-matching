/* @unit 0C156C30-0C156C94 +r13 +sa2kamuiflags +abs=_kmSetBorderColor=0C148C96 +inc=sdk_sa2/sdk/include */
/* Adapted from reshaped, Sonic Adventure 2 sdk/ninja/kmcalbac_kamui_lib.c.
 * CT1 keeps the end-of-YUV callback outside both units. */
/* Kamui's interrupt callbacks and their defaults, the horizontal blank
 * interrupt's line, and the scan line on display */
#include <kamui.h>
#include <kamui_internal.h>
#include <machine.h>
#include <sg_xpt.h>

/* a scan line, in KMI_SYNC_STATUS's low bits and in KMI_HBLANK_INTERRUPT's */
#define SCANLINE_MASK 0x03ff
/* KMI_HBLANK_INTERRUPT's other field, the start of the horizontal blank */
#define HBLANK_START 0x03ff0000
/* the bit of KMI_SYNC_STATUS that kmGetCurrentScanline takes for the second
 * field */
#define FIELD_TWO 0x40000
/* sync_load's lines a field, from bit 16, or from bit 17 for two fields */
#define LOAD_LINES_SHIFT 16
/* the PAL extension callback's default choice of pal_lines */
#define DEFAULT_PAL_SELECTION 1
/* the border's colors for kmiFatalErrorEntry's codes */
#define BLUE 0xff0000ff
#define RED 0xffff0000
#define GREEN 0xff00ff00
#define MAGENTA 0xffff00ff

/* names Kamui exports that no header declares */
/* NOLINTBEGIN(misc-use-internal-linkage) */
void kmiRegisterCallback(volatile struct kmi_device_extension *device,
                         KMINT32 slot, PKMCALLBACKFUNC callback,
                         void *argument);
KMSTATUS kmSetHSyncLine(KMINT32 line);
KMSTATUS kmGetCurrentScanline(KMINT32 *line);
KMSTATUS kmSetTexOverflowCallback(PKMCALLBACKFUNC callback, void *argument);
KMSTATUS kmSetStripOverRunCallback(PKMCALLBACKFUNC callback, void *argument);
KMSTATUS kmSetEndOfYUVCallback(PKMCALLBACKFUNC callback, void *argument);
/* NOLINTEND(misc-use-internal-linkage) */

void default_wait_vsync(void *argument)
{
}

void default_fatal_error(void *code)
{
    KMPACKEDARGB color;

#ifdef NONMATCHING
    color.dwPacked = 0xff000000; /* black, for a code the switch lacks */
#endif
    switch ((KMDWORD)code) {
    case KMI_FATAL_DMA_QUEUE_FULL:
        color.dwPacked = BLUE;
        break;
    case KMI_FATAL_LIST_OVERFLOW:
        color.dwPacked = RED;
        break;
    case KMI_FATAL_BANK_OVERFLOW:
        color.dwPacked = GREEN;
        break;
    case KMI_FATAL_FLIP_TIMEOUT:
        color.dwPacked = MAGENTA;
        break;
    }
    /* @bug uninitialized: a code other than the four sets no color, and
     * kmSetBorderColor gets color's stack word unwritten (in SA2, the branch at
     * 0x8c12bf6a, the load at 0x8c12bf86) */
    kmSetBorderColor(color);
    for (;;) {
    }
}

void default_pal_extension(void *argument)
{
    ((PKMPALEXTINFO)argument)->nPALExtMode = DEFAULT_PAL_SELECTION;
}
