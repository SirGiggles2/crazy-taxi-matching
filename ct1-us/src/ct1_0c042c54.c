/* @unit 0C042C54-0C042DF0 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C042C54-0C042DF0: find the ground under a car and bounce off it
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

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
extern VEC D_0c0a35e8;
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
    back = front = D_0c0a35e8;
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
    VEC v;

    nlPushUnitMatrix();
    v.x = v.z = 0.0f;
    v.y = 1.0f;
    nlRotateV(&car->normal, &v);
    nlCalcVector(&car->move, &car->move);
    car->move.y = -(car->move.y * 0.3f);
    nlUnitMatrix();
    nlRotateV(&v, &car->normal);
    nlCalcVector(&car->move, &car->move);
    nlPopMatrix(1);
}
