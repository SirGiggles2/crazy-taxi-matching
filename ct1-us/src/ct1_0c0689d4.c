/* @unit 0C0689D4-0C06A1FA +r01 -round=zero -extra=a=400 -macsave=1 */
/* Skeleton animation, second form: the motion holds two axis vectors per joint instead of three angles. */
typedef struct { float x, y, z; } VEC;
typedef int OBJ;
typedef struct {
    unsigned int frames;
    int joints;
    VEC *data;          /* per frame: the root position, then two axis vectors for each joint */
} MOTION;

void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlGetPushedMatrix(int n);
void nlTranslate(float x, float y, float z);
void nlTranslateV(VEC *v);
void nlGetTranslate(VEC *v);
void nlObjPutUseViewMatrix(OBJ *obj);
void nlGetAverageVector(VEC *a, VEC *b, float fa, float fb, VEC *out);
void nlUnitVector(VEC *v);
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
void nlMultiMatrix8(void *m);
float nlFloor(float x);
float nlCeil(float x);
float nlFraction(float x);
void vsklRotate(VEC *a, VEC *b);

extern OBJ **D_0c131eb8[];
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
extern int D_0c13daa0;
extern int D_0c13daa4[];
extern int D_0c13daa8;
extern VEC D_0c13daac[];
extern VEC D_0c13dab8[];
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

#define ROTATE_IP(n) \
    nlGetAverageVector(&va[(n) * 2], &vb[(n) * 2], s, t, &a); \
    nlGetAverageVector(&va[(n) * 2 + 1], &vb[(n) * 2 + 1], s, t, &b); \
    nlUnitVector(&a); \
    nlUnitVector(&b); \
    vsklRotate(&a, &b);

void humanDraw(MOTION *mot, int kind, int frame, int flag)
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

void VSklIpPlay(MOTION *ma, int fa, MOTION *mb, int fb, int kind, int flag, float t)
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
    nlGetPushedMatrix(0);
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
    nlGetPushedMatrix(0);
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
    nlPopMatrix(2);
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
    nlGetPushedMatrix(0);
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
    nlPopMatrix(3);
}

void VSklSfPlay(MOTION *mot, float t, int kind, int flag)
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
