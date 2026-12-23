/* @unit 0C0296FC-0C0298A0 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0296FC-0C0298A0: start up the drawing library: screen, matrices, textures, sprites, palettes
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int D_0c1bf7b8[], D_0c1bfbf8[], D_0c1e312c[], D_0c1eba64[];
extern int D_0c1ebf40, D_0c1ebf48;
extern char D_0c08a218[], D_0c08a234[];
void nlSysMetricsInit(void);
void nlInitMatrix(void *buf, int n);
void nlSysUseLatency2V(void);
void nlSysSetDirectListTypeLatency2V(int type);
void nlSysSetTextureSize(int size);
void nlSysSetVertexBufferBaseAddress(int adr);
void nlCreateVertexBuffer(int a, int b, int c, int d);
void nlInitPrint(void);
void nlPrnIndentOn(void);
void setBorderColor(int color);
void nlSetFontSize(int w, int h);
void nlLocate(int x, int y);
void nlPrintf(char *s, ...);
void frameFlip(void);
void nlMatrixMode(int mode);
void nlUnitMatrix(void);
void nlPerspective(int ang, float aspect, float near_z, float far_z);
void nlInitCommonTexture(void *buf, int a, int b);
void nlInitSprite(void *buf, int a, int b);
void nlInitPalette(void *buf, int n);
void paletteSetMode(int mode);
void nlPaletteDirectMode(int on);
void nlObjPutInit(void);
void nlObjPutSetFadeColor(float r, float g, float b);
void InitRenderTexture1st(void);

void InitNaolib(void)
{
    nlSysMetricsInit();
    nlInitMatrix(D_0c1bf7b8, 16);
    nlSysUseLatency2V();
    nlSysSetDirectListTypeLatency2V(0);
    nlSysSetTextureSize(0x14a800);
    nlSysSetVertexBufferBaseAddress(0xcea0000);
    nlCreateVertexBuffer(0, 0x6000, 0x4c000, 0x6000);
    nlInitPrint();
    nlPrnIndentOn();
    setBorderColor(0);
    D_0c1ebf40 = 1;
    nlSetFontSize(16, 16);
    nlLocate(10, 12);
    if (D_0c1ebf48 == 1) nlPrintf(D_0c08a218);
    else nlPrintf(D_0c08a234);
    frameFlip();
    frameFlip();
    nlSetFontSize(8, 8);
    nlMatrixMode(3);
    nlUnitMatrix();
    nlPerspective(0x1d28, 4.0f / 3.0f, 0.3f, 300.0f);
    nlMatrixMode(1);
    nlInitCommonTexture(D_0c1bfbf8, 2000, 3000);
    nlInitSprite(D_0c1e312c, 1000, 1500);
    nlInitPalette(D_0c1eba64, 64);
    paletteSetMode(2);
    nlPaletteDirectMode(1);
    nlObjPutInit();
    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
    InitRenderTexture1st();
}
