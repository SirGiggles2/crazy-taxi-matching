/* @unit 0C0412E0-0C04146C -macsave=1 +r01 +abs=_D_0c0c1720=0C0C1720,_D_0c0c1734=0C0C1734 */
/* Crazy Taxi 2 US 0C0412E0-0C04146C: find the ground under a car and bounce off it
 * Based on ct1-us/src/ct1_0c042c54.c; changed: carColliReflection uses a constant up vector.
 * First draft of the CT1 file from consolesplayingconsoles/crazy-taxi-decomp (European release). */

/* names the other files of this repo use for these */
#define nlPushUnitMatrix FUN_0c073360
#define nlSetTranslate FUN_0c0739a0
#define nlCalcPoint FUN_0c072230
#define GetCollision2D FUN_0c029b12
#define nlCalcVector FUN_0c072290
#define carColliReflection FUN_0c0415ba

typedef struct { float x, y, z; } VEC;
typedef struct {
    int i0[3];
    VEC normal;                     /* 0C */
    float height;                   /* 18 */
    int no;                         /* 1C */
} HIT;
typedef struct {
    int i0[35];
    VEC pos;                        /* 8C */
    VEC move;                       /* 98 */
    short ax, ay, az, aa;           /* A4 */
    int iac[16];
    VEC normal;                     /* EC */
    int if8[3];
    float height;                   /* 104 */
} CAR;
extern VEC D_0c0c1720;
extern VEC D_0c0c1734;             /* straight up */
void nlPushUnitMatrix(void);
void nlPopMatrix(int n);
void nlUnitMatrix(void);
void nlSetTranslate(VEC *v);
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlRotateAZ(int a);
void nlRotateV(VEC *a, VEC *b);
void nlCalcPoint(VEC *in, VEC *out);
void nlCalcVector(VEC *in, VEC *out);
void nlGetAverageVector(VEC *a, VEC *b, float fa, float fb, VEC *out);
HIT *GetCollision2D(VEC *p, float r);

void carMultiCollision(CAR *car, float len)
{
    VEC back, front;
    HIT *hit;

    nlPushUnitMatrix();
    nlSetTranslate(&car->pos);
    nlRotateAY((unsigned short)car->ay);
    nlRotateAX((unsigned short)car->ax);
    nlRotateAZ((unsigned short)car->az);
    back = front = D_0c0c1720;
    back.z = -len;
    front.z = len;
    nlCalcPoint(&back, &back);
    nlCalcPoint(&front, &front);
    nlPopMatrix(1);
    hit = GetCollision2D(&back, 10.0f);
    if (hit->no != -1) {
        car->normal = hit->normal;
        car->height = hit->height;
    }
    hit = GetCollision2D(&front, 10.0f);
    if (hit->no != -1) {
        nlGetAverageVector(&car->normal, &hit->normal, 0.5f, 0.5f, &car->normal);
        car->height = (hit->height + car->height) * 0.5f;
    }
}

void carColliReflection(CAR *car)
{
    nlPushUnitMatrix();
    nlRotateV(&car->normal, &D_0c0c1734);
    nlCalcVector(&car->move, &car->move);
    car->move.y = -(car->move.y * 0.3f);
    nlUnitMatrix();
    nlRotateV(&D_0c0c1734, &car->normal);
    nlCalcVector(&car->move, &car->move);
    nlPopMatrix(1);
}
