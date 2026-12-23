/* Partial, not a build unit yet: 0C06A3D4-0C07125C, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Crazy Taxi 1 US 0C06A3D4-0C07125C: customers (tagPASSENGER), all of Sega's source file: set up, the entries of the states, the event of a
 * customer (Psg_Execute), the frame states, how he is shaken in the car, his place, motions and models, the time left on the screen, and
 * the customer after the ride (EndPsg). */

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
    int f028;                       /* 0x028, a place, a direction or a number */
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
    char pad000[0x20];
    int hit;                        /* 0x020, bits: what the car ran into */
    char pad024[0x30];
    int driving;                    /* 0x054 */
    int small;                      /* 0x058 */
    char pad05c[0x1c];
    NLpoint3 pos;                   /* 0x078 */
    short f084;                     /* 0x084 */
    short dir;                      /* 0x086 */
    char pad088[0xb4 - 0x88];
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
typedef struct { char pad00[33]; char f21; char pad22[10]; unsigned char port; char pad2d[3]; } PAD;

extern CAR D_0c176e4c[];            /* Car_Data */
extern PAD D_0c1ebf6c[];
extern NLpoint3 D_0c2aa678, D_0c2aa684, D_0c2aa690;     /* TaxiDriver: axes of the car */
extern NLpoint3 D_0c2aa720[];         /* TaxiDriver: acceleration */
extern tagFCVIPBUFFER D_0c2ab17c[7];
extern SWING D_0c2ab710[7];
extern NLpoint3 D_0c0d43b4;         /* 0, 0, 1 */
extern NLpoint3 D_0c0d43d8;         /* 0, 0, -1 */
extern NLpoint3 D_0c0d43e8[5];      /* where the customer gets on */
extern NLpoint3 D_0c13e0c4[7];      /* seats of the stage coach */
extern NLpoint3 **D_0c13e0b8[];
extern int *D_0c0d44f0[];        /* running motion, first kind is 23 */
extern int D_0c2ab7d4;              /* way of getting on */
extern int D_0c2aaa28;
extern float D_0c13dbe8;
extern int D_0c13dbec;
extern int D_0c13daa0, D_0c13daa4, D_0c13daa8;
extern unsigned char RideonCamFlag; /* one bit per customer: the camera has shown him getting on */
extern int CourseMode;
extern int MiniGame_No;
extern int D_0c1ebf30;
extern int D_0c1ec4b4;              /* time left */
extern int D_0c1ec4ec;
extern int D_0c1ec4f4;
extern int mot_0c956fcc[], mot_0c95a230[], mot_0c95d7c4[], mot_0c960308[], mot_0c962f0c[], mot_0c9659c0[], mot_0c9684a4[], mot_0c96b138[];
extern int mot_0c9891b0[], mot_0c98b054[], mot_0c98cef8[], mot_0c98e9ac[], mot_0c990460[], mot_0c992634[], mot_0c998e20[], mot_0c99ad04[];
extern int mot_0c9944d8[], mot_0c99697c[], mot_0c9c0a30, mot_0c9c20a4[], mot_0c9bbd68[], mot_0c9be3cc[];

float _builtin_sqrtf(float x);
float _builtin_fabsf(float x);
void nlPushMatrix(float *m);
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
    int f000;                       /* 0x000 */
    char pad004[0xc];
    int mode;                       /* 0x010 */
    char pad014[0x1d8 - 0x14];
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
    int left;                       /* 0x00 */
    int pad04[16];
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

typedef struct { int pad[8]; NLpoint3 pos; int pad2c[4]; int state, substate; } BOYFRIEND;
typedef struct { int pad00[2]; int left; int pad0c[2]; int right; } PARTS;     /* models of a customer */

typedef void (*PsgEntry)(tagPASSENGER *p, int arg);
typedef struct { PsgEntry f[7]; } PsgEntryTable;
typedef void (*PsgFrameFunc)(tagPASSENGER *p);

typedef struct {                    /* a place of the stage: a stop or a goal */
    int state;                      /* 0x00 */
    NLpoint3 pos;                   /* 0x04 */
    int f10;
    float radius;                   /* 0x14 */
} PLACE;

typedef struct {
    int state;                      /* 0x00, 5: the taxi has stopped for the customer */
    int f04;
    NLpoint3 pos;                   /* 0x08 */
} STOP;

typedef struct {                    /* event of a customer */
    char pad000[0x14];
    STOP *stop;                     /* 0x014 */
    int f018;
    tagPASSENGER psg;               /* 0x01c */
    int step;                       /* 0x174 */
    char pad178[0x198 - 0x178];
    PLACE *goal;                    /* 0x198 */
} PSGEVENT;

#define COUNT(a) (sizeof(a) / sizeof(a[0]))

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
extern float PsgPeraDistance;
extern float D_0c13dbdc;
extern float D_0c13dbe0;
extern float D_0c13dbe4;
extern NLpoint3 vecZero;
extern NLpoint3 vecAxisX;
extern TRACK D_0c0d4580[];
extern TRACK D_0c0d4588[];
extern int mot_0ca80184[];
extern int mot_0cad674c[];
extern int mot_0cadacf4[];
extern int mot_0cadb018[];
extern int mot_0cadb33c[];
extern int mot_0cadb660[];
extern int mot_0cadb984[];
extern int mot_0cadbca8[];
extern int mot_0cae3244[];
extern int mot_0cae3568[];
extern int mot_0cae388c[];
extern int mot_0cae7fc0[];
extern int mot_0caebf38[];
extern int mot_0caec25c[];
extern int mot_0caec580[];
extern int mot_0caf04f8[];
extern int mot_0caf081c[];
extern int mot_0caf4794[];
extern int mot_0caf4ab8[];
extern int mot_0cb03914[];
extern int mot_0cb095f0[];
extern int mot_0cb0f2cc[];
extern int mot_0cb0f5f0[];
extern int mot_0cb0f914[];
extern int mot_0cb0fc38[];
extern int mot_0cb17990[];
extern int mot_0cb1d66c[];
extern int mot_0cb24c08[];
extern int mot_0cb24f2c[];
extern int mot_0cb25250[];
extern int mot_0cb2c030[];
extern int mot_0c972e68[];
extern NLpoint3 D_0c2aa678;         /* TaxiDriver + 0x1e0, side of the car */
extern NLpoint3 D_0c0d44b4[5];      /* the same, for each car */
extern int mot_0c9cace8[];
extern int mot_0c9cc72c[];
extern int mot_0c9ce170[];
extern int mot_0c9cf7a4[];
extern int mot_0c9d0dd8[];
extern int mot_0c9d454c[];
extern int mot_0c9d7990[];
extern int mot_0c9dab34[];
extern int mot_0c9de008[];
extern int mot_0c9dfa4c[];
extern int mot_0c9e1590[];
extern int mot_0c9e3054[];
extern int mot_0c9ef530[];
extern int mot_0ca75d74[];
extern int mot_0ca7bbdc[];
extern int mot_0ca8bcbc[];
extern int mot_0ca977f4[];
extern int mot_0caa143c[];
extern int mot_0caab084[];
extern int mot_0cab6bbc[];
extern int mot_0cac26f4[];
extern int mot_0cb32654[];
extern int mot_0cb38c78[];
extern int D_0c0e37e0;
extern TRACK D_0c0d1ec8[];
extern TRACK D_0c0d1ee0[];
extern TRACK D_0c0d4590[];
extern TRACK D_0c0d45a0[];
extern TRACK D_0c0d45b0[];
extern TRACK D_0c0d45c0[];
extern TRACK D_0c0d45d0[];
extern TRACK D_0c0d45e0[];
extern TRACK D_0c0d45f0[];
extern TRACK D_0c0d4600[];
extern TRACK D_0c0d4610[];
extern TRACK D_0c0d4620[];
extern TRACK D_0c0d4630[];
extern TRACK D_0c0d4658[];
extern TRACK D_0c0d4670[];
extern TRACK D_0c0d4688[];
extern TRACK D_0c0d46a0[];
extern TRACK D_0c0d46b0[];
extern TRACK D_0c0d46c0[];
extern TRACK D_0c0d46d0[];
extern TRACK D_0c0d46e0[];
extern TRACK D_0c0d46f0[];
extern int mot_0c8f2698[];
extern int mot_0c8f3a6c[];
extern int mot_0c8f5680[];
extern int mot_0c8f7644[];
extern int mot_0c8f96e8[];
extern int mot_0c8faeec[];
extern int mot_0c8fc580[];
extern int mot_0c8fd474[];
extern int mot_0c8fe818[];
extern int mot_0c8ff7fc[];
extern int mot_0c900390[];
extern int mot_0c901764[];
extern int mot_0c902298[];
extern int mot_0c9032dc[];
extern int mot_0c903e20[];
extern int mot_0c904da4[];
extern int mot_0c9057e8[];
extern int mot_0c90682c[];
extern int mot_0c907360[];
extern int mot_0c9082e4[];
extern int mot_0c908cf8[];
extern int mot_0c909d3c[];
extern int mot_0c90a900[];
extern int mot_0c90b914[];
extern int mot_0c90c478[];
extern int mot_0c90d5dc[];
extern int mot_0c90e230[];
extern int mot_0c90f424[];
extern int mot_0c9100a8[];
extern int mot_0c91150c[];
extern int mot_0c912130[];
extern int mot_0c913174[];
extern int mot_0c913cc8[];
extern int mot_0c914f1c[];
extern int mot_0c916e40[];
extern int mot_0c917e84[];
extern int mot_0c918988[];
extern int mot_0c91984c[];
extern int mot_0c91a5c0[];
extern int mot_0c91b2d4[];
extern int mot_0c91bd48[];
extern int mot_0c91c4bc[];
extern int mot_0c91d170[];
extern int mot_0c91e924[];
extern int mot_0c91fd28[];
extern int mot_0c92160c[];
extern int mot_0c923610[];
extern int mot_0c924e04[];
extern int mot_0c926538[];
extern int mot_0c92796c[];
extern int mot_0c929130[];
extern int mot_0c92a7a4[];
extern int mot_0c92bb18[];
extern int mot_0c92d18c[];
extern int mot_0c92e500[];
extern int mot_0c92fc64[];
extern int mot_0c9323f8[];
extern int mot_0c934ccc[];
extern int mot_0c937750[];
extern int mot_0c93a1a4[];
extern int mot_0c93cd68[];
extern int mot_0c93f94c[];
extern int mot_0c9424c0[];
extern int mot_0c945094[];
extern int mot_0c9735dc[];
extern int mot_0c973fb0[];
extern int mot_0c974724[];
extern int mot_0c974e98[];
extern int mot_0c9756dc[];
extern int mot_0c976110[];
extern int mot_0c976ba4[];
extern int mot_0c9777e8[];
extern int mot_0c97842c[];
extern int mot_0c979010[];
extern int mot_0c979f64;
extern int mot_0c97ad18[];
extern int mot_0c97b9cc[];
extern int mot_0c97c860[];
extern int mot_0c97dd54[];
extern int *D_0c2ab7e0[2];          /* body motion: getting off, then standing */
extern TRACK *D_0c2ab7e8[2];          /* part tracks of both */
extern TRACK *D_0c2ab7f0[2];
extern TRACK D_0c0d4720[];
extern TRACK D_0c0d4738[];
extern TRACK D_0c0d4750[];
extern TRACK D_0c0d4798[];
extern TRACK D_0c0d47b0[];
extern TRACK D_0c0d47c8[];
extern TRACK D_0c0d47e0[];
extern TRACK D_0c0d47f8[];
extern TRACK D_0c0d4808[];
extern TRACK D_0c0d4820[];
extern TRACK D_0c0d4838[];
extern TRACK D_0c0d4850[];
extern TRACK D_0c0d4868[];
extern TRACK D_0c0d4880[];
extern TRACK D_0c0d4898[];
extern TRACK D_0c0d48b0[];
extern TRACK D_0c0d48c8[];
extern TRACK D_0c0d48e0[];
extern int mot_0c94aa20[];
extern int mot_0c94c2d4[];
extern int mot_0c94db88[];
extern int mot_0c94f70c[];
extern int mot_0c951290[];
extern int mot_0c952ff4[];
extern int mot_0c96de8c[];
extern int mot_0c9702c0[];
extern int mot_0c97fcd8[];
extern int mot_0c9812bc[];
extern int mot_0c9828a0[];
extern int mot_0c9840f4[];
extern int mot_0c985948[];
extern int mot_0c98757c[];
extern int mot_0c99cc18[];
extern int mot_0c99dbbc[];
extern int mot_0c99eb80[];
extern int mot_0c9a0194[];
extern int mot_0c9a5d30[];
extern int mot_0c9a6d24[];
extern int mot_0c9a7d18[];
extern int mot_0c9a8d2c[];
extern int mot_0c9a9d40[];
extern int mot_0c9abe04[];
extern int mot_0c9adec8[];
extern int mot_0c9af81c[];
extern int mot_0c9b1170[];
extern int mot_0c9b38f4[];
extern int mot_0c9b6078[];
extern int mot_0c9b700c[];
extern int mot_0c9c6c40[];
extern int mot_0c9c8c54[];
extern int mot_0c9f2090[];
extern int mot_0c9f33e4[];
extern int D_0c2ab7dc[];
extern tagPASSENGER *D_0c2ab7f8;    /* the customer of now */
extern int D_0c2a6e00[];
extern int D_0c0e37dc;
extern int D_0c2a2b10;
extern float D_0c13dbdc, D_0c13dbe0, D_0c13dbe4, D_0c13dbe8;    /* stand-wait distances, far to near */
extern NLpoint3 D_0c1775c0;              /* camera */
extern short D_0c1775da;            /* camera angle */
extern float D_0c13dbd8;            /* far away from here */
extern int *D_0c13e118[];            /* flat models, first kind is 23 */
extern int D_0c1ebf2c, D_0c1ebf34;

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
void Chat_HeyTaxi(tagPASSENGER *p);
int nlRand(void);
int Psg_GetCharaKind(int chara);
int Psg_IsMotionSetA(tagPASSENGER *p);
int Psg_CheckCharaBit4(tagPASSENGER *p);
void psgEnterState0(tagPASSENGER *p, int arg);
void psgEnterState6(tagPASSENGER *p, int arg);
extern int GetNumRideon(void);
void psgCallEnter(tagPASSENGER *p, int state, int arg);
int extRand(void);
int psgAllocIpBuff(tagPASSENGER *p);
void Chat_DontPass(tagPASSENGER *p);
void Chat_DamnIt(tagPASSENGER *p);
void Chat_Geton(tagPASSENGER *p);
void Chat_TellDestination(tagPASSENGER *p);
void Chat_Direction(tagPASSENGER *p);
void Chat_Iraira(tagPASSENGER *p, int a, int b);
int rinRand(void);
int psgPickExitSide(tagPASSENGER *p);
void Chat_Getoff(tagPASSENGER *p);
void nlProjectScreen3D(NLpoint3 *pos, NLpoint3 *out);
void camRestore(void);
void camPlayScript(tagPASSENGER *p, int no);
void Start_Party_Remain_Voice(void);
void Start_Remain_Icon_Flash(void);
void Chat_Crush(tagPASSENGER *p, int n);
void psgTimeDispInit();
void psgTimeDispExec();
int psgRoadCheck(tagPASSENGER *p);
void psgFrameState0(tagPASSENGER *p);
void psgFrameState1(tagPASSENGER *p);
void psgFrameState2(tagPASSENGER *p);
void psgFrameState3(tagPASSENGER *p);
void psgFrameState4(tagPASSENGER *p);
void psgFrameState5(tagPASSENGER *p);
void psgFrameState6(tagPASSENGER *p);
void psgSetCurrent(tagPASSENGER *p);
int CheckClipping(NLpoint3 *p, float r);

void Set_StandWaitDist(int mode)
{
    if (mode == 1) {
        PsgPeraDistance = 300.0f;
        D_0c13dbdc = 450.0f;
        D_0c13dbe0 = 350.0f;
        D_0c13dbe4 = 250.0f;
    } else {
        PsgPeraDistance = 500.0f;
        D_0c13dbdc = 1000.0f;
        D_0c13dbe0 = 750.0f;
        D_0c13dbe4 = 500.0f;
    }
    D_0c13dbe8 = 150.0f;
}

void Psg_Init(tagPASSENGER *p, int chara, int param)
{
    p->chara = chara;
    p->pos = vecZero;
    p->f010 = 0;
    p->dir = vecAxisX;
    p->state = 0;
    p->substate = 0;
    p->f02c = 0;
    p->f028 = 0;
    p->f030 = 0;
    p->f034 = mot_0cadb018;
    p->f038 = 0.0f;
    p->f108 = 0.0f;
    p->f10c = 0.0f;
    p->f110 = 0;
    p->f114 = 0.0f;
    p->f118 = 0;
    p->walkSpeed = 0.0f;
    p->runSpeed = 0.5f;
    p->f124 = D_0c0d4580;
    p->f128 = D_0c0d4588;
    p->f12c = 0;
    p->f130 = 0;
    p->f134 = vecZero;
    p->f140 = param;
    p->f144 = 0;
    p->kind = Psg_GetCharaKind(chara);
    p->motA = Psg_IsMotionSetA(p) ? 1 : 0;
    if (p->motA)
        FcvStoreBuffer(mot_0c9726f4, 0.0f, &p->fcv);
    else
        FcvStoreBuffer(mot_0c972e68, 0.0f, &p->fcv);
    p->b4 = Psg_CheckCharaBit4(p) ? 1 : 0;
    p->b5 = 0;
    p->b6 = 0;
    p->b7 = 0;
    p->b8 = 0;
    p->b9 = 3;
    p->b11 = 0;
    p->b12 = 0;
    p->b14 = 0;
    p->b15 = 0;
    p->b16 = 0;
    p->b17 = 0;
    p->b18 = 0;
    p->b19 = 0;
    p->b20 = 0;
    p->b21 = 2;
    p->b23 = 0;
    p->b24 = 0;
    p->b25 = 0;
    p->f150 = 0;
    psgSetState(p, 0, 0, 0);
    D_0c2ab7d8 = 0;
    if (CourseMode == 2) {
        int mg = MiniGame_No;

        if (mg == 8 || mg == 11)
            p->rideon = param;
        else
            p->rideon = 0;
    } else
        p->rideon = 0;
    RideonCamFlag &= ~(1 << p->rideon);
}

void psgSetState(tagPASSENGER *p, int state, int a, int b)
{
    p->state = state;
    p->f028 = a;
    p->f02c = b;
    p->substate = 0;
    p->f108 = 0.0f;
    psgCallEnter(p, state, 0);
    if (CourseMode == 2 && MiniGame_No == 14 && p->state == 2)
        p->rideon = GetNumRideon() - 1;
    p->b16 = p->f10c > 0.0f;
    p->b17 = 0;
}

void psgCallEnter(tagPASSENGER *p, int state, int arg)
{
    PsgEntry tbl[7] = { psgEnterState0, psgEnterState1, psgEnterState2, psgEnterState3, psgEnterState4, psgEnterState5, psgEnterState6 };
    PsgEntry f;

    f = tbl[state];
    f(p, arg);
}

void psgEnterState0(tagPASSENGER *p, int arg)
{
    int *wait10[10] = {
        mot_0cadb018,
        mot_0cadb33c,
        mot_0cadb660,
        mot_0cadb984,
        mot_0cadbca8,
        mot_0cae3244,
        mot_0cae3568,
        mot_0cae388c,
        mot_0cae7fc0,
        mot_0caebf38
    };
    int *wait6[6] = {
        mot_0caec25c,
        mot_0caec580,
        mot_0caf081c,
        mot_0caf4ab8,
        mot_0caf04f8,
        mot_0caf4794
    };
    int n10 = 10;
    int n6 = 6;
    int *call7[7] = {
        mot_0cb03914,
        mot_0cb24f2c,
        mot_0cb0f5f0,
        mot_0cb0f914,
        mot_0cb0fc38,
        mot_0cb17990,
        mot_0cb25250
    };
    int n7 = 7;
    int *hey5[5] = {
        mot_0cb095f0,
        mot_0cb0f2cc,
        mot_0cb1d66c,
        mot_0cb24c08,
        mot_0cb2c030
    };
    int n5 = 5;
    int *bf3[3] = {
        mot_0cad674c,
        mot_0cadacf4,
        mot_0ca80184
    };
    int n3 = 3;
    int **list;
    int n;

    if (CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(p->chara, 0) == 0) {
        list = bf3;
        n = n3;
    } else if (TaxiDriver.choin || p->f140 < 0) {
        if (p->motA) {
            list = wait10;
            n = n10;
        } else {
            list = wait6;
            n = n6;
        }
    } else {
        switch (arg) {
        case 0:
            if (p->motA) {
                list = wait10;
                n = n10;
            } else {
                list = wait6;
                n = n6;
            }
            break;
        case 1:
            list = call7;
            n = n7;
            break;
        case 2:
            list = hey5;
            n = n5;
            if (p->f140 != -1 && TaxiDriver.mode != 6)
                Chat_HeyTaxi(p);
            break;
        }
    }
    p->f034 = list[nlRand() % n];
    p->f124 = D_0c0d4580;
    p->f128 = D_0c0d4588;
    p->f038 = 0.0f;
    p->f10c = 0.0f;
    p->b21 = 2;
}

void psgEnterState1(tagPASSENGER *p, int arg)
{
    int *friend[3] = { mot_0cad674c, mot_0cadacf4, mot_0ca80184 };
    int *waitA[5] = { mot_0cadb018, mot_0cadb33c, mot_0cadb660, mot_0cadbca8, mot_0caebf38 };
    int *waitB[5] = { mot_0caec580, mot_0caf04f8, mot_0caf081c, mot_0caf4794, mot_0caf4ab8 };
    int *fallL[4] = { mot_0cab6bbc, mot_0ca8bcbc, mot_0caa143c, mot_0cb32654 };
    int *fallR[4] = { mot_0cac26f4, mot_0ca977f4, mot_0caab084, mot_0cb38c78 };
    int nFall = 4;
    float start[4] = { 20.0f, 20.0f, 20.0f, 20.0f };
    int *nearL[1] = { mot_0ca75d74 };
    int *nearR[1] = { mot_0ca7bbdc };
    float nearStart[1] = { 20.0f };
    int rnd;

    rnd = nlRand();
    switch (arg) {
    case 0:
        if (((CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(p->chara, 0)) || !(CourseMode == 2 && MiniGame_No == 8))
            && (TaxiDriver.choin || p->f140 < 0)) {
            rnd %= COUNT(waitA);
            if (p->motA)
                p->f110 = waitA[rnd];
            else
                p->f110 = waitB[rnd];
        } else {
            rnd %= COUNT(friend);
            p->f110 = friend[rnd];
        }
        p->f114 = 0.0f;
        p->f10c = 15.0f;
        p->b21 = 2;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        break;
    case 1:
        p->f038 = 0.0f;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        if (p->f140 != -1)
            Chat_DontPass(p);
        break;
    case 2:
        if (nlLength(&D_0c176e4c[0].pos, &p->pos) < 50.0f) {
            rnd = 0;
            if (p->b5)
                p->f110 = nearL[rnd];
            else
                p->f110 = nearR[rnd];
        } else {
            rnd %= nFall;
            if (p->b5)
                p->f110 = fallL[rnd];
            else
                p->f110 = fallR[rnd];
        }
        p->f114 = start[rnd];
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 10.0f;
        p->b21 = 2;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        Chat_DamnIt(p);
        break;
    case 3:
        p->f110 = mot_0cadb018;
        p->f114 = 0.0f;
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 5.0f;
        p->b21 = 2;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        break;
    }
}

void psgEnterState2(tagPASSENGER *p, int arg)
{
    int *getonL[5] = { mot_0c9e1590, mot_0c9cace8, mot_0c9ce170, mot_0c9d0dd8, mot_0c9d7990 };
    int *getonR[5] = { mot_0c9e3054, mot_0c9cc72c, mot_0c9cf7a4, mot_0c9d454c, mot_0c9dab34 };
    NLpoint3 pos, v;
    GROUND *g;
    float distL, distR;
    int hit;

    switch (arg) {
    case 0:
        switch (p->chara) {
        case 35:
            D_0c2ab7d4 = 4;
            break;
        default:
            D_0c2ab7d4 = extRand() % 4;
            break;
        }
        psgAllocIpBuff(p);
        p->f034 = mot_0c9ef530;
        p->f038 = 0.0f;
        FcvStoreBuffer(p->f034, p->f038, &p->fcv);
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        break;
    case 1:
        nlPushMatrix(D_0c176e4c[0].mat);
        hit = 0;
        distL = 0.0f;
        distR = 0.0f;
        nlTranslate(0.0f, 0.0f, D_0c0d43e8[D_0c2ab7d4].z);
        nlGetTranslate(&pos);
        pos.y += 7.5f;
        nlScaleVector(&v, &D_0c2aa678, 20.0f);
        g = GetCollisionFirst(&pos, &v, 0.0f);
        if (g->flag != -1) {
            distL = g->dist;
            hit = 1;
        }
        nlScaleVector(&v, &D_0c2aa678, -20.0f);
        g = GetCollisionFirst(&pos, &v, 0.0f);
        if (g->flag != -1) {
            distR = g->dist;
            hit |= 2;
        }
        pos.y -= 7.5f;
        switch (hit) {
        case 0:
            nlSubVector3op(&v, &p->pos, &pos);
            v.y = 0.0f;
            nlUnitVector(&v);
            if (nlInnerProduct(&D_0c2aa678, &v) > 0.0f) {
                nlTranslate(D_0c0d43e8[D_0c2ab7d4].x, 0.0f, 0.0f);
                p->b5 = 1;
            } else {
                nlTranslate(-D_0c0d43e8[D_0c2ab7d4].x, 0.0f, 0.0f);
                p->b5 = 0;
            }
            break;
        case 1:
            nlTranslate(-D_0c0d43e8[D_0c2ab7d4].x, 0.0f, 0.0f);
            p->b5 = 0;
            break;
        case 2:
            nlTranslate(D_0c0d43e8[D_0c2ab7d4].x, 0.0f, 0.0f);
            p->b5 = 1;
            break;
        case 3:
            if (distL >= distR) {
                nlTranslate(D_0c0d43e8[D_0c2ab7d4].x, 0.0f, 0.0f);
                p->b5 = 1;
            } else {
                nlTranslate(-D_0c0d43e8[D_0c2ab7d4].x, 0.0f, 0.0f);
                p->b5 = 0;
            }
            break;
        }
        nlTranslateV(&D_0c0d44b4[D_0c177208]);
        nlGetTranslate(&p->f134);
        nlPopMatrix(1);
        p->f110 = D_0c0d44f0[p->chara - 23];
        p->f114 = 0.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 10.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        if (D_0c1ebf30 != 2 || (D_0c1ebf30 == 2 && D_0c1ec4a8.left == 1))
            Chat_Geton(p);
        break;
    case 2:
        switch (p->chara) {
        case 35:
            if (p->b5)
                p->f110 = mot_0c9de008;
            else
                p->f110 = mot_0c9dfa4c;
            break;
        default:
            if (D_0c2ab7d4 == 3) {
                if (p->b5)
                    p->f110 = getonL[extRand() % 5 == 0 ? D_0c2ab7d4 + 1 : D_0c2ab7d4];
                else
                    p->f110 = getonR[extRand() % 5 == 0 ? D_0c2ab7d4 + 1 : D_0c2ab7d4];
            } else {
                if (p->b5)
                    p->f110 = getonL[D_0c2ab7d4];
                else
                    p->f110 = getonR[D_0c2ab7d4];
            }
            break;
        }
        p->f114 = 5.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 7.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        break;
    }
}

void psgEnterState3(tagPASSENGER *p, int arg)
{
    int *sit[4] = { mot_0c9726f4, mot_0c91bd48, mot_0c973fb0, mot_0c974724 };
    TRACK *sit1[4] = { D_0c0d4580, D_0c0d1ee0, D_0c0d1ee0, D_0c0d4580 };
    TRACK *sit2[4] = { D_0c0d4580, D_0c0d1ee0, D_0c0d4580, D_0c0d1ee0 };     /* not used */
    int *angry[2] = { mot_0c91e924, mot_0c91fd28 };
    int *late[2] = { mot_0c92160c, mot_0c923610 };
    TRACK *late1[2] = { D_0c0d4580, D_0c0d4670 };
    TRACK *late2[2] = { D_0c0d4588, D_0c0d4688 };
    int *look[1] = { mot_0c91d170 };
    TRACK *look1[1] = { D_0c0d4580 };
    TRACK *look2[1] = { D_0c0d4588 };
    int *nod[1] = { mot_0c91c4bc };
    TRACK *nod1[1] = { D_0c0d4580 };
    TRACK *nod2[1] = { D_0c0d4588 };
    int *shake[4] = { mot_0c92fc64, mot_0c934ccc, mot_0c93a1a4, mot_0c93f94c };     /* not used */
    int *rage[4] = { mot_0c9323f8, mot_0c937750, mot_0c93cd68, mot_0c9424c0 };
    int *scare[5] = { mot_0c8f3a6c, mot_0c8f5680, mot_0c8f7644, mot_0c8f96e8, mot_0c8faeec };
    int *joy[11] = { mot_0c8fc580, mot_0c8fd474, mot_0c9735dc, mot_0c974e98, mot_0c9756dc, mot_0c976110, mot_0c976ba4, mot_0c9777e8, mot_0c97842c, mot_0c979010, mot_0c97ad18 };
    int *combo[4] = { mot_0c97b9cc, mot_0c97dd54, mot_0c97c860, mot_0c8f2698 };
    TRACK *combo1[4] = { D_0c0d46a0, D_0c0d46c0, D_0c0d46e0, D_0c0d4580 };
    TRACK *combo2[4] = { D_0c0d46b0, D_0c0d46d0, D_0c0d46f0, D_0c0d4588 };
    unsigned short ang;
    int i;

    switch (arg) {
    case 0:
        if (p->b12 == 0) {
            if (p->motA)
                p->f034 = mot_0c9726f4;
            else
                p->f034 = mot_0c972e68;
        } else
            p->f034 = sit[p->b12];
        p->f124 = sit1[p->b12];
        p->f128 = sit1[p->b12];    /* Sega reads the first table again */
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        break;
    case 1:
        ang = *(short *)p->f028 - D_0c176e4c[0].dir + 0x1000;
        if (p->b8) {
            if (D_0c1ebf30 == 2 && (MiniGame_No == 4 || MiniGame_No == 12 || MiniGame_No == 15)) {
                p->f110 = mot_0c912130;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d45b0;
            } else if (ang > 0xe000) {
                p->f110 = mot_0c916e40;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4600;
            } else if (ang > 0xc000) {
                p->f110 = mot_0c91a5c0;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d45e0;
            } else if (ang > 0xa000) {
                p->f110 = mot_0c9100a8;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4620;
            } else if (ang > 0x8000) {
                p->f110 = mot_0c90c478;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d45c0;
            } else if (ang > 0x6000) {
                p->f110 = mot_0c90e230;
                p->f124 = D_0c0d4610;
                p->f128 = D_0c0d1ec8;
            } else if (ang > 0x4000) {
                p->f110 = mot_0c918988;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d45d0;
            } else if (ang > 0x2000) {
                p->f110 = mot_0c913cc8;
                p->f124 = D_0c0d45f0;
                p->f128 = D_0c0d1ec8;
            } else {
                p->f110 = mot_0c912130;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d45b0;
            }
        } else {
            if (D_0c1ebf30 == 2 && (MiniGame_No == 4 || MiniGame_No == 12 || MiniGame_No == 15)) {
                p->f110 = mot_0c903e20;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4590;
            } else if (ang > 0xe000) {
                p->f110 = mot_0c907360;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4590;
            } else if (ang > 0xc000) {
                p->f110 = mot_0c90a900;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4590;
            } else if (ang > 0xa000) {
                p->f110 = mot_0c902298;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4590;
            } else if (ang > 0x8000) {
                p->f110 = mot_0c8fe818;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4590;
            } else if (ang > 0x6000) {
                p->f110 = mot_0c900390;
                p->f124 = D_0c0d4590;
                p->f128 = D_0c0d1ec8;
            } else if (ang > 0x4000) {
                p->f110 = mot_0c908cf8;
                p->f124 = D_0c0d4590;
                p->f128 = D_0c0d1ec8;
            } else if (ang > 0x2000) {
                p->f110 = mot_0c9057e8;
                p->f124 = D_0c0d4590;
                p->f128 = D_0c0d1ec8;
            } else {
                p->f110 = mot_0c903e20;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4590;
            }
        }
        p->f114 = 10.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 10.0f;
        p->b21 = 0;
        if (p->b7)
            Chat_TellDestination(p);
        else
            Chat_Direction(p);
        break;
    case 2:
        break;
    case 3:
        switch ((int)p->f034) {
        case 0x0C907360:
            p->f034 = mot_0c9082e4;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d45a0;
            break;
        case 0x0C90A900:
            p->f034 = mot_0c90b914;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d45a0;
            break;
        case 0x0C902298:
            p->f034 = mot_0c9032dc;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d45a0;
            break;
        case 0x0C8FE818:
            p->f034 = mot_0c8ff7fc;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d45a0;
            break;
        case 0x0C900390:
            p->f034 = mot_0c901764;
            p->f124 = D_0c0d45a0;
            p->f128 = D_0c0d1ec8;
            break;
        case 0x0C908CF8:
            p->f034 = mot_0c909d3c;
            p->f124 = D_0c0d45a0;
            p->f128 = D_0c0d1ec8;
            break;
        case 0x0C9057E8:
            p->f034 = mot_0c90682c;
            p->f124 = D_0c0d45a0;
            p->f128 = D_0c0d1ec8;
            break;
        case 0x0C903E20:
            p->f034 = mot_0c904da4;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d45a0;
            break;
        case 0x0C916E40:
            p->f034 = mot_0c917e84;     /* the tracks stay as they are */
            break;
        case 0x0C91A5C0:
            p->f034 = mot_0c91b2d4;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d4630;
            break;
        case 0x0C9100A8:
            p->f034 = mot_0c91150c;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d4630;
            break;
        case 0x0C90C478:
            p->f034 = mot_0c90d5dc;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d4630;
            break;
        case 0x0C90E230:
            p->f034 = mot_0c90f424;
            p->f124 = D_0c0d4630;
            p->f128 = D_0c0d1ec8;
            break;
        case 0x0C918988:
            p->f034 = mot_0c91984c;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d4630;
            break;
        case 0x0C913CC8:
            p->f034 = mot_0c914f1c;
            p->f124 = D_0c0d4630;
            p->f128 = D_0c0d1ec8;
            break;
        case 0x0C912130:
            p->f034 = mot_0c913174;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d4630;
            break;
        }
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        break;
    case 4:
        p->f034 = mot_0c945094;
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        Chat_Iraira(p, 1, 0);
        break;
    case 5:
        p->f034 = angry[extRand() % COUNT(angry)];
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        Chat_Iraira(p, 1, 1);
        break;
    case 6:
        i = extRand() % COUNT(late);
        p->f034 = late[i];
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = late1[i];
        p->f128 = late2[i];
        Chat_Iraira(p, 1, 1);
        break;
    case 7:
        i = extRand() % COUNT(look);
        p->f034 = look[i];
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = look1[i];
        p->f128 = look2[i];
        break;
    case 8:
        i = extRand() % COUNT(nod);
        p->f034 = nod[i];
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = nod1[i];
        p->f128 = nod2[i];
        break;
    case 9:
        ang = *(short *)p->f028 - D_0c176e4c[0].dir + 0x1000;
        if (ang > 0xe000) {
            p->f034 = mot_0c92bb18;
            p->f124 = D_0c0d4580;
            p->f128 = D_0c0d4658;
        } else if (ang > 0xc000) {
            p->f034 = mot_0c92e500;
            p->f124 = D_0c0d4580;
            p->f128 = D_0c0d4658;
        } else if (ang > 0xa000) {
            p->f034 = mot_0c92796c;
            p->f124 = D_0c0d4580;
            p->f128 = D_0c0d4658;
        } else if (ang > 0x8000) {
            p->f034 = mot_0c924e04;
            p->f124 = D_0c0d4580;
            p->f128 = D_0c0d4658;
        } else if (ang > 0x6000) {
            p->f034 = mot_0c926538;
            p->f124 = D_0c0d45f0;
            p->f128 = D_0c0d4588;
        } else if (ang > 0x4000) {
            p->f034 = mot_0c92d18c;
            p->f124 = D_0c0d45f0;
            p->f128 = D_0c0d4588;
        } else if (ang > 0x2000) {
            p->f034 = mot_0c92a7a4;
            p->f124 = D_0c0d45f0;
            p->f128 = D_0c0d4588;
        } else {
            p->f034 = mot_0c929130;
            p->f124 = D_0c0d4580;
            p->f128 = D_0c0d4658;
        }
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        Drv_StartAction(7, 0, 0);
        Chat_Iraira(p, 0, 0);
        break;
    case 10:
        i = extRand() % COUNT(rage);
        p->f034 = rage[i];
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        Chat_Iraira(p, 2, 2);
        break;
    case 11:
        p->f110 = &mot_0c979f64;
        p->f114 = 0.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 15.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        break;
    case 12:
        p->f110 = &mot_0c979f64;
        p->f034 = p->f110;
        p->f114 = 73.0f;
        p->f038 = p->f114;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        break;
    case 13:
        p->f110 = scare[D_0c0e37e0 % COUNT(scare)];
        p->f114 = 0.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 15.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        break;
    case 14:
        p->f110 = joy[D_0c0e37e0 % COUNT(joy)];
        p->f114 = 0.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 5.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        break;
    case 15:
        p->f110 = combo[D_0c2ab7d8];
        if (D_0c2ab7d8 == 3)
            Drv_StartAction(8, 0, 0);
        p->f114 = 0.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 5.0f;
        p->b21 = 0;
        p->f124 = combo1[D_0c2ab7d8];
        p->f128 = combo2[D_0c2ab7d8];
        break;
    }
}

void psgEnterState4(tagPASSENGER *p, int arg)
{
    int *exitL[8] = { mot_0c9684a4, mot_0c956fcc, mot_0c95d7c4, mot_0c962f0c, mot_0c94aa20, mot_0c94db88, mot_0c951290, mot_0c96de8c };
    int *exitR[8] = { mot_0c96b138, mot_0c95a230, mot_0c960308, mot_0c9659c0, mot_0c94c2d4, mot_0c94f70c, mot_0c952ff4, mot_0c9702c0 };
    int *miniL[3] = { mot_0c9684a4, mot_0c94aa20, mot_0c96de8c };
    int *miniR[3] = { mot_0c96b138, mot_0c94c2d4, mot_0c9702c0 };
    int nMini = 3;
    int *payL[3] = { mot_0c94aa20, mot_0c94db88, mot_0c951290 };
    int *payR[3] = { mot_0c94c2d4, mot_0c94f70c, mot_0c952ff4 };
    int nPay = 3;
    int *okL0[3] = { mot_0c9f2090, mot_0c99eb80, mot_0c9c6c40 };
    TRACK *okL1[3] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *okL2[3] = { D_0c0d4738, D_0c0d1ec8, D_0c0d1ec8 };
    int *okR0[3] = { mot_0c9f33e4, mot_0c9a0194, mot_0c9c8c54 };
    TRACK *okR1[3] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *okR2[3] = { D_0c0d4750, D_0c0d1ec8, D_0c0d1ec8 };
    int *bagL0[2] = { mot_0c9a9d40, mot_0c9adec8 };
    TRACK *bagL1[2] = { D_0c0d4798, D_0c0d47c8 };
    TRACK *bagL2[2] = { D_0c0d1ec8, D_0c0d1ec8 };
    int *bagR0[2] = { mot_0c9abe04, mot_0c9af81c };
    TRACK *bagR1[2] = { D_0c0d1ec8, D_0c0d47e0 };
    TRACK *bagR2[2] = { D_0c0d47b0, D_0c0d1ec8 };
    int *badL0[4] = { mot_0c99cc18, mot_0c9b6078, mot_0c9a5d30, mot_0c9a7d18 };
    TRACK *badL1[4] = { D_0c0d1ec8, D_0c0d4808, D_0c0d4808, D_0c0d4820 };
    TRACK *badL2[4] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int *badR0[4] = { mot_0c99dbbc, mot_0c9b700c, mot_0c9a6d24, mot_0c9a8d2c };
    TRACK *badR1[4] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *badR2[4] = { D_0c0d1ec8, D_0c0d4808, D_0c0d4808, D_0c0d4820 };
    int *goodL0[9] = { mot_0c97fcd8, mot_0c9828a0, mot_0c985948, mot_0c9891b0, mot_0c98cef8, mot_0c990460, mot_0c998e20, &mot_0c9c0a30, mot_0c9bbd68 };
    TRACK *goodL1[9] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d4868, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *goodL2[9] = { D_0c0d4838, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d4880, D_0c0d4898, D_0c0d48c8, D_0c0d1ec8, D_0c0d1ec8 };
    int *goodR0[9] = { mot_0c9812bc, mot_0c9840f4, mot_0c98757c, mot_0c98b054, mot_0c98e9ac, mot_0c992634, mot_0c99ad04, mot_0c9c20a4, mot_0c9be3cc };
    TRACK *goodR1[9] = { D_0c0d4850, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d4868, D_0c0d48b0, D_0c0d48e0, D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *goodR2[9] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d4880, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int nOk = 3;
    int nGood = 9;
    float rate[3] = { 185.0f, 115.0f, 105.0f };
    int rnd, mode;
    NLpoint3 v;                     /* not used, but Sega's stack frame has room for it below rate[] */

    switch (arg) {
    case 0:
        D_0c13dbec = 0;
        if (CourseMode == 2 && MiniGame_No == 14) {
if (p->rideon == 0 || p->rideon == 1 || p->rideon == 3 || p->rideon == 5)
                p->b5 = 1;
            else
                p->b5 = 0;
        } else
            p->b5 = psgPickExitSide(p);
        rnd = rinRand();
        if (p->b9 == 0) {
            if (D_0c1ebf30 == 2 && (MiniGame_No == 14 || MiniGame_No == 10 || MiniGame_No == 11)) {
                if (MiniGame_No == 14) {
                    if (p->b5)
                        p->f110 = mot_0c94db88;
                    else
                        p->f110 = mot_0c94f70c;
                } else if (MiniGame_No == 11) {
                    if (p->b5)
                        p->f110 = mot_0c94aa20;
                    else
                        p->f110 = mot_0c94c2d4;
                } else {
                    if (p->b5) {
                        switch (p->chara) {
                        case 25: case 26: case 28: case 29: case 31: case 32: case 33: case 36: case 37: case 40: case 41: case 42: case 45: case 49: case 50: case 53: case 54: case 55: case 57:
                            p->f110 = miniL[rnd % 2];
                            break;
                        default:
                            p->f110 = miniL[rnd % nMini];
                            break;
                        }
                    } else {
                        switch (p->chara) {
                        case 25: case 26: case 28: case 29: case 31: case 32: case 33: case 36: case 37: case 40: case 41: case 42: case 45: case 49: case 50: case 53: case 54: case 55: case 57:
                            p->f110 = miniR[rnd % 2];
                            break;
                        default:
                            p->f110 = miniR[rnd % nMini];
                            break;
                        }
                    }
                }
            } else {
                if (p->b5) {
                    switch (p->chara) {
                    case 25: case 26: case 28: case 29: case 31: case 32: case 33: case 36: case 37: case 40: case 41: case 42: case 45: case 49: case 50: case 53: case 54: case 55: case 57:
                        p->f110 = exitL[rnd % 7];
                        break;
                    default:
                        p->f110 = exitL[rnd % 8];
                        break;
                    }
                } else {
                    switch (p->chara) {
                    case 25: case 26: case 28: case 29: case 31: case 32: case 33: case 36: case 37: case 40: case 41: case 42: case 45: case 49: case 50: case 53: case 54: case 55: case 57:
                        p->f110 = exitR[rnd % 7];
                        break;
                    default:
                        p->f110 = exitR[rnd % 8];
                        break;
                    }
                }
            }
            if (p->f110 == mot_0c962f0c || p->f110 == mot_0c9659c0) {
                D_0c2ab7e8[0] = D_0c0d1ec8;
                D_0c2ab7f0[0] = D_0c0d4720;
            } else {
                D_0c2ab7e8[0] = D_0c0d1ec8;
                D_0c2ab7f0[0] = D_0c0d1ec8;
            }
        } else {
            if (p->b5)
                p->f110 = payL[rnd % nPay];
            else
                p->f110 = payR[rnd % nPay];
            D_0c2ab7e8[0] = D_0c0d1ec8;
            D_0c2ab7f0[0] = D_0c0d1ec8;
        }
        D_0c2ab7e0[0] = p->f110;
        rnd = rinRand();
        switch (p->b9) {
        case 0:
            if (D_0c1ebf30 == 2 && MiniGame_No == 14) {
                rnd %= 2;
                D_0c2ab7e0[1] = bagL0[rnd];
                D_0c2ab7e8[1] = bagL1[rnd];
                D_0c2ab7f0[1] = bagL2[rnd];
            } else if (p->b5) {
                if (D_0c2ab7e0[0] == mot_0c96de8c) {
                    if (p->chara == 52) {
                        D_0c2ab7e0[1] = mot_0c9b1170;
                        D_0c2ab7e8[1] = D_0c0d47f8;
                        D_0c2ab7f0[1] = D_0c0d47f8;
                    } else {
                        rnd %= 2;
                        D_0c2ab7e0[1] = bagL0[rnd];
                        D_0c2ab7e8[1] = bagL1[rnd];
                        D_0c2ab7f0[1] = bagL2[rnd];
                    }
                } else if ((D_0c1ebf30 == 2 && MiniGame_No == 10) || MiniGame_No == 11) {
                    if (MiniGame_No == 11 && D_0c177208 < 4) {
                        D_0c2ab7e0[1] = okL0[2];
                        D_0c2ab7e8[1] = okL1[2];
                        D_0c2ab7f0[1] = okL2[2];
                    } else {
                        rnd %= 2;
                        D_0c2ab7e0[1] = bagL0[rnd];
                        D_0c2ab7e8[1] = bagL1[rnd];
                        D_0c2ab7f0[1] = bagL2[rnd];
                    }
                } else {
                    switch (p->chara) {
                    case 30:
                        rnd = 2;
                        break;
                    case 33: case 35: case 36:
                        rnd = 0;
                        break;
                    default:
                        rnd %= 2;
                        break;
                    }
                    D_0c2ab7e0[1] = okL0[rnd];
                    D_0c2ab7e8[1] = okL1[rnd];
                    D_0c2ab7f0[1] = okL2[rnd];
                }
            } else {
                if (D_0c2ab7e0[0] == mot_0c9702c0) {
                    if (p->chara == 52) {
                        D_0c2ab7e0[1] = mot_0c9b38f4;
                        D_0c2ab7e8[1] = D_0c0d47f8;
                        D_0c2ab7f0[1] = D_0c0d47f8;
                    } else {
                        rnd %= 2;
                        D_0c2ab7e0[1] = bagR0[rnd];
                        D_0c2ab7e8[1] = bagR1[rnd];
                        D_0c2ab7f0[1] = bagR2[rnd];
                    }
                } else {
                    mode = TaxiDriver.f000;
                    if ((D_0c1ebf30 == 2 && MiniGame_No == 10) || MiniGame_No == 14 || MiniGame_No == 11) {
                        if (mode != 3) {
                            switch (p->chara) {
                            case 23: case 27: case 29: case 30: case 34: case 39: case 40: case 43: case 50: case 54: case 56:
                                D_0c2ab7e0[1] = okR0[2];
                                D_0c2ab7e8[1] = okR1[2];
                                D_0c2ab7f0[1] = okR2[2];
                                break;
                            default:
                                rnd %= 2;
                                D_0c2ab7e0[1] = bagR0[rnd];
                                D_0c2ab7e8[1] = bagR1[rnd];
                                D_0c2ab7f0[1] = bagR2[rnd];
                                break;
                            }
                        } else {
                            rnd %= 2;
                            D_0c2ab7e0[1] = bagR0[rnd];
                            D_0c2ab7e8[1] = bagR1[rnd];
                            D_0c2ab7f0[1] = bagR2[rnd];
                        }
                    } else {
                        if (mode == 3) {
                            switch (p->chara) {
                            case 24: case 42: case 48:
                                rnd %= nOk;
                                break;
                            case 33: case 35: case 36:
                                rnd = 0;
                                break;
                            default:
                                rnd %= 2;
                                break;
                            }
                        } else {
                            switch (p->chara) {
                            case 23: case 27: case 29: case 34: case 39: case 40: case 43: case 50: case 54: case 56:
                                rnd %= nOk;
                                break;
                            case 33: case 35: case 36:
                                rnd = 0;
                                break;
                            default:
                                rnd %= 2;
                                break;
                            }
                        }
                        D_0c2ab7e0[1] = okR0[rnd];
                        D_0c2ab7e8[1] = okR1[rnd];
                        D_0c2ab7f0[1] = okR2[rnd];
                    }
                }
            }
            break;
        case 1:
            rnd %= 4;
            if (p->b5) {
                D_0c2ab7e0[1] = badL0[rnd];
                D_0c2ab7e8[1] = badL1[rnd];
                D_0c2ab7f0[1] = badL2[rnd];
            } else {
                D_0c2ab7e0[1] = badR0[rnd];
                D_0c2ab7e8[1] = badR1[rnd];
                D_0c2ab7f0[1] = badR2[rnd];
            }
            break;
        case 2:
            switch (p->chara) {
            case 32:
                if ((D_0c1ebf30 == 2 && MiniGame_No == 14) || p->b5)
                    D_0c2ab7e0[1] = mot_0c9944d8;
                else
                    D_0c2ab7e0[1] = mot_0c99697c;
                D_0c2ab7e8[1] = D_0c0d1ec8;
                D_0c2ab7f0[1] = D_0c0d1ec8;
                break;
            case 33: case 35: case 36:
                rnd %= 8;
                if (rnd >= 3)
                    rnd++;
                if (p->b5) {
                    D_0c2ab7e0[1] = goodL0[rnd];
                    D_0c2ab7e8[1] = goodL1[rnd];
                    D_0c2ab7f0[1] = goodL2[rnd];
                } else {
                    D_0c2ab7e0[1] = goodR0[rnd];
                    D_0c2ab7e8[1] = goodR1[rnd];
                    D_0c2ab7f0[1] = goodR2[rnd];
                }
                break;
            default:
                rnd %= nGood;
                if (p->b5) {
                    D_0c2ab7e0[1] = goodL0[rnd];
                    D_0c2ab7e8[1] = goodL1[rnd];
                    D_0c2ab7f0[1] = goodL2[rnd];
                } else {
                    D_0c2ab7e0[1] = goodR0[rnd];
                    D_0c2ab7e8[1] = goodR1[rnd];
                    D_0c2ab7f0[1] = goodR2[rnd];
                }
                break;
            }
            break;
        }
        p->f114 = 0.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 15.0f;
        p->b21 = 0;
        p->f124 = D_0c2ab7e8[0];
        p->f128 = D_0c2ab7f0[0];
        p->runSpeed = (float)*D_0c2ab7e0[0];
        switch ((int)D_0c2ab7e0[0]) {
        case 0x0C956FCC: case 0x0C95A230: case 0x0C95D7C4: case 0x0C960308:
        case 0x0C962F0C: case 0x0C9659C0: case 0x0C9684A4: case 0x0C96B138:
            break;
        default:
            if (D_0c2ab7e0[1] == mot_0c9bbd68 || D_0c2ab7e0[1] == mot_0c9be3cc)
                p->runSpeed += (float)mot_0c9c0a30;
            else
                p->runSpeed += (float)*D_0c2ab7e0[1];
            break;
        }
        p->runSpeed /= rate[p->b9];
        Chat_Getoff(p);
        break;
    case 1:
        p->f034 = D_0c2ab7e0[1];
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = D_0c2ab7e8[1];
        p->f128 = D_0c2ab7f0[1];
        break;
    case 2:
        FcvStoreBuffer(mot_0c9ef530, 0.0f, &p->fcv);
        p->f110 = D_0c0d44f0[p->chara - 23];
        p->f114 = 5.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 10.0f;
        p->b21 = 0;
        p->b17 = 1;
        Psg_SetMoveSpeed(p, 0.0f);
        break;
    }
}

void psgEnterState5(tagPASSENGER *p, int arg)
{
    int *angry[3] = { mot_0c91e924, mot_0c91fd28, mot_0c91d170 };
    TRACK *part1[3] = { D_0c0d4580, D_0c0d4580, D_0c0d4580 };
    TRACK *part2[3] = { D_0c0d4588, D_0c0d4588, D_0c0d4588 };
    int *sit[3] = { mot_0c92fc64, mot_0c934ccc, mot_0c93a1a4 };
    int *rage[3] = { mot_0c9323f8, mot_0c937750, mot_0c93cd68 };
    int i;

    switch (arg) {
    case 0:
        p->f034 = mot_0c945094;
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        Chat_Iraira(p, 1, 0);
        break;
    case 1:
        i = extRand() % COUNT(angry);
        p->f034 = angry[i];
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = part1[i];
        p->f128 = part2[i];
        Chat_Iraira(p, 1, 1);
        break;
    case 2:
        i = extRand() % COUNT(angry);
        p->f034 = rage[i];
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        Chat_Iraira(p, 2, 2);
        break;
    }
}

void psgEnterState6(tagPASSENGER *p, int arg)
{
    int *fallL[4] = { mot_0cab6bbc, mot_0ca8bcbc, mot_0caa143c, mot_0cb32654 };
    int *fallR[4] = { mot_0cac26f4, mot_0ca977f4, mot_0caab084, mot_0cb38c78 };
    unsigned int nFall = 4;
    float start[4] = { 20.0f, 20.0f, 20.0f, 20.0f };
    int *nearL[1] = { mot_0ca75d74 };
    int *nearR[1] = { mot_0ca7bbdc };
    float nearStart[1] = { 20.0f };
    NLpoint3 d, v;
    int rnd;

    rnd = nlRand();
    switch (arg) {
    case 0:
        nlSubVector3op(&d, &p->pos, &D_0c176e4c[0].pos);
        d.y = 0.0f;
        nlUnitVector(&d);
        v = D_0c2aa678;
        v.y = 0.0f;
        nlUnitVector(&v);
        if (nlInnerProduct(&d, &v) > 0.0f)
            p->b5 = 0;
        else
            p->b5 = 1;
        if (nlLength(&D_0c176e4c[0].pos, &p->pos) < 75.0f) {
            if (p->b5)
                p->f110 = nearL[0];
            else
                p->f110 = nearR[0];
            p->f114 = nearStart[0];
        } else {
            rnd %= nFall;
            if (p->b5)
                p->f110 = fallL[rnd];
            else
                p->f110 = fallR[rnd];
            p->f114 = start[rnd];
        }
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 10.0f;
        p->b21 = 2;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        Chat_DamnIt(p);
        break;
    case 1:
        break;
    }
}

void Psg_Execute(PSGEVENT *task, float dist)
{
    PSGEVENT *e = task;
    tagPASSENGER *p = &task->psg;
    NLpoint3 scr;
    float a;
    int n;

    switch (e->step) {
    case 0:                         /* placed: start waiting */
        if (p->f144 == 0)
            p->f144 = (WAITING *)task;
        psgSetState(p, 0, 0, 0);
        Psg_SetPosPtr(p, &e->stop->pos);
        break;
    case 1:                         /* waiting: hail the taxi as it comes near */
        nlProjectScreen3D(&p->pos, &scr);
        if (scr.x > 0.0f)
            p->b11 = 0;
        else
            p->b11 = 1;
        switch (p->state) {
        case 0:
            if (CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(p->chara, 0) == 0
                && D_0c177254[p->rideon % 5]->state == 4 && D_0c177254[p->rideon % 5]->substate == 2) {
                p->b18 = 1;
                Start_Proposal(p->rideon, 1, p->pos);
                return;
            }
            if ((e->stop->state != 4 && e->stop->state != 5) || (CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(p->chara, 0) == 0)) {
                if (D_0c13dbe8 > dist)
                    psgSetState(p, 1, (int)&e->stop->pos, 0);
                else if (D_0c13dbe4 > dist) {
                    if (p->substate != 2) {
                        p->substate = 2;
                        psgCallEnter(p, p->state, p->substate);
                    }
                } else if (D_0c13dbe0 > dist) {
                    if (p->substate != 1) {
                        p->substate = 1;
                        psgCallEnter(p, p->state, p->substate);
                    }
                } else if (D_0c13dbdc > dist) {
                    if (p->substate != 0) {
                        p->substate = 0;
                        psgCallEnter(p, p->state, p->substate);
                    }
                }
            }
            break;
        case 1:
            if (CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(p->chara, 0) == 0
                && D_0c177254[p->rideon % 5]->state == 4) {
                p->b18 = 1;
                Start_Proposal(p->rideon, 1, p->pos);
            }
            break;
        }
        if (e->stop->state == 5) {
            if (TaxiDriver.mode != 2) {
                if (D_0c1ebf54 == 1 && D_0c1775e0 != 9 && D_0c2a2b10 == 0) {
                    if (D_0c1775e0 == 10)
                        camRestore();
                    if (RideonCamFlag == 0 && !(CourseMode == 2 && MiniGame_No == 10) && !(CourseMode == 2 && MiniGame_No == 11)
                        && (!(CourseMode == 2 && MiniGame_No == 8) || (CourseMode == 2 && MiniGame_No == 8 && D_0c2a6e00[p->rideon] == 0))) {
                        camPlayScript(p, 0);
                        RideonCamFlag |= 1 << p->rideon;
                        if (CourseMode == 2 && MiniGame_No == 8)
                            D_0c2a6e00[p->rideon] = 1;
                    }
                }
            }
            if (p->state != 2) {
                D_0c2aaa28 |= 1;
                if (p->substate != 2) {
                    psgSetState(p, 2, 0, 0);
                    Drv_StartAction(2, (int)p, 0);
                    TaxiDriver.psg = p;
                    if (D_0c1ebf54 == 1) {
                        p->b23 = 1;
                        D_0c0e37dc = p->f140;
                        SetLandmark(0);
                    }
                }
            }
        }
        break;
    case 2:                         /* riding */
        if (p->state != 3) {
            p->f130 = 0;
            p->b7 = 1;
            TaxiDriver.f1df_5 = 1;
            D_0c2ab710[(char)p->rideon].up = 0.0f;
            D_0c2ab710[(char)p->rideon].a.x = 0;
            D_0c2ab710[(char)p->rideon].a.y = D_0c2ab710[(char)p->rideon].a.z = D_0c2ab710[(char)p->rideon].b.x = 0;
            D_0c2ab710[(char)p->rideon].b.y = D_0c2ab710[(char)p->rideon].b.z = 0;
            psgSetState(p, 3, (int)D_0c2ab7dc, 0);
            SetLandmark(1);
            if (CourseMode == 2 && MiniGame_No == 14)
                Start_Party_Remain_Voice();
            if (D_0c1ebf54 == 1)
                psgTimeDispInit(p);
        } else {
            if (D_0c1ebf54 == 1)
                psgTimeDispExec(p);
            if (D_0c1ec4ec <= 0)
                p->b20 = 1;
            if (!p->b20) {
                if (D_0c1ec4ec >= D_0c1ec4f4) {
                    n = p->substate;
                    if (n == 13)
                        break;
                    if (n == 14)
                        break;
                    if (D_0c176e4c[0].hit) {
                        a = drvAccelDot();
                        if ((D_0c176e4c[0].hit & 0x7ffe) || (D_0c176e4c[0].hit & 0x80000000)) {
                            if (a < -6.0f) {
                                p->substate = 13;
                                psgEnterState3(p, 13);
                                Chat_Crush(p, 2);
                            } else if (a < -4.0f) {
                                p->substate = 13;
                                psgEnterState3(p, p->substate);
                                Chat_Crush(p, 1);
                            } else if (a < -2.0f)
                                Chat_Crush(p, 0);
                        } else {
                            if (D_0c176e4c[0].hit & 0x1f0000) {
                                p->substate = 14;
                                psgEnterState3(p, 14);
                                Chat_Crush(p, 0);
                            } else if (D_0c176e4c[0].hit & 0x20000) {
                                p->substate = 14;
                                psgEnterState3(p, p->substate);
                                Chat_Crush(p, 1);
                            }
                        }
                    } else if (p->substate != 12) {
                        if (p->substate != 11 && D_0c2aa4a8 == 1) {
                            p->substate = 11;
                            psgEnterState3(p, 11);
                        } else if (p->substate == 11 && D_0c2aa4a8 != 1) {
                            p->substate = 12;
                            psgEnterState3(p, 12);
                        } else if (p->substate != 15 && !p->b15) {
                            if (p->substate != 11)
                            if (p->substate != 12) {
                                if (p->substate != 1)
                                if (p->substate != 2)
                                if (p->substate != 3) {
                                    if ((p->f130 % 420 == 419 || p->b7 || (CourseMode != 2 && D_0c1ebf54 == 1 && D_0c1ebf6c[0].f21)) && p->b17) {
                                        p->substate = 1;
                                        RideonCamFlag &= ~(1 << p->rideon);
                                        if (dist > 1500.0f)
                                            p->b8 = 0;
                                        else
                                            p->b8 = 1;
                                        psgEnterState3(p, p->substate);
                                        p->b7 = 0;
                                        p->f130 = 0;
                                    }
                                }
                            }
                        }
                    }
                    p->f130++;
                } else {
                    if (D_0c1ec4ec > D_0c1ec4f4 - 1)
                        break;
                    if (p->substate >= 4 && p->substate <= 10)
                        break;
                    p->substate = 4;
                    p->f130 = 0;
                    psgEnterState3(p, p->substate);
                    p->b7 = 0;
                    p->f130 = 0;
                }
            } else {
                if (e->goal->radius + 120.0f > dist || D_0c1ec4b4 <= 0)
                    p->b19 = 0;
                else {
                    p->b19 = 1;
                    TaxiDriver.psg = 0;
                    if (D_0c1ec4ec <= 1) {
                        p->b23 = 0;
                        SetLandmark(3);
                    }
                }
            }
        }
        break;
    case 3:                         /* time is up */
        if (D_0c1ec4ec <= D_0c1ec4f4 && p->state != 3 && p->state != 5) {
            if (D_0c1ebf54 == 1)
                psgTimeDispExec(p);
            psgSetState(p, 5, (int)D_0c2ab7dc, 0);
        }
        if (e->goal->radius + 120.0f > dist)
            p->b19 = 0;
        else {
            p->b19 = 1;
            TaxiDriver.psg = 0;
            if (D_0c1ec4ec <= 1) {
                p->b23 = 0;
                SetLandmark(3);
            }
        }
        break;
    case 4:                         /* there: getting off */
        if (p->state != 4) {
            D_0c2aaa28 |= 2;
            psgSetState(p, 4, (int)&e->goal->pos, 0);
            Drv_StartAction(4, (int)p, 0);
            if (D_0c1ebf54 == 1) {
                Start_Remain_Icon_Flash();
                if (!(CourseMode == 2 && MiniGame_No == 10))
                    camPlayScript(p, 1);
            }
            p->b23 = 0;
            SetLandmark(2);
            TaxiDriver.psg = 0;
        }
        break;
    case 5:
        break;
    case 6:
        psgFreeIpBuff(p);
        p->b23 = 0;
        break;
    }
    psgSetCurrent(p);
    psgFrame(p);
}

void psgSetCurrent(tagPASSENGER *p)
{
    D_0c2ab7f8 = p;
}

NLpoint3 *GetPsgPos(void)
{
    return &D_0c2ab7f8->pos;
}

void psgFrame(tagPASSENGER *p)
{
    PsgFrameFunc tbl[7] = { psgFrameState0, psgFrameState1, psgFrameState2, psgFrameState3, psgFrameState4, psgFrameState5, psgFrameState6 };
    PsgFrameFunc f;

    switch (p->state) {
    case 0:
    case 1:
        psgRoadCheck(p);
        break;
    }
    f = tbl[p->state];
    f(p);
}

void psgFrameState0(tagPASSENGER *p)
{
    float len;

    p->b17 = 1;
    len = nlLength(&D_0c1775c0, &p->pos);
    if (len > D_0c13dbd8) {
        nlPushMatrix(0);
        p->f010 = (unsigned short)D_0c1775da;
        nlTranslateV(&p->pos);
        nlRotateAY(p->f010 + 0x8000);
        nlObjPutUseViewMatrix(D_0c13e118[p->chara - 23]);
        nlPopMatrix(1);
    } else {
        if (CheckClipping(&p->pos, 5.0f)) {
            nlPushMatrix(0);
            if (CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(p->chara, 0) == 0) {
                psgFaceBoyFriend(p);
            } else {
                psgFaceTaxi(p);
            }
            psgPutShadow(p);
            psgUpdatePartTracks(p);
            humanDraw(p->f034, p->chara, (int)p->f038, 0);
            nlPopMatrix(1);
        }
        p->f038 += 1.0f;
    }
    psgPutMarker(p, len > 1000.0f ? 0 : 1);
}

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
        dist = psgRunToPoint(p, (NLpoint3 *)p->f028);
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
    

    d->x = nlInnerProduct(D_0c2aa720, &D_0c2aa678);
    d->y = nlInnerProduct(D_0c2aa720, &D_0c2aa684);
    d->z = nlInnerProduct(D_0c2aa720, &D_0c2aa690);
    d->x *= rate / 4.0f;
    d->y = d->y * (rate / 2.0f);
    d->z = d->z * (rate / 2.0f);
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
        D_0c2ab710[p->rideon].up += 0.5f * d->y;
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
    return nlInnerProduct(D_0c2aa720, &D_0c2aa690);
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
                    nlPushMatrix(D_0c176e4c[0].mat);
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
                    nlPushMatrix(D_0c176e4c[0].mat);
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
            NLpoint3 puff[2] = { { -2.3563f, 16.9127f, -1.9241f }, { 1.005639f, -0.486994f, -0.3996306f } };
            NLpoint3 at, to;

            if ((int)p->f038 == 69) {
                nlCalcPoint(&puff[0], &at);
                nlCalcVector(&puff[1], &to);
                SetEffect(&at, &to, 2);
            }
        } else if (p->f034 == mot_0c98b054) {
            NLpoint3 puff[2] = { { 2.3563f, 16.9127f, -1.9241f }, { -1.004438f, -0.4884726f, -0.4008439f } };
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
        } else if (p->f034 == &mot_0c9c0a30 || p->f034 == mot_0c9c20a4 || p->f034 == mot_0c9bbd68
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

    nlPushMatrix(D_0c176e4c[0].mat);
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
