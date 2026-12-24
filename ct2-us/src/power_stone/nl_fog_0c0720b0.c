/* @unit 0C0720B0-0C0721D8 -align16 -macsave=1 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_fog.c, all five functions, with our names; FUN_0c071a20 was added here. Credit: FrescoFlacko. See ORIGIN.md. */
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
extern int kmSetFogVertexColor(PackedColor color);
extern int kmSetFogDensity(u32 density);
extern int kmSetFogTable(float *table);
void thunk_kmSetFogTable_0c071a70(float *table);

/* clear the fog table */
void nlFogTableOff(void)
{
    float table[128];
    int i;

    for (i = 0; i < 128; i++) {
        table[i] = 0.0f;
    }
    thunk_kmSetFogTable_0c071a70(table);
}

/* nlFogTableColor in CT1 */
void FUN_0c0719e0(int argb)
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

/* the same for the fog on vertices */
void FUN_0c071a20(int argb)
{
    PackedColor color;
    int alpha = argb >> 24;
    int red = argb >> 16;
    int green = argb >> 8;

    color.byte.alpha = alpha;
    color.byte.red = red;
    color.byte.green = green;
    color.byte.blue = argb;
    kmSetFogVertexColor(color);
}

/* set the density word */
void FUN_0c071a60(int density)
{
    kmSetFogDensity(density);
}

/* nlFogTableSet in CT1 */
void thunk_kmSetFogTable_0c071a70(float *table)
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
