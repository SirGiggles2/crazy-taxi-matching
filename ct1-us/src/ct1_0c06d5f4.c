/* Partial, not a build unit yet: 0C06D5F4-0C06FDBC, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Customers (tagPASSENGER): what each state does every frame (1 running up, 2 getting on, 3 riding, 4 getting off, 5, 6 left behind),
 * the jolts of a seated customer, and setting the customer's place on the ground.
 * The real file goes on on both sides (psgSetState .. psgPutMarker): the functions between the STAND-IN lines are not Sega's code. They only
 * give SHC the callees of the same file at about the right distance (bsr near, a fresh address load far away). */

typedef struct tagNLpoint3 { float x, y, z; } NLpoint3;
typedef struct { int x, y, z; } ANGLE;

typedef struct {                    /* 0xCC, one pose */
    NLpoint3 pos[5];
    ANGLE ang[12];                  /* 0x3c */
} tagFCVIPBUFFER;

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
    int *f124;                      /* 0x124 */
    int *f128;                      /* 0x128 */
    int f12c;                       /* 0x12c */
    int f130;                       /* 0x130 */
    NLpoint3 f134;                  /* 0x134 */
    int f140;                       /* 0x140 */
    int f144;                       /* 0x144 */
    unsigned int kind : 3;          /* 0x148, from the most significant bit */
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
    char pad000[0x54];
    int driving;                    /* 0x054 */
    char pad058[0x20];
    NLpoint3 pos;                   /* 0x078 */
    char pad084[0x30];
    float mat[16];                  /* 0x0b4 */
} CAR;

typedef struct {
    NLpoint3 pos;                   /* 0x00 */
    NLpoint3 vec;                   /* 0x0c */
    float dist;                     /* 0x18 */
    int flag;                       /* 0x1c */
} GROUND;

typedef struct { float up; ANGLE a, b; } SWING;    /* speeds of a seated customer */
typedef struct { char pad00[44]; unsigned char port; char pad2d[3]; } PAD;
typedef struct { NLpoint3 pos, vec; } PUFF;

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
short GetAverageAngle(int a, int b, float rate);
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
void psgJolt(tagPASSENGER *p, tagFCVIPBUFFER *buf, float rate);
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

#define ROOT(p, k) (((NLpoint3 *)(p)->f034[2])[((int)(p)->f038 - (k)) * (((p)->f034[1] + 1) * 2 + 1)])

/* STAND-IN: psgSetState .. psgFrame */
void psgSetState(tagPASSENGER *p, int state, int a, int b)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
}

void psgEnterState1(tagPASSENGER *p, int arg)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
}

void psgEnterState2(tagPASSENGER *p, int arg)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
}

void psgEnterState3(tagPASSENGER *p, int arg)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
}

void psgEnterState4(tagPASSENGER *p, int arg)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
}

void psgEnterState5(tagPASSENGER *p, int arg)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
}

void standIn0(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
}

void standIn1(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
}

void standIn2(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
}

void standIn3(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
}

/* STAND-IN ends */

void psgFrameState1(tagPASSENGER *p)
{
    NLpoint3 d;
    NLpoint3 unused[4];             /* Sega's stack frame has 56 bytes that nothing uses */
    NLpoint3 v1, v2;
    float len, dist, c, s;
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
            s = _builtin_sqrtf(1.0f - c * c);
        else
            s = -_builtin_sqrtf(1.0f - c * c);
        ang = nlArcTan2(s, c);
        p->f010 = GetAverageAngle(p->f010, ang, 0.8f);
        nlRotateAY(p->f010 + 0x8000);
        v1 = ROOT(p, 1);
        v2 = ROOT(p, 0);
        v2.y = 0.0f;
        v1.y = 0.0f;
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
            nlGetAverageVector(&p->pos, &d, 1.0f, 0.25f, &p->pos);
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

    D_0c13daa0 = 0;
    D_0c13daa4 = 1;
    D_0c13daa8 = 1;
    nlPushMatrix(0);
    psgSeatMatrix(p);
    if (p->b16) {
        psgStepBlend(p);
        psgJolt(p, p->f118, 0.5f);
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
                switch ((D_0c1ec4f4 - 150) % 90) {
                case 30:
                    p->substate = 8;
                    break;
                case 60:
                    p->substate = 7;
                    break;
                default:
                    p->substate = 9;
                    break;
                }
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
                p->f038 += 1.0f;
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
            psgJolt(p, &p->fcv, rate);
            break;
        }
    }
    nlPopMatrix(1);
    D_0c13daa0 = 1;
    D_0c13daa4 = 0;
    D_0c13daa8 = 0;
}

void psgJolt(tagPASSENGER *p, tagFCVIPBUFFER *buf, float rate)
{
    NLpoint3 acc;
    NLpoint3 *d = &acc;
    float up;
    int turn;

    d->x = nlInnerProduct(&D_0c2aa720, &D_0c2aa678);
    d->y = nlInnerProduct(&D_0c2aa720, &D_0c2aa684);
    d->z = nlInnerProduct(&D_0c2aa720, &D_0c2aa690);
    d->x *= rate / 4.0f;
    d->y *= rate / 2.0f;
    d->z *= rate / 2.0f;
    if (d->x > 1.0f)
        d->x = 1.0f;
    else if (d->x < -1.0f)
        d->x = -1.0f;
    if (d->y > 1.0f)
        d->y = 1.0f;
    else if (d->y < 0.0f)
        d->y = 0.0f;
    if (d->z > 1.0f)
        d->z = 1.0f;
    else if (d->z < -1.0f)
        d->z = -1.0f;

    up = D_0c2ab17c[p->rideon].pos[0].y - buf->pos[0].y;
    if (up > -0.5f && up < 0.5f)
        D_0c2ab710[p->rideon].up += d->y * 0.5f;
    if (up >= 0.0f)
        D_0c2ab710[p->rideon].up -= up * 0.85f / 65.0f;
    else
        D_0c2ab710[p->rideon].up -= up * 7.0f / 65.0f;
    D_0c2ab710[p->rideon].up *= 0.8f;
    if (D_0c2ab710[p->rideon].up > 5.0f)
        D_0c2ab710[p->rideon].up = 5.0f;
    else if (D_0c2ab710[p->rideon].up < -1.0f)
        D_0c2ab710[p->rideon].up = -1.0f;
    D_0c2ab17c[p->rideon].pos[0].y += D_0c2ab710[p->rideon].up;

    turn = D_0c2ab17c[p->rideon].ang[0].z - buf->ang[0].z;
    D_0c2ab710[p->rideon].a.x += -(int)(d->x * 2730.0f);
    D_0c2ab710[p->rideon].a.x -= (int)((float)turn * 0.5f / 65.0f);
    D_0c2ab710[p->rideon].a.x = (int)((float)D_0c2ab710[p->rideon].a.x * 0.85f);
    D_0c2ab17c[p->rideon].ang[0].z += D_0c2ab710[p->rideon].a.x;
    if (D_0c2ab17c[p->rideon].ang[0].z > 3641)
        D_0c2ab17c[p->rideon].ang[0].z = 3641;
    else if (D_0c2ab17c[p->rideon].ang[0].z < -3641)
        D_0c2ab17c[p->rideon].ang[0].z = -3641;

    turn = D_0c2ab17c[p->rideon].ang[1].y - buf->ang[1].y;
    D_0c2ab710[p->rideon].a.z += -(int)(d->x * 2730.0f);
    D_0c2ab710[p->rideon].a.z -= (int)((float)turn * 3.0f / 15.0f);
    D_0c2ab710[p->rideon].a.z = (int)((float)D_0c2ab710[p->rideon].a.z * 0.8f);
    D_0c2ab17c[p->rideon].ang[1].y += D_0c2ab710[p->rideon].a.z;
    if (D_0c2ab17c[p->rideon].ang[1].y > 3641)
        D_0c2ab17c[p->rideon].ang[1].y = 3641;
    else if (D_0c2ab17c[p->rideon].ang[1].y < -3641)
        D_0c2ab17c[p->rideon].ang[1].y = -3641;

    turn = D_0c2ab17c[p->rideon].ang[1].z - buf->ang[1].z;
    D_0c2ab710[p->rideon].b.x += (int)(d->z * 2730.0f) - (int)(d->y * 2730.0f);
    D_0c2ab710[p->rideon].b.x -= (int)((float)turn * 0.6f / 15.0f);
    D_0c2ab710[p->rideon].b.x = (int)((float)D_0c2ab710[p->rideon].b.x * 0.95f);
    D_0c2ab17c[p->rideon].ang[1].z += D_0c2ab710[p->rideon].b.x;
    if (D_0c2ab17c[p->rideon].ang[1].z > 20025)
        D_0c2ab17c[p->rideon].ang[1].z = 20025;
    else if (D_0c2ab17c[p->rideon].ang[1].z < 8192)
        D_0c2ab17c[p->rideon].ang[1].z = 8192;

    turn = D_0c2ab17c[p->rideon].ang[2].x - buf->ang[2].x;
    D_0c2ab710[p->rideon].b.y += -(int)(d->x * 2730.0f);
    D_0c2ab710[p->rideon].b.y -= (int)((float)turn * 1.0f / 7.0f);
    D_0c2ab710[p->rideon].b.y = (int)((float)D_0c2ab710[p->rideon].b.y * 0.8f);
    D_0c2ab17c[p->rideon].ang[2].x += D_0c2ab710[p->rideon].b.y;
    if (D_0c2ab17c[p->rideon].ang[2].x > 5461)
        D_0c2ab17c[p->rideon].ang[2].x = 5461;
    else if (D_0c2ab17c[p->rideon].ang[2].x < -5461)
        D_0c2ab17c[p->rideon].ang[2].x = -5461;

    turn = D_0c2ab17c[p->rideon].ang[2].z - buf->ang[2].z;
    D_0c2ab710[p->rideon].b.z += (int)(d->z * 8192.0f);
    D_0c2ab710[p->rideon].b.z -= (int)((float)turn * 0.5f / 7.0f);
    D_0c2ab710[p->rideon].b.z = (int)((float)D_0c2ab710[p->rideon].b.z * 0.92f);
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
    float half;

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
                    nlRotateAZ(p->fcv.ang[1].z);
                    nlRotateAY(p->fcv.ang[1].y);
                    nlRotateAX(p->fcv.ang[1].x);
                    nlCalcVector(&D_0c0d43b4, &v);
                    v.y = 0.0f;
                    nlUnitVector(&v);
                    p->f010 = nlArcTan2(v.x, v.z) - 0x8000;
                    p->fcv.ang[1].x = 0;
                    p->fcv.ang[1].y = 0;
                    p->fcv.ang[1].z = 0;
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
            half = -(p->runSpeed * 0.5f);       /* both sides of each window are the same: it never opens */
            if ((p->f038 >= half + 66.0f && p->f038 < half + 66.0f) || (p->f038 >= half + 90.0f && p->f038 < half + 90.0f)) {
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
            PUFF puff = { { -2.3563f, 16.9127f, -1.9241f }, { 1.005639f, -0.486994f, -0.3996306f } };
            NLpoint3 at, to;

            if ((int)p->f038 == 69) {
                nlCalcPoint(&puff.pos, &at);
                nlCalcVector(&puff.vec, &to);
                SetEffect(&at, &to, 2);
            }
        } else if (p->f034 == mot_0c98b054) {
            PUFF puff = { { 2.3563f, 16.9127f, -1.9241f }, { -1.004438f, -0.4884726f, -0.4008439f } };
            NLpoint3 at, to;

            if ((int)p->f038 == 69) {
                nlCalcPoint(&puff.pos, &at);
                nlCalcVector(&puff.vec, &to);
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
            nlRotateAZ(p->fcv.ang[1].z);
            nlRotateAY(p->fcv.ang[1].y);
            nlRotateAX(p->fcv.ang[1].x);
            nlCalcVector(&D_0c0d43b4, &v);
            v.y = 0.0f;
            nlUnitVector(&v);
            p->f010 = nlArcTan2(v.x, v.z) - 0x8000;
            p->fcv.ang[1].x = 0;
            p->fcv.ang[1].y = 0;
            p->fcv.ang[1].z = 0;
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
        v2.y = 0.0f;
        v1.y = 0.0f;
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

/* STAND-IN: Psg_SetMoveSpeed .. psgPutMarker */
void standIn4(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
}

void standIn5(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
}

void psgFreeIpBuff(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
}

void psgPutShadow(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
}

void psgSeatMatrix(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
}

void psgFaceTaxi(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
}

void psgFaceBoyFriend(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
}

void psgPlayBlend(tagPASSENGER *p, int a)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
}

void psgStepBlend(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
}

float psgRunToPoint(tagPASSENGER *p, NLpoint3 *to)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    return to->x;
}

void psgUpdatePartTracks(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
}

void standIn6(tagPASSENGER *p)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
}

void psgPutMarker(tagPASSENGER *p, int on)
{
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
    ((volatile int *)p)[2]++;
    ((volatile int *)p)[3]++;
    ((volatile int *)p)[4]++;
    ((volatile int *)p)[5]++;
    ((volatile int *)p)[6]++;
    ((volatile int *)p)[7]++;
    ((volatile int *)p)[8]++;
    ((volatile int *)p)[9]++;
    ((volatile int *)p)[10]++;
    ((volatile int *)p)[11]++;
    ((volatile int *)p)[12]++;
    ((volatile int *)p)[13]++;
    ((volatile int *)p)[14]++;
    ((volatile int *)p)[15]++;
    ((volatile int *)p)[0]++;
    ((volatile int *)p)[1]++;
}

/* STAND-IN ends */
