/* @unit 0C026768-0C02693C @data 0C08A1B8-0C08A1C4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C026768-0C02693C: set up the camera behind a car
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { short x, y, z; } ANG;
typedef struct { int i0[30]; VEC pos; ANG ang; char c8a[818]; } CAR;     /* 3BC bytes */
typedef struct { short x, y, z; } SWING;
extern CAR D_0c176e4c[4];
extern int D_0c177628, D_0c1775e0, D_0c0e3814;
extern float D_0c177624;
extern VEC D_0c1775c0;              /* camera position */
extern ANG D_0c1775d8;              /* camera angle */
extern ANG D_0c17762c, D_0c08a49c;
extern float D_0c177634, D_0c1776d8;
extern short D_0c1776dc;
extern int D_0c1776e0, D_0c1776e4, D_0c177638;
extern float D_0c0e37f4, D_0c0e3804;
extern VEC *D_0c0e37f8;
extern ANG *D_0c0e37fc;
extern int D_0c0e3800;
extern struct { float now, limit, speed; } D_0c17763c;
extern SWING D_0c177648;
typedef struct { VEC pos, speed, old; } HOMING;
extern HOMING D_0c177650;           /* homing point, speed, last */
extern float D_0c095b68[];
extern float D_0c1775e4[];          /* view matrix */
void camSnapToCar(int no);
void InitHomingVector(HOMING *homing, float *from);
void nlPushUnitMatrix(void);
void nlTranslateV(VEC *v);
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlRotateAZ(int a);
void nlCalcPoint(VEC *in, VEC *out);
void nlInvertMatrix(float *m);
void nlGetMatrix(float *m);
void nlPopMatrix(int n);

void initCamera(int no)
{
    CAR *car = &D_0c176e4c[no];
    VEC front = { 0.0f, 5.0f, 0.0f };

    D_0c177628 = 7;
    D_0c177624 = 60.0f;
    D_0c1775e0 = 0;
    D_0c0e3814 = 1;
    D_0c1775c0 = car->pos;
    D_0c1775d8 = car->ang;
    D_0c17762c = D_0c08a49c;
    D_0c177634 = 0.0f;
    D_0c1776d8 = 0.0f;
    D_0c1776dc = car->ang.y;
    D_0c1776e0 = 0;
    D_0c1776e4 = 0;
    D_0c0e37f4 = 4.0f / 3.0f;
    D_0c177638 = 1;
    D_0c0e3804 = 60.0f;
    D_0c0e37f8 = &car->pos;
    D_0c0e37fc = &car->ang;
    D_0c0e3800 = 0;
    D_0c17763c.now = 0.0f;
    D_0c17763c.limit = 5.0f;
    D_0c17763c.speed = 0.0f;
    D_0c177648.x = 0;
    D_0c177648.y = 0;
    D_0c177648.z = 0;
    camSnapToCar(no);
    InitHomingVector(&D_0c177650, D_0c095b68);
    nlPushUnitMatrix();
    nlTranslateV(&D_0c1775c0);
    nlRotateAY((unsigned short)D_0c1775d8.y);
    nlRotateAX((unsigned short)D_0c1775d8.x);
    nlRotateAZ((unsigned short)D_0c1775d8.z);
    nlCalcPoint(&front, &D_0c177650.pos);
    nlInvertMatrix(0);
    nlGetMatrix(D_0c1775e4);
    nlPopMatrix(1);
    D_0c177650.old = D_0c177650.pos;
}
