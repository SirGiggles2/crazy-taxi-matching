/* @unit 0C038388-0C038610 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C038388-0C038610: set up the shadow models and draw an object that casts one
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct {
    int flag;
    int width, i8, height, i10;     /* 04 */
    float depth;                    /* 14 */
} SHADOW;
extern SHADOW D_0c2840f4;
extern char D_0c273650[];           /* work buffer */
extern VEC D_0c284118;              /* light */
extern VEC D_0c28410c;              /* light, seen from the camera */
extern void *D_0c0ed5a4[];
void nlMvSetWorkBuffer(void *buffer, SHADOW *s);
void GetLightVector(VEC *v);
void ChangeObjGroup(int no, void (*func)(void *model));
void nlMvSetShadowObjPutPol(void *model);
void nlMvNotShadowObjPutPol(void *model);
void nlObjPutSetVtxColorMode(int mode);
void nlPushUnitMatrix(void);
void nlMultiViewMatrix(void);
void nlCalcVector(VEC *in, VEC *out);
void nlGetPushedMatrix(int n);
void nlMvObjPut(void *model, SHADOW *s);
void nlPopMatrix(int n);
#define MODEL(address) ((void *)(address))

void InitMV(void)
{
    D_0c2840f4.width = 480;
    D_0c2840f4.i8 = 1060;
    D_0c2840f4.height = 640;
    D_0c2840f4.i10 = 80;
    D_0c2840f4.flag &= ~1;
    D_0c2840f4.depth = 100.0f;
    nlMvSetWorkBuffer(D_0c273650, &D_0c2840f4);
    GetLightVector(&D_0c284118);
    ChangeObjGroup(5, nlMvSetShadowObjPutPol);
    ChangeObjGroup(3, nlMvSetShadowObjPutPol);
    nlMvSetShadowObjPutPol(MODEL(0x0C3938E8));
    nlMvSetShadowObjPutPol(MODEL(0x0C3A60D0));
    nlMvSetShadowObjPutPol(MODEL(0x0C3B1220));
    nlMvSetShadowObjPutPol(MODEL(0x0C3C0CE8));
    nlMvSetShadowObjPutPol(MODEL(0x0C3D32E0));
    nlMvSetShadowObjPutPol(MODEL(0x0C3DE628));
    nlMvSetShadowObjPutPol(MODEL(0x0C3E1568));
    nlMvSetShadowObjPutPol(MODEL(0x0C3F3FE0));
    nlMvSetShadowObjPutPol(MODEL(0x0C3FD880));
    nlMvSetShadowObjPutPol(MODEL(0x0C3FF3C0));
    nlMvSetShadowObjPutPol(MODEL(0x0C414120));
    nlMvSetShadowObjPutPol(MODEL(0x0C421D18));
    nlMvSetShadowObjPutPol(MODEL(0x0C3B7C10));
    nlMvSetShadowObjPutPol(MODEL(0x0C3C05A8));
    nlMvSetShadowObjPutPol(MODEL(0x0C3C07C8));
    nlMvNotShadowObjPutPol(MODEL(0x0C3A15F0));
    nlMvNotShadowObjPutPol(MODEL(0x0C3A2540));
    nlMvNotShadowObjPutPol(MODEL(0x0C3A34F0));
    nlMvNotShadowObjPutPol(MODEL(0x0C3A4440));
    nlMvNotShadowObjPutPol(MODEL(0x0C3A53F0));
    nlMvNotShadowObjPutPol(MODEL(0x0C3A5A30));
    nlMvNotShadowObjPutPol(MODEL(0x0C3B0240));
    nlMvNotShadowObjPutPol(MODEL(0x0C3B0880));
    nlMvNotShadowObjPutPol(MODEL(0x0C3EFA70));
    nlMvNotShadowObjPutPol(MODEL(0x0C3F08E8));
    nlMvNotShadowObjPutPol(MODEL(0x0C3F17C0));
    nlMvNotShadowObjPutPol(MODEL(0x0C3F2638));
    nlMvNotShadowObjPutPol(MODEL(0x0C3F3510));
    nlMvNotShadowObjPutPol(MODEL(0x0C3F3A78));
    nlMvNotShadowObjPutPol(MODEL(0x0C3FCAB0));
    nlMvNotShadowObjPutPol(MODEL(0x0C3FD018));
    nlMvNotShadowObjPutPol(MODEL(0x0C40FB50));
    nlMvNotShadowObjPutPol(MODEL(0x0C4109C8));
    nlMvNotShadowObjPutPol(MODEL(0x0C4118A0));
    nlMvNotShadowObjPutPol(MODEL(0x0C412718));
    nlMvNotShadowObjPutPol(MODEL(0x0C4135F0));
    nlMvNotShadowObjPutPol(MODEL(0x0C413B58));
    nlMvNotShadowObjPutPol(MODEL(0x0C420EE8));
    nlMvNotShadowObjPutPol(MODEL(0x0C421450));
    nlMvNotShadowObjPutPol(MODEL(0x0C3BD538));
    nlMvNotShadowObjPutPol(MODEL(0x0C3BE3B0));
    nlObjPutSetVtxColorMode(1);
}

void PutMVObj(int no)
{
    nlPushUnitMatrix();
    nlMultiViewMatrix();
    nlCalcVector(&D_0c284118, &D_0c28410c);
    nlGetPushedMatrix(0);
    nlMultiViewMatrix();
    nlMvObjPut(D_0c0ed5a4[no], &D_0c2840f4);
    nlPopMatrix(1);
}
