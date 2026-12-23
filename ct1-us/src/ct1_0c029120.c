/* @unit 0C029120-0C02937C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C029120-0C02937C: the camera flight around the taxi before the start
 * First draft from consolesplayingconsoles/crazy-taxi-decomp, src/gen_apn.c (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct {
    int i0[12];
    VEC rot[4];                     /* 30 */
    int i60[6];
    VEC pos;                        /* 78 */
    unsigned short ax, ay, az, aa;  /* 84 */
} CAR;
extern CAR D_0c176e4c;
extern float D_0c177624;            /* angle of view */
extern int D_0c17771c, D_0c177720;  /* step, frames left in it */
extern VEC D_0c177724, D_0c177730, D_0c17773c;      /* eye, target, speed of the eye */
extern VEC D_0c095b68;              /* zero */
void nlPushUnitMatrix(void);
void nlPopMatrix(int n);
void nlTranslateV(VEC *v);
void MultiRot4Vec(VEC *rot);
void nlAddVector(VEC *a, VEC *b);
void nlCalcPoint(VEC *in, VEC *out);
void nlCalcVector(VEC *in, VEC *out);
void camSetEye(VEC *v, int a);
void camSetTarget(VEC *v, int a);
void camSetAngles(int x, int y, int z, int a);
void camSetMode(int mode);
void SetCameraAngleVelocity(int x, int y, int z);
void SetCameraAngleRatio(float a, float b);
void SetCameraMode(int mode);
void SetCameraPosRatio(float a, float b);
void SetCameraPosVelocity(VEC *v);

void ExecStartCamera(void)
{
    VEC p, v;

    if (D_0c17771c == 4) return;
    nlPushUnitMatrix();
    nlTranslateV(&D_0c176e4c.pos);
    MultiRot4Vec(D_0c176e4c.rot);
    if (D_0c17771c == 0) {
        nlAddVector(&D_0c177724, &D_0c17773c);
        nlCalcPoint(&D_0c177724, &p);
        camSetEye(&p, 0);
        camSetTarget(&D_0c177730, 0);
    }
    if (--D_0c177720 < 0) {
        D_0c17771c++;
        switch (D_0c17771c) {
        case 0:
            D_0c177720 = 120;
            break;
        case 1:
            p.x = 0.0f;
            p.y = 15.0f;
            p.z = 10.0f;
            v.x = 0.5f;
            v.y = 0.3f;
            v.z = 0.3f;
            D_0c177720 = 40;
            break;
        case 2:
            p.x = -20.0f;
            p.y = 10.0f;
            p.z = 10.0f;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -0.4f;
            camSetAngles(0xf800, D_0c176e4c.ay + 0xc000, 0, 0);
            SetCameraAngleVelocity(0, -21, 0);
            SetCameraAngleRatio(0.0f, 1.05f);
            SetCameraMode(0);
            D_0c177624 = 70.0f;
            D_0c177720 = 70;
            break;
        case 3:
            p.x = 0.0f;
            p.y = 2.0f;
            p.z = -20.0f;
            v = D_0c095b68;
            camSetMode(0);
            nlCalcPoint(&p, &p);
            camSetEye(&p, 0);
            D_0c177720 = 10000;
            nlPopMatrix(1);
            D_0c17771c++;
            return;
        }
        nlCalcPoint(&p, &p);
        nlCalcVector(&v, &v);
        camSetEye(&p, 0);
        SetCameraPosRatio(0.0f, 1.0f);
        SetCameraPosVelocity(&v);
    }
    p.x = 0.0f;
    p.y = 5.0f;
    p.z = 0.0f;
    nlCalcPoint(&p, &p);
    camSetTarget(&p, 0);
    nlPopMatrix(1);
}
