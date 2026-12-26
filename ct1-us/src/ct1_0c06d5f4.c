/* @unit 0C06D5F4-0C07125C @data 0C0D4DF8-0C0D4F40 -macsave=1 -extra=a=400 -round=zero +r01 +asmfunc=psgFrameState3,psgJolt +tail=psgFileRest */
/* Crazy Taxi 1 US 0C06D5F4-0C07125C: customers (tagPASSENGER): frame states 1 to 6, how a customer in the car is shaken, their place on the
 * ground, motions and models, the marker, the time left on the screen, and the customer after the ride (EndPsg).
 * psgFrameState3 and psgJolt keep their original instructions (+asmfunc): their C differs in 110 and 221 places (codediff.py).
 * Sega's file starts further up, at Psg_Init (0C06A41E) or before: see the stand-ins at the end.
 * First draft of the front of 0C06FDBC-0C070150 from consolesplayingconsoles/crazy-taxi-decomp (European release). */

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

void psgFrameState1(tagPASSENGER *p)
{
    NLpoint3 d;
    int unused[11];                 /* Sega's stack frame has 56 bytes that nothing uses */
    NLpoint3 v1, v2, v3;
    float len, dist, c;
    int ang;

    p->b17 = 1;
    len = nlLength(&p->pos, &D_0c176e4c[0].pos);
    nlSubVector3op(&d, &D_0c176e4c[0].pos, &p->pos);
    if (len > D_0c13dbe8 && p->substate != 1) {
        p->substate = 1;
        psgEnterState1(p, p->substate);
    }
    switch (p->substate) {
    case 0:
        p->b17 = 1;
        nlPushMatrix(0);
        if (CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(p->chara, 0) == 0)
            psgFaceBoyFriend(p);
        else
            psgFaceTaxi(p);
        psgPutShadow(p);
        if (p->b16)
            psgPlayBlend(p, 0);
        else {
            psgUpdatePartTracks(p);
            humanDraw(p->f034, p->chara, (int)p->f038, 0);
            p->f038 += 1.0f;
        }
        nlPopMatrix(1);
        break;
    case 1:
        p->b17 = 0;
        nlPushMatrix(0);
        dist = psgRunToPoint(p, p->f028);
        psgPutShadow(p);
        psgUpdatePartTracks(p);
        FcvPlay(D_0c0d44f0[p->chara - 23], p->chara, p->f038);
        p->f038 += p->runSpeed;
        if (dist < 3.0f) {
            p->b17 = 1;
            psgSetState(p, 0, 0, 0);
        }
        nlPopMatrix(1);
        break;
    case 2:
        p->b17 = 0;
        p->b6 = 1;
        nlPushMatrix(0);
        d.y = 0.0f;
        nlUnitVector(&d);
        c = nlInnerProduct(&d, &D_0c0d43b4);
        if (d.x > 0.0f)
            ang = nlArcTan2(_builtin_sqrtf(1.0f - c * c), c);
        else
            ang = nlArcTan2(-_builtin_sqrtf(1.0f - c * c), c);
        p->f010 = GetAverageAngle(p->f010, ang, 0.8f);
        nlRotateAY(p->f010 + 0x8000);
        v1 = ROOT(p, 1);
        v2 = ROOT(p, 0);
        v1.y = v2.y = 0.0f;
        nlSubVector(&v2, &v1);
        nlCalcVector(&v2, &v1);
        nlGetAverageVector(&v1, &d, 1.4f, -0.5f, &v2);
        nlAddVector3op(&v1, &p->pos, &v2);
        Psg_SetPosPtr(p, &v1);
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
    case 3:
        nlPushMatrix(0);
        psgPutShadow(p);
        if (p->b16)
            psgPlayBlend(p, 1);
        else {
            psgUpdatePartTracks(p);
            humanDraw(p->f034, p->chara, (int)p->f038, 1);
            psgSetState(p, 0, 0, 0);
        }
        nlPopMatrix(1);
        break;
    }
    psgPutMarker(p, 1);
}

void psgFrameState2(tagPASSENGER *p)
{
    NLpoint3 d;
    NLpoint3 *seat;
    float dist;
    int ang;

    switch (p->substate) {
    case 0:
        nlPushMatrix(0);
        psgPutShadow(p);
        psgUpdatePartTracks(p);
        FcvPlayBuffer(&p->fcv, p->chara);
        p->f038 += 1.0f;
        if (p->f038 > 10.0f) {
            p->substate++;
            psgEnterState2(p, p->substate);
            p->f150 = 0;
        }
        nlPopMatrix(1);
        break;
    case 1:
        nlPushMatrix(0);
        if (p->b16) {
            psgPutShadow(p);
            psgStepBlend(p);
            FcvPlayBuffer(&p->fcv, p->chara);
        } else {
            dist = psgRunToPoint(p, &p->f134);
            psgPutShadow(p);
            psgUpdatePartTracks(p);
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            FcvPlayBuffer(&p->fcv, p->chara);
            p->f038 += p->runSpeed;
            p->f150++;
            if (dist < 3.0f || p->f150 > 600) {
                p->substate++;
                p->f150 = 0;
                psgEnterState2(p, p->substate);
            }
        }
        nlPopMatrix(1);
        break;
    case 2:
        p->b17 = 0;
        nlPushMatrix(0);
        if (p->b16) {
            nlSubVector3op(&d, &p->f134, &p->pos);
            nlGetAverageVector(&p->pos, &d, 1.0f, 0.25f, &d);
            ang = nlArcTan2(D_0c2aa690.x, D_0c2aa690.z);
            p->f010 = GetAverageAngle(p->f010, ang, 0.2f);
            psgStepBlend(p);
            psgPutShadow(p);
            FcvPlayBuffer(&p->fcv, p->chara);
        } else {
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            nlMultiMatrix(D_0c176e4c[0].mat);
            nlRotateAY(0x8000);
            seat = &D_0c0d43e8[D_0c2ab7d4];
            if (p->b5)
                nlTranslate(-seat->x, -seat->y, -seat->z);
            else
                nlTranslate(seat->x, -seat->y, -seat->z);
            psgUpdatePartTracks(p);
            FcvPlayBuffer(&p->fcv, p->chara);
            p->f038 += 1.0f;
            if (p->chara == 32) {
                switch (D_0c2ab7d4) {
                case 0:
                    switch ((int)p->f038) {
                    case 23:
                        carSpreadWheelLoad(p->b5 ? 0.0f : 1.0f, 0.75f, 30.0f);
                        break;
                    case 60:
                        carSpreadWheelLoad(p->b5 ? 0.0f : 1.0f, 0.75f, 90.0f);
                        break;
                    }
                    break;
                case 1:
                    switch ((int)p->f038) {
                    case 17:
                        carSpreadWheelLoad(p->b5 ? 0.0f : 1.0f, 0.75f, 30.0f);
                        break;
                    case 45:
                        carSpreadWheelLoad(p->b5 ? 0.0f : 1.0f, 0.75f, 90.0f);
                        break;
                    }
                    break;
                case 2:
                    switch ((int)p->f038) {
                    case 45:
                        carSpreadWheelLoad(p->b5 ? 0.0f : 1.0f, 0.75f, 90.0f);
                        break;
                    }
                    break;
                case 3:
                    switch ((int)p->f038) {
                    case 40:
                        carSpreadWheelLoad(p->b5 ? 0.0f : 1.0f, 0.75f, 30.0f);
                        break;
                    case 73:
                        carSpreadWheelLoad(p->b5 ? 0.0f : 1.0f, 0.75f, 60.0f);
                        break;
                    case 95:
                        carSpreadWheelLoad(p->b5 ? 0.0f : 1.0f, 0.75f, 90.0f);
                        break;
                    }
                    break;
                }
            }
            if (p->f038 >= (float)(*p->f034 - 1)) {
                if (p->chara == 32)
                    ndPuru2Start(D_0c1ebf6c[0].port, 0x1000, 0);
                p->b17 = 1;
                D_0c2ab7d4 = 0;
                p->b24 = 1;
                D_0c2aaa28 &= ~1;
                if (CourseMode == 2 && MiniGame_No == 8)
                    D_0c176e4c[0].driving = 1;
            } else if (p->f038 >= 48.0f) {
                p->b24 = 1;
                D_0c2aaa28 &= ~1;
                if (CourseMode == 2 && MiniGame_No == 8)
                    D_0c176e4c[0].driving = 1;
            }
        }
        nlPopMatrix(1);
        break;
    }
}

void psgFrameState3(tagPASSENGER *p)
{
    float rate;
    int n;

    D_0c13daa0 = 0;
    D_0c13daa4 = 1;
    D_0c13daa8 = 1;
    nlPushMatrix(0);
    psgSeatMatrix(p);
    if (p->b16) {
        psgStepBlend(p);
        psgJolt(p, 0.5f, p->f118);
    } else {
        switch (p->substate) {
        case 0:
            p->b17 = 1;
            rate = 1.0f;
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            break;
        case 1:
            p->b17 = 0;
            rate = 0.3f;
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            p->f038 += 1.0f;
            if (p->f038 >= (float)(*p->f034 - 1)) {
                p->substate++;
                psgEnterState3(p, p->substate);
                Drv_StartAction(3, (int)p, 0);
            }
            break;
        case 2:
            p->b17 = 0;
            rate = 0.3f;
            FcvStoreBuffer(p->f034, (float)(*p->f034 - 2), &p->fcv);
            p->f038 += 1.0f;
            if (p->f038 >= 5.0f) {
                p->substate++;
                psgEnterState3(p, p->substate);
            }
            break;
        case 3:
            p->b17 = 0;
            rate = 0.3f;
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            p->f038 += 1.0f;
            if (p->f038 >= (float)(*p->f034 - 1)) {
                p->substate = 0;
                psgEnterState3(p, p->substate);
            }
            break;
        case 4:
            nlPushMatrix(0);
            psgUpdatePartTracks(p);
            if (p->f038 >= 58.0f)
                FcvStoreBuffer(p->f034, 58.0f, &p->fcv);
            else
                FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            p->f038 += 1.0f;
            nlPopMatrix(1);
            if (p->f038 >= 60.0f) {
                n = (D_0c1ec4f4 - 150) % 90;
                if (n == 30)
                    p->substate = 8;
                else if (n == 60)
                    p->substate = 7;
                else
                    p->substate = 9;
                psgEnterState3(p, p->substate);
            }
            break;
        case 8:
            nlPushMatrix(0);
            psgUpdatePartTracks(p);
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            p->f038 += 1.0f;
            nlPopMatrix(1);
            if (p->f038 >= 30.0f) {
                p->substate = 6;
                psgEnterState3(p, p->substate);
            }
            break;
        case 7:
            nlPushMatrix(0);
            psgUpdatePartTracks(p);
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            p->f038 += 1.0f;
            nlPopMatrix(1);
            if (p->f038 >= 60.0f) {
                p->substate = 9;
                psgEnterState3(p, p->substate);
            }
            break;
        case 5:
        case 6:
        case 9:
            nlPushMatrix(0);
            psgUpdatePartTracks(p);
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            p->f038 += 1.0f;
            nlPopMatrix(1);
            if (p->b19) {
                p->substate = 10;
                psgEnterState3(p, p->substate);
            } else if (p->f038 >= 90.0f) {
                if (p->b20) {
                    if (p->substate == 6)
                        p->substate = 9;
                    else
                        p->substate = 6;
                } else if (D_0c1ec4ec <= 105)
                    p->substate = 6;
                else if (p->substate == 9)
                    p->substate = 5;
                else
                    p->substate = 9;
                psgEnterState3(p, p->substate);
            }
            break;
        case 10:
            nlPushMatrix(0);
            psgUpdatePartTracks(p);
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            p->f038 += 1.0f;
            nlPopMatrix(1);
            switch ((int)p->f034) {
            case 0x0C92FC64: case 0x0C9323F8: case 0x0C934CCC: case 0x0C937750:
            case 0x0C93A1A4: case 0x0C93CD68: case 0x0C93F94C: case 0x0C9424C0:
                if (p->f038 == 5.0f && D_0c1ec4b4 > 0) {
                    Start_Pass_Judgement(-1);
                    Pass_Angry();
                }
                if (p->f038 == 120.0f)
                    Drv_StartAction(7, 0, 1);
                if (p->f038 >= 150.0f)
                    p->b18 = 1;
                break;
            }
            break;
        case 11:
            rate = 0.3f;
            nlPushMatrix(0);
            psgUpdatePartTracks(p);
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            if (p->f038 < (float)(*p->f034 - 2))
                p->f038++;
            nlPopMatrix(1);
            break;
        case 12:
            rate = 0.3f;
            nlPushMatrix(0);
            psgUpdatePartTracks(p);
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            p->f038 -= 1.5f;
            if (p->f038 <= 2.0f) {
                p->substate = 0;
                psgEnterState3(p, p->substate);
                FcvStoreBuffer(p->f034, p->f038, &D_0c2ab17c[p->rideon]);
            }
            nlPopMatrix(1);
            break;
        case 13:
        case 14:
            rate = 0.1f;
            nlPushMatrix(0);
            psgUpdatePartTracks(p);
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            p->f038 += 1.0f;
            if (p->f038 >= (float)(*p->f034 - 2)) {
                p->substate = 0;
                psgEnterState3(p, p->substate);
            }
            nlPopMatrix(1);
            break;
        case 15:
            rate = 0.1f;
            nlPushMatrix(0);
            psgUpdatePartTracks(p);
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            p->f038 += 1.0f;
            if ((int)p->f038 == 58)
                Sound_Request(2473, 2);
            if (p->f038 >= (float)(*p->f034 - 2)) {
                p->substate = 0;
                psgEnterState3(p, p->substate);
            }
            nlPopMatrix(1);
            break;
        }
        switch (p->substate) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            FcvPlayBuffer(&p->fcv, p->chara);
            break;
        default:
            psgJolt(p, rate, &p->fcv);
            break;
        }
    }
    nlPopMatrix(1);
    D_0c13daa0 = 1;
    D_0c13daa4 = 0;
    D_0c13daa8 = 0;
}

void psgJolt(tagPASSENGER *p, float rate, tagFCVIPBUFFER *buf)
{
    NLpoint3 acc;
    NLpoint3 *d = &acc;
    float up, k2, k, damp, t;
    int turn;
    NLpoint3 *g = &D_0c2aa720;

    d->x = nlInnerProduct(g, &D_0c2aa678);
    d->y = nlInnerProduct(g, &D_0c2aa684);
    d->z = nlInnerProduct(g, &D_0c2aa690);
    d->x *= rate / 4.0f;
    d->y *= rate / 2.0f;
    d->z *= rate / 2.0f;
    if (d->x > 1.0f)
        d->x = 1.0f;
    else if (d->x < -1.0f)
        d->x = -1.0f;
    t = d->y;
    if (t > 1.0f)
        d->y = 1.0f;
    else if (t < 0.0f)
        d->y = 0.0f;
    t = d->z;
    if (t > 1.0f)
        d->z = 1.0f;
    else if (t < -1.0f)
        d->z = -1.0f;

    k = 0.85f;
    k2 = 7.0f;
    damp = 0.8f;
    up = D_0c2ab17c[p->rideon].pos[0].y - buf->pos[0].y;
    if (up > -0.5f && up < 0.5f)
        D_0c2ab710[p->rideon].up += d->y * 0.5f;
    if (up >= 0.0f) {
        k *= up;
        D_0c2ab710[p->rideon].up -= k / 65.0f;
    } else {
        k2 *= up;
        D_0c2ab710[p->rideon].up -= k2 / 65.0f;
    }
    D_0c2ab710[p->rideon].up *= damp;
    if (D_0c2ab710[p->rideon].up > 5.0f)
        D_0c2ab710[p->rideon].up = 5.0f;
    else if (D_0c2ab710[p->rideon].up < -1.0f)
        D_0c2ab710[p->rideon].up = -1.0f;
    D_0c2ab17c[p->rideon].pos[0].y += D_0c2ab710[p->rideon].up;

    k = 0.5f;
    damp = 0.85f;
    turn = D_0c2ab17c[p->rideon].ang[0].z - buf->ang[0].z;
    D_0c2ab710[p->rideon].a.x += -(int)(d->x * 2730.0f);
    D_0c2ab710[p->rideon].a.x -= (int)((float)turn * k / 65.0f);
    D_0c2ab710[p->rideon].a.x = (int)((float)D_0c2ab710[p->rideon].a.x * damp);
    D_0c2ab17c[p->rideon].ang[0].z += D_0c2ab710[p->rideon].a.x;
    if (D_0c2ab17c[p->rideon].ang[0].z > 3641)
        D_0c2ab17c[p->rideon].ang[0].z = 3641;
    else if (D_0c2ab17c[p->rideon].ang[0].z < -3641)
        D_0c2ab17c[p->rideon].ang[0].z = -3641;

    k = 3.0f;
    damp = 0.8f;
    turn = D_0c2ab17c[p->rideon].ang[1].y - buf->ang[1].y;
    D_0c2ab710[p->rideon].a.z += -(int)(d->x * 2730.0f);
    D_0c2ab710[p->rideon].a.z -= (int)((float)turn * k / 15.0f);
    D_0c2ab710[p->rideon].a.z = (int)((float)D_0c2ab710[p->rideon].a.z * damp);
    D_0c2ab17c[p->rideon].ang[1].y += D_0c2ab710[p->rideon].a.z;
    if (D_0c2ab17c[p->rideon].ang[1].y > 3641)
        D_0c2ab17c[p->rideon].ang[1].y = 3641;
    else if (D_0c2ab17c[p->rideon].ang[1].y < -3641)
        D_0c2ab17c[p->rideon].ang[1].y = -3641;

    k = 0.6f;
    damp = 0.95f;
    turn = D_0c2ab17c[p->rideon].ang[1].z - buf->ang[1].z;
    D_0c2ab710[p->rideon].b.x += (int)(d->z * 2730.0f) - (int)(d->y * 2730.0f);
    D_0c2ab710[p->rideon].b.x -= (int)((float)turn * k / 15.0f);
    D_0c2ab710[p->rideon].b.x = (int)((float)D_0c2ab710[p->rideon].b.x * damp);
    D_0c2ab17c[p->rideon].ang[1].z += D_0c2ab710[p->rideon].b.x;
    if (D_0c2ab17c[p->rideon].ang[1].z > 20025)
        D_0c2ab17c[p->rideon].ang[1].z = 20025;
    else if (D_0c2ab17c[p->rideon].ang[1].z < 8192)
        D_0c2ab17c[p->rideon].ang[1].z = 8192;

    k = 1.0f;
    damp = 0.8f;
    turn = D_0c2ab17c[p->rideon].ang[2].x - buf->ang[2].x;
    D_0c2ab710[p->rideon].b.y += -(int)(d->x * 2730.0f);
    D_0c2ab710[p->rideon].b.y -= (int)((float)turn * k / 7.0f);
    D_0c2ab710[p->rideon].b.y = (int)((float)D_0c2ab710[p->rideon].b.y * damp);
    D_0c2ab17c[p->rideon].ang[2].x += D_0c2ab710[p->rideon].b.y;
    if (D_0c2ab17c[p->rideon].ang[2].x > 5461)
        D_0c2ab17c[p->rideon].ang[2].x = 5461;
    else if (D_0c2ab17c[p->rideon].ang[2].x < -5461)
        D_0c2ab17c[p->rideon].ang[2].x = -5461;

    k = 0.5f;
    damp = 0.92f;
    turn = D_0c2ab17c[p->rideon].ang[2].z - buf->ang[2].z;
    D_0c2ab710[p->rideon].b.z += (int)(d->z * 8192.0f);
    D_0c2ab710[p->rideon].b.z -= (int)((float)turn * k / 7.0f);
    D_0c2ab710[p->rideon].b.z = (int)((float)D_0c2ab710[p->rideon].b.z * damp);
    D_0c2ab17c[p->rideon].ang[2].z += D_0c2ab710[p->rideon].b.z;
    if (D_0c2ab17c[p->rideon].ang[2].z > 8192)
        D_0c2ab17c[p->rideon].ang[2].z = 8192;
    else if (D_0c2ab17c[p->rideon].ang[2].z < -8192)
        D_0c2ab17c[p->rideon].ang[2].z = -8192;

    D_0c2ab17c[p->rideon].pos[0].x = buf->pos[0].x;
    D_0c2ab17c[p->rideon].pos[0].z = buf->pos[0].z;
    D_0c2ab17c[p->rideon].pos[1].x = buf->pos[1].x;
    D_0c2ab17c[p->rideon].pos[1].y = buf->pos[1].y;
    D_0c2ab17c[p->rideon].pos[1].z = buf->pos[1].z;
    D_0c2ab17c[p->rideon].pos[2].x = buf->pos[2].x;
    D_0c2ab17c[p->rideon].pos[2].y = buf->pos[2].y;
    D_0c2ab17c[p->rideon].pos[2].z = buf->pos[2].z;
    D_0c2ab17c[p->rideon].pos[3].x = buf->pos[3].x;
    D_0c2ab17c[p->rideon].pos[3].y = buf->pos[3].y;
    D_0c2ab17c[p->rideon].pos[3].z = buf->pos[3].z;
    D_0c2ab17c[p->rideon].pos[4].x = buf->pos[4].x;
    D_0c2ab17c[p->rideon].pos[4].y = buf->pos[4].y;
    D_0c2ab17c[p->rideon].pos[4].z = buf->pos[4].z;
    D_0c2ab17c[p->rideon].ang[0].x = buf->ang[0].x;
    D_0c2ab17c[p->rideon].ang[0].y = buf->ang[0].y;
    D_0c2ab17c[p->rideon].ang[1].x = buf->ang[1].x;
    D_0c2ab17c[p->rideon].ang[2].y = buf->ang[2].y;
    D_0c2ab17c[p->rideon].ang[3].x = buf->ang[3].x;
    D_0c2ab17c[p->rideon].ang[3].y = buf->ang[3].y;
    D_0c2ab17c[p->rideon].ang[3].z = buf->ang[3].z;
    D_0c2ab17c[p->rideon].ang[4].x = buf->ang[4].x;
    D_0c2ab17c[p->rideon].ang[4].y = buf->ang[4].y;
    D_0c2ab17c[p->rideon].ang[4].z = buf->ang[4].z;
    D_0c2ab17c[p->rideon].ang[5].x = buf->ang[5].x;
    D_0c2ab17c[p->rideon].ang[5].y = buf->ang[5].y;
    D_0c2ab17c[p->rideon].ang[5].z = buf->ang[5].z;
    D_0c2ab17c[p->rideon].ang[6].x = buf->ang[6].x;
    D_0c2ab17c[p->rideon].ang[6].y = buf->ang[6].y;
    D_0c2ab17c[p->rideon].ang[6].z = buf->ang[6].z;
    D_0c2ab17c[p->rideon].ang[7].x = buf->ang[7].x;
    D_0c2ab17c[p->rideon].ang[7].y = buf->ang[7].y;
    D_0c2ab17c[p->rideon].ang[7].z = buf->ang[7].z;
    D_0c2ab17c[p->rideon].ang[8].x = buf->ang[8].x;
    D_0c2ab17c[p->rideon].ang[8].y = buf->ang[8].y;
    D_0c2ab17c[p->rideon].ang[8].z = buf->ang[8].z;
    D_0c2ab17c[p->rideon].ang[9].x = buf->ang[9].x;
    D_0c2ab17c[p->rideon].ang[9].y = buf->ang[9].y;
    D_0c2ab17c[p->rideon].ang[9].z = buf->ang[9].z;
    D_0c2ab17c[p->rideon].ang[10].x = buf->ang[10].x;
    D_0c2ab17c[p->rideon].ang[10].y = buf->ang[10].y;
    D_0c2ab17c[p->rideon].ang[10].z = buf->ang[10].z;
    D_0c2ab17c[p->rideon].ang[11].x = buf->ang[11].x;
    D_0c2ab17c[p->rideon].ang[11].y = buf->ang[11].y;
    D_0c2ab17c[p->rideon].ang[11].z = buf->ang[11].z;
    psgUpdatePartTracks(p);
    FcvPlayBuffer(&D_0c2ab17c[p->rideon], p->chara);
}

float drvAccelDot(void)
{
    return nlInnerProduct(&D_0c2aa720, &D_0c2aa690);
}

void psgFrameState4(tagPASSENGER *p)
{
    float wait[3] = { 170.0f, 115.0f, 115.0f };
    NLpoint3 v, pos;

    if (p->b24 == 0)
        D_0c13dbec++;
    switch (p->substate) {
    case 0:
        nlPushMatrix(0);
        psgSeatMatrix(p);
        if (p->b16) {
            psgStepBlend(p);
            FcvPlayBuffer(&p->fcv, p->chara);
        } else {
            psgUpdatePartTracks(p);
            FcvStoreBuffer(p->f034, p->f038, &p->fcv);
            FcvPlayBuffer(&p->fcv, p->chara);
            p->f038 += 1.0f;
            switch ((int)p->f034) {
            case 0x0C956FCC: case 0x0C95A230: case 0x0C95D7C4: case 0x0C960308:
            case 0x0C962F0C: case 0x0C9659C0: case 0x0C9684A4: case 0x0C96B138:
                if (p->f038 >= (float)(*p->f034 - 2)) {
                    nlRotateAZ(p->fcv.ang[0].z);
                    nlRotateAY(p->fcv.ang[0].y);
                    nlRotateAX(p->fcv.ang[0].x);
                    nlCalcVector(&D_0c0d43b4, &v);
                    v.y = 0.0f;
                    nlUnitVector(&v);
                    p->f010 = nlArcTan2(v.x, v.z) - 0x8000;
                    p->fcv.ang[0].x = 0;
                    p->fcv.ang[0].y = 0;
                    p->fcv.ang[0].z = 0;
                    nlPushMatrix((int)D_0c176e4c[0].mat);
                    if (CourseMode == 2 && MiniGame_No == 14) {
                        nlTranslateV(&D_0c13e0c4[p->rideon]);
                        if (p->b5 == 0)
                            p->f010 += 0x8000;
                    }
                    if (p->b5)
                        nlTranslate(14.828f, 7.5f, -6.464f);
                    else
                        nlTranslate(-14.828f, 7.5f, -6.464f);
                    nlGetTranslate(&pos);
                    Psg_SetPosPtr(p, &pos);
                    nlPopMatrix(1);
                    p->substate = 2;
                    psgEnterState4(p, p->substate);
                    if (p->b24 == 0) {
                        p->b24 = 1;
                        D_0c2aaa28 &= ~2;
                        SetLandmark(3);
                    }
                } else if (p->b24 == 0 && D_0c13dbec >= 170) {
                    p->b24 = 1;
                    D_0c2aaa28 &= ~2;
                    SetLandmark(3);
                }
                break;
            default:
                if (p->f038 >= (float)(*p->f034 - 2)) {
                    p->substate++;
                    nlCalcVector(&D_0c0d43d8, &v);
                    v.y = 0.0f;
                    nlUnitVector(&v);
                    p->f010 = nlArcTan2(v.x, v.z);
                    nlPushMatrix((int)D_0c176e4c[0].mat);
                    if (CourseMode == 2 && MiniGame_No == 14) {
                        if (p->b5 == 0)
                            p->f010 += 0x8000;
                        nlTranslateV(&D_0c13e0c4[p->rideon]);
                    }
                    if (p->b5)
                        nlTranslate(14.828f, 0.0f, -6.464f);
                    else
                        nlTranslate(-14.828f, 0.0f, -6.464f);
                    nlGetTranslate(&pos);
                    Psg_SetPosPtr(p, &pos);
                    nlPopMatrix(1);
                    psgEnterState4(p, p->substate);
                }
                break;
            }
        }
        nlPopMatrix(1);
        break;
    case 1:
        nlPushMatrix(0);
        psgPutShadow(p);
        psgUpdatePartTracks(p);
        FcvStoreBuffer(p->f034, p->f038, &p->fcv);
        FcvPlayBuffer(&p->fcv, p->chara);
        p->f038 += 1.0f;
        switch ((int)p->f034) {
        case 0x0C95D7C4: case 0x0C960308:
            if (p->b14 == 0 && p->f038 >= 57.0f) {
                Sound_Request(2473, 2);
                p->b14 = 1;
            }
            break;
        case 0x0C9A23C8: case 0x0C9A3E8C:
            /* both sides of each window are the same: it never opens */
            if ((p->f038 >= -(p->runSpeed * 0.5f) + 66.0f && p->f038 < -(p->runSpeed * 0.5f) + 66.0f)
                || (p->f038 >= -(p->runSpeed * 0.5f) + 90.0f && p->f038 < -(p->runSpeed * 0.5f) + 90.0f)) {
                Sound_Request(2473, 2);
                p->b14 = 1;
            }
            break;
        case 0x0C9C3718: case 0x0C9C51AC:
            if (p->b14 == 0 && p->f038 >= 29.0f) {
                Sound_Request(937, 2);
                p->b14 = 1;
            }
            break;
        case 0x0C9BBD68: case 0x0C9BE3CC: case 0x0C9C0A30: case 0x0C9C20A4:
            if (p->b14 == 0 && p->f038 >= 36.0f) {
                Sound_Request(937, 2);
                p->b14 = 1;
            }
            break;
        }
        if (p->f034 == mot_0c9891b0) {
            NLpoint3 puff[2] = { { -2.3563f, 16.9127f, -1.9241f }, { 1.00563887f, -0.48699395f, -0.3996306f } };
            NLpoint3 at, to;

            if ((int)p->f038 == 69) {
                nlCalcPoint(&puff[0], &at);
                nlCalcVector(&puff[1], &to);
                SetEffect(&at, &to, 2);
            }
        } else if (p->f034 == mot_0c98b054) {
            NLpoint3 puff[2] = { { 2.3563f, 16.9127f, -1.9241f }, { -1.00443831f, -0.48847253f, -0.40084384f } };
            NLpoint3 at, to;

            if ((int)p->f038 == 69) {
                nlCalcPoint(&puff[0], &at);
                nlCalcVector(&puff[1], &to);
                SetEffect(&at, &to, 2);
            }
        } else if (p->f034 == mot_0c98cef8 || p->f034 == mot_0c98e9ac || p->f034 == mot_0c990460
                   || p->f034 == mot_0c992634 || p->f034 == mot_0c998e20 || p->f034 == mot_0c99ad04) {
            if ((int)p->f038 == 48)
                carSpreadWheelLoad(p->b5 ? 0.0f : 1.0f, 0.75f, 10.0f);
        } else if (p->f034 == mot_0c9944d8 || p->f034 == mot_0c99697c) {
            switch ((int)p->f038) {
            case 10: case 20: case 30: case 40:
                carSpreadWheelLoad(p->b5 ? 0.0f : 1.0f, 0.75f, 10.0f);
                break;
            case 56:
                carSpreadWheelLoad(p->b5 ? 0.0f : 1.0f, 0.75f, 30.0f);
                break;
            }
        } else if (p->f034 == mot_0c9c0a30 || p->f034 == mot_0c9c20a4 || p->f034 == mot_0c9bbd68
                   || p->f034 == mot_0c9be3cc) {
            if ((int)p->f038 == 36)
                carSpreadWheelLoad(p->b5 ? 0.0f : 1.0f, 0.75f, 30.0f);
        }
        if (p->f038 >= (float)(*p->f034 - 2)) {
            nlRotateAZ(p->fcv.ang[0].z);
            nlRotateAY(p->fcv.ang[0].y);
            nlRotateAX(p->fcv.ang[0].x);
            nlCalcVector(&D_0c0d43b4, &v);
            v.y = 0.0f;
            nlUnitVector(&v);
            p->f010 = nlArcTan2(v.x, v.z) - 0x8000;
            p->fcv.ang[0].x = 0;
            p->fcv.ang[0].y = 0;
            p->fcv.ang[0].z = 0;
            p->walkSpeed = 0.0f;
            p->runSpeed = 0.5f;
            p->substate++;
            psgEnterState4(p, p->substate);
            if (p->b24 == 0) {
                p->b24 = 1;
                D_0c2aaa28 &= ~2;
                SetLandmark(3);
            }
        } else if (p->b24 == 0 && (float)D_0c13dbec >= wait[p->b9]) {
            p->b24 = 1;
            D_0c2aaa28 &= ~2;
            SetLandmark(3);
        }
        nlPopMatrix(1);
        break;
    case 2:
        nlPushMatrix(0);
        if (p->b16) {
            psgPutShadow(p);
            psgStepBlend(p);
            FcvPlayBuffer(&p->fcv, p->chara);
        } else {
            float dist;

            if (p->f118 != 0)
                psgFreeIpBuff(p);
            dist = psgRunToPoint(p, &D_0c13e0b8[D_0c1ebf30][MiniGame_No][p->f140]);
            psgPutShadow(p);
            psgUpdatePartTracks(p);
            FcvPlay(p->f034, p->chara, p->f038);
            p->f038 += p->runSpeed;
            if (dist < 3.0f) {
                p->substate++;
                if (CourseMode == 2 && MiniGame_No == 10 && p->chara == 33)
                    Start_PoleMarriageKiss();
                if (CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(p->chara, 0))
                    Start_Proposal(p->rideon, 0, p->pos);
            }
        }
        nlPopMatrix(1);
        break;
    case 3:
        p->b17 = 1;
        break;
    }
}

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

/* Not in this unit (+tail): functions of Sega's file that lie in front of it (0C06A41E on). The compiler reloads their addresses at each
   call only when they are in the same file. psgFileRest keeps them out of bsr's reach, as they are in the game. */
#define W1 _builtin_sleep();
#define W4 W1 W1 W1 W1
#define W16 W4 W4 W4 W4
#define W64 W16 W16 W16 W16
#define W256 W64 W64 W64 W64
void psgFileRest(void)
{
    W256 W256 W256 W256 W256 W256 W256 W256 W256
}
void psgSetState(tagPASSENGER *p, int state, int a, int b)
{
}
void psgEnterState1(tagPASSENGER *p, int arg)
{
}
void psgEnterState2(tagPASSENGER *p, int arg)
{
}
void psgEnterState3(tagPASSENGER *p, int arg)
{
}
void psgEnterState4(tagPASSENGER *p, int arg)
{
}
void psgEnterState5(tagPASSENGER *p, int arg)
{
}
