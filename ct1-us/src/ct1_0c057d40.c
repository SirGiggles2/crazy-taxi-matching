/* @unit 0C057D40-0C057E24 -macsave=1 -extra=a=400 -round=zero */
/* Crazy Taxi 1 US 0C057D40-0C057E24: a character drawn as a sprite */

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
void humanDraw(void *model, int motion, int frame, int flag);

void Put_Motion2D(int x, int y, float scale, void *model, int motion, SVEC ang, int frame)
{
    nlMatrixMode(3);
    nlPushMatrix(D_0c0cf830);
    nlMatrixMode(2);
    nlPushUnitMatrix();
    nlMatrixMode(1);
    nlPushUnitMatrix();
    nlTranslate(x - 320, 240 - y, -0.3f);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlRotateAZ(ang.z);
    nlScale(scale, scale, scale);
    humanDraw(model, motion, frame, 0);
    nlPopMatrix(1);
    nlMatrixMode(2);
    nlPopMatrix(1);
    nlMatrixMode(3);
    nlPopMatrix(1);
    nlMatrixMode(1);
}
