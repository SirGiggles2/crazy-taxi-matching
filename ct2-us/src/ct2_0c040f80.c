/* @unit 0C040F80-0C0410A0 +res00 -macsave=1 -round=zero +r01 +abs=_D_0c0bf114=0C0BF114 */
/* Crazy Taxi 2 US 0C040F80-0C0410A0: move a car along the circle its front wheels make
 * Based on ct1-us/src/ct1_0c0428f0.c; changed: kind is an int, the table has no size, getYXZrot runs only while steering.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

/* names the other files of this repo use for these */
#define nlPushUnitMatrix FUN_0c073360
#define nlTranslate FUN_0c073a30
#define getYXZrot FUN_0c046814
#define nlCalcVector FUN_0c072290
#define carSteering FUN_0c041178

typedef struct { float x, y, z; } VEC;
typedef struct { float base; int i4[41]; } SPEC;       /* 168 bytes for each car kind */
typedef struct {
    int i0[30];
    int kind;                       /* 78 */
    short s7c[14];
    VEC move;                       /* 98 */
    short ax, ay, az, aa;           /* A4 */
    int iac[5];
    int steer;                      /* C0 */
    float speed;                    /* C4 */
    int ic8;
    float back;                     /* CC */
} CAR;
extern SPEC D_0c0bf114[];
void nlPushUnitMatrix(void);
void nlPopMatrix(int n);
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlRotateAZ(int a);
void nlTranslate(float x, float y, float z);
float nlTan(int a);
int nlArcTan2(float x, float z);
void getYXZrot(short *ang);
void nlCalcVector(VEC *in, VEC *out);
void nlAddVector(VEC *a, VEC *b);

void carSteering(CAR *car)
{
    VEC v;
    float base, r, s;
    int a;

    nlPushUnitMatrix();
    nlRotateAY((unsigned short)car->ay);
    nlRotateAX((unsigned short)car->ax);
    nlRotateAZ((unsigned short)car->az);
    if (car->steer != 0) {
        base = D_0c0bf114[car->kind].base;
        nlTranslate(0.0f, 0.0f, -base);
        r = base / nlTan(car->steer);
        s = _builtin_sqrtf(r * r + car->back * car->back);
        s = 1.0f / s;
        a = nlArcTan2(car->back * s, _builtin_fabsf(r) * s);
        if (0.0f > r) a = -a;
        nlRotateAY(a);
        nlTranslate(0.0f, 0.0f, base);
        getYXZrot(&car->ax);
    }
    v.x = v.y = 0.0f;
    v.z = car->speed;
    nlCalcVector(&v, &v);
    nlPopMatrix(1);
    nlAddVector(&car->move, &v);
}
