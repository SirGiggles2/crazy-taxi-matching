/* @unit 0C065008-0C06A1FA @data 0C0D432C-0C0D4390 +r01 -round=zero -extra=a=400 -macsave=1 +asmfunc=sklRotate,FcvPlay,FcvPlayBuffer,SklIpPlay +brafpool=SklPlay */
/* Character animation: a 16-joint character drawn from Hermite curves (Fcv), from a motion with three angles for each joint (Skl), or
   from a motion with two axis vectors for each joint (VSkl).
   FcvPlay, FcvPlayBuffer and SklIpPlay keep their original instructions (+asmfunc): their C differs in the order of a few loads and in
   registers. sklRotate is exact, but the pool behind it also holds constants of SklIpPlay. */
typedef struct { float x, y, z; } VEC;
typedef struct { int x, y, z; } IROT;
typedef int OBJ;
typedef struct {
    int time;
    float value;
    float in;           /* slope before the key */
    float out;          /* slope after the key */
} KEY;
typedef struct {
    int time;
    int value;
    int in;
    int out;
} AKEY;
typedef struct {
    int n;
    KEY key[1];         /* n of them */
} CURVE;
typedef struct {
    int n;
    AKEY key[1];
} ACURVE;
typedef struct {
    int n;
    int curve[17];      /* place of each curve, in ints from the start */
} FCV;
typedef struct {
    VEC pos[5];         /* root, both feet, both hands */
    IROT ang[12];
} FCVBUF;
typedef struct { short x, y, z; } SROT;
typedef struct {
    unsigned short frames;
    short pad;
    int pos;            /* distance back to the root positions, one per frame */
    int rot;            /* distance back to the joint angles, 16 per frame */
} MOTION;
typedef struct {
    unsigned int frames;
    int joints;
    VEC *data;          /* per frame: the root position, then two axis vectors for each joint */
} VMOTION;

void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlGetPushedMatrix(int n);
void nlTranslate(float x, float y, float z);
void nlTranslateV(VEC *v);
void nlGetTranslate(VEC *v);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlRotateV(VEC *v, VEC *out);
void nlCalcVector(VEC *v, VEC *out);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
float nlUnitVectorsd(VEC *v, VEC *out);
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
float nlInnerProduct(VEC *a, VEC *b);
int nlArcTan2(float y, float x);
int nlArcCos(float x);
void nlObjPutUseViewMatrix(OBJ *obj);
void nlGetAverageVector(VEC *a, VEC *b, float fa, float fb, VEC *out);
void nlFastSinCos(int ang, float *s, float *c);
void nlMultiMatrix(void *m);
float nlFloor(float x);
void fcvRotate(IROT *r);
int GetAverageAngle(int a, int b, float t);
void fcvCalcPosition(int *c, float t, VEC *out);
void fcvCalcAngle(int *c, float t, IROT *out);
void fcvTranslateCurve(int *c, float t);
void fcvRotateCurve(int *c, float t);
float fcvHermite(KEY *a, KEY *b, float t);
int fcvHermiteAngle(AKEY *a, AKEY *b, float t);
void fcvSolveIK(int leg, VEC *from, VEC *to, int *a, int *b);
float nlCeil(float x);
float nlFraction(float x);
void sklRotate(SROT *r);
void nlUnitVector(VEC *v);
void nlMultiMatrix8(void *m);
void vsklRotate(VEC *a, VEC *b);

extern OBJ **D_0c131eb8[];
extern VEC vecAxisX;
extern VEC D_0c0d43a8;
extern VEC D_0c0d43b4;
extern int D_0c13daa0;
extern int D_0c13daa4[];
extern int D_0c13daa8;
extern VEC D_0c13daac[2];
extern int D_0c13dac4;
extern OBJ D_0c492da0;
extern OBJ D_0c493068;
extern OBJ D_0c4948e0;
extern OBJ D_0c495c20;
extern OBJ D_0c4970a0;
extern OBJ D_0c497368;
extern OBJ D_0c499990;
extern OBJ D_0c49afa8;
extern OBJ D_0c4a1dc0;
extern OBJ D_0c4a2c40;
extern OBJ D_0c4a49e0;
extern OBJ D_0c4a5a30;
extern OBJ D_0c4a68b0;
extern OBJ D_0c4a7900;
extern OBJ D_0c4a87c8;
extern OBJ D_0c4a9818;
extern OBJ D_0c4aaa40;
extern OBJ D_0c4abd18;
extern OBJ D_0c4af058;
extern OBJ D_0c4b15b8;
extern OBJ D_0c4bb208;
extern OBJ D_0c4bb7a8;
extern OBJ D_0c4bc440;
extern OBJ D_0c4bc8c8;
extern OBJ D_0c4c5b10;
extern OBJ D_0c4c5cf8;
extern OBJ D_0c4c5ef8;
extern OBJ D_0c4d2010;
extern OBJ D_0c4d35a8;
extern OBJ D_0c4d6b70;
extern OBJ D_0c4d6d60;
extern OBJ D_0c4dcde0;
extern OBJ D_0c4e21f8;
extern OBJ D_0c4e2720;
extern OBJ D_0c4ea2a8;
extern OBJ D_0c4ec4e8;
extern OBJ D_0c4ee460;
extern OBJ D_0c4f6420;
extern OBJ D_0c4f7c78;
extern OBJ D_0c4f8138;
extern OBJ D_0c4f85a8;
extern OBJ D_0c4fa698;
extern OBJ D_0c4fdd38;
extern OBJ D_0c501220;
extern OBJ D_0c5027e8;
extern OBJ D_0c50b4e0;
extern OBJ D_0c50c828;
extern OBJ D_0c511448;
extern OBJ D_0c5116e8;
extern OBJ D_0c516fd0;
extern OBJ D_0c51d520;
extern OBJ D_0c51da80;
extern OBJ D_0c51e450;
extern OBJ D_0c51e990;
extern OBJ D_0c5227d0;
extern OBJ D_0c527bc8;
extern OBJ D_0c528c18;
extern OBJ D_0c529218;
extern OBJ D_0c5296d8;
extern OBJ D_0c52e6c8;
extern OBJ D_0c532f58;
extern OBJ D_0c533fa8;
extern OBJ D_0c5386f8;
extern OBJ D_0c53e200;
extern OBJ D_0c549570;
extern OBJ D_0c54eb48;
extern OBJ D_0c550020;
extern OBJ D_0c5548a0;
extern OBJ D_0c55c470;
extern OBJ D_0c5634f8;
extern OBJ D_0c5638b8;
extern OBJ D_0c563d68;
extern OBJ D_0c5654d8;
extern OBJ D_0c566cb0;
extern OBJ D_0c567178;
extern OBJ D_0c569030;
extern OBJ D_0c5693f0;
extern OBJ D_0c5698a0;
extern OBJ D_0c56c0e8;
extern OBJ D_0c56dcc0;
extern OBJ D_0c56e778;
extern OBJ D_0c572d08;
extern OBJ D_0c572f28;
extern OBJ D_0c573600;
extern OBJ D_0c574ea0;
extern OBJ D_0c5768b8;
extern OBJ D_0c5786b8;
extern OBJ D_0c5794f0;
extern OBJ D_0c579670;
extern OBJ D_0c579890;
extern OBJ D_0c57cec8;
extern OBJ D_0c57f2c8;
extern OBJ D_0c5836a0;
extern OBJ D_0c5849b0;
extern OBJ D_0c585fa0;
extern OBJ D_0c586508;
extern OBJ D_0c587e40;
extern OBJ D_0c58b1e0;
extern OBJ D_0c58c9e8;
extern OBJ D_0c58dac0;
extern OBJ D_0c58fb18;
extern OBJ D_0c594548;
extern OBJ D_0c59e200;
extern OBJ D_0c5a0878;
extern OBJ D_0c5a1b78;
extern OBJ D_0c5a3430;
extern OBJ D_0c5a3788;
extern OBJ D_0c5a57e8;
extern OBJ D_0c5a5cd0;
extern OBJ D_0c5a6028;
extern OBJ D_0c5a8088;
extern OBJ D_0c5a8688;
extern VEC D_0c0d4290;
extern VEC D_0c0d429c;
extern VEC D_0c0d42a8;
extern VEC D_0c0d42b4;
extern VEC D_0c0d42c0;
extern VEC D_0c0d42cc;
extern VEC D_0c0d42d8;
extern VEC D_0c0d42e4;
extern VEC D_0c0d42f0;
extern VEC D_0c0d42fc;
extern VEC D_0c0d4308;
extern VEC D_0c0d4314;
extern VEC D_0c0d4320;
extern VEC D_0c13dab8[];
extern VEC D_0c13db88;
extern VEC D_0c13db98;
extern VEC D_0c13dba8;

/* The model test and call are repeated in line at every joint; the pragma makes SHC expand this helper there. */
#pragma inline(putModel)
static void putModel(OBJ **p)
{
    if (*p != 0) {
        nlObjPutUseViewMatrix(*p);
    }
}

void FcvPlay(FCV *f, float t, int kind)
{
    int *mot = (int *)f;
    OBJ **model = D_0c131eb8[kind];
    VEC foot0, foot1, hand0, hand1;
    VEC from;
    int b, a;

    t -= nlFloor(t / (f->n - 1)) * (f->n - 1);

    nlPushMatrix(0);
    nlPushMatrix(0);
    fcvTranslateCurve(mot + f->curve[5], t);
    nlGetTranslate(&foot0);
    nlPopMatrix(1);
    nlPushMatrix(0);
    fcvTranslateCurve(mot + f->curve[8], t);
    nlGetTranslate(&foot1);
    nlPopMatrix(1);
    nlPushMatrix(0);
    fcvTranslateCurve(mot + f->curve[12], t);
    nlGetTranslate(&hand0);
    nlPopMatrix(1);
    nlPushMatrix(0);
    fcvTranslateCurve(mot + f->curve[15], t);
    nlGetTranslate(&hand1);
    nlPopMatrix(1);
    fcvTranslateCurve(mot + f->curve[0], t);
    fcvRotateCurve(mot + f->curve[1], t);
    nlRotateAY(0x4000);
    nlPushMatrix(0);
    fcvRotateCurve(mot + f->curve[2], t);
    putModel(&model[8]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c567178);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c495c20);
        break;
    case 12:
        nlObjPutUseViewMatrix(&D_0c5a0878);
        break;
    case 17:
        nlObjPutUseViewMatrix(&D_0c4a2c40);
        break;
    case 18:
        nlObjPutUseViewMatrix(&D_0c4a49e0);
        break;
    case 19:
        nlObjPutUseViewMatrix(&D_0c4a68b0);
        break;
    case 20:
        nlObjPutUseViewMatrix(&D_0c4a87c8);
        break;
    case 21:
        nlObjPutUseViewMatrix(&D_0c4aaa40);
        break;
    case 23:
        nlObjPutUseViewMatrix(&D_0c4b15b8);
        break;
    case 29:
        nlObjPutUseViewMatrix(&D_0c4d35a8);
        break;
    case 34:
        nlObjPutUseViewMatrix(&D_0c4ee460);
        break;
    case 37:
        nlObjPutUseViewMatrix(&D_0c5027e8);
        break;
    case 53:
        nlObjPutUseViewMatrix(&D_0c55c470);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4d35a8);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56e778);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c49afa8);
        break;
    default:
        break;
    }
    nlPushMatrix(0);
    nlRotateAZ(-0x4000);
    nlTranslate(0.0f, 4.4849f, 0.0f);
    fcvRotateCurve(mot + f->curve[3], t);
    putModel(&model[1]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c5634f8);
        nlObjPutUseViewMatrix(&D_0c5638b8);
        nlObjPutUseViewMatrix(&D_0c563d68);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c572f28);
        nlObjPutUseViewMatrix(&D_0c572d08);
        nlObjPutUseViewMatrix(&D_0c573600);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c492da0);
        nlObjPutUseViewMatrix(&D_0c493068);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c5849b0);
        break;
    case 11:
        nlObjPutUseViewMatrix(&D_0c59e200);
        break;
    case 13:
        nlObjPutUseViewMatrix(&D_0c5a1b78);
        break;
    case 14:
        nlObjPutUseViewMatrix(&D_0c5a3430);
        nlObjPutUseViewMatrix(&D_0c5a3788);
        break;
    case 15:
        nlObjPutUseViewMatrix(&D_0c5a5cd0);
        nlObjPutUseViewMatrix(&D_0c5a6028);
        break;
    case 16:
        nlObjPutUseViewMatrix(&D_0c5a8688);
        break;
    case 17:
        nlObjPutUseViewMatrix(&D_0c4a1dc0);
        break;
    case 19:
        nlObjPutUseViewMatrix(&D_0c4a5a30);
        break;
    case 20:
        nlObjPutUseViewMatrix(&D_0c4a7900);
        break;
    case 21:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 22:
        nlObjPutUseViewMatrix(&D_0c4abd18);
        break;
    case 23:
        nlObjPutUseViewMatrix(&D_0c4af058);
        break;
    case 27:
        nlObjPutUseViewMatrix(&D_0c4c5b10);
        nlObjPutUseViewMatrix(&D_0c4c5cf8);
        nlObjPutUseViewMatrix(&D_0c4c5ef8);
        break;
    case 30:
        nlObjPutUseViewMatrix(&D_0c4d6b70);
        nlObjPutUseViewMatrix(&D_0c4d6d60);
        break;
    case 34:
        nlObjPutUseViewMatrix(&D_0c4ec4e8);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f6420);
        break;
    case 39:
        nlObjPutUseViewMatrix(&D_0c50b4e0);
        break;
    case 40:
        nlObjPutUseViewMatrix(&D_0c511448);
        nlObjPutUseViewMatrix(&D_0c5116e8);
        break;
    case 41:
        nlObjPutUseViewMatrix(&D_0c516fd0);
        break;
    case 43:
        nlObjPutUseViewMatrix(&D_0c5227d0);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c527bc8);
        break;
    case 46:
        nlObjPutUseViewMatrix(&D_0c532f58);
        break;
    case 47:
        nlObjPutUseViewMatrix(&D_0c5386f8);
        break;
    case 48:
        nlObjPutUseViewMatrix(&D_0c53e200);
        break;
    case 50:
        nlObjPutUseViewMatrix(&D_0c549570);
        break;
    case 51:
        nlObjPutUseViewMatrix(&D_0c54eb48);
        break;
    case 52:
        nlObjPutUseViewMatrix(&D_0c5548a0);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 55:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 56:
        nlObjPutUseViewMatrix(&D_0c5227d0);
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 57:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 58:
        nlObjPutUseViewMatrix(&D_0c5548a0);
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c569030);
        nlObjPutUseViewMatrix(&D_0c5693f0);
        nlObjPutUseViewMatrix(&D_0c5698a0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c579890);
        nlObjPutUseViewMatrix(&D_0c579670);
        nlObjPutUseViewMatrix(&D_0c5794f0);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c4970a0);
        nlObjPutUseViewMatrix(&D_0c497368);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58b1e0);
        break;
    }
    if (D_0c13daa4[0] != 0) {
        nlGetTranslate(&D_0c13daac[0]);
    }
    nlGetPushedMatrix(0);
    nlTranslate(3.6611f, 0.056f, -1.7876f);
    nlGetTranslate(&from);
    fcvRotateCurve(mot + f->curve[4], t);
    nlPushMatrix(0);
    fcvSolveIK(0, &from, &foot0, &a, &b);
    nlRotateAZ(a);
    putModel(&model[4]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c5654d8);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c574ea0);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c586508);
        break;
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bb208);
        break;
    case 32:
        nlObjPutUseViewMatrix(&D_0c4e21f8);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51d520);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56c0e8);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c57cec8);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58dac0);
        break;
    default:
        break;
    }
    nlTranslate(2.508f, 0.0f, 0.0f);
    nlRotateAZ(b);
    putModel(&model[3]);
    switch (kind) {
    case 4:
        nlObjPutUseViewMatrix(&D_0c585fa0);
        break;
    case 5:
        nlObjPutUseViewMatrix(&D_0c594548);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58c9e8);
        break;
    default:
        break;
    }
    nlTranslate(2.5145f, 0.0f, 0.0f);
    fcvRotateCurve(mot + f->curve[6], t);
    putModel(&model[2]);
    if (D_0c13daa0 != 0) {
        switch (kind) {
        case 33:
            nlObjPutUseViewMatrix(&D_0c4ea2a8);
            break;
        case 36:
            nlObjPutUseViewMatrix(&D_0c4fdd38);
            break;
        default:
            break;
        }
    }
    nlPopMatrix(1);
    nlGetPushedMatrix(0);
    nlTranslate(3.6611f, 0.056f, 1.7876f);
    nlGetTranslate(&from);
    fcvRotateCurve(mot + f->curve[7], t);
    nlPushMatrix(0);
    fcvSolveIK(0, &from, &foot1, &a, &b);
    nlRotateAZ(a);
    putModel(&model[7]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c566cb0);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c5768b8);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c587e40);
        break;
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bb7a8);
        break;
    case 32:
        nlObjPutUseViewMatrix(&D_0c4e2720);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51da80);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56dcc0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c57f2c8);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58fb18);
        break;
    default:
        break;
    }
    nlTranslate(2.508f, 0.0f, 0.0f);
    nlRotateAZ(b);
    putModel(&model[6]);
    nlTranslate(2.5145f, 0.0f, 0.0f);
    fcvRotateCurve(mot + f->curve[9], t);
    putModel(&model[5]);
    if (D_0c13daa0 != 0) {
        switch (kind) {
        case 35:
            nlObjPutUseViewMatrix(&D_0c4fa698);
            break;
        default:
            break;
        }
    }
    nlPopMatrix(2);
    nlGetPushedMatrix(0);
    fcvRotateCurve(mot + f->curve[10], t);
    putModel(&model[15]);
    switch (kind) {
    case 2:
        nlObjPutUseViewMatrix(&D_0c5786b8);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c4948e0);
        break;
    case 14:
        nlObjPutUseViewMatrix(&D_0c5a57e8);
        break;
    case 15:
        nlObjPutUseViewMatrix(&D_0c5a8088);
        break;
    case 29:
        nlObjPutUseViewMatrix(&D_0c4d2010);
        break;
    case 31:
        nlObjPutUseViewMatrix(&D_0c4dcde0);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f7c78);
        break;
    case 37:
        nlObjPutUseViewMatrix(&D_0c501220);
        break;
    case 39:
        nlObjPutUseViewMatrix(&D_0c50c828);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c528c18);
        break;
    case 45:
        nlObjPutUseViewMatrix(&D_0c52e6c8);
        break;
    case 46:
        nlObjPutUseViewMatrix(&D_0c533fa8);
        break;
    case 51:
        nlObjPutUseViewMatrix(&D_0c550020);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4d2010);
        break;
    case 55:
        nlObjPutUseViewMatrix(&D_0c4dcde0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c5836a0);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c499990);
        break;
    default:
        break;
    }
    if (D_0c13daa8 != 0) {
        nlGetTranslate(&D_0c13daac[1]);
    }
    nlPushMatrix(0);
    nlTranslate(1.1603f, 0.1486f, -1.1764f);
    nlGetTranslate(&from);
    fcvRotateCurve(mot + f->curve[11], t);
    nlPushMatrix(0);
    fcvSolveIK(1, &from, &hand0, &a, &b);
    nlRotateAZ(a);
    putModel(&model[11]);
    switch (kind) {
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bc440);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f8138);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51e450);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c529218);
        break;
    default:
        break;
    }
    nlTranslate(4.051f, 0.0f, 0.0f);
    nlRotateAZ(b);
    putModel(&model[10]);
    nlTranslate(4.2466f, 0.0f, 0.0f);
    fcvRotateCurve(mot + f->curve[13], t);
    putModel(&model[9]);
    nlPopMatrix(1);
    nlGetPushedMatrix(0);
    nlTranslate(1.1603f, 0.1486f, 1.1764f);
    nlGetTranslate(&from);
    fcvRotateCurve(mot + f->curve[14], t);
    nlPushMatrix(0);
    fcvSolveIK(1, &from, &hand1, &a, &b);
    nlRotateAZ(a);
    putModel(&model[14]);
    switch (kind) {
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bc8c8);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f85a8);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51e990);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c5296d8);
        break;
    default:
        break;
    }
    nlTranslate(4.051f, 0.0f, 0.0f);
    nlRotateAZ(b);
    putModel(&model[13]);
    nlTranslate(4.2466f, 0.0f, 0.0f);
    fcvRotateCurve(mot + f->curve[16], t);
    putModel(&model[12]);
    nlPopMatrix(4);
}

void FcvStoreBuffer(int *mot, FCVBUF *buf, float t)
{
    FCV *f = (FCV *)mot;

    t -= nlFloor(t / (f->n - 1)) * (f->n - 1);
    fcvCalcPosition(mot + f->curve[5], t, &buf->pos[1]);
    fcvCalcPosition(mot + f->curve[8], t, &buf->pos[2]);
    fcvCalcPosition(mot + f->curve[12], t, &buf->pos[3]);
    fcvCalcPosition(mot + f->curve[15], t, &buf->pos[4]);
    fcvCalcPosition(mot + f->curve[0], t, &buf->pos[0]);
    fcvCalcAngle(mot + f->curve[1], t, &buf->ang[0]);
    fcvCalcAngle(mot + f->curve[2], t, &buf->ang[1]);
    fcvCalcAngle(mot + f->curve[3], t, &buf->ang[2]);
    fcvCalcAngle(mot + f->curve[4], t, &buf->ang[3]);
    fcvCalcAngle(mot + f->curve[6], t, &buf->ang[4]);
    fcvCalcAngle(mot + f->curve[7], t, &buf->ang[5]);
    fcvCalcAngle(mot + f->curve[9], t, &buf->ang[6]);
    fcvCalcAngle(mot + f->curve[10], t, &buf->ang[7]);
    fcvCalcAngle(mot + f->curve[11], t, &buf->ang[8]);
    fcvCalcAngle(mot + f->curve[13], t, &buf->ang[9]);
    fcvCalcAngle(mot + f->curve[14], t, &buf->ang[10]);
    fcvCalcAngle(mot + f->curve[16], t, &buf->ang[11]);
}

void FcvStorePartsBuffer(int *mot, float t, int no, FCVBUF *buf)
{
    /* where each curve goes: pos[] for curves 0, 5, 8, 12 and 15, ang[] for the others */
    int place[17] = { 0, 0, 1, 2, 3, 1, 4, 5, 2, 6, 7, 8, 3, 9, 10, 4, 11 };
    FCV *f = (FCV *)mot;

    t -= nlFloor(t / f->n) * f->n;
    switch (no) {
    case 0:
    case 5:
    case 8:
    case 12:
    case 15:
        fcvCalcPosition(mot + f->curve[no], t, &buf->pos[place[no]]);
        break;
    default:
        fcvCalcAngle(mot + f->curve[no], t, &buf->ang[place[no]]);
        break;
    }
}

void FcvInterpolateBuffer(FCVBUF *dst, FCVBUF *src, float t)
{
    float s = 1.0f - t;
    int i;
    VEC v;
    IROT *p, *q;

    for (i = 0; i < 5; i++) {
        nlGetAverageVector(&dst->pos[i], &src->pos[i], s, t, &v);
        dst->pos[i] = v;
    }
    p = dst->ang;
    q = src->ang;
    for (i = 0; i < 12; i++) {
        p->x = (short)GetAverageAngle(p->x, q->x, s);
        p->y = (short)GetAverageAngle(p->y, q->y, s);
        p->z = (short)GetAverageAngle(p->z, q->z, s);
        p++;
        q++;
    }
}

void FcvInterpolateBuffer3op(FCVBUF *a, FCVBUF *b, FCVBUF *out, float t)
{
    float s = 1.0f - t;
    int i;

    for (i = 0; i < 5; i++) {
        nlGetAverageVector(&a->pos[i], &b->pos[i], s, t, &out->pos[i]);
    }
    for (i = 0; i < 12; i++) {
        out->ang[i].x = (short)GetAverageAngle(a->ang[i].x, b->ang[i].x, s);
        out->ang[i].y = (short)GetAverageAngle(a->ang[i].y, b->ang[i].y, s);
        out->ang[i].z = (short)GetAverageAngle(a->ang[i].z, b->ang[i].z, s);
    }
}

void FcvPlayBuffer(FCVBUF *buf, int kind)
{
    OBJ **model = D_0c131eb8[kind];
    VEC foot0, foot1, hand0, hand1;
    VEC from;
    int b, a;

    nlPushMatrix(0);
    nlPushMatrix(0);
    nlTranslateV(&buf->pos[1]);
    nlGetTranslate(&foot0);
    nlGetPushedMatrix(0);
    nlTranslateV(&buf->pos[2]);
    nlGetTranslate(&foot1);
    nlGetPushedMatrix(0);
    nlTranslateV(&buf->pos[3]);
    nlGetTranslate(&hand0);
    nlGetPushedMatrix(0);
    nlTranslateV(&buf->pos[4]);
    nlGetTranslate(&hand1);
    nlPopMatrix(1);
    nlTranslateV(&buf->pos[0]);
    fcvRotate(&buf->ang[0]);
    nlRotateAY(0x4000);
    nlPushMatrix(0);
    fcvRotate(&buf->ang[1]);
    putModel(&model[8]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c567178);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c495c20);
        break;
    case 12:
        nlObjPutUseViewMatrix(&D_0c5a0878);
        break;
    case 17:
        nlObjPutUseViewMatrix(&D_0c4a2c40);
        break;
    case 18:
        nlObjPutUseViewMatrix(&D_0c4a49e0);
        break;
    case 19:
        nlObjPutUseViewMatrix(&D_0c4a68b0);
        break;
    case 20:
        nlObjPutUseViewMatrix(&D_0c4a87c8);
        break;
    case 21:
        nlObjPutUseViewMatrix(&D_0c4aaa40);
        break;
    case 23:
        nlObjPutUseViewMatrix(&D_0c4b15b8);
        break;
    case 29:
        nlObjPutUseViewMatrix(&D_0c4d35a8);
        break;
    case 34:
        nlObjPutUseViewMatrix(&D_0c4ee460);
        break;
    case 37:
        nlObjPutUseViewMatrix(&D_0c5027e8);
        break;
    case 53:
        nlObjPutUseViewMatrix(&D_0c55c470);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4d35a8);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56e778);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c49afa8);
        break;
    default:
        break;
    }
    nlPushMatrix(0);
    nlRotateAZ(-0x4000);
    nlTranslate(0.0f, 4.4849f, 0.0f);
    fcvRotate(&buf->ang[2]);
    putModel(&model[1]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c5634f8);
        nlObjPutUseViewMatrix(&D_0c5638b8);
        nlObjPutUseViewMatrix(&D_0c563d68);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c572f28);
        nlObjPutUseViewMatrix(&D_0c572d08);
        nlObjPutUseViewMatrix(&D_0c573600);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c492da0);
        nlObjPutUseViewMatrix(&D_0c493068);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c5849b0);
        break;
    case 11:
        nlObjPutUseViewMatrix(&D_0c59e200);
        break;
    case 13:
        nlObjPutUseViewMatrix(&D_0c5a1b78);
        break;
    case 14:
        nlObjPutUseViewMatrix(&D_0c5a3430);
        nlObjPutUseViewMatrix(&D_0c5a3788);
        break;
    case 15:
        nlObjPutUseViewMatrix(&D_0c5a5cd0);
        nlObjPutUseViewMatrix(&D_0c5a6028);
        break;
    case 16:
        nlObjPutUseViewMatrix(&D_0c5a8688);
        break;
    case 17:
        nlObjPutUseViewMatrix(&D_0c4a1dc0);
        break;
    case 19:
        nlObjPutUseViewMatrix(&D_0c4a5a30);
        break;
    case 20:
        nlObjPutUseViewMatrix(&D_0c4a7900);
        break;
    case 21:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 22:
        nlObjPutUseViewMatrix(&D_0c4abd18);
        break;
    case 23:
        nlObjPutUseViewMatrix(&D_0c4af058);
        break;
    case 27:
        nlObjPutUseViewMatrix(&D_0c4c5b10);
        nlObjPutUseViewMatrix(&D_0c4c5cf8);
        nlObjPutUseViewMatrix(&D_0c4c5ef8);
        break;
    case 30:
        nlObjPutUseViewMatrix(&D_0c4d6b70);
        nlObjPutUseViewMatrix(&D_0c4d6d60);
        break;
    case 34:
        nlObjPutUseViewMatrix(&D_0c4ec4e8);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f6420);
        break;
    case 39:
        nlObjPutUseViewMatrix(&D_0c50b4e0);
        break;
    case 40:
        nlObjPutUseViewMatrix(&D_0c511448);
        nlObjPutUseViewMatrix(&D_0c5116e8);
        break;
    case 41:
        nlObjPutUseViewMatrix(&D_0c516fd0);
        break;
    case 43:
        nlObjPutUseViewMatrix(&D_0c5227d0);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c527bc8);
        break;
    case 46:
        nlObjPutUseViewMatrix(&D_0c532f58);
        break;
    case 47:
        nlObjPutUseViewMatrix(&D_0c5386f8);
        break;
    case 48:
        nlObjPutUseViewMatrix(&D_0c53e200);
        break;
    case 50:
        nlObjPutUseViewMatrix(&D_0c549570);
        break;
    case 51:
        nlObjPutUseViewMatrix(&D_0c54eb48);
        break;
    case 52:
        nlObjPutUseViewMatrix(&D_0c5548a0);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 55:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 56:
        nlObjPutUseViewMatrix(&D_0c5227d0);
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 57:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 58:
        nlObjPutUseViewMatrix(&D_0c5548a0);
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c569030);
        nlObjPutUseViewMatrix(&D_0c5693f0);
        nlObjPutUseViewMatrix(&D_0c5698a0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c579890);
        nlObjPutUseViewMatrix(&D_0c579670);
        nlObjPutUseViewMatrix(&D_0c5794f0);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c4970a0);
        nlObjPutUseViewMatrix(&D_0c497368);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58b1e0);
        break;
    }
    if (D_0c13daa4[0] != 0) {
        nlGetTranslate(&D_0c13daac[0]);
    }
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslate(3.6611f, 0.056f, -1.7876f);
    nlGetTranslate(&from);
    fcvRotate(&buf->ang[3]);
    nlPushMatrix(0);
    fcvSolveIK(0, &from, &foot0, &a, &b);
    nlRotateAZ(a);
    putModel(&model[4]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c5654d8);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c574ea0);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c586508);
        break;
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bb208);
        break;
    case 32:
        nlObjPutUseViewMatrix(&D_0c4e21f8);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51d520);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56c0e8);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c57cec8);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58dac0);
        break;
    default:
        break;
    }
    nlTranslate(2.508f, 0.0f, 0.0f);
    nlRotateAZ(b);
    putModel(&model[3]);
    switch (kind) {
    case 4:
        nlObjPutUseViewMatrix(&D_0c585fa0);
        break;
    case 5:
        nlObjPutUseViewMatrix(&D_0c594548);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58c9e8);
        break;
    default:
        break;
    }
    nlTranslate(2.5145f, 0.0f, 0.0f);
    fcvRotate(&buf->ang[4]);
    putModel(&model[2]);
    if (D_0c13daa0 != 0) {
        switch (kind) {
        case 33:
            nlObjPutUseViewMatrix(&D_0c4ea2a8);
            break;
        case 36:
            nlObjPutUseViewMatrix(&D_0c4fdd38);
            break;
        default:
            break;
        }
    }
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslate(3.6611f, 0.056f, 1.7876f);
    nlGetTranslate(&from);
    fcvRotate(&buf->ang[5]);
    nlPushMatrix(0);
    fcvSolveIK(0, &from, &foot1, &a, &b);
    nlRotateAZ(a);
    putModel(&model[7]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c566cb0);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c5768b8);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c587e40);
        break;
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bb7a8);
        break;
    case 32:
        nlObjPutUseViewMatrix(&D_0c4e2720);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51da80);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56dcc0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c57f2c8);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58fb18);
        break;
    default:
        break;
    }
    nlTranslate(2.508f, 0.0f, 0.0f);
    nlRotateAZ(b);
    putModel(&model[6]);
    nlTranslate(2.5145f, 0.0f, 0.0f);
    fcvRotate(&buf->ang[6]);
    putModel(&model[5]);
    if (D_0c13daa0 != 0) {
        switch (kind) {
        case 35:
            nlObjPutUseViewMatrix(&D_0c4fa698);
            break;
        default:
            break;
        }
    }
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlPushMatrix(0);
    fcvRotate(&buf->ang[7]);
    putModel(&model[15]);
    switch (kind) {
    case 2:
        nlObjPutUseViewMatrix(&D_0c5786b8);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c4948e0);
        break;
    case 14:
        nlObjPutUseViewMatrix(&D_0c5a57e8);
        break;
    case 15:
        nlObjPutUseViewMatrix(&D_0c5a8088);
        break;
    case 29:
        nlObjPutUseViewMatrix(&D_0c4d2010);
        break;
    case 31:
        nlObjPutUseViewMatrix(&D_0c4dcde0);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f7c78);
        break;
    case 37:
        nlObjPutUseViewMatrix(&D_0c501220);
        break;
    case 39:
        nlObjPutUseViewMatrix(&D_0c50c828);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c528c18);
        break;
    case 45:
        nlObjPutUseViewMatrix(&D_0c52e6c8);
        break;
    case 46:
        nlObjPutUseViewMatrix(&D_0c533fa8);
        break;
    case 51:
        nlObjPutUseViewMatrix(&D_0c550020);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4d2010);
        break;
    case 55:
        nlObjPutUseViewMatrix(&D_0c4dcde0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c5836a0);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c499990);
        break;
    default:
        break;
    }
    if (D_0c13daa8 != 0) {
        nlGetTranslate(&D_0c13daac[1]);
    }
    nlPushMatrix(0);
    nlTranslate(1.1603f, 0.1486f, -1.1764f);
    nlGetTranslate(&from);
    fcvRotate(&buf->ang[8]);
    nlPushMatrix(0);
    fcvSolveIK(1, &from, &hand0, &a, &b);
    nlRotateAZ(a);
    putModel(&model[11]);
    switch (kind) {
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bc440);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f8138);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51e450);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c529218);
        break;
    default:
        break;
    }
    nlTranslate(4.051f, 0.0f, 0.0f);
    nlRotateAZ(b);
    putModel(&model[10]);
    nlTranslate(4.2466f, 0.0f, 0.0f);
    fcvRotate(&buf->ang[9]);
    putModel(&model[9]);
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslate(1.1603f, 0.1486f, 1.1764f);
    nlGetTranslate(&from);
    fcvRotate(&buf->ang[10]);
    nlPushMatrix(0);
    fcvSolveIK(1, &from, &hand1, &a, &b);
    nlRotateAZ(a);
    putModel(&model[14]);
    switch (kind) {
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bc8c8);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f85a8);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51e990);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c5296d8);
        break;
    default:
        break;
    }
    nlTranslate(4.051f, 0.0f, 0.0f);
    nlRotateAZ(b);
    putModel(&model[13]);
    nlTranslate(4.2466f, 0.0f, 0.0f);
    fcvRotate(&buf->ang[11]);
    putModel(&model[12]);
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlPopMatrix(1);
}

/* A curve is a count and that many keys; three curves follow each other, for x, y and z. */
void fcvCalcPosition(int *c, float t, VEC *out)
{
    int i, k;
    float u;

    for (i = 0; i < 3; i++) {
        for (k = 0; k < c[0] - 1; k++) {
            if (((CURVE *)c)->key[k].time <= t && ((CURVE *)c)->key[k + 1].time > t) {
                u = (t - ((CURVE *)c)->key[k].time) / (((CURVE *)c)->key[k + 1].time - ((CURVE *)c)->key[k].time);
                ((float *)out)[i] = fcvHermite(&((CURVE *)c)->key[k], &((CURVE *)c)->key[k + 1], u);
                break;
            } else if (((CURVE *)c)->key[k + 1].time == t) {
                ((float *)out)[i] = ((CURVE *)c)->key[k + 1].value;
                break;
            }
        }
        c = c + c[0] * 4 + 1;
    }
}

void fcvCalcAngle(int *c, float t, IROT *out)
{
    int i, k;
    float u;

    for (i = 0; i < 3; i++) {
        for (k = 0; k < c[0] - 1; k++) {
            if (((ACURVE *)c)->key[k].time <= t && ((ACURVE *)c)->key[k + 1].time > t) {
                u = (t - ((ACURVE *)c)->key[k].time) / (((ACURVE *)c)->key[k + 1].time - ((ACURVE *)c)->key[k].time);
                ((int *)out)[i] = fcvHermiteAngle(&((ACURVE *)c)->key[k], &((ACURVE *)c)->key[k + 1], u);
                break;
            } else if (((ACURVE *)c)->key[k + 1].time == t) {
                ((int *)out)[i] = ((ACURVE *)c)->key[k + 1].value;
                break;
            }
        }
        c = c + c[0] * 4 + 1;
    }
}

void fcvTranslateCurve(int *c, float t)
{
    VEC v;

    fcvCalcPosition(c, t, &v);
    nlTranslateV(&v);
}

#define CELL(m, r, c) (*(float *)((int)&m + (r) * 16 + (c) * 4))   /* the address as an int: SHC then steps three registers */

void fcvRotateCurve(int *c, float t)
{
    IROT r;
    float sx, sy, sz, cx, cy, cz;

    fcvCalcAngle(c, t, &r);
    nlFastSinCos(r.x, &sx, &cx);
    nlFastSinCos(r.y, &sy, &cy);
    nlFastSinCos(r.z, &sz, &cz);
    CELL(D_0c13dac4, 0, 0) = cy * cz;
    CELL(D_0c13dac4, 0, 1) = cy * sz;
    CELL(D_0c13dac4, 0, 2) = -sy;
    CELL(D_0c13dac4, 1, 0) = sx * sy * cz - cx * sz;
    CELL(D_0c13dac4, 1, 1) = sx * sy * sz + cx * cz;
    CELL(D_0c13dac4, 1, 2) = sx * cy;
    CELL(D_0c13dac4, 2, 0) = cx * sy * cz + sx * sz;
    CELL(D_0c13dac4, 2, 1) = cx * sy * sz - sx * cz;
    CELL(D_0c13dac4, 2, 2) = cx * cy;
    nlMultiMatrix(&D_0c13dac4);
}

float fcvHermite(KEY *a, KEY *b, float t)
{
    float t2, t3;

    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    t2 = t * t;
    t3 = t * t2;
    return a->value * (2.0f * t3 - 3.0f * t2 + 1.0f) + b->value * (3.0f * t2 - 2.0f * t3)
        + a->out * (t - 2.0f * t2 + t3) + b->in * (t3 - t2);
}

int fcvHermiteAngle(AKEY *a, AKEY *b, float t)
{
    float t2, t3;

    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    t2 = t * t;
    t3 = t * t2;
    return a->value * (2.0f * t3 - 3.0f * t2 + 1.0f) + b->value * (3.0f * t2 - 2.0f * t3)
        + a->out * (t - 2.0f * t2 + t3) + b->in * (t3 - t2);
}

/* Turns the matrix from one joint towards the target and gives the two bend angles of the limb. */
void fcvSolveIK(int leg, VEC *from, VEC *to, int *a, int *b)
{
    float upper[2] = { 2.5079758167266846f, 4.050958633422852f };
    float lower[2] = { 2.514476776123047f, 4.2466278076171875f };
    float upper2[2] = { 6.2899434f, 16.410268783569336f };
    float lower2[2] = { 6.322594165802002f, 18.033849f };
    VEC ax, ay, az;
    VEC vx, vy, vz;
    VEC way, dir;
    float len, len2;
    float c0, c1;

    nlCalcVector(&vecAxisX, &ax);
    nlCalcVector(&D_0c0d43a8, &ay);
    nlCalcVector(&D_0c0d43b4, &az);
    nlSubVector3op(&way, to, from);
    len = nlUnitVectorsd(&way, &vx);
    len2 = len * len;
    nlOuterProduct(&az, &vx, &vy);
    nlOuterProduct(&vx, &vy, &vz);
    dir.x = nlInnerProduct(&vx, &ax);
    dir.y = nlInnerProduct(&vx, &ay);
    dir.z = nlInnerProduct(&vx, &az);
    nlRotateV(&vecAxisX, &dir);
    nlCalcVector(&vecAxisX, &vx);
    nlCalcVector(&D_0c0d43a8, &vy);
    nlCalcVector(&D_0c0d43b4, &vz);
    nlRotateAX(-nlArcTan2(nlInnerProduct(&ay, &vz), nlInnerProduct(&az, &vz)));
    c0 = (upper2[leg] - lower2[leg] + len2) / (upper[leg] * len * 2.0f);
    c1 = (len2 - lower2[leg] - upper2[leg]) / (lower[leg] * upper[leg] * 2.0f);
    *a = nlArcCos(c0);
    *b = -nlArcCos(c1);
}

#define ROTATE_IP(n) { \
    SROT *pa = &ra[n]; \
    SROT *pb = &rb[n]; \
    SROT r; \
    r.x = GetAverageAngle(pa->x, pb->x, s); \
    r.y = GetAverageAngle(pa->y, pb->y, s); \
    r.z = GetAverageAngle(pa->z, pb->z, s); \
    sklRotate(&r); \
}

void SklPlay(MOTION *mot, int kind, int frame, int flag)
{
    OBJ **model = D_0c131eb8[kind];
    VEC *pos;
    SROT *rot;
    OBJ *hat;

    frame = frame % mot->frames;
    pos = (VEC *)((char *)mot - mot->pos) + frame;
    rot = (SROT *)((char *)mot - mot->rot) + frame * 16;

    nlPushMatrix(0);
    if (flag == 0) {
        nlTranslateV(pos);
    } else {
        nlTranslate(0.0f, pos->y, 0.0f);
    }
    sklRotate(&rot[0]);
    nlPushMatrix(0);
    sklRotate(&rot[8]);
    putModel(&model[8]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c567178);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c495c20);
        break;
    case 12:
        nlObjPutUseViewMatrix(&D_0c5a0878);
        break;
    case 17:
        nlObjPutUseViewMatrix(&D_0c4a2c40);
        break;
    case 18:
        nlObjPutUseViewMatrix(&D_0c4a49e0);
        break;
    case 19:
        nlObjPutUseViewMatrix(&D_0c4a68b0);
        break;
    case 20:
        nlObjPutUseViewMatrix(&D_0c4a87c8);
        break;
    case 21:
        nlObjPutUseViewMatrix(&D_0c4aaa40);
        break;
    case 23:
        nlObjPutUseViewMatrix(&D_0c4b15b8);
        break;
    case 29:
        nlObjPutUseViewMatrix(&D_0c4d35a8);
        break;
    case 34:
        nlObjPutUseViewMatrix(&D_0c4ee460);
        break;
    case 37:
        nlObjPutUseViewMatrix(&D_0c5027e8);
        break;
    case 53:
        nlObjPutUseViewMatrix(&D_0c55c470);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4d35a8);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56e778);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c49afa8);
        break;
    default:
        break;
    }
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d4290);
    sklRotate(&rot[1]);
    putModel(&model[1]);
    hat = &D_0c4a9818;
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c5634f8);
        nlObjPutUseViewMatrix(&D_0c5638b8);
        nlObjPutUseViewMatrix(&D_0c563d68);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c572f28);
        nlObjPutUseViewMatrix(&D_0c572d08);
        nlObjPutUseViewMatrix(&D_0c573600);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c492da0);
        nlObjPutUseViewMatrix(&D_0c493068);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c5849b0);
        break;
    case 11:
        nlObjPutUseViewMatrix(&D_0c59e200);
        break;
    case 13:
        nlObjPutUseViewMatrix(&D_0c5a1b78);
        break;
    case 14:
        nlObjPutUseViewMatrix(&D_0c5a3430);
        nlObjPutUseViewMatrix(&D_0c5a3788);
        break;
    case 15:
        nlObjPutUseViewMatrix(&D_0c5a5cd0);
        nlObjPutUseViewMatrix(&D_0c5a6028);
        break;
    case 16:
        nlObjPutUseViewMatrix(&D_0c5a8688);
        break;
    case 17:
        nlObjPutUseViewMatrix(&D_0c4a1dc0);
        break;
    case 19:
        nlObjPutUseViewMatrix(&D_0c4a5a30);
        break;
    case 20:
        nlObjPutUseViewMatrix(&D_0c4a7900);
        break;
    case 21:
        nlObjPutUseViewMatrix(hat);
        break;
    case 22:
        nlObjPutUseViewMatrix(&D_0c4abd18);
        break;
    case 23:
        nlObjPutUseViewMatrix(&D_0c4af058);
        break;
    case 27:
        nlObjPutUseViewMatrix(&D_0c4c5b10);
        nlObjPutUseViewMatrix(&D_0c4c5cf8);
        nlObjPutUseViewMatrix(&D_0c4c5ef8);
        break;
    case 30:
        nlObjPutUseViewMatrix(&D_0c4d6b70);
        nlObjPutUseViewMatrix(&D_0c4d6d60);
        break;
    case 34:
        nlObjPutUseViewMatrix(&D_0c4ec4e8);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f6420);
        break;
    case 39:
        nlObjPutUseViewMatrix(&D_0c50b4e0);
        break;
    case 40:
        nlObjPutUseViewMatrix(&D_0c511448);
        nlObjPutUseViewMatrix(&D_0c5116e8);
        break;
    case 41:
        nlObjPutUseViewMatrix(&D_0c516fd0);
        break;
    case 43:
        nlObjPutUseViewMatrix(&D_0c5227d0);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c527bc8);
        break;
    case 46:
        nlObjPutUseViewMatrix(&D_0c532f58);
        break;
    case 47:
        nlObjPutUseViewMatrix(&D_0c5386f8);
        break;
    case 48:
        nlObjPutUseViewMatrix(&D_0c53e200);
        break;
    case 50:
        nlObjPutUseViewMatrix(&D_0c549570);
        break;
    case 51:
        nlObjPutUseViewMatrix(&D_0c54eb48);
        break;
    case 52:
        nlObjPutUseViewMatrix(&D_0c5548a0);
        break;
    case 54:
        nlObjPutUseViewMatrix(hat);
        break;
    case 55:
        nlObjPutUseViewMatrix(hat);
        break;
    case 56:
        nlObjPutUseViewMatrix(&D_0c5227d0);
        nlObjPutUseViewMatrix(hat);
        break;
    case 57:
        nlObjPutUseViewMatrix(hat);
        break;
    case 58:
        nlObjPutUseViewMatrix(&D_0c5548a0);
        nlObjPutUseViewMatrix(hat);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c569030);
        nlObjPutUseViewMatrix(&D_0c5693f0);
        nlObjPutUseViewMatrix(&D_0c5698a0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c579890);
        nlObjPutUseViewMatrix(&D_0c579670);
        nlObjPutUseViewMatrix(&D_0c5794f0);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c4970a0);
        nlObjPutUseViewMatrix(&D_0c497368);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58b1e0);
        break;
    }
    if (D_0c13daa4[0] != 0) {
        nlGetTranslate(D_0c13daac);
    }
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d429c);
    sklRotate(&rot[4]);
    putModel(&model[4]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c5654d8);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c574ea0);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c586508);
        break;
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bb208);
        break;
    case 32:
        nlObjPutUseViewMatrix(&D_0c4e21f8);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51d520);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56c0e8);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c57cec8);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58dac0);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42a8);
    sklRotate(&rot[3]);
    putModel(&model[3]);
    switch (kind) {
    case 4:
        nlObjPutUseViewMatrix(&D_0c585fa0);
        break;
    case 5:
        nlObjPutUseViewMatrix(&D_0c594548);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58c9e8);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42b4);
    sklRotate(&rot[2]);
    putModel(&model[2]);
    if (D_0c13daa0 != 0) {
        switch (kind) {
        case 33:
            nlObjPutUseViewMatrix(&D_0c4ea2a8);
            break;
        case 36:
            nlObjPutUseViewMatrix(&D_0c4fdd38);
            break;
        default:
            break;
        }
    }
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d42c0);
    sklRotate(&rot[7]);
    putModel(&model[7]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c566cb0);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c5768b8);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c587e40);
        break;
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bb7a8);
        break;
    case 32:
        nlObjPutUseViewMatrix(&D_0c4e2720);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51da80);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56dcc0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c57f2c8);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58fb18);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42cc);
    sklRotate(&rot[6]);
    putModel(&model[6]);
    nlTranslateV(&D_0c0d42d8);
    sklRotate(&rot[5]);
    putModel(&model[5]);
    if (D_0c13daa0 != 0) {
        switch (kind) {
        case 35:
            nlObjPutUseViewMatrix(&D_0c4fa698);
            break;
        default:
            break;
        }
    }
    nlPopMatrix(2);
    nlPushMatrix(0);
    sklRotate(&rot[15]);
    putModel(&model[15]);
    switch (kind) {
    case 2:
        nlObjPutUseViewMatrix(&D_0c5786b8);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c4948e0);
        break;
    case 14:
        nlObjPutUseViewMatrix(&D_0c5a57e8);
        break;
    case 15:
        nlObjPutUseViewMatrix(&D_0c5a8088);
        break;
    case 29:
        nlObjPutUseViewMatrix(&D_0c4d2010);
        break;
    case 31:
        nlObjPutUseViewMatrix(&D_0c4dcde0);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f7c78);
        break;
    case 37:
        nlObjPutUseViewMatrix(&D_0c501220);
        break;
    case 39:
        nlObjPutUseViewMatrix(&D_0c50c828);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c528c18);
        break;
    case 45:
        nlObjPutUseViewMatrix(&D_0c52e6c8);
        break;
    case 46:
        nlObjPutUseViewMatrix(&D_0c533fa8);
        break;
    case 51:
        nlObjPutUseViewMatrix(&D_0c550020);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4d2010);
        break;
    case 55:
        nlObjPutUseViewMatrix(&D_0c4dcde0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c5836a0);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c499990);
        break;
    default:
        break;
    }
    if (D_0c13daa8 != 0) {
        nlGetTranslate(D_0c13dab8);
    }
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d42e4);
    sklRotate(&rot[11]);
    putModel(&model[11]);
    switch (kind) {
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bc440);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f8138);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51e450);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c529218);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42f0);
    sklRotate(&rot[10]);
    putModel(&model[10]);
    nlTranslateV(&D_0c0d42fc);
    sklRotate(&rot[9]);
    putModel(&model[9]);
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d4308);
    sklRotate(&rot[14]);
    putModel(&model[14]);
    switch (kind) {
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bc8c8);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f85a8);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51e990);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c5296d8);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d4314);
    sklRotate(&rot[13]);
    putModel(&model[13]);
    nlTranslateV(&D_0c0d4320);
    sklRotate(&rot[12]);
    putModel(&model[12]);
    nlPopMatrix(3);
}

void SklIpPlay(MOTION *ma, int fa, MOTION *mb, int fb, int kind, int flag, float t)
{
    float s = 1.0f - t;
    OBJ **model = D_0c131eb8[kind];
    SROT *ra;
    SROT *rb;
    VEC v;

    fa %= ma->frames - 1;
    fa++;
    fb %= mb->frames - 1;
    fb++;
    ra = (SROT *)((char *)ma - ma->rot) + fa * 16;
    rb = (SROT *)((char *)mb - mb->rot) + fb * 16;
    nlPushMatrix(0);
    nlGetAverageVector((VEC *)((char *)ma - ma->pos) + fa, (VEC *)((char *)mb - mb->pos) + fb, s, t, &v);
    if (flag == 0) {
        nlTranslateV(&v);
    } else {
        nlTranslate(0.0f, v.y, 0.0f);
    }
    ROTATE_IP(0)
    nlPushMatrix(0);
    ROTATE_IP(8)
    putModel(&model[8]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c567178);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c495c20);
        break;
    case 12:
        nlObjPutUseViewMatrix(&D_0c5a0878);
        break;
    case 17:
        nlObjPutUseViewMatrix(&D_0c4a2c40);
        break;
    case 18:
        nlObjPutUseViewMatrix(&D_0c4a49e0);
        break;
    case 19:
        nlObjPutUseViewMatrix(&D_0c4a68b0);
        break;
    case 20:
        nlObjPutUseViewMatrix(&D_0c4a87c8);
        break;
    case 21:
        nlObjPutUseViewMatrix(&D_0c4aaa40);
        break;
    case 23:
        nlObjPutUseViewMatrix(&D_0c4b15b8);
        break;
    case 29:
        nlObjPutUseViewMatrix(&D_0c4d35a8);
        break;
    case 34:
        nlObjPutUseViewMatrix(&D_0c4ee460);
        break;
    case 37:
        nlObjPutUseViewMatrix(&D_0c5027e8);
        break;
    case 53:
        nlObjPutUseViewMatrix(&D_0c55c470);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4d35a8);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56e778);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c49afa8);
        break;
    default:
        break;
    }
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d4290);
    ROTATE_IP(1)
    putModel(&model[1]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c5634f8);
        nlObjPutUseViewMatrix(&D_0c5638b8);
        nlObjPutUseViewMatrix(&D_0c563d68);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c572f28);
        nlObjPutUseViewMatrix(&D_0c572d08);
        nlObjPutUseViewMatrix(&D_0c573600);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c492da0);
        nlObjPutUseViewMatrix(&D_0c493068);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c5849b0);
        break;
    case 11:
        nlObjPutUseViewMatrix(&D_0c59e200);
        break;
    case 13:
        nlObjPutUseViewMatrix(&D_0c5a1b78);
        break;
    case 14:
        nlObjPutUseViewMatrix(&D_0c5a3430);
        nlObjPutUseViewMatrix(&D_0c5a3788);
        break;
    case 15:
        nlObjPutUseViewMatrix(&D_0c5a5cd0);
        nlObjPutUseViewMatrix(&D_0c5a6028);
        break;
    case 16:
        nlObjPutUseViewMatrix(&D_0c5a8688);
        break;
    case 17:
        nlObjPutUseViewMatrix(&D_0c4a1dc0);
        break;
    case 19:
        nlObjPutUseViewMatrix(&D_0c4a5a30);
        break;
    case 20:
        nlObjPutUseViewMatrix(&D_0c4a7900);
        break;
    case 21:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 22:
        nlObjPutUseViewMatrix(&D_0c4abd18);
        break;
    case 23:
        nlObjPutUseViewMatrix(&D_0c4af058);
        break;
    case 27:
        nlObjPutUseViewMatrix(&D_0c4c5b10);
        nlObjPutUseViewMatrix(&D_0c4c5cf8);
        nlObjPutUseViewMatrix(&D_0c4c5ef8);
        break;
    case 30:
        nlObjPutUseViewMatrix(&D_0c4d6b70);
        nlObjPutUseViewMatrix(&D_0c4d6d60);
        break;
    case 34:
        nlObjPutUseViewMatrix(&D_0c4ec4e8);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f6420);
        break;
    case 39:
        nlObjPutUseViewMatrix(&D_0c50b4e0);
        break;
    case 40:
        nlObjPutUseViewMatrix(&D_0c511448);
        nlObjPutUseViewMatrix(&D_0c5116e8);
        break;
    case 41:
        nlObjPutUseViewMatrix(&D_0c516fd0);
        break;
    case 43:
        nlObjPutUseViewMatrix(&D_0c5227d0);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c527bc8);
        break;
    case 46:
        nlObjPutUseViewMatrix(&D_0c532f58);
        break;
    case 47:
        nlObjPutUseViewMatrix(&D_0c5386f8);
        break;
    case 48:
        nlObjPutUseViewMatrix(&D_0c53e200);
        break;
    case 50:
        nlObjPutUseViewMatrix(&D_0c549570);
        break;
    case 51:
        nlObjPutUseViewMatrix(&D_0c54eb48);
        break;
    case 52:
        nlObjPutUseViewMatrix(&D_0c5548a0);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 55:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 56:
        nlObjPutUseViewMatrix(&D_0c5227d0);
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 57:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 58:
        nlObjPutUseViewMatrix(&D_0c5548a0);
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c569030);
        nlObjPutUseViewMatrix(&D_0c5693f0);
        nlObjPutUseViewMatrix(&D_0c5698a0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c579890);
        nlObjPutUseViewMatrix(&D_0c579670);
        nlObjPutUseViewMatrix(&D_0c5794f0);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c4970a0);
        nlObjPutUseViewMatrix(&D_0c497368);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58b1e0);
        break;
    }
    if (D_0c13daa4[0] != 0) {
        nlGetTranslate(D_0c13daac);
    }
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d429c);
    ROTATE_IP(4)
    putModel(&model[4]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c5654d8);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c574ea0);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c586508);
        break;
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bb208);
        break;
    case 32:
        nlObjPutUseViewMatrix(&D_0c4e21f8);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51d520);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56c0e8);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c57cec8);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58dac0);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42a8);
    ROTATE_IP(3)
    putModel(&model[3]);
    switch (kind) {
    case 4:
        nlObjPutUseViewMatrix(&D_0c585fa0);
        break;
    case 5:
        nlObjPutUseViewMatrix(&D_0c594548);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58c9e8);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42b4);
    ROTATE_IP(2)
    putModel(&model[2]);
    if (D_0c13daa0 != 0) {
        switch (kind) {
        case 33:
            nlObjPutUseViewMatrix(&D_0c4ea2a8);
            break;
        case 36:
            nlObjPutUseViewMatrix(&D_0c4fdd38);
            break;
        default:
            break;
        }
    }
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d42c0);
    ROTATE_IP(7)
    putModel(&model[7]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c566cb0);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c5768b8);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c587e40);
        break;
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bb7a8);
        break;
    case 32:
        nlObjPutUseViewMatrix(&D_0c4e2720);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51da80);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56dcc0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c57f2c8);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58fb18);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42cc);
    ROTATE_IP(6)
    putModel(&model[6]);
    nlTranslateV(&D_0c0d42d8);
    ROTATE_IP(5)
    putModel(&model[5]);
    if (D_0c13daa0 != 0) {
        switch (kind) {
        case 35:
            nlObjPutUseViewMatrix(&D_0c4fa698);
            break;
        default:
            break;
        }
    }
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlPushMatrix(0);
    ROTATE_IP(15)
    putModel(&model[15]);
    switch (kind) {
    case 2:
        nlObjPutUseViewMatrix(&D_0c5786b8);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c4948e0);
        break;
    case 14:
        nlObjPutUseViewMatrix(&D_0c5a57e8);
        break;
    case 15:
        nlObjPutUseViewMatrix(&D_0c5a8088);
        break;
    case 29:
        nlObjPutUseViewMatrix(&D_0c4d2010);
        break;
    case 31:
        nlObjPutUseViewMatrix(&D_0c4dcde0);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f7c78);
        break;
    case 37:
        nlObjPutUseViewMatrix(&D_0c501220);
        break;
    case 39:
        nlObjPutUseViewMatrix(&D_0c50c828);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c528c18);
        break;
    case 45:
        nlObjPutUseViewMatrix(&D_0c52e6c8);
        break;
    case 46:
        nlObjPutUseViewMatrix(&D_0c533fa8);
        break;
    case 51:
        nlObjPutUseViewMatrix(&D_0c550020);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4d2010);
        break;
    case 55:
        nlObjPutUseViewMatrix(&D_0c4dcde0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c5836a0);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c499990);
        break;
    default:
        break;
    }
    if (D_0c13daa8 != 0) {
        nlGetTranslate(D_0c13dab8);
    }
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d42e4);
    ROTATE_IP(11)
    putModel(&model[11]);
    switch (kind) {
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bc440);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f8138);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51e450);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c529218);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42f0);
    ROTATE_IP(10)
    putModel(&model[10]);
    nlTranslateV(&D_0c0d42fc);
    ROTATE_IP(9)
    putModel(&model[9]);
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d4308);
    ROTATE_IP(14)
    putModel(&model[14]);
    switch (kind) {
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bc8c8);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f85a8);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51e990);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c5296d8);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d4314);
    ROTATE_IP(13)
    putModel(&model[13]);
    nlTranslateV(&D_0c0d4320);
    ROTATE_IP(12)
    putModel(&model[12]);
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlPopMatrix(1);
}

void SklSfPlay(MOTION *mot, float t, int kind, int flag)
{
    int a, b;
    float r;

    a = nlFloor(t);
    b = nlCeil(t);
    r = nlFraction(t);
    SklIpPlay(mot, a, mot, b, kind, flag, r);
}

extern int D_0c13db04;
extern int D_0c13db44;
#define CELL(m, r, c) (*(float *)((int)&m + (r) * 16 + (c) * 4))   /* the address as an int: SHC then steps three registers */

void fcvRotate(IROT *r)
{
    float sx, sy, sz, cx, cy, cz;

    nlFastSinCos(r->x, &sx, &cx);
    nlFastSinCos(r->y, &sy, &cy);
    nlFastSinCos(r->z, &sz, &cz);
    CELL(D_0c13db04, 0, 0) = cy * cz;
    CELL(D_0c13db04, 0, 1) = cy * sz;
    CELL(D_0c13db04, 0, 2) = -sy;
    CELL(D_0c13db04, 1, 0) = sx * sy * cz - cx * sz;
    CELL(D_0c13db04, 1, 1) = sx * sy * sz + cx * cz;
    CELL(D_0c13db04, 1, 2) = sx * cy;
    CELL(D_0c13db04, 2, 0) = cx * sy * cz + sx * sz;
    CELL(D_0c13db04, 2, 1) = cx * sy * sz - sx * cz;
    CELL(D_0c13db04, 2, 2) = cx * cy;
    nlMultiMatrix(&D_0c13db04);
}

void sklRotate(SROT *r)
{
    float sx, sy, sz, cx, cy, cz;

    nlFastSinCos(r->x, &sx, &cx);
    nlFastSinCos(r->y, &sy, &cy);
    nlFastSinCos(r->z, &sz, &cz);
    CELL(D_0c13db44, 0, 0) = cy * cz;
    CELL(D_0c13db44, 0, 1) = cy * sz;
    CELL(D_0c13db44, 0, 2) = -sy;
    CELL(D_0c13db44, 1, 0) = sx * sy * cz - cx * sz;
    CELL(D_0c13db44, 1, 1) = sx * sy * sz + cx * cz;
    CELL(D_0c13db44, 1, 2) = sx * cy;
    CELL(D_0c13db44, 2, 0) = cx * sy * cz + sx * sz;
    CELL(D_0c13db44, 2, 1) = cx * sy * sz - sx * cz;
    CELL(D_0c13db44, 2, 2) = cx * cy;
    nlMultiMatrix(&D_0c13db44);
}

#define VROTATE_IP(n) \
    nlGetAverageVector(&va[(n) * 2], &vb[(n) * 2], s, t, &a); \
    nlGetAverageVector(&va[(n) * 2 + 1], &vb[(n) * 2 + 1], s, t, &b); \
    nlUnitVector(&a); \
    nlUnitVector(&b); \
    vsklRotate(&a, &b);

void humanDraw(VMOTION *mot, int kind, int frame, int flag)
{
    OBJ **model = D_0c131eb8[kind];
    VEC *v;
    OBJ *hat;

    frame = frame % (mot->frames - 1) + 1;
    v = mot->data + frame * ((mot->joints + 1) * 2 + 1);

    nlPushMatrix(0);
    if (flag == 0) {
        nlTranslateV(v);
    } else {
        nlTranslate(0.0f, v->y, 0.0f);
    }
    vsklRotate(&v[1], &v[2]);
    v++;
    nlPushMatrix(0);
    vsklRotate(&v[16], &v[17]);
    putModel(&model[8]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c567178);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c495c20);
        break;
    case 12:
        nlObjPutUseViewMatrix(&D_0c5a0878);
        break;
    case 17:
        nlObjPutUseViewMatrix(&D_0c4a2c40);
        break;
    case 18:
        nlObjPutUseViewMatrix(&D_0c4a49e0);
        break;
    case 19:
        nlObjPutUseViewMatrix(&D_0c4a68b0);
        break;
    case 20:
        nlObjPutUseViewMatrix(&D_0c4a87c8);
        break;
    case 21:
        nlObjPutUseViewMatrix(&D_0c4aaa40);
        break;
    case 23:
        nlObjPutUseViewMatrix(&D_0c4b15b8);
        break;
    case 29:
        nlObjPutUseViewMatrix(&D_0c4d35a8);
        break;
    case 34:
        nlObjPutUseViewMatrix(&D_0c4ee460);
        break;
    case 37:
        nlObjPutUseViewMatrix(&D_0c5027e8);
        break;
    case 53:
        nlObjPutUseViewMatrix(&D_0c55c470);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4d35a8);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56e778);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c49afa8);
        break;
    default:
        break;
    }
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d4290);
    vsklRotate(&v[2], &v[3]);
    putModel(&model[1]);
    hat = &D_0c4a9818;
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c5634f8);
        nlObjPutUseViewMatrix(&D_0c5638b8);
        nlObjPutUseViewMatrix(&D_0c563d68);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c572f28);
        nlObjPutUseViewMatrix(&D_0c572d08);
        nlObjPutUseViewMatrix(&D_0c573600);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c492da0);
        nlObjPutUseViewMatrix(&D_0c493068);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c5849b0);
        break;
    case 11:
        nlObjPutUseViewMatrix(&D_0c59e200);
        break;
    case 13:
        nlObjPutUseViewMatrix(&D_0c5a1b78);
        break;
    case 14:
        nlObjPutUseViewMatrix(&D_0c5a3430);
        nlObjPutUseViewMatrix(&D_0c5a3788);
        break;
    case 15:
        nlObjPutUseViewMatrix(&D_0c5a5cd0);
        nlObjPutUseViewMatrix(&D_0c5a6028);
        break;
    case 16:
        nlObjPutUseViewMatrix(&D_0c5a8688);
        break;
    case 17:
        nlObjPutUseViewMatrix(&D_0c4a1dc0);
        break;
    case 19:
        nlObjPutUseViewMatrix(&D_0c4a5a30);
        break;
    case 20:
        nlObjPutUseViewMatrix(&D_0c4a7900);
        break;
    case 21:
        nlObjPutUseViewMatrix(hat);
        break;
    case 22:
        nlObjPutUseViewMatrix(&D_0c4abd18);
        break;
    case 23:
        nlObjPutUseViewMatrix(&D_0c4af058);
        break;
    case 27:
        nlObjPutUseViewMatrix(&D_0c4c5b10);
        nlObjPutUseViewMatrix(&D_0c4c5cf8);
        nlObjPutUseViewMatrix(&D_0c4c5ef8);
        break;
    case 30:
        nlObjPutUseViewMatrix(&D_0c4d6b70);
        nlObjPutUseViewMatrix(&D_0c4d6d60);
        break;
    case 34:
        nlObjPutUseViewMatrix(&D_0c4ec4e8);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f6420);
        break;
    case 39:
        nlObjPutUseViewMatrix(&D_0c50b4e0);
        break;
    case 40:
        nlObjPutUseViewMatrix(&D_0c511448);
        nlObjPutUseViewMatrix(&D_0c5116e8);
        break;
    case 41:
        nlObjPutUseViewMatrix(&D_0c516fd0);
        break;
    case 43:
        nlObjPutUseViewMatrix(&D_0c5227d0);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c527bc8);
        break;
    case 46:
        nlObjPutUseViewMatrix(&D_0c532f58);
        break;
    case 47:
        nlObjPutUseViewMatrix(&D_0c5386f8);
        break;
    case 48:
        nlObjPutUseViewMatrix(&D_0c53e200);
        break;
    case 50:
        nlObjPutUseViewMatrix(&D_0c549570);
        break;
    case 51:
        nlObjPutUseViewMatrix(&D_0c54eb48);
        break;
    case 52:
        nlObjPutUseViewMatrix(&D_0c5548a0);
        break;
    case 54:
        nlObjPutUseViewMatrix(hat);
        break;
    case 55:
        nlObjPutUseViewMatrix(hat);
        break;
    case 56:
        nlObjPutUseViewMatrix(&D_0c5227d0);
        nlObjPutUseViewMatrix(hat);
        break;
    case 57:
        nlObjPutUseViewMatrix(hat);
        break;
    case 58:
        nlObjPutUseViewMatrix(&D_0c5548a0);
        nlObjPutUseViewMatrix(hat);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c569030);
        nlObjPutUseViewMatrix(&D_0c5693f0);
        nlObjPutUseViewMatrix(&D_0c5698a0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c579890);
        nlObjPutUseViewMatrix(&D_0c579670);
        nlObjPutUseViewMatrix(&D_0c5794f0);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c4970a0);
        nlObjPutUseViewMatrix(&D_0c497368);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58b1e0);
        break;
    }
    if (D_0c13daa4[0] != 0) {
        nlGetTranslate(D_0c13daac);
    }
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d429c);
    vsklRotate(&v[8], &v[9]);
    putModel(&model[4]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c5654d8);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c574ea0);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c586508);
        break;
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bb208);
        break;
    case 32:
        nlObjPutUseViewMatrix(&D_0c4e21f8);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51d520);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56c0e8);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c57cec8);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58dac0);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42a8);
    vsklRotate(&v[6], &v[7]);
    putModel(&model[3]);
    switch (kind) {
    case 4:
        nlObjPutUseViewMatrix(&D_0c585fa0);
        break;
    case 5:
        nlObjPutUseViewMatrix(&D_0c594548);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58c9e8);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42b4);
    vsklRotate(&v[4], &v[5]);
    putModel(&model[2]);
    if (D_0c13daa0 != 0) {
        switch (kind) {
        case 33:
            nlObjPutUseViewMatrix(&D_0c4ea2a8);
            break;
        case 36:
            nlObjPutUseViewMatrix(&D_0c4fdd38);
            break;
        default:
            break;
        }
    }
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d42c0);
    vsklRotate(&v[14], &v[15]);
    putModel(&model[7]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c566cb0);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c5768b8);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c587e40);
        break;
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bb7a8);
        break;
    case 32:
        nlObjPutUseViewMatrix(&D_0c4e2720);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51da80);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56dcc0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c57f2c8);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58fb18);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42cc);
    vsklRotate(&v[12], &v[13]);
    putModel(&model[6]);
    nlTranslateV(&D_0c0d42d8);
    vsklRotate(&v[10], &v[11]);
    putModel(&model[5]);
    if (D_0c13daa0 != 0) {
        switch (kind) {
        case 35:
            nlObjPutUseViewMatrix(&D_0c4fa698);
            break;
        default:
            break;
        }
    }
    nlPopMatrix(2);
    vsklRotate(&v[30], &v[31]);
    putModel(&model[15]);
    switch (kind) {
    case 2:
        nlObjPutUseViewMatrix(&D_0c5786b8);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c4948e0);
        break;
    case 14:
        nlObjPutUseViewMatrix(&D_0c5a57e8);
        break;
    case 15:
        nlObjPutUseViewMatrix(&D_0c5a8088);
        break;
    case 29:
        nlObjPutUseViewMatrix(&D_0c4d2010);
        break;
    case 31:
        nlObjPutUseViewMatrix(&D_0c4dcde0);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f7c78);
        break;
    case 37:
        nlObjPutUseViewMatrix(&D_0c501220);
        break;
    case 39:
        nlObjPutUseViewMatrix(&D_0c50c828);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c528c18);
        break;
    case 45:
        nlObjPutUseViewMatrix(&D_0c52e6c8);
        break;
    case 46:
        nlObjPutUseViewMatrix(&D_0c533fa8);
        break;
    case 51:
        nlObjPutUseViewMatrix(&D_0c550020);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4d2010);
        break;
    case 55:
        nlObjPutUseViewMatrix(&D_0c4dcde0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c5836a0);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c499990);
        break;
    default:
        break;
    }
    if (D_0c13daa8 != 0) {
        nlGetTranslate(D_0c13dab8);
    }
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d42e4);
    vsklRotate(&v[22], &v[23]);
    putModel(&model[11]);
    switch (kind) {
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bc440);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f8138);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51e450);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c529218);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42f0);
    vsklRotate(&v[20], &v[21]);
    putModel(&model[10]);
    nlTranslateV(&D_0c0d42fc);
    vsklRotate(&v[18], &v[19]);
    putModel(&model[9]);
    nlPopMatrix(1);
    nlTranslateV(&D_0c0d4308);
    vsklRotate(&v[28], &v[29]);
    putModel(&model[14]);
    switch (kind) {
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bc8c8);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f85a8);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51e990);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c5296d8);
        break;
    default:
        break;
    }
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d4314);
    vsklRotate(&v[26], &v[27]);
    putModel(&model[13]);
    nlTranslateV(&D_0c0d4320);
    vsklRotate(&v[24], &v[25]);
    putModel(&model[12]);
    nlPopMatrix(2);
}

void VSklIpPlay(VMOTION *ma, int fa, VMOTION *mb, int fb, int kind, int flag, float t)
{
    OBJ **model = D_0c131eb8[kind];
    float s = 1.0f - t;
    VEC *va;
    VEC *vb;
    VEC a;
    VEC b;

    fa = fa % (ma->frames - 1) + 1;
    fb = fb % (mb->frames - 1) + 1;
    va = ma->data + fa * 33;
    vb = mb->data + fb * 33;
    nlPushMatrix(0);
    nlGetAverageVector(va, vb, s, t, &a);
    if (flag == 0) {
        nlTranslateV(&a);
    } else {
        nlTranslate(0.0f, a.y, 0.0f);
    }
    nlGetAverageVector(&va[1], &vb[1], s, t, &a);
    nlUnitVector(&a);
    nlGetAverageVector(&va[2], &vb[2], s, t, &b);
    nlUnitVector(&b);
    vsklRotate(&a, &b);
    va++;
    vb++;
    nlPushMatrix(0);
    VROTATE_IP(8)
    putModel(&model[8]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c567178);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c495c20);
        break;
    case 12:
        nlObjPutUseViewMatrix(&D_0c5a0878);
        break;
    case 17:
        nlObjPutUseViewMatrix(&D_0c4a2c40);
        break;
    case 18:
        nlObjPutUseViewMatrix(&D_0c4a49e0);
        break;
    case 19:
        nlObjPutUseViewMatrix(&D_0c4a68b0);
        break;
    case 20:
        nlObjPutUseViewMatrix(&D_0c4a87c8);
        break;
    case 21:
        nlObjPutUseViewMatrix(&D_0c4aaa40);
        break;
    case 23:
        nlObjPutUseViewMatrix(&D_0c4b15b8);
        break;
    case 29:
        nlObjPutUseViewMatrix(&D_0c4d35a8);
        break;
    case 34:
        nlObjPutUseViewMatrix(&D_0c4ee460);
        break;
    case 37:
        nlObjPutUseViewMatrix(&D_0c5027e8);
        break;
    case 53:
        nlObjPutUseViewMatrix(&D_0c55c470);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4d35a8);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56e778);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c49afa8);
        break;
    default:
        break;
    }
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d4290);
    VROTATE_IP(1)
    putModel(&model[1]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c5634f8);
        nlObjPutUseViewMatrix(&D_0c5638b8);
        nlObjPutUseViewMatrix(&D_0c563d68);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c572f28);
        nlObjPutUseViewMatrix(&D_0c572d08);
        nlObjPutUseViewMatrix(&D_0c573600);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c492da0);
        nlObjPutUseViewMatrix(&D_0c493068);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c5849b0);
        break;
    case 11:
        nlObjPutUseViewMatrix(&D_0c59e200);
        break;
    case 13:
        nlObjPutUseViewMatrix(&D_0c5a1b78);
        break;
    case 14:
        nlObjPutUseViewMatrix(&D_0c5a3430);
        nlObjPutUseViewMatrix(&D_0c5a3788);
        break;
    case 15:
        nlObjPutUseViewMatrix(&D_0c5a5cd0);
        nlObjPutUseViewMatrix(&D_0c5a6028);
        break;
    case 16:
        nlObjPutUseViewMatrix(&D_0c5a8688);
        break;
    case 17:
        nlObjPutUseViewMatrix(&D_0c4a1dc0);
        break;
    case 19:
        nlObjPutUseViewMatrix(&D_0c4a5a30);
        break;
    case 20:
        nlObjPutUseViewMatrix(&D_0c4a7900);
        break;
    case 21:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 22:
        nlObjPutUseViewMatrix(&D_0c4abd18);
        break;
    case 23:
        nlObjPutUseViewMatrix(&D_0c4af058);
        break;
    case 27:
        nlObjPutUseViewMatrix(&D_0c4c5b10);
        nlObjPutUseViewMatrix(&D_0c4c5cf8);
        nlObjPutUseViewMatrix(&D_0c4c5ef8);
        break;
    case 30:
        nlObjPutUseViewMatrix(&D_0c4d6b70);
        nlObjPutUseViewMatrix(&D_0c4d6d60);
        break;
    case 34:
        nlObjPutUseViewMatrix(&D_0c4ec4e8);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f6420);
        break;
    case 39:
        nlObjPutUseViewMatrix(&D_0c50b4e0);
        break;
    case 40:
        nlObjPutUseViewMatrix(&D_0c511448);
        nlObjPutUseViewMatrix(&D_0c5116e8);
        break;
    case 41:
        nlObjPutUseViewMatrix(&D_0c516fd0);
        break;
    case 43:
        nlObjPutUseViewMatrix(&D_0c5227d0);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c527bc8);
        break;
    case 46:
        nlObjPutUseViewMatrix(&D_0c532f58);
        break;
    case 47:
        nlObjPutUseViewMatrix(&D_0c5386f8);
        break;
    case 48:
        nlObjPutUseViewMatrix(&D_0c53e200);
        break;
    case 50:
        nlObjPutUseViewMatrix(&D_0c549570);
        break;
    case 51:
        nlObjPutUseViewMatrix(&D_0c54eb48);
        break;
    case 52:
        nlObjPutUseViewMatrix(&D_0c5548a0);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 55:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 56:
        nlObjPutUseViewMatrix(&D_0c5227d0);
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 57:
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 58:
        nlObjPutUseViewMatrix(&D_0c5548a0);
        nlObjPutUseViewMatrix(&D_0c4a9818);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c569030);
        nlObjPutUseViewMatrix(&D_0c5693f0);
        nlObjPutUseViewMatrix(&D_0c5698a0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c579890);
        nlObjPutUseViewMatrix(&D_0c579670);
        nlObjPutUseViewMatrix(&D_0c5794f0);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c4970a0);
        nlObjPutUseViewMatrix(&D_0c497368);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58b1e0);
        break;
    }
    if (D_0c13daa4[0] != 0) {
        nlGetTranslate(D_0c13daac);
    }
    nlGetPushedMatrix(0);
    nlTranslateV(&D_0c0d429c);
    VROTATE_IP(4)
    putModel(&model[4]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c5654d8);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c574ea0);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c586508);
        break;
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bb208);
        break;
    case 32:
        nlObjPutUseViewMatrix(&D_0c4e21f8);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51d520);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56c0e8);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c57cec8);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58dac0);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42a8);
    VROTATE_IP(3)
    putModel(&model[3]);
    switch (kind) {
    case 4:
        nlObjPutUseViewMatrix(&D_0c585fa0);
        break;
    case 5:
        nlObjPutUseViewMatrix(&D_0c594548);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58c9e8);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42b4);
    VROTATE_IP(2)
    putModel(&model[2]);
    if (D_0c13daa0 != 0) {
        switch (kind) {
        case 33:
            nlObjPutUseViewMatrix(&D_0c4ea2a8);
            break;
        case 36:
            nlObjPutUseViewMatrix(&D_0c4fdd38);
            break;
        default:
            break;
        }
    }
    nlGetPushedMatrix(0);
    nlTranslateV(&D_0c0d42c0);
    VROTATE_IP(7)
    putModel(&model[7]);
    switch (kind) {
    case 1:
        nlObjPutUseViewMatrix(&D_0c566cb0);
        break;
    case 2:
        nlObjPutUseViewMatrix(&D_0c5768b8);
        break;
    case 4:
        nlObjPutUseViewMatrix(&D_0c587e40);
        break;
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bb7a8);
        break;
    case 32:
        nlObjPutUseViewMatrix(&D_0c4e2720);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51da80);
        break;
    case 59:
        nlObjPutUseViewMatrix(&D_0c56dcc0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c57f2c8);
        break;
    case 62:
        nlObjPutUseViewMatrix(&D_0c58fb18);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42cc);
    VROTATE_IP(6)
    putModel(&model[6]);
    nlTranslateV(&D_0c0d42d8);
    VROTATE_IP(5)
    putModel(&model[5]);
    if (D_0c13daa0 != 0) {
        switch (kind) {
        case 35:
            nlObjPutUseViewMatrix(&D_0c4fa698);
            break;
        default:
            break;
        }
    }
    nlPopMatrix(2);
    nlPushMatrix(0);
    VROTATE_IP(15)
    putModel(&model[15]);
    switch (kind) {
    case 2:
        nlObjPutUseViewMatrix(&D_0c5786b8);
        break;
    case 3:
        nlObjPutUseViewMatrix(&D_0c4948e0);
        break;
    case 14:
        nlObjPutUseViewMatrix(&D_0c5a57e8);
        break;
    case 15:
        nlObjPutUseViewMatrix(&D_0c5a8088);
        break;
    case 29:
        nlObjPutUseViewMatrix(&D_0c4d2010);
        break;
    case 31:
        nlObjPutUseViewMatrix(&D_0c4dcde0);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f7c78);
        break;
    case 37:
        nlObjPutUseViewMatrix(&D_0c501220);
        break;
    case 39:
        nlObjPutUseViewMatrix(&D_0c50c828);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c528c18);
        break;
    case 45:
        nlObjPutUseViewMatrix(&D_0c52e6c8);
        break;
    case 46:
        nlObjPutUseViewMatrix(&D_0c533fa8);
        break;
    case 51:
        nlObjPutUseViewMatrix(&D_0c550020);
        break;
    case 54:
        nlObjPutUseViewMatrix(&D_0c4d2010);
        break;
    case 55:
        nlObjPutUseViewMatrix(&D_0c4dcde0);
        break;
    case 60:
        nlObjPutUseViewMatrix(&D_0c5836a0);
        break;
    case 61:
        nlObjPutUseViewMatrix(&D_0c499990);
        break;
    default:
        break;
    }
    if (D_0c13daa8 != 0) {
        nlGetTranslate(D_0c13dab8);
    }
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d42e4);
    VROTATE_IP(11)
    putModel(&model[11]);
    switch (kind) {
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bc440);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f8138);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51e450);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c529218);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d42f0);
    VROTATE_IP(10)
    putModel(&model[10]);
    nlTranslateV(&D_0c0d42fc);
    VROTATE_IP(9)
    putModel(&model[9]);
    nlGetPushedMatrix(0);
    nlTranslateV(&D_0c0d4308);
    VROTATE_IP(14)
    putModel(&model[14]);
    switch (kind) {
    case 25:
        nlObjPutUseViewMatrix(&D_0c4bc8c8);
        break;
    case 35:
        nlObjPutUseViewMatrix(&D_0c4f85a8);
        break;
    case 42:
        nlObjPutUseViewMatrix(&D_0c51e990);
        break;
    case 44:
        nlObjPutUseViewMatrix(&D_0c5296d8);
        break;
    default:
        break;
    }
    nlTranslateV(&D_0c0d4314);
    VROTATE_IP(13)
    putModel(&model[13]);
    nlTranslateV(&D_0c0d4320);
    VROTATE_IP(12)
    putModel(&model[12]);
    nlPopMatrix(3);
}

void VSklSfPlay(VMOTION *mot, float t, int kind, int flag)
{
    int a, b;
    float r;

    a = nlFloor(t);
    b = nlCeil(t);
    r = nlFraction(t);
    VSklIpPlay(mot, a, mot, b, kind, flag, r);
}

void vsklRotate(VEC *a, VEC *b)
{
    D_0c13db88 = *a;
    D_0c13db98 = *b;
    nlOuterProduct(a, b, &D_0c13dba8);
    nlMultiMatrix8(&D_0c13db88);
}

int GetAverageAngle(int a, int b, float t)
{
    int d = a - b;

    if ((short)d < (short)d + 0x8000) {
        b += (int)((float)(short)d * t);
    } else {
        b -= (int)((float)((short)b - (short)a) * t);
    }
    return b;
}
