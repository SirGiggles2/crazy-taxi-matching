/* @unit 0C080CA0-0C080D78 +r32 -align16 +abs=_g_nl_material_pcw_bits=0C2B4DF8 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_material_bits.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* Shared PVR polygon state: the two words the draw routines merge into each
   global parameter (TSP/ISP mode bits). Each setter replaces one field. */
typedef struct {
    unsigned int mode;
    unsigned int attributes;
} PolygonState;

extern PolygonState g_nl_material_pcw_bits;

void nlSetGP_TileClip(int value)
{
    g_nl_material_pcw_bits.mode &= 0xfffcffff;
    g_nl_material_pcw_bits.mode |= value << 16;
}

void nlSetGP_VolumeMode(int value)
{
    g_nl_material_pcw_bits.mode &= 0xffffff3f;
    g_nl_material_pcw_bits.mode |= value << 6;
}

void nlSetGP_FogControl(int value)
{
    g_nl_material_pcw_bits.attributes &= 0xff3fffff;
    g_nl_material_pcw_bits.attributes |= value << 22;
}

void nlSetGP_ColorClamp(int value)
{
    g_nl_material_pcw_bits.attributes &= 0xffdfffff;
    g_nl_material_pcw_bits.attributes |= value << 21;
}

void nlSetGP_MipMapAdjust(int value)
{
    g_nl_material_pcw_bits.attributes &= 0xfffff0ff;
    g_nl_material_pcw_bits.attributes |= value << 8;
}

void nlSetGP_CullingReverse(int enable)
{
    if (enable == 0) {
        g_nl_material_pcw_bits.mode &= 0x7fffffff;
    } else {
        g_nl_material_pcw_bits.mode |= 0x80000000;
    }
}
