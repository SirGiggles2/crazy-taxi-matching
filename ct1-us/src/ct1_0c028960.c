/* @unit 0C028960-0C029120 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C028960-0C029120: the camera while the game plays by itself: behind the car, chase, thrown, fixed, and the start flight
 * First drafts from consolesplayingconsoles/crazy-taxi-decomp (European release).
 * ExecAdvCameraRandom reaches the height of the thrown camera (0C1776FC) by fixed numbers through structs that are not real.
 * This is a workaround for the compiler, not Sega's likely source: no simpler form tried loads the address anew each time. */

typedef struct { float x, y, z; } VEC;
typedef struct { int x, y, z; } ANG;
typedef struct {
    int i0[12];
    VEC rot[4];                     /* 30 */
    int i60[6];
    VEC pos;                        /* 78 */
    unsigned short ax, ay, az, aa;  /* 84 */
    int i8c[28];
    VEC speed;                      /* FC */
} CAR;
typedef struct { VEC pos, n; float h; int kind; } RESULT;       /* the ground found */
typedef struct { VEC a, b; } TWO;
extern CAR D_0c176e4c[4];
extern int CourseMode, D_0c2a2b10;
extern int D_0c0e3c38;              /* which camera, 1 to 4 */
extern float D_0c177624;            /* angle of view */
extern VEC D_0c1776e8;              /* place of the fixed camera */
extern int D_0c1776f4;              /* 1: start again */
extern float D_0c1776f8, D_0c1776fc, D_0c177700;    /* place of the thrown camera */
extern float D_0c177704, D_0c177708, D_0c17770c;    /* its speed */
extern int D_0c177710, D_0c177714, D_0c177718;      /* roll, roll speed, random choice */
extern int D_0c17771c, D_0c177720;  /* start flight: step, frames left in it */
extern VEC D_0c177724, D_0c177730, D_0c17773c;      /* eye, target, speed of the eye */
extern VEC D_0c095b68;              /* zero */
void ResetSpark(void);
void nlPushUnitMatrix(void);
void nlPopMatrix(int n);
void nlTranslateV(VEC *v);
void nlRotateAX(int a);
void nlRotateAY(int a);
void MultiRot4Vec(VEC *rot);
void GetAng4Mat(ANG *a);
void nlAddVector(VEC *a, VEC *b);
void nlScaleVector(VEC *out, VEC *in, float s);
void nlCalcPoint(VEC *in, VEC *out);
void nlCalcVector(VEC *in, VEC *out);
float nlRandom(void);
int nlRand(void);
RESULT *GetCollision(VEC *pos, VEC *vel, float rest, float radius);
RESULT *GetCollision2D(VEC *pos, float tol);
void CheckColliWall(VEC *pos, float radius);
void camSetMode(int mode);
void camSetEye(VEC *v, int a);
void camSetTarget(VEC *v, int a);
void camSetAngles(int x, int y, int z, int a);
void SetCameraMode(int mode);
void SetCameraDistance(float d, int a);
float GetCameraDistance(void);
void SetCameraPosRatio(float a, float b);
void SetCameraPosVelocity(VEC *v);
void SetCameraTargetRatio(float a, float b);
void SetCameraAngleVelocity(int x, int y, int z);
void SetCameraAngleRatio(float a, float b);
void ExecAdvCameraFollow(void);
void ExecAdvCameraChase(void);
void ExecAdvCameraRandom(void);
void ExecAdvCameraFixed(void);

void InitAdvCamera(void)
{
    camSetMode(7);
    D_0c1776f4 = 1;
}

void ExecAdvCamera(void)
{
    switch (D_0c0e3c38) {
    case 1:
        ExecAdvCameraFollow();
        break;
    case 2:
        ExecAdvCameraChase();
        break;
    case 3:
        ExecAdvCameraRandom();
        break;
    case 4:
        ExecAdvCameraFixed();
        break;
    }
}

void ExecAdvCameraFollow(void)
{
    VEC p;

    p = D_0c176e4c->pos;
    p.y += 5.0f;
    if (D_0c1776f4) {
        SetCameraDistance(60.0f, 0);
        camSetTarget(&p, 0);
        SetCameraTargetRatio(0.3f, 0.3f);
        if (D_0c2a2b10 == 1 && CourseMode == 1) {
            camSetAngles(0, D_0c176e4c->ay - 0x6000, 0, 0);
            camSetAngles(-0x4000, D_0c176e4c->ay - 0x6000, -0x3000, 1);
        } else {
            camSetAngles(0, D_0c176e4c->ay, 0, 0);
            camSetAngles(-0x4000, D_0c176e4c->ay, -0x3000, 1);
        }
        SetCameraAngleRatio(0.00001f, 1.0f);
        SetCameraAngleVelocity(8, 144, 16);
        SetCameraMode(2);
        ResetSpark();
        D_0c1776f4 = 0;
    }
    camSetTarget(&p, 2);
}

void ExecAdvCameraChase(void)
{
    ANG a;
    VEC p;

    p.x = 0.0f;
    p.z = 10.0f;
    p.y = 5.0f;
    nlPushUnitMatrix();
    MultiRot4Vec(&D_0c176e4c->rot[0]);
    nlCalcPoint(&p, &p);
    nlRotateAY(0x1800);
    nlRotateAX(0xfc00);
    GetAng4Mat(&a);
    nlPopMatrix(1);
    nlAddVector(&p, &D_0c176e4c->pos);
    if (D_0c1776f4) {
        SetCameraDistance(35.0f, 0);
        camSetTarget(&p, 0);
        SetCameraTargetRatio(0.8f, 0.3f);
        SetCameraMode(2);
        ResetSpark();
        D_0c1776f4 = 0;
    }
    camSetTarget(&p, 2);
    camSetAngles(a.x, a.y, a.z, 0);
}

void ExecAdvCameraRandom(void)
{
    float dist;
    RESULT *r;
    VEC p;

    nlPushUnitMatrix();
    nlTranslateV(&D_0c176e4c->pos);
    MultiRot4Vec(&D_0c176e4c->rot[0]);
    dist = GetCameraDistance();
    if (dist > 500.0f) D_0c1776f4 = 1;
    if (D_0c1776f4) {
        D_0c1776f8 = D_0c177700 = 0.0f;
        D_0c1776fc = 5.0f;
        nlCalcPoint((VEC *)&D_0c1776f8, (VEC *)&D_0c1776f8);
        D_0c177704 = (nlRandom() - 0.5f) * 68.0f;
        D_0c177708 = (nlRandom() - 0.5f) * 16.0f;
        D_0c17770c = 27.0f + nlRandom() * 27.0f;
        nlCalcVector((VEC *)&D_0c177704, (VEC *)&D_0c177704);
        GetCollision((VEC *)&D_0c1776f8, (VEC *)&D_0c177704, 1.0f, 5.0f);
        nlScaleVector((VEC *)&D_0c177704, &D_0c176e4c->speed, nlRandom() + 2.0f);
        camSetEye((VEC *)&D_0c1776f8, 0);
        SetCameraPosVelocity((VEC *)&D_0c177704);
        SetCameraPosRatio(0.9f, 0.2f);
        D_0c177710 = nlRand() << 17 >> 19;
        D_0c177714 = nlRand() << 17 >> 25;
        D_0c177718 = nlRand() & 3;
        SetCameraMode(1);
        ResetSpark();
        D_0c1776f4 = 0;
    }
    nlScaleVector((VEC *)&D_0c177704, (VEC *)&D_0c177704, 0.98f);
    GetCollision((VEC *)&D_0c1776f8, (VEC *)&D_0c177704, 0.0f, 5.0f);
    CheckColliWall((VEC *)&D_0c1776f8, 5.0f);
    r = GetCollision2D((VEC *)&D_0c1776f8, 5.0f);
    if (r->kind != -1) {
        if (r->h > *(float *)0x0c1776fc - 5.0f) ((VEC *)0x0c1776f8)->y = r->h + 5.0f;
        if (r->h < ((VEC *)0x0c1776f4)->z - 100.0f) ((TWO *)0x0c1776f0)->b.x = r->h + 100.0f;
    } else D_0c1776f4 = 1;
    camSetEye((VEC *)&D_0c1776f8, 2);
    p = D_0c095b68;
    p.y += 5.0f;
    if (D_0c177718 & 2) p.z += 50.0f;
    nlCalcPoint(&p, &p);
    camSetTarget(&p, 2);
    nlPopMatrix(1);
    D_0c177710 += D_0c177714;
    if (D_0c177710 < -0x1800 || D_0c177710 > 0x1800) {
        if (D_0c177714 < 0) D_0c177714++;
        else if (D_0c177714 > 0) D_0c177714--;
    }
    camSetAngles(0, 0, D_0c177710, 0);
    if (D_0c177718 & 1) {
        dist = (400.0f - dist) / 800.0f;
        if (dist < 0.0f) dist = 0.0f;
        D_0c177624 = 27.0f + dist * 28.0f;
    } else D_0c177624 = 43.0f;
}

void ExecAdvCameraFixed(void)
{
    VEC p;
    float t;

    p = D_0c176e4c->pos;
    p.y += 5.0f;
    if (D_0c1776f4) {
        camSetEye(&D_0c1776e8, 0);
        SetCameraTargetRatio(0.3f, 0.3f);
        SetCameraMode(1);
        ResetSpark();
        D_0c1776f4 = 0;
    }
    camSetTarget(&p, 2);
    t = (400.0f - GetCameraDistance()) / 800.0f;
    if (t < 0.0f) t = 0.0f;
    D_0c177624 = 30.0f + t * 30.0f;
}

void SetAdvCamera(VEC *pos, int kind)
{
    if (kind < 0 || kind > 4) kind = 3;
    D_0c0e3c38 = kind;
    D_0c1776e8 = *pos;
    camSetAngles(0, 0, 0, 0);
    camSetMode(7);
    D_0c1776f4 = 1;
}

void SetStartCamera(void)
{
    VEC p, v;

    D_0c17771c = -1;
    D_0c177720 = 0;
    D_0c177724.x = -16.0f;
    D_0c177724.y = 1.0f;
    D_0c177724.z = 30.0f;
    D_0c17773c.x = 0.2f;
    D_0c17773c.y = -0.01f;
    D_0c17773c.z = 0.0f;
    nlPushUnitMatrix();
    nlTranslateV(&D_0c176e4c->pos);
    MultiRot4Vec(&D_0c176e4c->rot[0]);
    nlCalcPoint(&D_0c177724, &p);
    nlCalcVector(&D_0c17773c, &v);
    camSetEye(&p, 0);
    SetCameraPosRatio(0.0f, 1.0f);
    SetCameraPosVelocity(&v);
    D_0c177730.x = 0.0f;
    D_0c177730.y = 5.0f;
    D_0c177730.z = 0.0f;
    nlCalcPoint(&D_0c177730, &D_0c177730);
    camSetTarget(&D_0c177730, 0);
    SetCameraMode(1);
    camSetMode(7);
    D_0c177624 = 60.0f;
    nlPopMatrix(1);
}
