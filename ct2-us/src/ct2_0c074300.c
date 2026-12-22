/* @unit 0C074300-0C074340 */
extern int *g_0c2b29c0;
extern int g_0c2b29c4;
extern int g_0c2b317c;
extern int g_0c2b3184;
extern int g_0c2af364;
extern int g_0c14a7b8;
extern char g_0c2b3390[];
extern float g_0c14a910;
extern float g_0c2b316c;
extern void (*g_0c14a9a8[])(int);
extern float g_0c2b76cc[2];
extern float g_0c2b76d4[2];
extern char g_0c0d68d9[];
extern int g_0c2b783c[];
extern char g_0c14aadc[];
extern char *g_0c2b7bd8;
extern int nlPushMatrix(void *m);
extern void nlUnitMatrix();
extern void nlPopMatrix(int n);
extern float nlFloor(float x);
extern float nlLog(float x);
extern float FUN_0c073c60(float *v); /* US 0C074360 (nlScalor) */
extern void nlCalcPoint(int a, int b);
extern void nlstripSetVertexContext(void *ctx);
extern void nldispstripSub(int a, int b, int c);
extern void kmRender();
extern void kmFlipFrameBuffer();
extern void kmSetFogDensity(int w);
float nlScaleUnitVector(float *dst, float *src, float s);

float nlScaleUnitVector(float *dst, float *src, float s)
{
    float l = FUN_0c073c60(src);
    float k = s / l;

    dst[0] = src[0] * k;
    dst[1] = src[1] * k;
    dst[2] = src[2] * k;
    return l;
}
