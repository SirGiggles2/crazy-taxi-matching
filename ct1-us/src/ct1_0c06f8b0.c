/* @unit 0C06F8B0-0C07125C @data 0C0D4E34-0C0D4F40 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C06F8B0-0C07125C: customers (tagPASSENGER): the last two frame states, their place on the ground, motions and models,
 * the marker, the time left on the screen, and the customer after the ride (EndPsg).
 * Sega's file starts further up (0C06D5F4 or before): ct1_0c06d5f4.c in front is not finished.
 * Psg_SetMoveSpeed to psgPutShadow, psgTimeDispExec and psgRoadCheck were linked before as ct1_0c06fdbc.c and ct1_0c070770.c;
 * first draft of the front of 0C06FDBC-0C070150 from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct tagNLpoint3 { float x, y, z; } NLpoint3;
typedef struct { int x, y, z; } ANGLE;

typedef struct {                    /* 0xCC, one pose */
    NLpoint3 pos[5];
    ANGLE ang[12];                  /* 0x3c */
} tagFCVIPBUFFER;

typedef struct { int no; float time; } TRACK;

typedef struct {                    /* event of a waiting customer */
    int pad000[5];
    int *f014;                      /* 0x014 */
    char pad018[0x178 - 0x18];
    float vy;                       /* 0x178, the marker bounces */
    float y;                        /* 0x17c */
    unsigned short ang;             /* 0x180 */
    char pad182[0x194 - 0x182];
    float far;                      /* 0x194, 0 to 1: colour */
    int *f198;                      /* 0x198 */
} WAITING;

typedef struct tagPASSENGER {
    int chara;                      /* 0x000 */
    NLpoint3 pos;                   /* 0x004 */
    int f010;                       /* 0x010, direction */
    NLpoint3 dir;                   /* 0x014 */
    int state;                      /* 0x020 */
    int substate;                   /* 0x024 */
    NLpoint3 *f028;                 /* 0x028 */
    int f02c;                       /* 0x02c */
    int f030;                       /* 0x030 */
    int *f034;                      /* 0x034, motion: frames, joints, table of root places */
    float f038;                     /* 0x038, frame */
    tagFCVIPBUFFER fcv;             /* 0x03c */
    float f108;                     /* 0x108 */
    float f10c;                     /* 0x10c */
    int *f110;                      /* 0x110 */
    float f114;                     /* 0x114 */
    tagFCVIPBUFFER *f118;           /* 0x118 */
    float walkSpeed;                /* 0x11c */
    float runSpeed;                 /* 0x120 */
    TRACK *f124;                    /* 0x124, times of a model part */
    TRACK *f128;                    /* 0x128 */
    int f12c;                       /* 0x12c */
    int f130;                       /* 0x130 */
    NLpoint3 f134;                  /* 0x134 */
    int f140;                       /* 0x140 */
    WAITING *f144;                  /* 0x144 */
    unsigned int b0 : 1;            /* 0x148, from the most significant bit */
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int motA : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;            /* side of the car */
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 2;
    unsigned int b11 : 1;
    unsigned int b12 : 2;
    unsigned int b14 : 1;           /* the sound of this motion was sent */
    unsigned int b15 : 1;
    unsigned int b16 : 1;           /* moving over to the next motion */
    unsigned int b17 : 1;           /* standing */
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 2;
    unsigned int b23 : 1;
    unsigned int b24 : 1;           /* the ride may go on */
    unsigned int b25 : 1;
    unsigned int b26 : 6;
    int f14c;                       /* 0x14c */
    unsigned int f150 : 32;         /* 0x150 */
    int rideon;                     /* 0x154 */
} tagPASSENGER;

typedef struct {
    char pad000[0x20];
    int hit;                        /* 0x020, bits: what the car ran into */
    char pad024[0x30];
    int driving;                    /* 0x054 */
    int small;                      /* 0x058 */
    char pad05c[0x1c];
    NLpoint3 pos;                   /* 0x078 */
    char pad084[0x30];
    float mat[16];                  /* 0x0b4 */
    char pad0f4[0x15c - 0xf4];
    float speed;                    /* 0x15c */
    char pad160[0x198 - 0x160];
    short f198;                     /* 0x198 */
} CAR;

typedef struct {
    NLpoint3 pos;                   /* 0x00 */
    NLpoint3 vec;                   /* 0x0c */
    float dist;                     /* 0x18 */
    int flag;                       /* 0x1c */
} GROUND;

typedef struct { float up; ANGLE a, b; } SWING;    /* speeds of a seated customer */
typedef struct { char pad00[44]; unsigned char port; char pad2d[3]; } PAD;

extern CAR D_0c176e4c[];            /* Car_Data */
extern PAD D_0c1ebf6c[];
extern NLpoint3 D_0c2aa678, D_0c2aa684, D_0c2aa690;     /* TaxiDriver: axes of the car */
extern NLpoint3 D_0c2aa720;         /* TaxiDriver: acceleration */
extern tagFCVIPBUFFER D_0c2ab17c[7];
extern SWING D_0c2ab710[7];
extern NLpoint3 D_0c0d43b4;         /* 0, 0, 1 */
extern NLpoint3 D_0c0d43d8;         /* 0, 0, -1 */
extern NLpoint3 D_0c0d43e8[4];      /* where the customer gets on */
extern NLpoint3 D_0c13e0c4[7];      /* seats of the stage coach */
extern NLpoint3 **D_0c13e0b8[];
extern int *D_0c0d44f0[];        /* running motion, first kind is 23 */
extern int D_0c2ab7d4;              /* way of getting on */
extern int D_0c2aaa28;
extern float D_0c13dbe8;
extern int D_0c13dbec;
extern int D_0c13daa0, D_0c13daa4, D_0c13daa8;
extern int CourseMode;
extern int MiniGame_No;
extern int D_0c1ebf30;
extern int D_0c1ec4b4;              /* time left */
extern int D_0c1ec4ec;
extern int D_0c1ec4f4;
extern int mot_0c956fcc[], mot_0c95a230[], mot_0c95d7c4[], mot_0c960308[], mot_0c962f0c[], mot_0c9659c0[], mot_0c9684a4[], mot_0c96b138[];
extern int mot_0c9891b0[], mot_0c98b054[], mot_0c98cef8[], mot_0c98e9ac[], mot_0c990460[], mot_0c992634[], mot_0c998e20[], mot_0c99ad04[];
extern int mot_0c9944d8[], mot_0c99697c[], mot_0c9c0a30[], mot_0c9c20a4[], mot_0c9bbd68[], mot_0c9be3cc[];

float _builtin_sqrtf(float x);
float _builtin_fabsf(float x);
void nlPushMatrix(int m);
void nlPopMatrix(int n);
void nlGetPushedMatrix(int n);
void nlMultiMatrix(float *m);
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlRotateAZ(int a);
void nlTranslate(float x, float y, float z);
void nlTranslateV(NLpoint3 *v);
void nlGetTranslate(NLpoint3 *v);
void nlCalcPoint(NLpoint3 *in, NLpoint3 *out);
void nlCalcVector(NLpoint3 *in, NLpoint3 *out);
float nlUnitVector(NLpoint3 *v);
float nlLength(NLpoint3 *a, NLpoint3 *b);
float nlInnerProduct(NLpoint3 *a, NLpoint3 *b);
void nlSubVector(NLpoint3 *a, NLpoint3 *b);
void nlAddVector(NLpoint3 *a, NLpoint3 *b);
void nlScaleVector(NLpoint3 *out, NLpoint3 *in, float s);
void nlSubVector3op(NLpoint3 *out, NLpoint3 *a, NLpoint3 *b);
void nlAddVector3op(NLpoint3 *out, NLpoint3 *a, NLpoint3 *b);
void nlGetAverageVector(NLpoint3 *a, NLpoint3 *b, float wa, float wb, NLpoint3 *out);
int nlArcTan2(float x, float z);
short GetAverageAngle(int a, unsigned int b, float rate);
GROUND *GetCollision2D(NLpoint3 *pos, float h);
void CalcShadow4Normal(NLpoint3 *out, NLpoint3 *normal);
void FcvPlay(int *motion, int chara, float frame);
void FcvStoreBuffer(int *motion, float frame, tagFCVIPBUFFER *buf);
void FcvPlayBuffer(tagFCVIPBUFFER *buf, int chara);
void humanDraw(int *motion, int chara, int frame, int a);
int IsBoyFriend(int kind, int n);
void Drv_StartAction(int no, int a, int b);
void Start_Pass_Judgement(int sec);
void Pass_Angry(void);
void Sound_Request(int no, int ch);
void SetLandmark(int m);
void SetEffect(NLpoint3 *pos, NLpoint3 *vel, int kind);
void carSpreadWheelLoad(float side, float front, float load);
void ndPuru2Start(int port, int kind, int n);
void Start_PoleMarriageKiss(void);
void Start_Proposal(int no, int a, NLpoint3 pos);

void psgSetState(tagPASSENGER *p, int state, int a, int b);
void psgEnterState1(tagPASSENGER *p, int arg);
void psgEnterState2(tagPASSENGER *p, int arg);
void psgEnterState3(tagPASSENGER *p, int arg);
void psgEnterState4(tagPASSENGER *p, int arg);
void psgEnterState5(tagPASSENGER *p, int arg);
void psgJolt(tagPASSENGER *p, float rate, tagFCVIPBUFFER *buf);
void Psg_SetPosPtr(tagPASSENGER *p, NLpoint3 *pos);
void psgFreeIpBuff(tagPASSENGER *p);
void psgPutShadow(tagPASSENGER *p);
void psgSeatMatrix(tagPASSENGER *p);
void psgFaceTaxi(tagPASSENGER *p);
void psgFaceBoyFriend(tagPASSENGER *p);
void psgPlayBlend(tagPASSENGER *p, int a);
void psgStepBlend(tagPASSENGER *p);
float psgRunToPoint(tagPASSENGER *p, NLpoint3 *to);
void psgUpdatePartTracks(tagPASSENGER *p);
void psgPutMarker(tagPASSENGER *p, int on);

/* the place of the root joint in one frame of a motion: frames, joints, table */
#define ROOT(p, k) (((NLpoint3 *)*(int *)((int)(p)->f034 + 8))[((int)(p)->f038 - (k)) * ((*(int *)((int)(p)->f034 + 4) + 1) * 2 + 1)])


typedef struct {                    /* the customer after the ride */
    int pad000[5];
    int f014;                       /* 0x014 */
    int f018;                       /* 0x018 */
    tagPASSENGER psg;               /* 0x01c */
    int step;                       /* 0x174 */
    int time;                       /* 0x178 */
} ENDPSG;

typedef struct {
    char pad000[0x1d8];
    tagPASSENGER *psg;              /* 0x1d8 */
    char pad1dc[3];
    unsigned char f1df_0 : 1;       /* 0x1df */
    unsigned char f1df_1 : 1;
    unsigned char f1df_2 : 1;
    unsigned char f1df_3 : 1;
    unsigned char f1df_4 : 1;
    unsigned char f1df_5 : 1;
    unsigned char choin : 1;
    unsigned char f1df_7 : 1;
    NLpoint3 side, up, front;       /* 0x1e0, axes of the car */
    NLpoint3 pos;                   /* 0x204 */
} DRIVER;

typedef struct {
    int pad00[17];
    int time;                       /* 0x44 */
    int f48;
    int limit;                      /* 0x4c */
} GAMETIME;

typedef struct {                    /* the time left, moving to its place on the screen */
    int step;
    int f04;
    float x, y;                     /* 0x08 */
    float vx, vy;                   /* 0x10 */
    float sx, sy;                   /* 0x18 */
    float turn;                     /* 0x20 */
} TIMEDISP;

typedef struct { int pad[8]; NLpoint3 pos; } BOYFRIEND;
typedef struct { int pad00[2]; int left; int pad0c[2]; int right; } PARTS;     /* models of a customer */

extern DRIVER TaxiDriver;
extern GAMETIME D_0c1ec4a8;
extern TIMEDISP D_0c2ab7fc;
extern BOYFRIEND *D_0c177254[5];
extern int *D_0c1324d4[];           /* pairs: left, right */
extern PARTS *D_0c131eb8[];
extern NLpoint3 D_0c0d4424[17];     /* seat of each car */
extern NLpoint3 D_0c13dbf0[102];
extern NLpoint3 D_0c13daac, D_0c13dab8;
extern NLpoint3 D_0c2aa69c[];       /* TaxiDriver: place of the car */
extern NLpoint3 D_0c2aa754[35];     /* TaxiDriver: the way the car will take */
extern tagPASSENGER *D_0c2aaa2c[9]; /* who has which buffer */
extern tagFCVIPBUFFER D_0c2aaa50[9];
extern int D_0c177208;              /* car */
extern int D_0c1775e0;              /* camera */
extern int D_0c1ebf54;
extern int D_0c2a6de4;
extern int D_0c2aa4a8;
extern int D_0c2ab7d8;
extern int D_0c5aa038[], D_0c0ea510[], D_0c0e9a10[], D_0c0ea130[];
extern int mot_0c9726f4[];

void Psg_SetMoveSpeed(tagPASSENGER *p, float speed);
GROUND *GetCollisionFirst(NLpoint3 *pos, NLpoint3 *vec, float r);
void nlUnitMatrix(void);
void nlPushUnitMatrix(void);
void nlMultiViewMatrix(void);
void nlMakeFastModelProjectMatrixVM(void);
void nlFastScreenPoint(NLpoint3 *in, NLpoint3 *out);
void nlScale(float x, float y, float z);
void nlSetScaleFactor(float s);
void nlObjPut(int *model);
void nlObjPutUseViewMatrix(int *model);
void nlObjPutSetFadeColor(float r, float g, float b);
void ResetFadeColor(void);
void CalcShadow2Matrix(NLpoint3 *shadow);
float nlFloor(float x);
float nlScalor2(NLpoint3 *v);
void VSklIpPlay(float rate, int *from, int frame, int *to, int frame2, int chara, int a);
void FcvInterpolateBuffer(tagFCVIPBUFFER *a, tagFCVIPBUFFER *b, float rate);
void PTime_Pos_Set(float x, float y);
void PTime_Scale_Set(float x, float y);
void PTime_Color_Set(float r, float g, float b);
void Start_Pass_Default_Sprite(int *time);
void *set_event(int size, void (*func)());
void nlCloseEvent(void *e);
void rinRandomSeed(int seed);
int CheckKyakuArea(NLpoint3 *pos, int area);
void Psg_Init(tagPASSENGER *p, int chara, int b);
void Chat_Choin(tagPASSENGER *p, int n);
void psgFrame(tagPASSENGER *p);
float drvAccelDot(void);
void EndPsg_Execute(ENDPSG *e);
void EndPsg_CrushReact(ENDPSG *e);

void psgFrameState5(tagPASSENGER *p)
{
    switch (p->substate) {
    case 0:
        nlPushMatrix(0);
        psgSeatMatrix(p);
        psgUpdatePartTracks(p);
        if (p->f038 >= 58.0f)
            FcvStoreBuffer(p->f034, 58.0f, &p->fcv);
        else
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
        FcvPlayBuffer(&p->fcv, p->chara);
        p->f038 += 1.0f;
        if (p->f038 >= (float)(*p->f034 - 2)) {
            p->substate++;
            psgEnterState5(p, p->substate);
        }
        nlPopMatrix(1);
        break;
    case 1:
        nlPushMatrix(0);
        psgSeatMatrix(p);
        psgUpdatePartTracks(p);
        FcvStoreBuffer(p->f034, p->f038, &p->fcv);
        FcvPlayBuffer(&p->fcv, p->chara);
        p->f038 += 1.0f;
        if (p->b19) {
            p->substate++;
            psgEnterState5(p, p->substate);
        } else if (p->f038 >= (float)(*p->f034 - 2))
            psgEnterState5(p, p->substate);
        nlPopMatrix(1);
        break;
    case 2:
        nlPushMatrix(0);
        psgSeatMatrix(p);
        psgUpdatePartTracks(p);
        FcvStoreBuffer(p->f034, p->f038, &p->fcv);
        FcvPlayBuffer(&p->fcv, p->chara);
        p->f038 += 1.0f;
        if ((int)p->f038 == 5 && D_0c1ec4b4 > 0)
            Start_Pass_Judgement(-1);
        if (p->f038 == 120.0f)
            Drv_StartAction(7, 0, 1);
        if (p->f038 >= 150.0f)
            p->b18 = 1;
        nlPopMatrix(1);
        break;
    }
}

void psgFrameState6(tagPASSENGER *p)
{
    NLpoint3 v1, v2, d;
    float len;
    int ang;

    switch (p->substate) {
    case 0:
        p->b17 = 0;
        p->b6 = 1;
        nlPushMatrix(0);
        nlSubVector3op(&d, &p->pos, &D_0c176e4c[0].pos);
        nlUnitVector(&d);
        ang = nlArcTan2(-d.x, -d.z);
        p->f010 = GetAverageAngle(p->f010, ang, 0.85f);
        nlRotateAY(p->f010 + 0x8000);
        v1 = ROOT(p, 1);
        v2 = ROOT(p, 0);
        v1.y = v2.y = 0.0f;
        nlSubVector(&v2, &v1);
        nlCalcVector(&v2, &v1);
        nlGetAverageVector(&v1, &d, 1.35f, 0.75f, &v2);
        len = nlUnitVector(&v2);
        if (len > 2.75f)
            len = 2.75f;
        nlScaleVector(&v2, &v2, len);
        nlAddVector(&v2, &p->pos);
        Psg_SetPosPtr(p, &v2);
        nlGetPushedMatrix(0);
        psgPutShadow(p);
        if (p->b16)
            psgPlayBlend(p, 1);
        else {
            psgUpdatePartTracks(p);
            humanDraw(p->f034, p->chara, (int)p->f038, 1);
            p->f038 += 1.0f;
            if (p->f038 >= (float)(unsigned int)(*p->f034 - 2))
                psgSetState(p, 0, 0, 0);
        }
        nlPopMatrix(1);
        break;
    case 1:
        break;
    }
    psgPutMarker(p, 1);
}

void Psg_SetPosVal(tagPASSENGER *p, float x, float y, float z)
{
    NLpoint3 pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    Psg_SetPosPtr(p, &pos);
}

void Psg_SetPosPtr(tagPASSENGER *p, NLpoint3 *pos)
{
    GROUND *g;

    g = GetCollision2D(pos, 5.0f);
    if (g->flag != -1) {
        if (p->state == 2 || (p->state == 4 && p->substate == 2)) {
            if (_builtin_fabsf(pos->y - g->pos.y) < 65.0f) {
                p->pos = g->pos;
                CalcShadow4Normal(&p->dir, &g->vec);
            } else {
                p->pos.x = pos->x;
                p->pos.z = pos->z;
            }
        } else {
            if (_builtin_fabsf(pos->y - g->pos.y) < 20.0f) {
                p->pos = g->pos;
                CalcShadow4Normal(&p->dir, &g->vec);
            }
        }
    } else {
        if (p->state == 2 || (p->state == 4 && p->substate == 2)) {
            p->pos.x = pos->x;
            p->pos.z = pos->z;
        }
    }
}

void Psg_SetPosPtrSet(tagPASSENGER *p, NLpoint3 *pos)
{
    GROUND *g;

    g = GetCollision2D(pos, 5.0f);
    if (g->flag != -1) {
        p->pos = g->pos;
        CalcShadow4Normal(&p->dir, &g->vec);
    } else {
        if (p->state == 2 || (p->state == 4 && p->substate == 2)) {
            p->pos.x = pos->x;
            p->pos.z = pos->z;
        }
    }
}


void Psg_SetMoveSpeed(tagPASSENGER *psg, float speed)
{
    psg->walkSpeed = speed;
    psg->runSpeed = speed / 0.5f;
}

int Psg_IsMotionSetA(tagPASSENGER *psg)
{
    switch (psg->chara) {
    case 1:
    case 2:
    case 3:
    case 24:
    case 26:
    case 31:
    case 32:
    case 33:
    case 35:
    case 36:
    case 38:
    case 41:
    case 42:
    case 44:
    case 46:
    case 48:
    case 49:
    case 51:
    case 52:
    case 55:
    case 57:
        return 1;
    }
    return 0;
}

int Psg_CheckCharaBit4(tagPASSENGER *psg)
{
    switch (psg->chara) {
    case 1:
    case 3:
    case 4:
    case 23:
    case 24:
    case 30:
    case 32:
    case 33:
    case 35:
    case 37:
    case 39:
    case 40:
    case 42:
    case 43:
    case 44:
    case 45:
    case 48:
    case 49:
    case 50:
    case 52:
    case 53:
    case 56:
    case 57:
        return 1;
    }
    return 0;
}

int Psg_GetCharaKind(int no)
{
    int kind[36] = {
        3, 1, 2, 0, 2, 2, 2, 4, 0, 1, 1, 2,
        1, 1, 3, 0, 2, 3, 1, 1, 3, 1, 3, 0,
        3, 1, 1, 3, 0, 1, 3, 2, 0, 3, 1, 1,
    };

    return kind[no - 23];
}

int psgPickExitSide(tagPASSENGER *p)
{
    NLpoint3 right = { 14.828f, 7.5f, -6.464f };
    NLpoint3 left = { -14.828f, 7.5f, -6.464f };
    NLpoint3 d;
    GROUND *g;
    int side;

    nlPushMatrix((int)D_0c176e4c[0].mat);
    nlCalcPoint(&right, &right);
    nlCalcPoint(&left, &left);
    nlSubVector3op(&d, &D_0c13dbf0[p->f140], &D_0c2aa69c[0]);
    nlSubVector3op(&d, &D_0c13e0b8[D_0c1ebf30][MiniGame_No][p->f140], &D_0c2aa69c[0]);
    if (nlInnerProduct(&d, &D_0c2aa678) >= 0.0f)
        side = 1;
    else
        side = 0;
    if (side == 1) {
        g = GetCollision2D(&right, 0.0f);
        if (g->flag == -1) {
            side = !side;
        } else {
            nlScaleVector(&d, &D_0c2aa678, 20.0f);
            g = GetCollisionFirst(&right, &d, 0.0f);
            if (g->flag != -1)
                side = !side;
        }
    } else {
        g = GetCollision2D(&left, 0.0f);
        if (g->flag == -1) {
            side = !side;
        } else {
            nlScaleVector(&d, &D_0c2aa678, -20.0f);
            g = GetCollisionFirst(&left, &d, 0.0f);
            if (g->flag != -1)
                side = !side;
        }
    }
    nlPopMatrix(1);
    return side;
}

int psgAllocIpBuff(tagPASSENGER *p)
{
    int i;

    for (i = 0; i < 9; i++) {
        if (D_0c2aaa2c[i] == p) {
            D_0c2aaa2c[i] = p;
            p->f118 = &D_0c2aaa50[i];
            return i;
        }
    }
    for (i = 0; i < 9; i++) {
        if (D_0c2aaa2c[i] == 0) {
            D_0c2aaa2c[i] = p;
            p->f118 = &D_0c2aaa50[i];
            return i;
        }
    }
    return -1;
}

void psgFreeIpBuff(tagPASSENGER *p)
{
    int i;

    for (i = 0; i < 9; i++) {
        if (D_0c2aaa2c[i] == p) {
            D_0c2aaa2c[i] = 0;
            p->f118 = 0;
            break;
        }
    }
}

void psgPutShadow(tagPASSENGER *p)
{
    nlTranslateV(&p->pos);
    nlRotateAY(p->f010 + 0x8000);
    nlPushMatrix(0);
    CalcShadow2Matrix(&p->dir);
    nlObjPutUseViewMatrix(D_0c5aa038);
    nlPopMatrix(1);
}

void psgSeatMatrix(tagPASSENGER *p)
{
    NLpoint3 v;
    int car;

    nlMultiMatrix(&D_0c176e4c[0].mat[0]);
    car = D_0c177208;
    if ((CourseMode == 2 && MiniGame_No == 11) || MiniGame_No == 14) {
        if (MiniGame_No == 11)
            nlAddVector3op(&v, &D_0c0d4424[car], &D_0c13e0c4[p->rideon + D_0c2a6de4 - 7]);
        else
            nlAddVector3op(&v, &D_0c0d4424[car], &D_0c13e0c4[p->rideon]);
        nlTranslateV(&v);
    } else {
        nlTranslateV(&D_0c0d4424[0] + car);
    }
    nlRotateAY(0x8000);
    nlGetTranslate(&p->pos);
}

void psgFaceTaxi(tagPASSENGER *p)
{
    NLpoint3 d;
    float c;
    int ang;

    nlSubVector3op(&d, &D_0c176e4c[0].pos, &p->pos);
    d.y = 0.0f;
    nlUnitVector(&d);
    c = nlInnerProduct(&d, &D_0c0d43b4);
    if (d.x > 0.0f)
        ang = nlArcTan2(_builtin_sqrtf(1.0f - c * c), c);
    else
        ang = nlArcTan2(-_builtin_sqrtf(1.0f - c * c), c);
    p->f010 = GetAverageAngle(p->f010, ang, 0.95f);
}

void psgFaceBoyFriend(tagPASSENGER *p)
{
    NLpoint3 d;
    NLpoint3 pos;
    float c;
    int ang;

    pos = D_0c177254[p->rideon % 5]->pos;
    nlSubVector3op(&d, &pos, &p->pos);
    d.y = 0.0f;
    nlUnitVector(&d);
    c = nlInnerProduct(&d, &D_0c0d43b4);
    if (d.x > 0.0f)
        ang = nlArcTan2(_builtin_sqrtf(1.0f - c * c), c);
    else
        ang = nlArcTan2(-_builtin_sqrtf(1.0f - c * c), c);
    p->f010 = GetAverageAngle(p->f010, ang, 0.95f);
}

void psgPlayBlend(tagPASSENGER *p, int a)
{
    float rate;

    if (p->f10c == 0.0f) {
        p->b16 = 0;
        return;
    }
    rate = p->f108 / p->f10c;
    VSklIpPlay(rate, p->f034, (int)p->f038, p->f110, (int)p->f114, p->chara, a);
    p->f108 += 1.0f;
    if (p->f108 == p->f10c) {
        p->b16 = 0;
        p->f034 = p->f110;
        p->f038 = p->f114;
    }
}

void psgStepBlend(tagPASSENGER *p)
{
    if (p->f10c == 0.0f) {
        p->b16 = 0;
        return;
    }
    FcvInterpolateBuffer(&p->fcv, p->f118, p->f108 / p->f10c);
    p->f108 += 1.0f;
    if (p->f108 == p->f10c) {
        p->b16 = 0;
        p->f034 = p->f110;
        p->f038 = p->f114;
    }
}

float psgRunToPoint(tagPASSENGER *p, NLpoint3 *to)
{
    NLpoint3 d;
    NLpoint3 v;
    int ang;
    float len, rate;

    nlSubVector3op(&d, to, &p->pos);
    d.y = 0.0f;
    len = nlUnitVector(&d);
    if (len < 50.0f)
        rate = 0.0f;
    else if (len < 70.5f)
        rate = 0.85f;
    else if (len < 100.0f)
        rate = 0.875f;
    else if (len < 125.0f)
        rate = 0.925f;
    else
        rate = 0.95f;
    ang = nlArcTan2(d.x, d.z);
    p->f010 = GetAverageAngle(p->f010, ang, rate);
    if (p->walkSpeed < 0.625f)
        Psg_SetMoveSpeed(p, p->walkSpeed + 0.02f);
    nlPushUnitMatrix();
    nlRotateAY(p->f010 + 0x8000);
    nlCalcVector(&D_0c0d43d8, &d);
    nlGetAverageVector(&p->pos, &d, 1.0f, p->walkSpeed, &v);
    Psg_SetPosPtr(p, &v);
    nlPopMatrix(1);
    return len;
}

void psgUpdatePartTracks(tagPASSENGER *p)
{
    float t, len;

    t = p->f038;
    switch (p->b21) {
    case 0:
        len = (float)*p->f034;
        break;
    case 1:
        len = (float)*(unsigned short *)p->f034;
        break;
    case 2:
        len = (float)*(unsigned int *)p->f034;
        break;
    }
    t -= nlFloor(t / len) * len;
    if (t > p->f124->time)
        p->f124++;
    if (t > p->f128->time)
        p->f128++;
    D_0c131eb8[p->chara]->left = D_0c1324d4[p->chara][p->f124->no * 2];
    D_0c131eb8[p->chara]->right = D_0c1324d4[p->chara][p->f128->no * 2 + 1];
}

void psgTimeDispInit(void)
{
    D_0c2ab7fc.step = D_0c2ab7fc.f04 = 0;
    D_0c2ab7fc.x = 420.0f;
    D_0c2ab7fc.y = 250.0f;
    D_0c2ab7fc.vx = -1.0f;
    D_0c2ab7fc.vy = -30.0f;
    D_0c2ab7fc.sx = D_0c2ab7fc.sy = 0.5f;
    D_0c2ab7fc.turn = 15.0f;
    PTime_Pos_Set(D_0c2ab7fc.x, D_0c2ab7fc.y);
    PTime_Scale_Set(0.5f, 0.5f);
    PTime_Color_Set(0.9f, 0.9f, 0.6f);
}

void psgTimeDispExec(void)
{
    NLpoint3 s;
    float dx, dy, len;
    int n;

    switch (D_0c2ab7fc.step) {
    case 0:
        D_0c2ab7fc.step++;
        break;
    case 1:
        nlPushUnitMatrix();
        nlMakeFastModelProjectMatrixVM();
        nlFastScreenPoint(&D_0c13dab8, &s);
        nlPopMatrix(1);
        D_0c2ab7fc.x = s.x;
        D_0c2ab7fc.y = s.y;
        PTime_Pos_Set(D_0c2ab7fc.x, D_0c2ab7fc.y);
        if (D_0c1ebf30 != 2)
            Start_Pass_Default_Sprite(&D_0c1ec4a8.time);
        D_0c2ab7fc.step++;
        break;
    case 2:
        nlPushUnitMatrix();
        nlMakeFastModelProjectMatrixVM();
        nlFastScreenPoint(&D_0c13daac, &s);
        nlPopMatrix(1);
        s.x += 37.2f;
        s.y += -23.4f;
        dx = s.x - D_0c2ab7fc.x;
        dy = s.y - D_0c2ab7fc.y;
        len = _builtin_sqrtf(dx * dx + dy * dy);
        if (len < 5.0f) {
            D_0c2ab7fc.vx = D_0c2ab7fc.vy = 1.0f;
            D_0c2ab7fc.step++;
        } else {
            dy /= len;
            dx /= len;
            D_0c2ab7fc.x += 0.9f * dx + D_0c2ab7fc.turn * dy;
            D_0c2ab7fc.y += dy * 0.9f - D_0c2ab7fc.turn * dx;
            D_0c2ab7fc.turn *= 0.94f;
        }
    case 3:
        nlPushUnitMatrix();
        nlMakeFastModelProjectMatrixVM();
        nlFastScreenPoint(&D_0c13daac, &s);
        nlPopMatrix(1);
        s.x += 37.2f;
        s.y += -23.4f;
        D_0c2ab7fc.vx += 0.18f * (s.x - D_0c2ab7fc.x - D_0c2ab7fc.vx);
        D_0c2ab7fc.x += D_0c2ab7fc.vx;
        D_0c2ab7fc.y += 0.25f * (s.y - D_0c2ab7fc.y);
        PTime_Pos_Set(D_0c2ab7fc.x, D_0c2ab7fc.y);
        if (D_0c1ec4a8.time > D_0c1ec4a8.limit)
            break;
        PTime_Color_Set(1.0f, 0.33f, 0.0f);
        D_0c2ab7fc.step++;
        break;
    case 4:
        nlPushUnitMatrix();
        nlMakeFastModelProjectMatrixVM();
        nlFastScreenPoint(&D_0c13daac, &s);
        nlPopMatrix(1);
        s.x += 37.2f;
        s.y += -23.4f;
        D_0c2ab7fc.vx += 0.18f * (s.x - D_0c2ab7fc.x - D_0c2ab7fc.vx);
        D_0c2ab7fc.x += D_0c2ab7fc.vx;
        D_0c2ab7fc.y += 0.25f * (s.y - D_0c2ab7fc.y);
        PTime_Pos_Set(D_0c2ab7fc.x, D_0c2ab7fc.y);
        if (D_0c1ec4a8.time <= 0)
            D_0c2ab7fc.step++;
        if (D_0c1ec4a8.time < 180) {
            float size[5] = { 0.0f, 0.08f, 0.14f, 0.08f, 0.0f };

            n = D_0c1ec4a8.time % 30;
            D_0c2ab7fc.sx = size[n % 5] + 0.5f;
            D_0c2ab7fc.sy = size[n % 5] + 0.5f;
        } else {
            n = D_0c1ec4a8.time % 60;
            if (n < 30) {
                D_0c2ab7fc.sx += 0.01f;
                D_0c2ab7fc.sy += 0.01f;
            } else if (n < 45) {
                D_0c2ab7fc.sx -= (D_0c2ab7fc.sx + -0.5f) * 0.01f;
                D_0c2ab7fc.sy -= (D_0c2ab7fc.sy + -0.5f) * 0.01f;
            } else {
                float size[5] = { 0.0f, 0.06f, 0.12f, 0.06f, 0.0f };

                D_0c2ab7fc.sx = size[n % 5] + 0.5f;
                D_0c2ab7fc.sy = size[n % 5] + 0.5f;
            }
        }
        PTime_Scale_Set(D_0c2ab7fc.sx, D_0c2ab7fc.sy);
        break;
    case 5:
        break;
    }
}

int psgRoadCheck(tagPASSENGER *p)
{
    NLpoint3 d;
    NLpoint3 v;
    NLpoint3 unused;                /* 12 bytes of Sega's stack frame that nothing uses */
    int hit;
    int i;
    float len, t;

    hit = 0;
    if (p->f12c > 0)
        p->f12c -= 2;
    for (i = 0; i < 34; i++) {
        nlSubVector3op(&d, &D_0c2aa754[i + 1], &D_0c2aa754[i]);
        d.y = 0.0f;
        len = nlUnitVector(&d);
        nlSubVector3op(&v, &p->pos, &D_0c2aa754[i]);
        v.y = 0.0f;
        t = nlInnerProduct(&d, &v);
        if (t >= 0.0f && t <= len) {
            t = nlScalor2(&v);
            if (t < 225.0f) {
                p->f12c += 35 - i;
                break;
            }
        }
    }
    if (p->f12c > 15) {
        psgSetState(p, 6, (int)p->f028, p->f02c);
        p->f12c = 0;
        hit = 1;
    }
    return hit;
}

void psgPutMarker(tagPASSENGER *p, int on)
{
    NLpoint3 color[5] = {
        { 1.0f, 0.0f, 0.0f }, { 1.0f, 0.4f, 0.0f }, { 1.0f, 1.0f, 0.0f }, { 0.7f, 1.0f, 0.1f }, { 0.0f, 1.0f, 0.35f }
    };
    NLpoint3 pos;
    NLpoint3 *c;

    if ((D_0c1775e0 == 0 || D_0c1775e0 == 1 || D_0c1775e0 == 9 || D_0c1775e0 == 10)
        && !(CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(*(int *)(*(int *)((int)p->f144 + 0x14) + 4), 1) == 0)) {
        if (*p->f144->f198 == -1)
            return;
        nlPushUnitMatrix();
        nlTranslateV(&p->pos);
        nlTranslate(0.0f, p->f144->y, 0.0f);
        nlRotateAY(p->f144->ang);
        c = &color[(int)(p->f144->far * 4.0f)];
        nlObjPutSetFadeColor(c->x, c->y, c->z);
        if (D_0c176e4c[0].small) {
            nlScale(0.5f, 0.5f, 0.5f);
            nlSetScaleFactor(0.5f);
        }
        if (on == 0)
            nlObjPutUseViewMatrix(D_0c0ea510);
        else
            nlObjPutUseViewMatrix(D_0c0e9a10);
        nlMultiViewMatrix();
        nlGetTranslate(&pos);
        nlUnitMatrix();
        nlTranslateV(&pos);
        if (D_0c176e4c[0].small) {
            nlScale(0.5f, 0.5f, 0.5f);
            nlSetScaleFactor(0.5f);
        }
        nlObjPut(D_0c0ea130);
        p->f144->y += p->f144->vy;
        if (p->f144->y < 35.0f) {
            p->f144->y = 35.0f;
            p->f144->vy = 0.7f;
        }
        p->f144->vy -= 0.025f;
        p->f144->ang += 256;
        ResetFadeColor();
        nlPopMatrix(1);
    }
}

void Psg_ChoinIt(int n)
{
    if (TaxiDriver.choin == 1 && TaxiDriver.psg && TaxiDriver.psg->state == 3 && TaxiDriver.psg->substate == 0) {
        D_0c2ab7d8 = n;
        TaxiDriver.psg->substate = 15;
        psgEnterState3(TaxiDriver.psg, 15);
        Chat_Choin(TaxiDriver.psg, n);
    }
}

ENDPSG *EndPsg_Start(int chara, int b, int c, int seed)
{
    ENDPSG *e;
    int i;

    e = set_event(sizeof(ENDPSG), EndPsg_Execute);
    if (e == 0)
        return 0;
    e->f014 = c;
    e->f018 = seed;
    Psg_Init(&e->psg, chara, b);
    psgSetState(&e->psg, 3, 0, 0);
    psgAllocIpBuff(&e->psg);
    i = 0;
    e->step = i;
    e->time = i;
    return e;
}

void EndPsg_Kill(ENDPSG *e)
{
    if (e) {
        psgFreeIpBuff(&e->psg);
        nlCloseEvent(e);
    }
}

void EndPsg_ClearIpBuff(void)
{
    int *m;
    int i;

    for (i = 0, m = mot_0c9726f4; i < 9; i++) {
        FcvStoreBuffer(m, 0.0f, (D_0c2aaa2c[i] = 0, &D_0c2aaa50[i]));
    }
}

void EndPsg_Execute(ENDPSG *e)
{
    CAR *car;
    int sub;

    if (e == 0)
        return;
    car = D_0c176e4c;
    switch (e->step) {
    case 0:
        sub = e->psg.substate;
        if (sub != 13 && sub != 14)
            EndPsg_CrushReact(e);
        if (D_0c1ebf54 && CheckKyakuArea(&car->pos, e->psg.f140) && _builtin_fabsf(car->speed) < 0.15f
            && _builtin_fabsf((float)car->f198) < 16.0f) {
            car->driving = 0;
            rinRandomSeed(e->f018);
            e->psg.b9 = e->f014;
            psgSetState(&e->psg, 4, (int)&D_0c13e0b8[D_0c1ebf30][MiniGame_No][e->psg.f140], 0);
            Drv_StartAction(4, (int)&e->psg, 0);
            e->step++;
        }
        break;
    case 1:
        if (e->psg.state == 4) {
            if (e->psg.b24 && !e->psg.b25)
                car->driving = 1;
            if (e->psg.substate == 3) {
                EndPsg_Kill(e);
                e = 0;
            }
        }
        break;
    }
    if (e) {
        psgFrame(&e->psg);
        if (D_0c1ebf54) {
            e->time++;
            if (e->time > 600)
                EndPsg_Kill(e);
        }
    }
}

void EndPsg_CrushReact(ENDPSG *e)
{
    float acc;

    if (D_0c176e4c[0].hit) {
        acc = drvAccelDot();
        if ((D_0c176e4c[0].hit & 0x7ffe) || (D_0c176e4c[0].hit & 0x80000000)) {
            if (acc < -6.0f || acc < -4.0f) {
                e->psg.substate = 13;
                psgEnterState3(&e->psg, e->psg.substate);
            }
        } else {
            if (!(D_0c176e4c[0].hit & 0x1f0000)) {
                if (!(D_0c176e4c[0].hit & 0x20000))
                    return;
            }
            e->psg.substate = 14;
            psgEnterState3(&e->psg, e->psg.substate);
        }
    } else {
        if (e->psg.substate == 12)
            return;
        if (e->psg.substate != 11 && D_0c2aa4a8 == 1) {
            e->psg.substate = 11;
            psgEnterState3(&e->psg, e->psg.substate);
        } else if (e->psg.substate == 11 && D_0c2aa4a8 != 1) {
            e->psg.substate = 12;
            psgEnterState3(&e->psg, e->psg.substate);
        }
    }
}
