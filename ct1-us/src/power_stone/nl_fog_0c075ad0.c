/* @unit 0C075AD0-0C075BB4 +r01 +jsrflags -division=cpu -round=nearest -pic=0 -optimize=1 -size -string=const -align16 -macsave=1 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_fog.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* NAOMI nl fog settings, passed on to Kamui */
typedef unsigned char u8;
typedef unsigned int u32;

typedef union {
    u32 word;
    struct {
        u8 blue, green, red, alpha;
    } byte;
} PackedColor;

extern int kmSetFogTableColor(PackedColor color);
extern int kmSetFogDensity(u32 density);
extern int kmSetFogTable(float *table);
void nlFogTableSet(float *table);

/* clear the fog table */
void nlFogTableOff(void)
{
    float table[128];
    int i;

    for (i = 0; i < 128; i++) {
        table[i] = 0.0f;
    }
    nlFogTableSet(table);
}

void nlFogTableColor(int argb)
{
    PackedColor color;
    int alpha = argb >> 24;
    int red = argb >> 16;
    int green = argb >> 8;

    color.byte.alpha = alpha;
    color.byte.red = red;
    color.byte.green = green;
    color.byte.blue = argb;
    kmSetFogTableColor(color);
}

void njSetRenderWidth(int density)
{
    kmSetFogDensity(density);
}

void nlFogTableSet(float *table)
{
    kmSetFogTable(table);
}

/* set the density from a float: an 8-bit mantissa and an exponent byte */
int nlFogDensityF(float density)
{
    int word = *(int *)&density;
    int exponent = (word >> 23) - 127;
    int mantissa = ((word >> 16) | 0x80) & 0xff;

    if (exponent < 0) {
        exponent = -exponent;
        mantissa >>= exponent;
        exponent = 0;
    }
    mantissa <<= 8;
    exponent = (u8)exponent;
    word = mantissa;
    word |= exponent;
    kmSetFogDensity(word);
    return word;
}
