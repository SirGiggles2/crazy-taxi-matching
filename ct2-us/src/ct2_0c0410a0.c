/* @unit 0C0410A0-0C0412E0 +res00 -macsave=1 +r01 +abs=_D_0c0c1720=0C0C1720 */
/* Crazy Taxi 2 US 0C0410A0-0C0412E0: how much a car slows down, forwards and sideways
 * Same C as ct1-us/src/ct1_0c042a14.c except for the names.
 * First draft of the CT1 file from consolesplayingconsoles/crazy-taxi-decomp, src/gen_ff.c (European release). */

/* names the other files of this repo use for these */
#define nlPushUnitMatrix FUN_0c073360
#define nlCalcVector FUN_0c072290
#define nlScalor FUN_0c073c60
#define carResistance FUN_0c041298

typedef struct { float x, y, z; } VEC;
typedef struct {
    int i0[33];
    int flag;                       /* 84 */
    int i88[4];
    VEC move;                       /* 98 */
    unsigned short ax, ay, az, aa;  /* A4 */
    int iac[2];
    float fb4;                      /* B4 */
    int ib8[4];
    float limit;                    /* C8 */
    int icc[13];
    float grip;                     /* 100 */
} CAR;
extern VEC D_0c0c1720;              /* zero */
void nlPushUnitMatrix(void);
void nlPopMatrix(int n);
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlRotateAZ(int a);
void nlCalcVector(VEC *in, VEC *out);
float nlScalor(VEC *v);
void nlScaleUnitVector(VEC *out, VEC *in, float s);
void nlSubVector(VEC *a, VEC *b);

#define SIGN(x) ((x) > 0.0f ? 1 : 0.0f > (x) ? -1 : 0)

void carResistance(CAR *car)
{
    VEC loc, v;
    float s, k, lim;

    nlPushUnitMatrix();
    nlRotateAZ(-car->az);
    nlRotateAX(-car->ax);
    nlRotateAY(-car->ay);
    nlCalcVector(&car->move, &loc);
    nlPopMatrix(1);
    v = loc;
    v.y = 0.0f;
    if (!((s = nlScalor(&v)) > 0.0f)) return;
    v = D_0c0c1720;
    if (!(car->flag & 32)) {
        if (s < 0.01f) {
            v = loc;
            loc = D_0c0c1720;
        } else if (car->limit != 0.0f) {
            if (s > car->limit) {
                nlScaleUnitVector(&v, &loc, car->limit);
            } else {
                v = loc;
                loc = D_0c0c1720;
            }
        }
        s = _builtin_fabsf(loc.x);
        lim = car->fb4 < 5000.0f ? 0.5f : 1.0f;
        if (s < lim) {
            v.x += 0.9f * loc.x;
        } else {
            v.x += SIGN(loc.x) * (s * 0.4f < 0.1f ? s * 0.4f : 0.1f);
        }
        k = 0.015f;
    } else {
        /* the bracket is in the wrong place in the original too: fabs of the comparison */
        if (_builtin_fabsf(car->grip < 0.00000001f) != 0.0f && s < 0.4f) {
            v = loc;
            loc = D_0c0c1720;
        }
        k = 0.05f;
    }
    v.x += k * loc.x;
    v.z += k * loc.z;
    nlPushUnitMatrix();
    nlRotateAY(car->ay);
    nlRotateAX(car->ax);
    nlRotateAZ(car->az);
    nlCalcVector(&v, &v);
    nlPopMatrix(1);
    nlSubVector(&car->move, &v);
}
