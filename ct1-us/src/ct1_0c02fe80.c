/* @unit 0C02FE80-0C03007C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02FE80-0C03007C: light direction, ambience and fade colours. */
/* First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;

extern int D_0c0e93a0, D_0c0e93a4;                      /* light angles */
extern VEC D_0c26bee0;                                  /* light direction */
extern float D_0c0e93a8;                                /* ambience */
extern float D_0c0e93ac, D_0c0e93b0, D_0c0e93b4;        /* fade colour, base */
extern float D_0c0e93b8, D_0c0e93bc, D_0c0e93c0;        /* fade colour, offset */
float nlFastSin(int ang);
float nlFastCos(int ang);
void nlObjPutSetLightDirectionV(VEC *v);
void nlObjPutSetGlobalAmbience(float a);
void nlObjPutSetFadeColorBase(float r, float g, float b);
void nlObjPutSetFadeColorOffset(float r, float g, float b);

void SetLight(int a, int b)
{
    D_0c0e93a0 = a;
    D_0c0e93a4 = b;
    D_0c26bee0.x = nlFastCos(a) * nlFastSin(b);
    D_0c26bee0.y = nlFastSin(a);
    D_0c26bee0.z = nlFastCos(a) * nlFastCos(b);
    nlObjPutSetLightDirectionV(&D_0c26bee0);
}

void GetLightVector(VEC *v)
{
    *v = D_0c26bee0;
}

void SetLightAmbience(float a)
{
    D_0c0e93a8 = a;
    nlObjPutSetGlobalAmbience(a);
}

float GetLightAmbience(void)
{
    return D_0c0e93a8;
}

void ResetLight(void)
{
    nlObjPutSetLightDirectionV(&D_0c26bee0);
    nlObjPutSetGlobalAmbience(D_0c0e93a8);
}

void SetFadeColorBase(float r, float g, float b)
{
    D_0c0e93ac = r;
    D_0c0e93b0 = g;
    D_0c0e93b4 = b;
}

void SetFadeColorOffset(float r, float g, float b)
{
    D_0c0e93b8 = r;
    D_0c0e93bc = g;
    D_0c0e93c0 = b;
}

void SetFadeColorMulti(float r, float g, float b)
{
    nlObjPutSetFadeColorBase(D_0c0e93ac * r, D_0c0e93b0 * g, D_0c0e93b4 * b);
    nlObjPutSetFadeColorOffset(D_0c0e93b8 * r, D_0c0e93bc * g, D_0c0e93c0 * b);
}

void SetFadeColorBaseMulti(float r, float g, float b)
{
    nlObjPutSetFadeColorBase(D_0c0e93ac * r, D_0c0e93b0 * g, D_0c0e93b4 * b);
}

void SetFadeColorOffsetMulti(float r, float g, float b)
{
    nlObjPutSetFadeColorOffset(D_0c0e93b8 * r, D_0c0e93bc * g, D_0c0e93c0 * b);
}

void ResetFadeColor(void)
{
    nlObjPutSetFadeColorBase(D_0c0e93ac, D_0c0e93b0, D_0c0e93b4);
    nlObjPutSetFadeColorOffset(D_0c0e93b8, D_0c0e93bc, D_0c0e93c0);
}

void LightEffect(int on)
{
    if (on) {
        SetFadeColorBase(0.5f, 0.6f, 1.0f);
        SetFadeColorOffset(0.3f, 0.4f, 0.5f);
    } else {
        SetFadeColorBase(1.0f, 1.0f, 1.0f);
        SetFadeColorOffset(1.0f, 1.0f, 1.0f);
    }
    ResetFadeColor();
}
