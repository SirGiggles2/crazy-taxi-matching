/* @unit 0C073ED0-0C074034 -align16 +res00 +abs=_US_0c073d20=0C073D20,_US_0c073de0=0C073DE0,_US_0c073e40=0C073E40,_US_0c073ea0=0C073EA0 */
float FUN_0c070a60(float);
float nlSinf(float);
void nlRotateXSC(float, float);
void US_0c073d20(float, float);
void nlRotateYSC(float, float);
void US_0c073de0(float, float);
void US_0c073e40(float, float);
void US_0c073ea0(float, float);
void nlOuterProduct(float *, float *, float *);
float FUN_0c073e10(float *);
float FUN_0c073b40(float *, float *);
void FUN_0c073520(float *, float, float);

void FUN_0c0737d0(float a)
{
    nlRotateXSC(nlSinf(a), FUN_0c070a60(a));
}

void US_0c073ef0(float a)
{
    US_0c073d20(nlSinf(a), FUN_0c070a60(a));
}

void US_0c073f10(float a)
{
    nlRotateYSC(nlSinf(a), FUN_0c070a60(a));
}

void US_0c073f30(float a)
{
    US_0c073de0(nlSinf(a), FUN_0c070a60(a));
}

void US_0c073f50(float a)
{
    US_0c073e40(nlSinf(a), FUN_0c070a60(a));
}

void US_0c073f70(float a)
{
    US_0c073ea0(nlSinf(a), FUN_0c070a60(a));
}

struct vec3 { float x; float y; float z; };

void nlRotateV(float *a, float *b)
{
    struct vec3 v;
    float len;
    float dot;

    nlOuterProduct(a, b, (float *)&v);
    len = FUN_0c073e10((float *)&v);
    dot = FUN_0c073b40(a, b);
    if (len != 0.0f) {
        FUN_0c073520((float *)&v, len, dot);
    } else if (0.0f > dot) {
        v.x = a[1];
        v.y = a[2];
        v.z = a[0];
        FUN_0c073520((float *)&v, 0.0f, -1.0f);
    }
}
