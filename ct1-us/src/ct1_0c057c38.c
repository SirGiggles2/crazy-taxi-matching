/* @unit 0C057C38-0C057D40 -macsave=1 -extra=a=400 -round=zero */
/* Crazy Taxi 1 US 0C057C38-0C057D40: a model drawn as a sprite, turned on three axes */

typedef struct { unsigned short x, y, z; } SVEC;

extern float D_0c0cf830[16];
void nlMatrixMode(int mode);
void nlPushMatrix(float *m);
void nlPopMatrix(int n);
void nlPushUnitMatrix(void);
void nlTranslate(float x, float y, float z);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlScale(float x, float y, float z);
void nlSetScaleFactor(float s);
void nlObjPut(void *obj);

void Model_Put_Sprite3D(int x, int y, void *obj, SVEC ang, float scale)
{
    nlMatrixMode(3);
    nlPushMatrix(D_0c0cf830);
    nlMatrixMode(2);
    nlPushUnitMatrix();
    nlMatrixMode(1);
    nlPushUnitMatrix();
    nlTranslate((x - 320) * 0.001f, (240 - y) * 0.001f, -0.6f);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlRotateAZ(ang.z);
    nlScale(scale, scale, scale);
    nlScale(scale * 0.001f, scale * 0.001f, scale * 0.001f);
    nlSetScaleFactor(scale * 0.001f);
    nlObjPut(obj);
    nlPopMatrix(1);
    nlMatrixMode(2);
    nlPopMatrix(1);
    nlMatrixMode(3);
    nlPopMatrix(1);
    nlMatrixMode(1);
}
