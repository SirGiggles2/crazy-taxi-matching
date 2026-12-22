/* @unit 0C077760-0C0778C4 +abs=_FUN_0c073520=0C0774B0,_US_0c073d20=0C0775B0,_US_0c073de0=0C077670,_US_0c073e40=0C0776D0,_US_0c073ea0=0C077730,_nlCosf=0C074BA0,_nlInnerProduct=0C077AD0,_nlOuterProduct=0C077B10,_nlRotateXSC=0C077460,_nlRotateYSC=0C077610,_nlSinf=0C0751D0,_nlUnitVector=0C077DA0 -align16 */
float nlCosf(float);
float nlSinf(float);
void nlRotateXSC(float, float);
void US_0c073d20(float, float);
void nlRotateYSC(float, float);
void US_0c073de0(float, float);
void US_0c073e40(float, float);
void US_0c073ea0(float, float);
void nlOuterProduct(float *, float *, float *);
float nlUnitVector(float *);
float nlInnerProduct(float *, float *);
void FUN_0c073520(float *, float, float);

void nlRotateRX(float a)
{
    nlRotateXSC(nlSinf(a), nlCosf(a));
}

void US_0c073ef0(float a)
{
    US_0c073d20(nlSinf(a), nlCosf(a));
}

void US_0c073f10(float a)
{
    nlRotateYSC(nlSinf(a), nlCosf(a));
}

void US_0c073f30(float a)
{
    US_0c073de0(nlSinf(a), nlCosf(a));
}

void US_0c073f50(float a)
{
    US_0c073e40(nlSinf(a), nlCosf(a));
}

void US_0c073f70(float a)
{
    US_0c073ea0(nlSinf(a), nlCosf(a));
}

struct vec3 { float x; float y; float z; };

void nlRotateV(float *a, float *b)
{
    struct vec3 v;
    float len;
    float dot;

    nlOuterProduct(a, b, (float *)&v);
    len = nlUnitVector((float *)&v);
    dot = nlInnerProduct(a, b);
    if (len != 0.0f) {
        FUN_0c073520((float *)&v, len, dot);
    } else if (0.0f > dot) {
        v.x = a[1];
        v.y = a[2];
        v.z = a[0];
        FUN_0c073520((float *)&v, 0.0f, -1.0f);
    }
}
