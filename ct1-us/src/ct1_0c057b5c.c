/* @unit 0C057B5C-0C057C38 -macsave=1 -extra=a=400 -round=zero */
/* Crazy Taxi 1 US 0C057B5C-0C057C38: a model drawn as a sprite, second form */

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
void nlObjPut(void *obj);

void Model_Put_Sprite2(int x, int y, void *obj, SVEC ang, float scale)
{
    nlMatrixMode(3);
    nlPushMatrix(D_0c0cf830);
    nlMatrixMode(2);
    nlPushUnitMatrix();
    nlMatrixMode(1);
    nlPushUnitMatrix();
    nlTranslate(x - 320, 240 - y, 10.0f);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlRotateAZ(ang.z);
    nlScale(scale, scale, 1.0f);
    nlObjPut(obj);
    nlPopMatrix(1);
    nlMatrixMode(2);
    nlPopMatrix(1);
    nlMatrixMode(3);
    nlPopMatrix(1);
    nlMatrixMode(1);
}
