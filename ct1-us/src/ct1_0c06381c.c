/* @unit 0C06381C-0C065008 @data 0C0D40D8-0C0D428C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Camera scripts: camPlayScript, KyaCamera, camSave, camRestore, camGetOn*, camGetOffSelect, camGetOffShot1-4, camGetOffEnd. */

typedef struct tagNLpoint3 {
    float x, y, z;
} NLpoint3;

typedef struct tagAngle3 {
    unsigned short x, y, z;
} Angle3;

typedef struct tagPASSENGER {
    int chara;              /* 0x000 */
    NLpoint3 pos;           /* 0x004 */
    int f010;               /* 0x010 */
    NLpoint3 dir;           /* 0x014 */
    int state;              /* 0x020 */
    int substate;           /* 0x024 */
    int f028;               /* 0x028 */
    int f02c;               /* 0x02c */
    int f030;               /* 0x030 */
    void *f034;             /* 0x034 */
    float f038;             /* 0x038 */
    char fcv[0xCC];         /* 0x03c */
    float f108;             /* 0x108 */
    float f10c;             /* 0x10c */
    int f110;               /* 0x110 */
    float f114;             /* 0x114 */
    int f118;               /* 0x118 */
    float walkSpeed;        /* 0x11c */
    float runSpeed;         /* 0x120 */
    void *f124;             /* 0x124 */
    void *f128;             /* 0x128 */
    int f12c;               /* 0x12c */
    int f130;               /* 0x130 */
    NLpoint3 f134;          /* 0x134 */
    int f140;               /* 0x140 */
    int f144;               /* 0x144 */
    unsigned int kind : 3;  /* 0x148 */
    unsigned int motA : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 2;
    unsigned int b11 : 1;
    unsigned int b12 : 2;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 2;
    unsigned int b23 : 1;
    unsigned int b24 : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 3;
    unsigned int b29 : 1;
    unsigned int b30 : 2;
    int f14c;               /* 0x14c */
    unsigned int f150 : 32; /* 0x150 */
    int rideon;             /* 0x154 */
} tagPASSENGER;

typedef struct tagCAR {
    char pad[0xb4];
    float mat[16];
} tagCAR;

extern tagCAR D_0c176e4c[];
extern NLpoint3 D_0c1775c0;
extern NLpoint3 D_0c1775cc;
extern Angle3 D_0c1775d8;
extern int D_0c1775e0;

extern tagPASSENGER TaxiDriver;
extern NLpoint3 D_0c2aa684;
extern NLpoint3 D_0c2aa690;

extern tagPASSENGER *D_0c2aa9e0;
extern tagPASSENGER *D_0c2aa9e4;
extern int D_0c2aa9e8;
extern NLpoint3 D_0c2aa9ec;
extern NLpoint3 D_0c2aa9f8;
extern Angle3 D_0c2aaa04;
extern int D_0c2aaa10;
extern int D_0c2aaa14;
extern int D_0c2aaa18;
extern int D_0c2aaa28;

extern void camSetMode(int mode);
extern void SetCameraMode(int mode);
extern void camSetEye(NLpoint3 *v, int mode);
extern void camSetTarget(NLpoint3 *v, int mode);
extern void camSetAngles(int x, int y, int z, int mode);

extern void nlCalcPoint(NLpoint3 *src, NLpoint3 *dst);
extern void nlCalcVector(NLpoint3 *src, NLpoint3 *dst);
extern void nlPopMatrix(int n);
extern void nlPushMatrix(void *m);
extern void nlPushUnitMatrix(void);
extern void nlRotateAxe(NLpoint3 *axis, int ang);
extern void nlAddVector3op(NLpoint3 *dst, NLpoint3 *a, NLpoint3 *b);
extern void nlGetAverageVector(NLpoint3 *a, NLpoint3 *b, float wa, float wb, NLpoint3 *dst);
extern float nlInnerProduct(NLpoint3 *a, NLpoint3 *b);
extern float nlLength(NLpoint3 *a, NLpoint3 *b);
extern void nlScaleVector(NLpoint3 *dst, NLpoint3 *src, float s);
extern void nlSubVector(NLpoint3 *dst, NLpoint3 *src);
extern void nlSubVector3op(NLpoint3 *dst, NLpoint3 *a, NLpoint3 *b);
extern float nlUnitVector(NLpoint3 *v);

void camSave(void);
void camRestore(void);
void camGetOnScript(void);
void camGetOnSelect(void);
void camGetOnNear(void);
void camGetOnMid(void);
void camGetOnFar(void);
void camGetOnReturn(void);
void camGetOffScript(void);
void camGetOffSelect(void);
void camGetOffShot1(void);
void camGetOffShot2(void);
void camGetOffShot3(void);
void camGetOffShot4(void);
void camGetOffEnd(void);
extern void Bezier(NLpoint3 *p, NLpoint3 *dst, float t);

void camPlayScript(tagPASSENGER *psg, int mode)
{
    camSave();
    switch (mode) {
    case 0:
        D_0c1775e0 = 9;
        break;
    case 1:
    default:
        D_0c1775e0 = 10;
        break;
    }
    D_0c2aa9e0 = &TaxiDriver;
    D_0c2aa9e4 = psg;
    D_0c2aaa10 = 0;
    D_0c2aaa14 = 0;
    D_0c2aaa18 = 0;
}

void KyaCamera(int kind)
{
    void (*tbl[2])(void) = {
        camGetOnScript,
        camGetOffScript,
    };
    void (*fn)(void) = tbl[kind];
    fn();
}

void camSave(void)
{
    D_0c2aa9e8 = D_0c1775e0;
    D_0c2aa9ec = D_0c1775c0;
    D_0c2aa9f8 = D_0c1775cc;
    D_0c2aaa04 = D_0c1775d8;
}

void camRestore(void)
{
    camSetMode(D_0c2aa9e8);
    camSetEye(&D_0c2aa9ec, 0);
    camSetTarget(&D_0c2aa9f8, 0);
    camSetAngles(D_0c2aaa04.x, D_0c2aaa04.y, D_0c2aaa04.z, 0);
}

void camGetOnScript(void)
{
    void (*tbl[5])(void) = {
        camGetOnSelect,
        camGetOnNear,
        camGetOnMid,
        camGetOnFar,
        camGetOnReturn,
    };
    void (*fn)(void) = tbl[D_0c2aaa14];
    fn();
    D_0c2aaa10++;
}

void camGetOnSelect(void)
{
    float len;

    D_0c2aaa18 = 0;
    len = nlLength(&D_0c2aa9e0->pos, &D_0c2aa9e4->pos);
    if (len < 40.0f) {
        D_0c2aaa14 = 1;
    } else if (len < 80.0f) {
        D_0c2aaa14 = 2;
    } else {
        D_0c2aaa14 = 3;
    }
}

void camGetOnNear(void)
{
    NLpoint3 eye;
    NLpoint3 diff;
    NLpoint3 tgt;

    SetCameraMode(1);
    nlGetAverageVector(&D_0c2aa9ec, &D_0c2aa690, 1.0f, 20.0f, &eye);
    nlGetAverageVector(&eye, &D_0c2aa684, 1.0f, 10.0f, &eye);
    nlSubVector3op(&diff, &eye, &D_0c1775c0);
    nlGetAverageVector(&D_0c1775c0, &diff, 1.0f, 0.1f, &eye);
    camSetEye(&eye, 1);

    nlGetAverageVector(&D_0c2aa9e4->pos, &D_0c2aa684, 1.0f, 10.0f, &tgt);
    nlSubVector3op(&diff, &tgt, &D_0c1775cc);
    nlGetAverageVector(&D_0c1775cc, &diff, 1.0f, 0.3f, &tgt);
    camSetTarget(&tgt, 1);

    if (D_0c2aa9e4->state == 2 && D_0c2aa9e4->substate == 2) {
        D_0c2aaa14 = 4;
    }
    if ((D_0c2aaa28 & 1) == 0) {
        camRestore();
    }
}

void camGetOnMid(void)
{
    NLpoint3 diff;
    NLpoint3 eye;
    NLpoint3 tgt;
    float dot;

    SetCameraMode(1);
    nlSubVector3op(&diff, &D_0c2aa9e4->pos, &D_0c2aa9e0->pos);
    nlUnitVector(&diff);
    nlGetAverageVector(&D_0c2aa9e0->pos, &diff, 1.0f, -20.0f, &eye);
    dot = nlInnerProduct(&D_0c2aa690, &diff);
    if (dot > 0.0f) {
        dot = 0.0f;
    } else {
        dot *= -1.0f;
    }
    nlGetAverageVector(&eye, &D_0c2aa684, 1.0f, 15.0f + dot * 10.0f, &eye);
    nlSubVector3op(&diff, &eye, &D_0c1775c0);
    nlGetAverageVector(&D_0c1775c0, &diff, 1.0f, 0.3f, &eye);
    camSetEye(&eye, 1);

    nlGetAverageVector(&D_0c2aa9e0->pos, &D_0c2aa9e4->pos, 0.5f, 0.5f, &tgt);
    nlGetAverageVector(&tgt, &D_0c2aa684, 1.0f, 10.0f, &tgt);
    nlSubVector3op(&diff, &tgt, &D_0c1775cc);
    nlGetAverageVector(&D_0c1775cc, &diff, 1.0f, 0.3f, &tgt);
    camSetTarget(&tgt, 1);

    if (D_0c2aa9e4->state == 2 && D_0c2aa9e4->substate == 2) {
        D_0c2aaa14 = 4;
    }
    if ((D_0c2aaa28 & 1) == 0) {
        camRestore();
    }
}

void camGetOnFar(void)
{
    camGetOnMid();
}

void camGetOnReturn(void)
{
    NLpoint3 diff;
    NLpoint3 eye;
    NLpoint3 tgt;

    if (D_0c2aa9e4->b16) {
        return;
    }
    SetCameraMode(1);
    nlSubVector3op(&diff, &D_0c2aa9ec, &D_0c1775c0);
    nlGetAverageVector(&D_0c1775c0, &diff, 1.0f, 0.05f, &eye);
    camSetEye(&eye, 1);

    nlSubVector3op(&diff, &D_0c2aa9f8, &D_0c1775cc);
    nlGetAverageVector(&D_0c1775cc, &diff, 1.0f, 0.05f, &tgt);
    camSetTarget(&tgt, 1);

    if ((D_0c2aaa28 & 1) == 0) {
        camRestore();
    }
}

void camGetOffScript(void)
{
    void (*tbl[6])(void) = {
        camGetOffSelect,
        camGetOffShot1,
        camGetOffShot2,
        camGetOffShot3,
        camGetOffShot4,
        camGetOffEnd,
    };
    void (*fn)(void) = tbl[D_0c2aaa14];
    fn();
    D_0c2aaa10++;
}

void camGetOffSelect(void)
{
    switch (D_0c2aa9e4->b9) {
    case 0:
        switch (D_0c2aa9e4->f110) {
        case 0x0c956fcc:
        case 0x0c95a230:
        case 0x0c95d7c4:
        case 0x0c960308:
        case 0x0c962f0c:
        case 0x0c9659c0:
        case 0x0c9684a4:
        case 0x0c96b138:
            D_0c2aaa14 = 1;
            break;
        case 0x0c96de8c:
        case 0x0c9702c0:
            D_0c2aaa14 = 2;
            break;
        default:
            D_0c2aaa14 = 3;
            break;
        }
        break;
    case 1:
        D_0c2aaa14 = 4;
        break;
    case 2:
        D_0c2aaa14 = 4;
        break;
    }
    D_0c2aaa18 = 0;
}

void camGetOffShot1(void)
{
    NLpoint3 tbl_eye[4] = {
        { -13.22f, 25.15f,  7.59f },
        {  17.07f,  8.37f, 34.60f },
        {  30.21f,  9.91f, 12.84f },
        {   0.00f,  9.31f,-30.98f },
    };
    NLpoint3 tbl_tgt[4] = {
        {   0.00f, 11.70f, -2.20f },
        {  -8.47f,  9.28f,  8.54f },
        {  13.66f,  8.33f,-13.21f },
        {  14.11f,  6.80f, -0.70f },
    };

    SetCameraMode(1);
    switch (D_0c2aaa18) {
    case 0:
        {
            NLpoint3 eye, tgt;
        nlPushMatrix(D_0c176e4c[0].mat);
        nlCalcPoint(&tbl_eye[0], &eye);
        nlCalcPoint(&tbl_tgt[0], &tgt);
        nlPopMatrix(1);
        camSetEye(&eye, 0);
        camSetTarget(&tgt, 0);
        D_0c2aaa18++;
        }
        break;
    case 1:
        {
            NLpoint3 eye, tgt, vec;
        nlSubVector3op(&vec, &D_0c1775c0, &D_0c1775cc);
        nlPushUnitMatrix();
        nlRotateAxe(&D_0c2aa684, -816);
        nlCalcVector(&vec, &vec);
        nlPopMatrix(1);
        nlAddVector3op(&eye, &D_0c1775cc, &vec);
        eye.y -= 0.2f;
        camSetEye(&eye, 0);
        if (D_0c2aaa10 >= 80) {
            D_0c2aaa18++;
        }
        }
        break;
    case 2:
        {
            NLpoint3 eye, tgt;
        nlPushMatrix(D_0c176e4c[0].mat);
        eye.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_eye[1].x;
        eye.y = tbl_eye[1].y;
        eye.z = tbl_eye[1].z;
        nlCalcPoint(&eye, &eye);
        camSetEye(&eye, 0);
        tgt.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_tgt[1].x;
        tgt.y = tbl_tgt[1].y;
        tgt.z = tbl_tgt[1].z;
        nlCalcPoint(&tgt, &tgt);
        camSetTarget(&tgt, 0);
        nlPopMatrix(1);
        D_0c2aaa18++;
        }
        break;
    case 3:
        {
            NLpoint3 eye, tgt, vec, p1, p2;
        nlPushMatrix(D_0c176e4c[0].mat);
        eye.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_eye[1].x;
        eye.y = tbl_eye[1].y;
        eye.z = tbl_eye[1].z;
        nlCalcPoint(&eye, &p1);
        eye.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_eye[2].x;
        eye.y = tbl_eye[2].y;
        eye.z = tbl_eye[2].z;
        nlCalcPoint(&eye, &p2);
        nlSubVector(&p2, &p1);
        nlScaleVector(&vec, &p2, 1.0f / 60.0f);
        nlAddVector3op(&eye, &D_0c1775c0, &vec);
        camSetEye(&eye, 0);

        tgt.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_tgt[1].x;
        tgt.y = tbl_tgt[1].y;
        tgt.z = tbl_tgt[1].z;
        nlCalcPoint(&tgt, &p1);
        tgt.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_tgt[2].x;
        tgt.y = tbl_tgt[2].y;
        tgt.z = tbl_tgt[2].z;
        nlCalcPoint(&tgt, &p2);
        nlSubVector(&p2, &p1);
        nlScaleVector(&vec, &p2, 1.0f / 60.0f);
        nlAddVector3op(&tgt, &D_0c1775cc, &vec);
        camSetTarget(&tgt, 0);

        if (D_0c2aaa10 >= 140) {
            D_0c2aaa18++;
        }
        nlPopMatrix(1);
        }
        break;
    case 4:
        {
            NLpoint3 eye, tgt, vec, p1;
        nlPushMatrix(D_0c176e4c[0].mat);
        p1.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_eye[3].x;
        p1.y = tbl_eye[3].y;
        p1.z = tbl_eye[3].z;
        nlCalcPoint(&p1, &eye);
        camSetEye(&eye, 0);
        p1.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_tgt[3].x;
        p1.y = tbl_tgt[3].y;
        p1.z = tbl_tgt[3].z;
        nlCalcPoint(&p1, &tgt);
        camSetTarget(&tgt, 0);
        nlPopMatrix(1);
        D_0c2aaa18++;
        }
        break;
    case 5:
        {
            NLpoint3 eye, tgt, vec;
        nlSubVector3op(&vec, &D_0c2aa9ec, &D_0c1775c0);
        nlGetAverageVector(&D_0c1775c0, &vec, 1.0f, 0.08f, &eye);
        camSetEye(&eye, 0);
        nlSubVector3op(&vec, &D_0c2aa9f8, &D_0c1775cc);
        nlGetAverageVector(&D_0c1775cc, &vec, 1.0f, 0.08f, &tgt);
        camSetTarget(&tgt, 0);
        }
        break;
    }
    if ((D_0c2aaa28 & 2) == 0) {
        camRestore();
    }
}

void camGetOffShot2(void)
{
    NLpoint3 tbl_eye[5] = {
        { -17.28f, 50.57f,-22.62f },
        { -26.60f,  7.39f,-19.73f },
        { -34.16f, 22.31f,  4.89f },
        {   0.00f,  0.00f,  0.00f },
        {   0.00f,  9.31f,-30.98f },
    };
    NLpoint3 tbl_tgt[5] = {
        {  -4.88f,  8.75f,-10.04f },
        { -13.69f, 12.93f, -9.45f },
        {   0.00f,  7.18f, -1.56f },
        { -10.20f, 10.18f, -1.56f },
        {  14.11f,  6.80f, -0.70f },
    };
    NLpoint3 eye;
    NLpoint3 tgt;
    NLpoint3 vec;
    NLpoint3 tmp;
    NLpoint3 unused;
    float w;

    SetCameraMode(1);
    switch (D_0c2aaa18) {
    case 0:
        nlPushMatrix(D_0c176e4c[0].mat);
        nlCalcPoint(&tbl_eye[0], &eye);
        nlCalcPoint(&tbl_tgt[0], &tgt);
        nlPopMatrix(1);
        camSetEye(&eye, 0);
        camSetTarget(&tgt, 0);
        D_0c2aaa18++;
        break;
    case 1:
        w = (float)D_0c2aaa10 * 0.15f / 100.0f;
        nlPushMatrix(D_0c176e4c[0].mat);
        tmp.x = (D_0c2aa9e4->b5 ? -1.0f : 1.0f) * tbl_eye[1].x;
        tmp.y = tbl_eye[1].y;
        tmp.z = tbl_eye[1].z;
        nlCalcPoint(&tmp, &eye);
        nlSubVector3op(&vec, &eye, &D_0c1775c0);
        nlGetAverageVector(&D_0c1775c0, &vec, 1.0f, w, &eye);
        camSetEye(&eye, 0);

        tmp.x = (D_0c2aa9e4->b5 ? -1.0f : 1.0f) * tbl_tgt[1].x;
        tmp.y = tbl_tgt[1].y;
        tmp.z = tbl_tgt[1].z;
        nlCalcPoint(&tmp, &tgt);
        nlSubVector3op(&vec, &tgt, &D_0c1775cc);
        nlGetAverageVector(&D_0c1775cc, &vec, 1.0f, w, &tgt);
        camSetTarget(&tgt, 0);
        nlPopMatrix(1);
        if (D_0c2aaa10 >= 100) {
            D_0c2aaa18++;
        }
        break;
    case 2:
        nlPushMatrix(D_0c176e4c[0].mat);
        tmp.x = (D_0c2aa9e4->b5 ? -1.0f : 1.0f) * tbl_eye[2].x;
        tmp.y = tbl_eye[2].y;
        tmp.z = tbl_eye[2].z;
        nlCalcPoint(&tmp, &eye);
        tmp.x = (D_0c2aa9e4->b5 ? -1.0f : 1.0f) * tbl_tgt[2].x;
        tmp.y = tbl_tgt[2].y;
        tmp.z = tbl_tgt[2].z;
        nlCalcPoint(&tmp, &tgt);
        nlPopMatrix(1);
        camSetEye(&eye, 0);
        camSetTarget(&tgt, 0);
        D_0c2aaa18++;
        break;
    case 3:
        nlPushMatrix(D_0c176e4c[0].mat);
        tmp.x = (D_0c2aa9e4->b5 ? -1.0f : 1.0f) * tbl_tgt[3].x;
        tmp.y = tbl_tgt[3].y;
        tmp.z = tbl_tgt[3].z;
        nlCalcPoint(&tmp, &tgt);
        nlSubVector3op(&tmp, &tgt, &D_0c1775cc);
        nlScaleVector(&vec, &tmp, 0.035f);
        nlAddVector3op(&tgt, &D_0c1775cc, &vec);
        camSetTarget(&tgt, 0);
        nlPopMatrix(1);

        nlPushUnitMatrix();
        nlSubVector3op(&vec, &D_0c1775c0, &tgt);
        nlRotateAxe(&D_0c2aa684, D_0c2aa9e4->b5 ? -376 : 376);
        nlCalcVector(&vec, &tmp);
        w = nlUnitVector(&tmp);
        nlScaleVector(&vec, &tmp, w + 0.1f);
        nlAddVector3op(&eye, &D_0c1775cc, &vec);
        eye.y -= 2.0f / 9.0f;
        camSetEye(&eye, 0);
        nlPopMatrix(1);
        if (D_0c2aaa10 >= 145) {
            D_0c2aaa18++;
        }
        break;
    case 4:
        if (D_0c2aaa10 >= 150) {
            D_0c2aaa18++;
        }
        break;
    case 5:
        nlPushMatrix(D_0c176e4c[0].mat);
        tmp.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_eye[4].x;
        tmp.y = tbl_eye[4].y;
        tmp.z = tbl_eye[4].z;
        nlCalcPoint(&tmp, &eye);
        camSetEye(&eye, 0);
        tmp.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_tgt[4].x;
        tmp.y = tbl_tgt[4].y;
        tmp.z = tbl_tgt[4].z;
        nlCalcPoint(&tmp, &tgt);
        camSetTarget(&tgt, 0);
        nlPopMatrix(1);
        D_0c2aaa18++;
        break;
    case 6:
        if (D_0c2aaa10 >= 147) {
            D_0c2aaa18++;
        }
        break;
    case 7:
        nlSubVector3op(&vec, &D_0c2aa9ec, &D_0c1775c0);
        nlGetAverageVector(&D_0c1775c0, &vec, 1.0f, 0.08f, &eye);
        camSetEye(&eye, 0);
        nlSubVector3op(&vec, &D_0c2aa9f8, &D_0c1775cc);
        nlGetAverageVector(&D_0c1775cc, &vec, 1.0f, 0.08f, &tgt);
        camSetTarget(&tgt, 0);
        break;
    }
    if ((D_0c2aaa28 & 2) == 0) {
        camRestore();
    }
}

void camGetOffShot3(void)
{
    NLpoint3 tbl_eye[5] = {
        {  17.07f,  8.37f, 34.60f },
        {  30.21f,  9.91f, 12.84f },
        {   0.00f,  0.00f,  0.00f },
        {   4.67f, 24.49f,-25.87f },
        {   0.00f,  9.31f,-30.98f },
    };
    NLpoint3 tbl_tgt[5] = {
        {  -8.47f,  9.28f,  8.54f },
        {  13.66f,  8.33f,-13.21f },
        {   0.00f, 12.00f,  0.00f },
        {   9.88f, 10.95f, -1.12f },
        {  14.11f,  6.80f, -0.70f },
    };
    float len;

    SetCameraMode(1);
    switch (D_0c2aaa18) {
    case 0:
        {
            NLpoint3 eye, tgt, vec, p1;
        nlPushMatrix(D_0c176e4c[0].mat);
        p1.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_eye[0].x;
        p1.y = tbl_eye[0].y;
        p1.z = tbl_eye[0].z;
        nlCalcPoint(&p1, &eye);
        camSetEye(&eye, 0);
        p1.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_tgt[0].x;
        p1.y = tbl_tgt[0].y;
        p1.z = tbl_tgt[0].z;
        nlCalcPoint(&p1, &tgt);
        camSetTarget(&tgt, 0);
        nlPopMatrix(1);
        D_0c2aaa18++;
        }
        break;
    case 1:
        {
            NLpoint3 eye, tgt, vec, p1, p2;
        nlPushMatrix(D_0c176e4c[0].mat);
        eye.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_eye[0].x;
        eye.y = tbl_eye[0].y;
        eye.z = tbl_eye[0].z;
        nlCalcPoint(&eye, &p1);
        eye.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_eye[1].x;
        eye.y = tbl_eye[1].y;
        eye.z = tbl_eye[1].z;
        nlCalcPoint(&eye, &p2);
        nlSubVector(&p2, &p1);
        nlScaleVector(&vec, &p2, 1.0f / 60.0f);
        nlAddVector3op(&eye, &D_0c1775c0, &vec);
        camSetEye(&eye, 0);

        tgt.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_tgt[0].x;
        tgt.y = tbl_tgt[0].y;
        tgt.z = tbl_tgt[0].z;
        nlCalcPoint(&tgt, &p1);
        tgt.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_tgt[1].x;
        tgt.y = tbl_tgt[1].y;
        tgt.z = tbl_tgt[1].z;
        nlCalcPoint(&tgt, &p2);
        nlSubVector(&p2, &p1);
        nlScaleVector(&vec, &p2, 1.0f / 60.0f);
        nlAddVector3op(&tgt, &D_0c1775cc, &vec);
        camSetTarget(&tgt, 0);
        nlPopMatrix(1);
        if (D_0c2aaa10 >= 60) {
            D_0c2aaa18++;
        }
        }
        break;
    case 2:
        {
            NLpoint3 eye, tgt, vec, p1;
        nlPushMatrix(D_0c176e4c[0].mat);
        p1.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_eye[3].x;
        p1.y = tbl_eye[3].y;
        p1.z = tbl_eye[3].z;
        nlCalcPoint(&p1, &eye);
        camSetEye(&eye, 0);
        p1.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_tgt[3].x;
        p1.y = tbl_tgt[3].y;
        p1.z = tbl_tgt[3].z;
        nlCalcPoint(&p1, &tgt);
        camSetTarget(&tgt, 0);
        nlPopMatrix(1);
        D_0c2aaa18++;
        }
        break;
    case 3:
        {
            NLpoint3 eye, tgt, vec;
        nlPushMatrix(D_0c176e4c[0].mat);
        nlCalcPoint(&tbl_tgt[2], &tgt);
        nlSubVector3op(&vec, &tgt, &D_0c1775cc);
        nlScaleVector(&vec, &vec, 0.01f);
        nlAddVector3op(&tgt, &D_0c1775cc, &vec);
        camSetTarget(&tgt, 0);
        nlPopMatrix(1);

        nlSubVector3op(&vec, &D_0c1775c0, &D_0c1775cc);
        nlPushUnitMatrix();
        nlRotateAxe(&D_0c2aa684, D_0c2aa9e4->b5 ? 512 : -512);
        nlCalcVector(&vec, &vec);
        nlPopMatrix(1);
        len = nlUnitVector(&vec);
        nlScaleVector(&vec, &vec, len + (-0.05f));
        nlAddVector3op(&eye, &D_0c1775cc, &vec);
        eye.y -= 0.2f;
        camSetEye(&eye, 0);
        if (D_0c2aaa10 >= 120) {
            D_0c2aaa18++;
        }
        }
        break;
    case 4:
        if (D_0c2aaa10 >= 123) {
            D_0c2aaa18++;
        }
        break;
    case 5:
        {
            NLpoint3 eye, tgt, vec, p1;
        nlPushMatrix(D_0c176e4c[0].mat);
        p1.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_eye[4].x;
        p1.y = tbl_eye[4].y;
        p1.z = tbl_eye[4].z;
        nlCalcPoint(&p1, &eye);
        camSetEye(&eye, 0);
        p1.x = (D_0c2aa9e4->b5 ? 1.0f : -1.0f) * tbl_tgt[4].x;
        p1.y = tbl_tgt[4].y;
        p1.z = tbl_tgt[4].z;
        nlCalcPoint(&p1, &tgt);
        camSetTarget(&tgt, 0);
        nlPopMatrix(1);
        D_0c2aaa18++;
        }
        break;
    case 6:
        {
            NLpoint3 eye, tgt, vec;
        nlSubVector3op(&vec, &D_0c2aa9ec, &D_0c1775c0);
        nlGetAverageVector(&D_0c1775c0, &vec, 1.0f, 0.08f, &eye);
        camSetEye(&eye, 0);
        nlSubVector3op(&vec, &D_0c2aa9f8, &D_0c1775cc);
        nlGetAverageVector(&D_0c1775cc, &vec, 1.0f, 0.08f, &tgt);
        camSetTarget(&tgt, 0);
        }
        break;
    }
    if ((D_0c2aaa28 & 2) == 0) {
        camRestore();
    }
}

void camGetOffShot4(void)
{
    NLpoint3 eye, tgt, p, diff;

    SetCameraMode(1);
    nlPushMatrix(D_0c176e4c[0].mat);
    if (D_0c2aaa10 > 7 && D_0c2aaa10 < 80) {
        NLpoint3 dir[2] = {
            {   0.0f,  50.0f,   5.0f },
            {  50.0f,  50.0f,  -5.0f },
        };
        NLpoint3 from = {  17.0f,   2.0f,  32.0f };
        NLpoint3 to = {  10.0f,   5.0f, -15.0f };
        NLpoint3 bez[4];

        if (!D_0c2aa9e4->b5) {
            dir[0].x *= -1.0f;
            dir[1].x *= -1.0f;
            from.x *= -1.0f;
            to.x *= -1.0f;
        }
        bez[0] = D_0c2aa9ec;
        nlCalcPoint(&from, &bez[3]);
        nlCalcVector(&dir[0], &p);
        nlAddVector3op(&bez[1], &bez[0], &p);
        nlCalcVector(&dir[1], &p);
        nlAddVector3op(&bez[2], &bez[3], &p);
        Bezier(bez, &p, (D_0c2aaa10 - 7) / 72.0f);
        nlSubVector3op(&diff, &p, &D_0c1775c0);
        nlGetAverageVector(&D_0c1775c0, &diff, 1.0f, 0.3f, &eye);
        camSetEye(&eye, 1);
        nlCalcPoint(&to, &p);
        nlSubVector3op(&diff, &p, &D_0c1775cc);
        nlGetAverageVector(&D_0c1775cc, &diff, 1.0f, 0.05f, &tgt);
        camSetTarget(&tgt, 1);
    } else if (D_0c2aaa10 > 110) {
        nlSubVector3op(&p, &D_0c2aa9ec, &D_0c1775c0);
        nlGetAverageVector(&D_0c1775c0, &p, 1.0f, 0.05f, &eye);
        camSetEye(&eye, 1);
        nlSubVector3op(&p, &D_0c2aa9f8, &D_0c1775cc);
        nlGetAverageVector(&D_0c1775cc, &p, 1.0f, 0.05f, &tgt);
        camSetTarget(&tgt, 1);
    }
    nlPopMatrix(1);
    if ((D_0c2aaa28 & 2) == 0) {
        camRestore();
    }
}

void camGetOffEnd(void)
{
    if ((D_0c2aaa28 & 2) == 0) {
        camRestore();
    }
}
