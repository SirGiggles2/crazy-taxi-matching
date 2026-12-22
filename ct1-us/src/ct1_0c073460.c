/* @unit 0C073460-0C0734E0 +abs=_gPaletteDirty=0C2B5060,_gPaletteData=0C2B50E0,_kmSetPaletteData=0C148BE0,_gPaletteMode=0C2B5061,_gPaletteModeTable=0C0D50D8,_kmSetPaletteMode=0C148BC0,_g_0c14a644=0C148440 -align16 */
/* Palette upload and mode, part of the Naomi library layer (built with -align16). */

extern unsigned char gPaletteDirty;
extern unsigned char gPaletteMode;
extern int gPaletteData[];
extern int gPaletteModeTable[];
extern int g_0c14a644;
void kmSetPaletteData(void *data);
void kmSetPaletteMode(int mode);

void paletteUpload(void)
{
    if (gPaletteDirty == 0)
        return;
    gPaletteDirty = 0;
    kmSetPaletteData(gPaletteData);
}

void paletteSetMode(int mode)
{
    gPaletteMode = mode;
    kmSetPaletteMode(gPaletteModeTable[mode]);
}

void nlPaletteDirectMode(int value)
{
    g_0c14a644 = value;
}
