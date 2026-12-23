/* @unit 0C0427AC-0C0428F0 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0427AC-0C0428F0: debug index stepping and the steering angle to a target
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int i0; int push; } PAD;
typedef struct {
    int i0[35];
    VEC pos;                        /* 8C */
    int i98[3];
    short ax, ay, az, aa;           /* A4 */
    int iac[5];
    int steer;                      /* C0 */
    int ic4[7];
    VEC target;                     /* E0 */
} CAR;
extern PAD D_0c1ebfa0[];
void nlPushUnitMatrix(void);
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlRotateAZ(int a);
void nlSubVector(VEC *a, VEC *b);
void nlCalcVector(VEC *in, VEC *out);
void nlPopMatrix(int n);
int nlArcTan2(float x, float z);

int padStepIndex(int n)
{
    n += ((D_0c1ebfa0[0].push & 32) != 0) - ((D_0c1ebfa0[0].push & 16) != 0);
    if (n < 0) {
        n = 21;
    } else if ((unsigned int)n >= 22) {
        n = 0;
    }
    return n;
}

int getSteering(CAR *car, int *angle)
{
    VEC v;
    int a;

    nlPushUnitMatrix();
    nlRotateAZ(-(unsigned short)car->az);
    nlRotateAX(-(unsigned short)car->ax);
    nlRotateAY(-(unsigned short)car->ay);
    v = car->target;
    nlSubVector(&v, &car->pos);
    nlCalcVector(&v, &v);
    nlPopMatrix(1);
    *angle = (short)nlArcTan2(v.x, v.z);
    a = (int)((float)*angle * 0.6f);
    if (a < -5120) {
        a = -5120;
    } else if (a > 5120) {
        a = 5120;
    }
    a = (int)((float)(a - car->steer) * 0.4f);
    if (a < -64) {
        a = -64;
    } else if (a > 64) {
        a = 64;
    }
    return a;
}
