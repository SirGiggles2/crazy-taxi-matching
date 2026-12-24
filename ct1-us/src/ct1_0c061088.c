/* @unit 0C061088-0C06381C @data 0C0D3AD8-0C0D40D8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* The driver: one entry (Drv_Start*) and one exec function (Drv_Exec*) for each action, then drawing, the jolt of the
 * upper body, and the path the car will take. Actions 0-9 are the car's, 10-18 the bike's. */

#define COUNT(a) (sizeof(a) / sizeof((a)[0]))

typedef struct { float x, y, z; } VEC;
typedef struct { int x, y, z; } ANG;
typedef struct { int no; float end; } TRACK;            /* which part model to show until which frame */
typedef struct { VEC pos; ANG rot[16]; } BUFFER;        /* one pose of a skeleton */

typedef struct {
    int chara;                  /* 000 */
    VEC pos;                    /* 004 */
    int f010;
    VEC dir;                    /* 014 */
    int state;                  /* 020 */
    int substate;               /* 024 */
    int f028, f02c, f030;
    int *motion;                /* 034 */
    char pad038[0x110];
    unsigned int kind : 3;      /* 148, from the most significant bit */
    unsigned int motA : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;        /* side of the car */
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 2;        /* how the ride went */
    unsigned int b11 : 21;
} PASSENGER;

typedef struct {
    int chara;                  /* 000 */
    VEC pos;                    /* 004 */
    int action;                 /* 010 */
    int step;                   /* 014 */
    PASSENGER *psg;             /* 018, or a number */
    unsigned int time;          /* 01c */
    int *motion;                /* 020, the first word is the number of frames */
    float frame;                /* 024 */
    BUFFER buf;                 /* 028 */
    float blend;                /* 0f4 */
    float blendLen;             /* 0f8 */
    int *motion2;               /* 0fc, the motion to blend into */
    float frame2;               /* 100 */
    BUFFER buf2;                /* 104 */
    TRACK *trackL;              /* 1d0 */
    TRACK *trackR;              /* 1d4 */
    int f1d8;
    unsigned int blending : 1;  /* 1dc */
    unsigned int b1 : 1;
    unsigned int right : 1;
    unsigned int dist : 2;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int bike : 1;
    unsigned int timer : 24;
} DRIVER;

typedef struct {
    char pad000[0x78];
    VEC pos;                    /* 078 */
    char pad084[8];
    VEC oldPos;                 /* 08c */
    char pad098[0x1c];
    float mat[16];              /* 0b4 */
    char pad0f4[8];
    VEC speed;                  /* 0fc */
    VEC oldSpeed;               /* 108 */
    short steer;                /* 114 */
    char pad116[10];
    int gear;                   /* 120 */
    char pad124[0x38];
    float accel;                /* 15c */
} CAR;

typedef struct { char pad[0x1c]; int hit; } COLLI;
typedef struct { char pad[34]; char horn; } PADINFO;
typedef struct { float y; int z4, pad8, y5, z5, pad14, pad18; } JOLT;

extern DRIVER TaxiDriver;
extern CAR D_0c176e4c[];
extern int D_0c177208;
extern PADINFO D_0c1ebf6c[];
extern int *D_0c2ab7e0[2];
extern int D_0c2aaa28;
extern VEC vecAxisX, D_0c0d43a8, D_0c0d43b4;
extern VEC D_0c2aa678, D_0c2aa684, D_0c2aa690;
extern VEC D_0c2aa69c[6], D_0c2aa6e4[5], D_0c2aa720[4];
extern float D_0c2aa750;
extern BUFFER D_0c2aa8f8;
extern JOLT D_0c2aa9c4;
extern int *D_0c131eb8[];
extern int *D_0c1324d4[];
extern int D_0c3bffe0[], D_0c3c05a8[], D_0c3c07c8[];
extern int D_0c133e58[];
extern int D_0c1358ec[];
extern int D_0c137900[];
extern int D_0c1390c4[];
extern int D_0c13a828[];
extern int D_0c13c10c[];
extern int D_0c880000[];
extern int D_0c881d84[];
extern int D_0c882f18[];
extern int D_0c88465c[];
extern int D_0c885df0[];
extern int D_0c887554[];
extern int D_0c888a18[];
extern int D_0c88a53c[];
extern int D_0c88b670[];
extern int D_0c88cb64[];
extern int D_0c88dc98[];
extern int D_0c88f29c[];
extern int D_0c88fe40[];
extern int D_0c890b94[];
extern int D_0c891f68[];
extern int D_0c892c5c[];
extern int D_0c893960[];
extern int D_0c894704[];
extern int D_0c895508[];
extern int D_0c8972fc[];
extern int D_0c898fe0[];
extern int D_0c89ad74[];
extern int D_0c89cb08[];
extern int D_0c89e52c[];
extern int D_0c8a0080[];
extern int D_0c8a1af4[];
extern int D_0c8a3428[];
extern int D_0c8a55ac[];
extern int D_0c8a6b30[];
extern int D_0c8a7ab4[];
extern int D_0c8a8378[];
extern int D_0c8a8c6c[];
extern int D_0c8a9a10[];
extern int D_0c8aa754[];
extern int D_0c8ab4c8[];
extern int D_0c8ac34c[];
extern int D_0c8acda0[];
extern int D_0c8ad6f4[];
extern int D_0c8ae048[];
extern int D_0c8af7fc[];
extern int D_0c8b0ba0[];
extern int D_0c8b20e4[];
extern int D_0c8b2eb8[];
extern int D_0c8b3a4c[];
extern int D_0c8b4650[];
extern int D_0c8b51d4[];
extern int D_0c8b5c78[];
extern int D_0c8b67bc[];
extern int D_0c8b72b0[];
extern int D_0c8b7e34[];
extern int D_0c8b8ba8[];
extern int D_0c8b976c[];
extern int D_0c8ba4d0[];
extern int D_0c8bb1b4[];
extern int D_0c8bbf88[];
extern int D_0c8bccdc[];
extern int D_0c8bdb10[];
extern int D_0c8be8d4[];
extern int D_0c8c02c8[];
extern int D_0c8c1c5c[];
extern int D_0c8c3630[];
extern int D_0c8c5084[];
extern int D_0c8c69e8[];
extern int D_0c8c818c[];
extern int D_0c8c98a0[];
extern int D_0c8cb1a4[];
extern int D_0c8cbf78[];
extern int D_0c8ccd3c[];
extern int D_0c8cda70[];
extern int D_0c8ce474[];
extern int D_0c8cf178[];
extern int D_0c8cff0c[];
extern int D_0c8d0c10[];
extern int D_0c8d1824[];
extern int D_0c8d2488[];
extern int D_0c8d2eec[];
extern int D_0c8d37e0[];
extern int D_0c8d5798[];
extern int D_0c8d62bc[];
extern int D_0c8d7120[];
extern int D_0c8d7f34[];
extern int D_0c8d8ef8[];
extern int D_0c8dab0c[];
extern int D_0c8dbdc0[];
extern int D_0c8dd074[];
extern int D_0c8de4d8[];
extern int D_0c8df93c[];
extern int D_0c8e0da0[];
extern int D_0c8e2978[];
extern int D_0c8e32ac[];
extern int D_0c8e3d50[];
extern int D_0c8e5af8[];
extern int D_0c8e68cc[];
extern int D_0c8e7070[];
extern int D_0c8e77e4[];
extern int D_0c8e82f8[];
extern int D_0c8e8e0c[];
extern int D_0c8e96a0[];
extern int D_0c8ea2f4[];
extern int D_0c8eaf88[];
extern TRACK D_0c0d1ec8[];
extern TRACK D_0c0d1ee0[];
extern TRACK D_0c0d3338[];
extern TRACK D_0c0d3340[];
extern TRACK D_0c0d3348[];
extern TRACK D_0c0d3350[];
extern TRACK D_0c0d3358[];
extern TRACK D_0c0d3370[];
extern TRACK D_0c0d3388[];
extern TRACK D_0c0d33a8[];
extern TRACK D_0c0d33c0[];
extern TRACK D_0c0d33e0[];
extern TRACK D_0c0d33f8[];
extern TRACK D_0c0d3410[];
extern TRACK D_0c0d3428[];
extern TRACK D_0c0d3448[];
extern TRACK D_0c0d3460[];
extern TRACK D_0c0d3478[];
extern TRACK D_0c0d3490[];
extern TRACK D_0c0d34a8[];
extern TRACK D_0c0d34c0[];
extern TRACK D_0c0d34d8[];
extern TRACK D_0c0d34f0[];
extern TRACK D_0c0d3508[];
extern TRACK D_0c0d3520[];
extern TRACK D_0c0d3538[];
extern TRACK D_0c0d3550[];
extern TRACK D_0c0d3568[];
extern TRACK D_0c0d3580[];
extern TRACK D_0c0d3598[];
extern TRACK D_0c0d35b8[];
extern TRACK D_0c0d35d0[];
extern TRACK D_0c0d35f8[];
extern TRACK D_0c0d3610[];
extern TRACK D_0c0d3638[];
extern TRACK D_0c0d3650[];
extern TRACK D_0c0d3680[];
extern TRACK D_0c0d3698[];
extern TRACK D_0c0d36b0[];
extern TRACK D_0c0d3870[];
extern TRACK D_0c0d3890[];
extern TRACK D_0c0d38b8[];
extern TRACK D_0c0d38d0[];
extern TRACK D_0c0d38e8[];
extern TRACK D_0c0d38f8[];
extern TRACK D_0c0d3908[];
extern TRACK D_0c0d3918[];
extern TRACK D_0c0d3928[];
extern TRACK D_0c0d3950[];
extern TRACK D_0c0d3968[];
extern TRACK D_0c0d39d8[];
extern TRACK D_0c0d39f0[];
extern TRACK D_0c0d3a10[];
extern TRACK D_0c0d3a28[];
extern TRACK D_0c0d3a40[];
extern TRACK D_0c0d3a58[];
extern TRACK D_0c0d3ab8[];
extern TRACK D_0c0d3ac8[];
extern VEC vecZero;
extern VEC D_0c13da70, D_0c13da7c, D_0c13da88, D_0c13da94;
extern VEC D_0c2aa754[35];
extern int D_0c8e2204[];
extern int D_0c8e4d64[];
extern int D_0c1ec4b4;

void FcvStoreBuffer(int *motion, float frame, BUFFER *buf);
void FcvInterpolateBuffer(BUFFER *a, BUFFER *b, float t);
void FcvPlayBuffer(BUFFER *buf, int chara);
void Sound_Request(int no, int a);
void Chat_PickSomeoneUp(int no);
unsigned int rinRand(void);
unsigned int extRand(void);
COLLI *GetCollision2D(VEC *pos, float r);
COLLI *GetCollisionFirst(VEC *pos, VEC *dir, float r);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
float nlUnitVector(VEC *v);
float nlInnerProduct(VEC *a, VEC *b);
float nlScalor(VEC *v);
void nlScaleVector(VEC *out, VEC *v, float s);
int nlArcTan2(float y, float x);
float nlFloor(float x);
void nlPushMatrix(void *m);
void nlPopMatrix(int n);
void nlGetPushedMatrix(int n);
void nlCalcPoint(VEC *in, VEC *out);
void nlCalcVector(VEC *in, VEC *out);
void nlTranslate(float x, float y, float z);
void nlTranslateV(VEC *v);
void nlGetTranslate(VEC *v);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlObjPutUseViewMatrix(int *obj);
void Drv_StartAction(int no, int a, int b);
void Drv_StartReverse(int step);
void Drv_StartGetOn(int step);
void Drv_StartSeated(int step);
void Drv_StartGetOff(int step);
void Drv_StartPickUp(int step);
void Drv_StartReady(int step);
void Drv_StartPsgReact(int step);
void Drv_StartChoin(int step);
void Drv_StartHorn(int step);
void Drv_StartBikePedal(int step);
void Drv_StartBikeReverse(int step);
void Drv_StartBikeGuest(int step);
void Drv_StartBikeReady(int step);
void Drv_SetMotion(int *motion, float frame);
void Drv_ExecDrive(void);
float Drv_DriveFrame(void);
void Drv_ExecReverse(void);
float Drv_ReverseFrame(void);
void Drv_ExecGetOn(void);
float Drv_FacePsgFrame(PASSENGER *psg);
void Drv_ExecSeated(void);
void Drv_ExecGetOff(void);
void Drv_ExecPickUp(void);
void Drv_ExecReady(void);
void Drv_ExecPsgReact(void);
void Drv_ExecChoin(void);
void Drv_ExecHorn(void);
void Drv_ExecBikePedal(void);
float Drv_BikePedalStep(void);
void Drv_ExecBikeReverse(void);
void Drv_ExecBikeGuest(void);
void Drv_ExecBikeReady(void);
int Drv_CheckSideClear(PASSENGER *psg, VEC *dir);
void Drv_ExecBlend(void);
void Drv_Put(void);
void drvJolt(void);
void drvUpdatePartTracks(void);
void drvPredictPath(void);
void Drv_CallActionStart(int no, int step);
void Drv_StartDrive(int step);
/* By address: with the full names the table in Drv_CallActionStart is one line too long for the assembler. */
void D_0c06132c(int step);        /* Drv_StartReverse */
void D_0c061374(int step);        /* Drv_StartGetOn */
void D_0c061962(int step);        /* Drv_StartSeated */
void D_0c0619f8(int step);        /* Drv_StartGetOff */
void D_0c061efa(int step);        /* Drv_StartPickUp */
void D_0c061f78(int step);        /* Drv_StartReady */
void D_0c062074(int step);        /* Drv_StartPsgReact */
void D_0c062132(int step);        /* Drv_StartChoin */
void D_0c062158(int step);        /* Drv_StartHorn */
void D_0c0621c8(int step);        /* Drv_StartBikePedal */
void D_0c062208(int step);        /* Drv_StartBikeReverse */
void D_0c06222c(int step);        /* Drv_StartBikeGuest */
void D_0c062250(int step);        /* Drv_StartBikeReady */
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
void nlAddVector(VEC *a, VEC *b);
void nlGetAverageVector(VEC *a, VEC *b, float fa, float fb, VEC *out);

void Drv_Init(void)
{
    int kinds[12] = { 1, 2, 3, 4, 1, 2, 3, 4, 52, 48, 30, 32 };
    int i;

    TaxiDriver.chara = kinds[D_0c177208];
    TaxiDriver.pos = vecZero;
    TaxiDriver.action = 0;
    TaxiDriver.step = 0;
    TaxiDriver.time = 0;
    TaxiDriver.psg = 0;
    TaxiDriver.motion = D_0c8e2204;
    TaxiDriver.frame = 0.0f;
    FcvStoreBuffer(TaxiDriver.motion, 0.0f, &TaxiDriver.buf);
    TaxiDriver.blend = 0.0f;
    TaxiDriver.blendLen = 0.0f;
    TaxiDriver.motion2 = TaxiDriver.motion;
    TaxiDriver.frame2 = TaxiDriver.frame;
    FcvStoreBuffer(TaxiDriver.motion2, TaxiDriver.frame2, &TaxiDriver.buf2);
    TaxiDriver.trackL = D_0c0d3338;
    TaxiDriver.trackR = D_0c0d3340;
    TaxiDriver.f1d8 = 0;
    TaxiDriver.blending = 0;
    TaxiDriver.b1 = 1;
    TaxiDriver.right = 0;
    TaxiDriver.dist = 0;
    TaxiDriver.b5 = 0;
    TaxiDriver.b6 = 0;
    TaxiDriver.timer = 0;
    if (D_0c177208 >= 4) TaxiDriver.bike = 1;
    else TaxiDriver.bike = 0;
    Drv_StartAction(0, 0, 0);
    D_0c13da70 = D_0c176e4c[0].pos;
    D_0c13da7c = D_0c176e4c[0].speed;
    nlSubVector3op(&D_0c13da88, &D_0c176e4c[0].speed, &D_0c176e4c[0].oldSpeed);
    D_0c13da94 = D_0c13da88;
    for (i = 0; i < 35; i++) D_0c2aa754[i] = vecZero;
    D_0c2aa9c4.y = 0.0f;
    D_0c2aa9c4.z4 = 0;
    D_0c2aa9c4.pad8 = 0;
    D_0c2aa9c4.y5 = 0;
    D_0c2aa9c4.z5 = 0;
    D_0c2aa9c4.pad14 = 0;
    D_0c2aa9c4.pad18 = 0;
}

void Drv_StartAction(int no, int a, int b)
{
    TaxiDriver.action = no;
    TaxiDriver.psg = (PASSENGER *)a;
    TaxiDriver.time = b;
    TaxiDriver.step = 0;
    TaxiDriver.blend = 0.0f;
    Drv_CallActionStart(no, 0);
    TaxiDriver.blending = TaxiDriver.blendLen > 0.0f;
    TaxiDriver.b1 = 0;
}

void Drv_CallActionStart(int no, int step)
{
    void (*start[19])(int) = {
        Drv_StartDrive, D_0c06132c, D_0c061374, D_0c061962, D_0c0619f8,
        D_0c061efa, D_0c061f78, D_0c062074, D_0c062132, D_0c062158,
        D_0c0621c8, D_0c062208, D_0c06222c, D_0c0621c8, D_0c06222c,
        D_0c0621c8, D_0c062250, D_0c0621c8, D_0c0621c8
    };
    void (*f)(int);

    if (!TaxiDriver.bike) f = *(start + no);
    else f = *(start + no + 10);
    f(step);
}

void Drv_StartDrive(int step)
{
    TaxiDriver.trackL = D_0c0d3338;
    TaxiDriver.trackR = D_0c0d3340;
    Drv_SetMotion(D_0c8e4d64, Drv_DriveFrame());
    TaxiDriver.blendLen = 15.0f;
}

void Drv_StartReverse(int step)
{
    TaxiDriver.trackL = D_0c0d3348;
    TaxiDriver.trackR = D_0c0d3350;
    Drv_SetMotion(D_0c8ac34c, Drv_ReverseFrame());
    TaxiDriver.blendLen = 15.0f;
}

void Drv_StartGetOn(int step)
{
    int *farMot[8] = { D_0c8b67bc, D_0c8b51d4, D_0c8b4650, D_0c8b5c78, D_0c8b72b0, D_0c8b3a4c, D_0c8b20e4, D_0c8b2eb8 };
    TRACK *farL[8] = { D_0c0d33a8, D_0c0d33e0, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d3410, D_0c0d3370, D_0c0d1ec8 };
    TRACK *farR[8] = { D_0c0d1ee0, D_0c0d1ee0, D_0c0d3358, D_0c0d33f8, D_0c0d33c0, D_0c0d3428, D_0c0d3388, D_0c0d1ee0 };
    int *midMot[8] = { D_0c8bccdc, D_0c8bb1b4, D_0c8ba4d0, D_0c8bbf88, D_0c8bdb10, D_0c8b976c, D_0c8b7e34, D_0c8b8ba8 };
    TRACK *midL[8] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d3490, D_0c0d34d8, D_0c0d3460, D_0c0d1ec8 };
    TRACK *midR[8] = { D_0c0d1ee0, D_0c0d1ee0, D_0c0d3448, D_0c0d34c0, D_0c0d34a8, D_0c0d34f0, D_0c0d3478, D_0c0d1ee0 };
    int *nearMot[8] = { D_0c8c818c, D_0c8c5084, D_0c8c3630, D_0c8c69e8, D_0c8c98a0, D_0c8c1c5c, D_0c8be8d4, D_0c8c02c8 };
    TRACK *nearL[8] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d3538, D_0c0d3508, D_0c0d3568, D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *nearR[8] = { D_0c0d1ee0, D_0c0d1ee0, D_0c0d1ee0, D_0c0d3550, D_0c0d3520, D_0c0d3580, D_0c0d1ee0, D_0c0d1ee0 };
    int *sideMot[8] = { D_0c8cff0c, D_0c8ce474, D_0c8cda70, D_0c8cf178, D_0c8d0c10, D_0c8ccd3c, D_0c8cb1a4, D_0c8cbf78 };
    TRACK *sideL[8] = { D_0c0d35f8, D_0c0d3638, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d3698, D_0c0d35b8, D_0c0d3680 };
    TRACK *sideR[8] = { D_0c0d1ee0, D_0c0d1ee0, D_0c0d3598, D_0c0d3650, D_0c0d3610, D_0c0d36b0, D_0c0d35d0, D_0c0d1ee0 };
    int farLen[8] = { 56, 56, 59, 58, 58, 57, 57, 57 };
    int midLen[8] = { 89, 96, 93, 80, 92, 101, 99, 101 };
    int nearLen[8] = { 95, 93, 62, 97, 99, 97, 49, 94 };
    int sideLen[8] = { 81, 77, 85, 72, 82, 80, 80, 82 };
    int *farMot3[8] = { D_0c88b670, D_0c888a18, D_0c887554, D_0c88a53c, D_0c88cb64, D_0c885df0, D_0c882f18, D_0c88465c };
    TRACK *farL3[8] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *farR3[8] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int *midMot3[8] = { D_0c893960, D_0c891f68, D_0c890b94, D_0c892c5c, D_0c894704, D_0c88fe40, D_0c88dc98, D_0c88f29c };
    TRACK *midL3[8] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *midR3[8] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int *nearMot3[8] = { D_0c8a0080, D_0c89cb08, D_0c89ad74, D_0c89e52c, D_0c8a1af4, D_0c898fe0, D_0c895508, D_0c8972fc };
    TRACK *nearL3[8] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *nearR3[8] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int *sideMot3[8] = { D_0c893960, D_0c891f68, D_0c890b94, D_0c892c5c, D_0c894704, D_0c88fe40, D_0c88dc98, D_0c88f29c };
    TRACK *sideL3[8] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *sideR3[8] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int farLen3[8] = { 59, 53, 61, 54, 54, 55, 57, 56 };
    int midLen3[8] = { 59, 53, 61, 54, 54, 55, 57, 56 };
    int nearLen3[8] = { 95, 93, 62, 97, 99, 97, 49, 94 };
    int sideLen3[8] = { 59, 53, 61, 54, 54, 55, 57, 56 };
    int right = TaxiDriver.right;
    PASSENGER *psg = TaxiDriver.psg;
    VEC v;
    float dist, front, side;
    int **mot, *len, *motion;
    TRACK **trackL, **trackR;

    switch (step) {
    case 0:
        nlSubVector3op(&v, &psg->pos, &TaxiDriver.pos);
        v.y = 0.0f;
        dist = nlUnitVector(&v);
        front = nlInnerProduct(&D_0c2aa690, &v);
        side = nlInnerProduct(&D_0c2aa678, &v);
        TaxiDriver.right = Drv_CheckSideClear(psg, &v);
        if (TaxiDriver.chara == 3) {
        if (psg->b6) {
            mot = sideMot3;
            trackL = sideL3;
            trackR = sideR3;
            len = sideLen3;
            TaxiDriver.dist = 3;
        } else if (dist > 80.0f) {
            mot = nearMot3;
            trackL = nearL3;
            trackR = nearR3;
            len = nearLen3;
            TaxiDriver.dist = 2;
        } else if (dist > 40.0f) {
            mot = midMot3;
            trackL = midL3;
            trackR = midR3;
            len = midLen3;
            TaxiDriver.dist = 1;
        } else {
            mot = farMot3;
            trackL = farL3;
            trackR = farR3;
            len = farLen3;
            TaxiDriver.dist = 0;
        }
        } else {
        if (psg->b6) {
            mot = sideMot;
            trackL = sideL;
            trackR = sideR;
            len = sideLen;
            TaxiDriver.dist = 3;
        } else if (dist > 80.0f) {
            mot = nearMot;
            trackL = nearL;
            trackR = nearR;
            len = nearLen;
            TaxiDriver.dist = 2;
        } else if (dist > 40.0f) {
            mot = midMot;
            trackL = midL;
            trackR = midR;
            len = midLen;
            TaxiDriver.dist = 1;
        } else {
            mot = farMot;
            trackL = farL;
            trackR = farR;
            len = farLen;
            TaxiDriver.dist = 0;
        }
        }
        if (front > 0.0f) {
            if (side > 0.9238795325f) {
                motion = mot[0];
                TaxiDriver.trackL = trackL[0];
                TaxiDriver.trackR = trackR[4];
                TaxiDriver.time = len[0];
            } else if (side > 0.38268343f) {
                motion = mot[1];
                TaxiDriver.trackL = trackL[1];
                TaxiDriver.trackR = trackR[1];
                TaxiDriver.time = len[1];
            } else if (side > -0.38268343f) {
                motion = mot[2];
                TaxiDriver.trackL = trackL[2];
                TaxiDriver.trackR = trackR[2];
                TaxiDriver.time = len[2];
            } else if (side > -0.9238795325f) {
                motion = mot[3];
                TaxiDriver.trackL = trackL[3];
                TaxiDriver.trackR = trackR[3];
                TaxiDriver.time = len[3];
            } else {
                motion = mot[4];
                TaxiDriver.trackL = trackL[4];
                TaxiDriver.trackR = trackR[4];
                TaxiDriver.time = len[4];
            }
        } else {
            if (side > 0.9238795325f) {
                motion = mot[0];
                TaxiDriver.trackL = trackL[0];
                TaxiDriver.trackR = trackR[0];
                TaxiDriver.time = len[0];
            } else if (side > 0.38268343f) {
                motion = mot[7];
                TaxiDriver.trackL = trackL[7];
                TaxiDriver.trackR = trackR[7];
                TaxiDriver.time = len[7];
            } else if (side > -0.38268343f) {
                motion = mot[6];
                TaxiDriver.trackL = trackL[6];
                TaxiDriver.trackR = trackR[6];
                TaxiDriver.time = len[6];
            } else if (side > -0.9238795325f) {
                motion = mot[5];
                TaxiDriver.trackL = trackL[5];
                TaxiDriver.trackR = trackR[5];
                TaxiDriver.time = len[5];
            } else {
                motion = mot[4];
                TaxiDriver.trackL = trackL[4];
                TaxiDriver.trackR = trackR[4];
                TaxiDriver.time = len[4];
            }
        }
        Drv_SetMotion(motion, 0.0f);
        TaxiDriver.blending = 1;
        TaxiDriver.blend = 0.0f;
        TaxiDriver.blendLen = 15.0f;
        TaxiDriver.b6 = 1;
        break;
    case 1:
        if (right) motion = D_0c8e68cc;
        else motion = D_0c8e7070;
        TaxiDriver.trackL = D_0c0d1ec8;
        TaxiDriver.trackR = D_0c0d1ee0;
        Drv_SetMotion(motion, Drv_FacePsgFrame(psg));
        TaxiDriver.blending = 1;
        TaxiDriver.blend = 0.0f;
        TaxiDriver.blendLen = 30.0f;
        break;
    case 2:
        if (right) motion = D_0c8aa754;
        else motion = D_0c8ab4c8;
        TaxiDriver.trackL = D_0c0d1ec8;
        TaxiDriver.trackR = D_0c0d3870;
        Drv_SetMotion(motion, 0.0f);
        TaxiDriver.blending = 1;
        TaxiDriver.blend = 0.0f;
        TaxiDriver.blendLen = 10.0f;
        break;
    case 3:
        TaxiDriver.motion = D_0c8e8e0c;
        TaxiDriver.trackL = D_0c0d1ec8;
        TaxiDriver.trackR = D_0c0d3890;
        TaxiDriver.frame = 0.0f;
        TaxiDriver.blending = 0;
        TaxiDriver.blend = 0.0f;
        TaxiDriver.blendLen = 0.0f;
        break;
    }
}

void Drv_StartSeated(int step)
{
    PASSENGER *psg = TaxiDriver.psg;
    int *motion;

    if (psg->b8) {
        motion = D_0c8eaf88;
        TaxiDriver.trackL = D_0c0d1ec8;
        TaxiDriver.trackR = D_0c0d1ee0;
    } else {
        motion = D_0c8d2eec;
        TaxiDriver.trackL = D_0c0d1ec8;
        TaxiDriver.trackR = D_0c0d1ec8;
    }
    Drv_SetMotion(motion, 20.0f);
    TaxiDriver.blending = 1;
    TaxiDriver.blend = 0.0f;
    TaxiDriver.blendLen = 20.0f;
}

void Drv_StartGetOff(int step)
{
    int *payMotL[2] = { D_0c8d7120, D_0c8acda0 };
    TRACK *payL1[2] = { D_0c0d39d8, D_0c0d1ec8 };
    TRACK *payL2[2] = { D_0c0d1ee0, D_0c0d1ee0 };
    int *payMotR[2] = { D_0c8d7f34, D_0c8ad6f4 };
    TRACK *payR1[2] = { D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *payR2[2] = { D_0c0d39f0, D_0c0d3a10 };
    PASSENGER *psg = TaxiDriver.psg;
    int rnd = rinRand();
    int *motion;
    int *last;

    switch (TaxiDriver.step) {
    case 0:
        switch ((int)D_0c2ab7e0[0]) {
        case 0x0C9684A4:
            motion = D_0c8df93c;
            TaxiDriver.trackL = D_0c0d1ec8;
            TaxiDriver.trackR = D_0c0d1ee0;
            break;
        case 0x0C96B138:
            motion = D_0c8e0da0;
            TaxiDriver.trackL = D_0c0d1ec8;
            TaxiDriver.trackR = D_0c0d1ee0;
            break;
        case 0x0C956FCC:
            motion = D_0c8d8ef8;
            TaxiDriver.trackL = D_0c0d1ec8;
            TaxiDriver.trackR = D_0c0d38b8;
            break;
        case 0x0C95A230:
            motion = D_0c8d8ef8;
            TaxiDriver.trackL = D_0c0d1ec8;
            TaxiDriver.trackR = D_0c0d38b8;
            break;
        case 0x0C95D7C4:
            motion = D_0c8dab0c;
            TaxiDriver.trackL = D_0c0d1ec8;
            TaxiDriver.trackR = D_0c0d38d0;
            break;
        case 0x0C960308:
            motion = D_0c8dbdc0;
            TaxiDriver.trackL = D_0c0d1ec8;
            TaxiDriver.trackR = D_0c0d38d0;
            break;
        case 0x0C962F0C:
            motion = D_0c8dd074;
            TaxiDriver.trackL = D_0c0d1ec8;
            TaxiDriver.trackR = D_0c0d1ee0;
            break;
        case 0x0C9659C0:
            motion = D_0c8de4d8;
            TaxiDriver.trackL = D_0c0d1ec8;
            TaxiDriver.trackR = D_0c0d1ee0;
            break;
        case 0x0C8EBF3C: case 0x0C94AA20: case 0x0C94DB88: case 0x0C951290: case 0x0C954D58: case 0x0C96DE8C:
            switch (psg->b9) {
            case 0:
                motion = D_0c8e2978;
                TaxiDriver.trackL = D_0c0d1ec8;
                TaxiDriver.trackR = D_0c0d1ee0;
                break;
            case 1:
                motion = D_0c8a7ab4;
                TaxiDriver.trackL = D_0c0d1ec8;
                TaxiDriver.trackR = D_0c0d1ee0;
                break;
            case 2:
                motion = D_0c8d1824;
                TaxiDriver.trackL = D_0c0d1ec8;
                TaxiDriver.trackR = D_0c0d1ee0;
                break;
            }
            break;
        case 0x0C8EE1B0: case 0x0C8F0424: case 0x0C94C2D4: case 0x0C94F70C: case 0x0C952FF4: case 0x0C9702C0:
            switch (psg->b9) {
            case 0:
                motion = D_0c8e32ac;
                TaxiDriver.trackL = D_0c0d38e8;
                TaxiDriver.trackR = D_0c0d38f8;
                break;
            case 1:
                motion = D_0c8a8378;
                TaxiDriver.trackL = D_0c0d1ec8;
                TaxiDriver.trackR = D_0c0d3908;
                break;
            case 2:
                motion = D_0c8d2488;
                TaxiDriver.trackL = D_0c0d1ec8;
                TaxiDriver.trackR = D_0c0d3918;
                break;
            }
            break;
        }
        Drv_SetMotion(motion, 0.0f);
        TaxiDriver.blending = 1;
        TaxiDriver.blend = 0.0f;
        TaxiDriver.blendLen = 15.0f;
        TaxiDriver.b6 = 0;
        break;
    case 1:
        if (psg->b5) {
            switch (psg->b9) {
            case 0:
                switch ((int)D_0c2ab7e0[1]) {
                case 0x0C99EB80:
                    motion = D_0c8af7fc;
                    TaxiDriver.trackL = D_0c0d1ec8;
                    TaxiDriver.trackR = D_0c0d1ec8;
                    break;
                case 0x0C9A9D40: case 0x0C9ADEC8: case 0x0C9B1170:
                    motion = D_0c8d7120;
                    TaxiDriver.trackL = D_0c0d39d8;
                    TaxiDriver.trackR = D_0c0d1ee0;
                    break;
                case 0x0C9C6C40:
                    motion = D_0c8d37e0;
                    TaxiDriver.trackL = D_0c0d1ec8;
                    TaxiDriver.trackR = D_0c0d1ec8;
                    break;
                case 0x0C9F2090:
                    motion = D_0c8e96a0;
                    TaxiDriver.trackL = D_0c0d1ec8;
                    TaxiDriver.trackR = D_0c0d3928;
                    break;
                default:
                    motion = D_0c8e96a0;
                    TaxiDriver.trackL = D_0c0d1ec8;
                    TaxiDriver.trackR = D_0c0d3928;
                    break;
                }
                break;
            case 1:
                rnd %= COUNT(payMotL);
                motion = payMotL[rnd];
                TaxiDriver.trackL = payL1[rnd];
                TaxiDriver.trackR = payL2[rnd];
                break;
            case 2:
                switch ((int)D_0c2ab7e0[1]) {
                case 0x0C9891B0:
                    motion = D_0c8a8c6c;
                    TaxiDriver.trackL = D_0c0d1ec8;
                    TaxiDriver.trackR = D_0c0d1ec8;
                    break;
                default:
                    motion = D_0c8e77e4;
                    TaxiDriver.trackL = D_0c0d1ec8;
                    TaxiDriver.trackR = D_0c0d3a28;
                    break;
                }
                break;
            }
        } else {
            switch (psg->b9) {
            case 0:
                last = D_0c8ea2f4;
                switch ((int)D_0c2ab7e0[1]) {
                case 0x0C9A0194:
                    motion = D_0c8b0ba0;
                    TaxiDriver.trackL = D_0c0d1ec8;
                    TaxiDriver.trackR = D_0c0d1ec8;
                    break;
                case 0x0C9ABE04: case 0x0C9AF81C: case 0x0C9B38F4:
                    motion = D_0c8d7f34;
                    TaxiDriver.trackL = D_0c0d1ec8;
                    TaxiDriver.trackR = D_0c0d39f0;
                    break;
                case 0x0C9C8C54:
                    motion = D_0c8ae048;
                    TaxiDriver.trackL = D_0c0d1ec8;
                    TaxiDriver.trackR = D_0c0d1ec8;
                    break;
                case 0x0C9F33E4:
                default:
                    motion = last;
                    TaxiDriver.trackL = D_0c0d3950;
                    TaxiDriver.trackR = D_0c0d3968;
                    break;
                }
                break;
            case 1:
                rnd %= COUNT(payMotR);
                motion = payMotR[rnd];
                TaxiDriver.trackL = payR1[rnd];
                TaxiDriver.trackR = payR2[rnd];
                break;
            case 2:
                switch ((int)D_0c2ab7e0[1]) {
                case 0x0C98B054:
                    motion = D_0c8a9a10;
                    TaxiDriver.trackL = D_0c0d1ec8;
                    TaxiDriver.trackR = D_0c0d1ec8;
                    break;
                default:
                    motion = D_0c8e82f8;
                    TaxiDriver.trackL = D_0c0d1ec8;
                    TaxiDriver.trackR = D_0c0d3a40;
                    break;
                }
                break;
            }
        }
        TaxiDriver.motion = motion;
        TaxiDriver.frame = 0.0f;
        TaxiDriver.blend = 0.0f;
        TaxiDriver.blendLen = 0.0f;
        break;
    }
}

void Drv_StartPickUp(int step)
{
    switch ((int)TaxiDriver.psg) {
    case 0:
        Drv_SetMotion(D_0c8d62bc, 0.0f);
        break;
    case 1:
        Drv_SetMotion(D_0c8e3d50, 0.0f);
        break;
    }
    TaxiDriver.blendLen = 10.0f;
    TaxiDriver.trackL = D_0c0d3338;
    TaxiDriver.trackR = D_0c0d3340;
    Chat_PickSomeoneUp(0);
}

void Drv_StartReady(int step)
{
    int *mot[4] = { D_0c880000, D_0c881d84, D_0c8a3428, D_0c8a55ac };
    TRACK *trackL[4] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *trackR[4] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int no = TaxiDriver.chara - 1;

    if (TaxiDriver.time <= 0 && step == 0) {
        step = 1;
        TaxiDriver.step = step;
    }
    switch (step) {
    case 0:
        TaxiDriver.trackL = D_0c0d3338;
        TaxiDriver.trackR = D_0c0d3340;
        Drv_SetMotion(mot[no], 0.0f);
        TaxiDriver.blendLen = 15.0f;
        TaxiDriver.timer = *mot[no] + 120;
        break;
    case 1:
        TaxiDriver.trackL = trackL[no];
        TaxiDriver.trackR = trackR[no];
        Drv_SetMotion(mot[no], 0.0f);
        TaxiDriver.blendLen = 15.0f;
        break;
    }
}

void Drv_StartPsgReact(int step)
{
    int *mot0[2] = { D_0c8d2eec, D_0c8eaf88 };
    TRACK *trackL0[2] = { D_0c0d1ec8, D_0c0d1ec8 };
    TRACK *trackR0[2] = { D_0c0d1ec8, D_0c0d1ee0 };
    int *mot1[1] = { D_0c8e5af8 };
    TRACK *trackL1[1] = { D_0c0d1ec8 };
    TRACK *trackR1[1] = { D_0c0d3a58 };
    int rnd = extRand();

    TaxiDriver.step = TaxiDriver.time;
    switch (TaxiDriver.step) {
    case 0:
        rnd %= COUNT(mot0);
        TaxiDriver.trackL = trackL0[rnd];
        TaxiDriver.trackR = trackR0[rnd];
        Drv_SetMotion(mot0[rnd], 0.0f);
        TaxiDriver.blendLen = 15.0f;
        break;
    case 1:
        rnd %= COUNT(mot1);
        TaxiDriver.trackL = trackL1[rnd];
        TaxiDriver.trackR = trackR1[rnd];
        Drv_SetMotion(mot1[rnd], 0.0f);
        TaxiDriver.blendLen = 15.0f;
        break;
    }
}

void Drv_StartChoin(int step)
{
    TaxiDriver.trackL = D_0c0d3338;
    TaxiDriver.trackR = D_0c0d3340;
    Drv_SetMotion(D_0c8a6b30, 0.0f);
    TaxiDriver.blendLen = 15.0f;
}

void Drv_StartHorn(int step)
{
    TaxiDriver.trackL = D_0c0d3338;
    TaxiDriver.trackR = D_0c0d3340;
    Drv_SetMotion(D_0c8d5798, 14.0f);
    TaxiDriver.blendLen = 2.0f;
}

void Drv_StartBikePedal(int step)
{
    int *mot[3] = { D_0c1358ec, D_0c137900, D_0c1390c4 };

    TaxiDriver.trackL = D_0c0d1ee0;
    TaxiDriver.trackR = D_0c0d1ee0;
    Drv_SetMotion(mot[step], 0.0f);
    TaxiDriver.blendLen = 15.0f;
}

void Drv_StartBikeReverse(int step)
{
    TaxiDriver.trackL = D_0c0d1ee0;
    TaxiDriver.trackR = D_0c0d1ee0;
    Drv_SetMotion(D_0c13a828, 0.0f);
    TaxiDriver.blendLen = 15.0f;
}

void Drv_StartBikeGuest(int step)
{
    TaxiDriver.trackL = D_0c0d1ee0;
    TaxiDriver.trackR = D_0c0d1ee0;
    Drv_SetMotion(D_0c13c10c, 0.0f);
    TaxiDriver.blendLen = 15.0f;
}

void Drv_StartBikeReady(int step)
{
    TaxiDriver.trackL = D_0c0d3ab8;
    TaxiDriver.trackR = D_0c0d3ac8;
    Drv_SetMotion(D_0c133e58, 0.0f);
    TaxiDriver.blendLen = 15.0f;
}

void Drv_SetMotion(int *motion, float frame)
{
    if (TaxiDriver.motion2 != motion || TaxiDriver.frame2 != frame) {
        TaxiDriver.motion2 = motion;
        TaxiDriver.frame2 = frame;
        FcvStoreBuffer(TaxiDriver.motion2, TaxiDriver.frame2, &TaxiDriver.buf2);
    }
}

/* By address: with the full names the table is one line too long for the assembler. */
void D_0c062324(void);        /* Drv_ExecDrive */
void D_0c0623d2(void);        /* Drv_ExecReverse */
void D_0c0624a2(void);        /* Drv_ExecGetOn */
void D_0c0626e0(void);        /* Drv_ExecSeated */
void D_0c062768(void);        /* Drv_ExecGetOff */
void D_0c0628d0(void);        /* Drv_ExecPickUp */
void D_0c062924(void);        /* Drv_ExecReady */
void D_0c0629dc(void);        /* Drv_ExecPsgReact */
void D_0c062a30(void);        /* Drv_ExecChoin */
void D_0c062aa4(void);        /* Drv_ExecHorn */
void D_0c062b54(void);        /* Drv_ExecBikePedal */
void D_0c062ccc(void);        /* Drv_ExecBikeReverse */
void D_0c062d82(void);        /* Drv_ExecBikeGuest */
void D_0c062e00(void);        /* Drv_ExecBikeReady */

void Drv_Execute(void)
{
    void (*exec[19])(void) = {
        D_0c062324, D_0c0623d2, D_0c0624a2, D_0c0626e0, D_0c062768,
        D_0c0628d0, D_0c062924, D_0c0629dc, D_0c062a30, D_0c062aa4,
        D_0c062b54, D_0c062ccc, D_0c062d82, D_0c062b54, D_0c062d82,
        D_0c062b54, D_0c062e00, D_0c062b54, D_0c062b54
    };
    void (*f)(void);

    if (!TaxiDriver.bike) f = *(exec + TaxiDriver.action);
    else f = *(exec + TaxiDriver.action + 10);
    f();
    Drv_Put();
    drvPredictPath();
}

void Drv_ExecDrive(void)
{
    TaxiDriver.b1 = 1;
    if (TaxiDriver.blending) {
        Drv_ExecBlend();
    } else {
        TaxiDriver.frame = Drv_DriveFrame();
        FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
    }
    if (D_0c176e4c[0].gear == 0 && D_0c176e4c[0].accel < 0.1f) Drv_StartAction(1, 0, 0);
    if (D_0c1ebf6c[0].horn) {
        Drv_StartAction(9, 0, 0);
        TaxiDriver.frame = 14.0f;
    }
}

float Drv_DriveFrame(void)
{
    float f = -((float)D_0c176e4c[0].steer * 20.0f / 3434.0f) + 20.0f;

    if (f > 38.9f) f = 38.9f;
    else if (f < 0.1f) f = 0.1f;
    return f;
}

void Drv_ExecReverse(void)
{
    TaxiDriver.b1 = 1;
    if (TaxiDriver.blending) {
        Drv_ExecBlend();
    } else {
        TaxiDriver.frame = Drv_ReverseFrame();
        FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
    }
    if (D_0c176e4c[0].gear != 0 && D_0c176e4c[0].accel > -0.1f) Drv_StartAction(0, 0, 0);
}

float Drv_ReverseFrame(void)
{
    float f = -((float)D_0c176e4c[0].steer * 20.0f) / 3434.0f;

    if (f < -20.0f) f = -20.0f;
    else if (f > 20.0f) f = 20.0f;
    if (f < 0.0f) f += 60.0f;
    return f;
}

void Drv_ExecGetOn(void)
{
    VEC v;                      /* not used, but Sega's stack frame has room for it */
    PASSENGER *psg = TaxiDriver.psg;

    if (TaxiDriver.blending) {
        Drv_ExecBlend();
        return;
    }
    switch (TaxiDriver.step) {
    case 0:
        drvUpdatePartTracks();
        FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
        TaxiDriver.frame += 1.0f;
        if (TaxiDriver.frame >= (float)TaxiDriver.time) {
            TaxiDriver.step = TaxiDriver.step + 1;
            Drv_StartGetOn(TaxiDriver.step);
        }
        break;
    case 1:
        TaxiDriver.frame = Drv_FacePsgFrame(psg);
        drvUpdatePartTracks();
        FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
        if (psg->substate == 2) {
            TaxiDriver.step = TaxiDriver.step + 1;
            Drv_StartGetOn(TaxiDriver.step);
        }
        break;
    case 2:
        drvUpdatePartTracks();
        FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
        TaxiDriver.frame += 1.5f;
        if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) TaxiDriver.frame = (float)(*TaxiDriver.motion - 2);
        if (psg->state == 3) {
            TaxiDriver.step = TaxiDriver.step + 1;
            Drv_StartGetOn(TaxiDriver.step);
        }
        break;
    case 3:
        drvUpdatePartTracks();
        FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
        TaxiDriver.frame += 1.0f;
        if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) Drv_StartAction(0, 0, 0);
        break;
    }
}

float Drv_FacePsgFrame(PASSENGER *psg)
{
    VEC v;
    float side, front, ang, f;
    int a;
    DRIVER *d = &TaxiDriver;

    nlSubVector3op(&v, &psg->pos, &TaxiDriver.pos);
    v.y = 0.0f;
    nlUnitVector(&v);
    side = nlInnerProduct(&D_0c2aa678, &v);
    front = nlInnerProduct(&D_0c2aa690, &v);
    a = nlArcTan2(_builtin_fabsf(side), front);
    ang = (float)a;
    if (d->right) f = (float)(*d->motion - 1) * ang / 15045.0f;
    else f = (float)(*d->motion - 1) * ang / 11686.0f;
    if (f < 0.0f) f = 0.0f;
    else if (f >= (float)*d->motion - 1.0f) f = (float)*d->motion - 2.0f;
    return f;
}

void Drv_ExecSeated(void)
{
    if (TaxiDriver.blending) {
        Drv_ExecBlend();
        return;
    }
    drvUpdatePartTracks();
    FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
    TaxiDriver.frame += 1.0f;
    if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) Drv_StartAction(0, 0, 0);
}

void Drv_ExecGetOff(void)
{
    PASSENGER *psg = TaxiDriver.psg;

    switch (TaxiDriver.step) {
    case 0:
        if (TaxiDriver.blending) {
            Drv_ExecBlend();
            return;
        }
        drvUpdatePartTracks();
        FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
        TaxiDriver.frame += 1.0f;
        if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1) || ((TaxiDriver.motion == D_0c8d1824 || TaxiDriver.motion == D_0c8d2488) && TaxiDriver.frame >= 60.0f)) {
            switch ((int)psg->motion) {
            case 0x0C956FCC: case 0x0C95A230: case 0x0C95D7C4: case 0x0C960308:
            case 0x0C962F0C: case 0x0C9659C0: case 0x0C9684A4: case 0x0C96B138:
                Drv_StartAction(0, 0, 0);
                TaxiDriver.b1 = 1;
                break;
            default:
                TaxiDriver.frame = (float)(*TaxiDriver.motion - 2);
                if (psg->substate == 1) {
            TaxiDriver.step = TaxiDriver.step + 1;
            Drv_StartGetOff(TaxiDriver.step);
        }
                break;
            }
        }
        break;
    case 1:
        drvUpdatePartTracks();
        FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
        TaxiDriver.frame += 1.0f;
        if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) Drv_StartAction(0, 0, 0);
        break;
    }
}

void Drv_ExecPickUp(void)
{
    if (TaxiDriver.blending) {
        Drv_ExecBlend();
        return;
    }
    drvUpdatePartTracks();
    FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
    TaxiDriver.frame += 1.0f;
    if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) Drv_StartAction(0, 0, 0);
}

void Drv_ExecReady(void)
{
    if (TaxiDriver.blending) {
        Drv_ExecBlend();
    } else {
        drvUpdatePartTracks();
        FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
        switch (TaxiDriver.step) {
        case 0:
            if (TaxiDriver.time <= TaxiDriver.timer) {
                TaxiDriver.timer = 0;
                TaxiDriver.step = TaxiDriver.step + 1;
                Drv_StartReady(TaxiDriver.step);
                TaxiDriver.blending = 1;
                TaxiDriver.blend = 0.0f;
                TaxiDriver.blendLen = 15.0f;
            }
            break;
        case 1:
            TaxiDriver.frame += 1.0f;
            if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) Drv_StartAction(0, 0, 0);
            break;
        }
    }
    TaxiDriver.time--;
}

void Drv_ExecPsgReact(void)
{
    if (TaxiDriver.blending) {
        Drv_ExecBlend();
        return;
    }
    drvUpdatePartTracks();
    FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
    TaxiDriver.frame += 1.0f;
    if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) Drv_StartAction(0, 0, 0);
}

void Drv_ExecChoin(void)
{
    if (TaxiDriver.blending) {
        Drv_ExecBlend();
        return;
    }
    drvUpdatePartTracks();
    FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
    TaxiDriver.frame += 1.0f;
    if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) Drv_StartAction(0, 0, 0);
}

void Drv_ExecHorn(void)
{
    if (TaxiDriver.blending) {
        Drv_ExecBlend();
    } else {
        drvUpdatePartTracks();
        FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
        TaxiDriver.frame += 1.0f;
        if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) {
            if (D_0c176e4c[0].gear != 0) Drv_StartAction(0, 0, 0);
            else Drv_StartAction(1, 0, 0);
        }
    }
    if (D_0c1ebf6c[0].horn) {
        Drv_StartAction(9, 0, 0);
        TaxiDriver.frame = 14.0f;
    }
    if (TaxiDriver.frame == 22.0f) {
        if (TaxiDriver.chara == 1 || TaxiDriver.chara == 3) Sound_Request(0x501a9, 0);
        else Sound_Request(0x401a9, 0);
    }
}

void Drv_ExecBikePedal(void)
{
    float f, speed;

    TaxiDriver.b1 = 1;
    if (TaxiDriver.blending) {
        Drv_ExecBlend();
    } else {
        FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
        TaxiDriver.frame += Drv_BikePedalStep();
        if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) TaxiDriver.frame = 0.0f;
        f = TaxiDriver.frame;
        speed = D_0c2aa750;
        switch (TaxiDriver.step) {
        case 0:
            if (speed > 0.1f && speed < 1.5f) {
                TaxiDriver.step = 1;
                Drv_StartBikePedal(1);
                TaxiDriver.frame2 = f;
            }
            if (D_0c2aa750 > 6.0f) {
                f = TaxiDriver.frame;
                TaxiDriver.step = 2;
                Drv_StartBikePedal(2);
                TaxiDriver.frame2 = f;
            }
            break;
        case 1:
            if (speed > 2.0f) {
                TaxiDriver.step = 0;
                Drv_StartBikePedal(0);
                TaxiDriver.frame2 = f;
            }
            break;
        case 2:
            if (speed < 7.0f) {
                TaxiDriver.step = 0;
                Drv_StartBikePedal(0);
                TaxiDriver.frame2 = f;
            }
            break;
        }
    }
    if (D_0c176e4c[0].gear == 0 && D_0c176e4c[0].accel < 0.1f) Drv_StartAction(1, 0, 0);
    if (D_0c1ebf6c[0].horn) Sound_Request(0x308a9, 0);
}

float Drv_BikePedalStep(void)
{
    float f;

    if (D_0c2aa750 > 10.0f) f = 10.0f;
    else if (D_0c2aa750 < 0.0f) f = 0.0f;
    else f = D_0c2aa750;
    return f * 2.5f / 10.0f;
}

void Drv_ExecBikeReverse(void)
{
    TaxiDriver.b1 = 1;
    if (TaxiDriver.blending) {
        Drv_ExecBlend();
    } else {
        FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
        TaxiDriver.frame += Drv_BikePedalStep();
        if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) TaxiDriver.frame = 0.0f;
    }
    if (D_0c176e4c[0].gear != 0 && D_0c176e4c[0].accel > -0.1f) Drv_StartAction(0, 0, 0);
}

void Drv_ExecBikeGuest(void)
{
    TaxiDriver.b1 = 1;
    if (TaxiDriver.blending) {
        Drv_ExecBlend();
        return;
    }
    FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
    TaxiDriver.frame += 1.0f;
    if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) TaxiDriver.frame = 0.0f;
    if ((TaxiDriver.action == 2 && !(D_0c2aaa28 & 1)) || (TaxiDriver.action == 4 && !(D_0c2aaa28 & 2)))
        Drv_StartAction(0, 0, 0);
}

void Drv_ExecBikeReady(void)
{
    if (TaxiDriver.blending) {
        Drv_ExecBlend();
        return;
    }
    drvUpdatePartTracks();
    FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &TaxiDriver.buf);
    TaxiDriver.frame += 1.0f;
    if (TaxiDriver.frame >= (float)(*TaxiDriver.motion - 1)) Drv_StartAction(0, 0, 0);
}

int Drv_CheckSideClear(PASSENGER *psg, VEC *dir)
{
    VEC a = { 15.0f, 7.5f, -7.5f };
    VEC b = { -15.0f, 7.5f, -7.5f };
    VEC ray;
    COLLI *c;
    int right;

    nlPushMatrix(D_0c176e4c[0].mat);
    nlCalcPoint(&a, &a);
    nlCalcPoint(&b, &b);
    if (nlInnerProduct(dir, &D_0c2aa678) >= 0.0f) right = 1;
    else right = 0;
    if (right == 1) {
        c = GetCollision2D(&a, 0.0f);
        if (c->hit == -1) right = !right;
        else {
            nlScaleVector(&ray, &D_0c2aa678, 20.0f);
            c = GetCollisionFirst(&a, &ray, 0.0f);
            if (c->hit != -1) right = !right;
        }
    } else {
        c = GetCollision2D(&b, 0.0f);
        if (c->hit == -1) right = !right;
        else {
            nlScaleVector(&ray, &D_0c2aa678, -20.0f);
            c = GetCollisionFirst(&b, &ray, 0.0f);
            if (c->hit != -1) ;     /* tested, but nothing is done with it */
        }
    }
    nlPopMatrix(1);
    return right;
}

void Drv_ExecBlend(void)
{
    float t;

    if (TaxiDriver.blendLen == 0.0f) {
        TaxiDriver.blending = 0;
        return;
    }
    t = TaxiDriver.blend / TaxiDriver.blendLen;
    FcvInterpolateBuffer(&TaxiDriver.buf, &TaxiDriver.buf2, t);
    TaxiDriver.blend += 1.0f;
    if (TaxiDriver.blend == TaxiDriver.blendLen) {
        TaxiDriver.blending = 0;
        TaxiDriver.motion = TaxiDriver.motion2;
        TaxiDriver.frame = TaxiDriver.frame2;
    }
}

void Drv_Put(void)
{
    VEC seat[12] = {
        { 4.36f, 0.0f, -1.012f }, { 4.36f, 0.0f, -0.12199998f }, { 4.36f, 0.0f, -1.672f }, { 4.36f, 1.21f, 0.72800005f }
    };
    VEC v;                      /* not used */
    int ang;

    D_0c2aa69c[5] = D_0c2aa69c[4];
    D_0c2aa69c[4] = D_0c2aa69c[3];
    D_0c2aa69c[3] = D_0c2aa69c[2];
    D_0c2aa69c[2] = D_0c2aa69c[1];
    D_0c2aa69c[1] = D_0c2aa69c[0];
    D_0c2aa69c[0] = D_0c176e4c[0].pos;
    D_0c2aa6e4[4] = D_0c2aa6e4[3];
    D_0c2aa6e4[3] = D_0c2aa6e4[2];
    D_0c2aa6e4[2] = D_0c2aa6e4[1];
    D_0c2aa6e4[1] = D_0c2aa6e4[0];
    nlSubVector3op(&D_0c2aa6e4[0], &D_0c2aa69c[0], &D_0c2aa69c[1]);
    D_0c2aa750 = nlScalor(&D_0c2aa6e4[0]);
    D_0c2aa720[3] = D_0c2aa720[2];
    D_0c2aa720[2] = D_0c2aa720[1];
    D_0c2aa720[1] = D_0c2aa720[0];
    nlSubVector3op(&D_0c2aa720[0], &D_0c2aa6e4[0], &D_0c2aa6e4[1]);
    nlPushMatrix(D_0c176e4c[0].mat);
    nlCalcVector(&vecAxisX, &D_0c2aa678);
    nlCalcVector(&D_0c0d43a8, &D_0c2aa684);
    nlCalcVector(&D_0c0d43b4, &D_0c2aa690);
    nlTranslateV(&seat[D_0c177208]);
    nlRotateAY(0x8000);
    switch (TaxiDriver.action) {
    case 2:
    case 4:
        FcvPlayBuffer(&TaxiDriver.buf, TaxiDriver.chara);
        break;
    default:
        if (TaxiDriver.blending) FcvPlayBuffer(&TaxiDriver.buf, TaxiDriver.chara);
        else drvJolt();
        break;
    }
    nlGetTranslate(&TaxiDriver.pos);
    if (TaxiDriver.bike) {
        nlTranslate(0.0f, 3.5f, -3.26f);
        if (TaxiDriver.motion == D_0c1358ec || TaxiDriver.motion == D_0c137900 || TaxiDriver.motion == D_0c1390c4)
            ang = -(int)(TaxiDriver.frame * 65535.0f / 60.0f) + 0x8000;
        else if (TaxiDriver.motion == D_0c13a828) ang = (int)(TaxiDriver.frame * 65535.0f / 60.0f) - 0x8000;
        else if (TaxiDriver.motion == D_0c13c10c) ang = 0x8000;
        nlRotateAX(ang);
        nlObjPutUseViewMatrix(D_0c3bffe0);
        nlPushMatrix(0);
        nlTranslate(-2.3f, -2.3f, 0.0f);
        if (TaxiDriver.motion != D_0c133e58) nlRotateAX(TaxiDriver.buf.rot[13].x - ang);
        nlObjPutUseViewMatrix(D_0c3c05a8);
        nlGetPushedMatrix(0);
        nlTranslate(2.3f, 2.3f, 0.0f);
        if (TaxiDriver.motion != D_0c133e58) nlRotateAX(TaxiDriver.buf.rot[15].x - ang);
        nlObjPutUseViewMatrix(D_0c3c07c8);
        nlPopMatrix(1);
    }
    nlPopMatrix(1);
}

void drvJolt(void)
{
    VEC v;
    VEC *d1;
    float d, k, k2, damp, t;
    int a;

    d1 = &v, d1->x = nlInnerProduct(&D_0c2aa720[0], &D_0c2aa678);   /* one statement: decides the order of the two loads */
    d1->y = nlInnerProduct(&D_0c2aa720[0], &D_0c2aa684);
    d1->z = nlInnerProduct(&D_0c2aa720[0], &D_0c2aa690);
    d1->x = d1->x * 0.25f;
    d1->y *= 0.5f;
    d1->z *= 0.5f;
    if (d1->x > 1.0f) d1->x = 1.0f;
    else if (d1->x < -1.0f) d1->x = -1.0f;
    t = d1->y;
    if (t > 1.0f) d1->y = 1.0f;
    else if (t < -1.0f) d1->y = -1.0f;
    t = d1->z;
    if (t > 1.0f) d1->z = 1.0f;
    else if (t < -1.0f) d1->z = -1.0f;
    FcvStoreBuffer(TaxiDriver.motion, TaxiDriver.frame, &D_0c2aa8f8);
    k = 0.85f;
    k2 = 7.0f;
    damp = 0.8f;
    d = D_0c2aa8f8.pos.y - TaxiDriver.buf.pos.y;
    if (d > -0.5f && d < 0.5f) D_0c2aa9c4.y += 0.5f * d1->y;
    if (d >= 0.0f) {
        k *= d;
        D_0c2aa9c4.y -= k / 65.0f;
    } else {
        k2 *= d;
        D_0c2aa9c4.y -= k2 / 65.0f;
    }
    D_0c2aa9c4.y *= damp;
    if (D_0c2aa9c4.y > 5.0f) D_0c2aa9c4.y = 5.0f;
    else if (D_0c2aa9c4.y < -1.0f) D_0c2aa9c4.y = -1.0f;
    D_0c2aa8f8.pos.y += D_0c2aa9c4.y;

    k = 0.5f;
    damp = 0.85f;
    a = D_0c2aa8f8.rot[4].z - TaxiDriver.buf.rot[4].z;
    D_0c2aa9c4.z4 += -(int)(d1->x * 2730.0f);
    D_0c2aa9c4.z4 -= (int)((float)a * k / 65.0f);
    D_0c2aa9c4.z4 *= damp;
    D_0c2aa8f8.rot[4].z += D_0c2aa9c4.z4;
    if (D_0c2aa8f8.rot[4].z > 3641) D_0c2aa8f8.rot[4].z = 3641;
    else if (D_0c2aa8f8.rot[4].z < -3641) D_0c2aa8f8.rot[4].z = -3641;

    k = 3.0f;
    damp = 0.8f;
    a = D_0c2aa8f8.rot[5].y - TaxiDriver.buf.rot[5].y;
    D_0c2aa9c4.y5 += -(int)(d1->x * 2730.0f);
    D_0c2aa9c4.y5 -= (int)((float)a * k / 15.0f);
    D_0c2aa9c4.y5 *= damp;
    D_0c2aa8f8.rot[5].y += D_0c2aa9c4.y5;
    if (D_0c2aa8f8.rot[5].y > 3641) D_0c2aa8f8.rot[5].y = 3641;
    else if (D_0c2aa8f8.rot[5].y < -3641) D_0c2aa8f8.rot[5].y = -3641;

    k = 0.6f;
    damp = 0.95f;
    a = D_0c2aa8f8.rot[5].z - TaxiDriver.buf.rot[5].z;
    D_0c2aa9c4.z5 += (int)(d1->z * 2730.0f);
    D_0c2aa9c4.z5 -= (int)((float)a * k / 15.0f);
    D_0c2aa9c4.z5 *= damp;
    D_0c2aa8f8.rot[5].z += D_0c2aa9c4.z5;
    if (D_0c2aa8f8.rot[5].z > 20025) D_0c2aa8f8.rot[5].z = 20025;
    else if (D_0c2aa8f8.rot[5].z < 8192) D_0c2aa8f8.rot[5].z = 8192;
    FcvPlayBuffer(&D_0c2aa8f8, TaxiDriver.chara);
}

void drvUpdatePartTracks(void)
{
    float len = (float)*TaxiDriver.motion;
    float f = TaxiDriver.frame;

    f -= nlFloor(f / len) * len;
    if (f > TaxiDriver.trackL->end) TaxiDriver.trackL++;
    if (f > TaxiDriver.trackR->end) TaxiDriver.trackR++;
    D_0c131eb8[TaxiDriver.chara][2] = D_0c1324d4[TaxiDriver.chara][TaxiDriver.trackL->no << 1];
    D_0c131eb8[TaxiDriver.chara][5] = D_0c1324d4[TaxiDriver.chara][(TaxiDriver.trackR->no << 1) + 1];
}

void drvPredictPath(void)
{
    VEC pos, speed, accel, unused;
    int i;

    nlSubVector3op(&accel, &D_0c176e4c[0].speed, &D_0c176e4c[0].oldSpeed);
    nlGetAverageVector(&accel, &D_0c13da94, 0.5f, 0.5f, &accel);
    D_0c13da94 = accel;
    nlGetAverageVector(&accel, &D_0c13da88, 0.5f, 0.5f, &accel);
    D_0c13da88 = accel;
    nlGetAverageVector(&D_0c176e4c[0].speed, &D_0c176e4c[0].oldSpeed, 0.5f, 0.5f, &speed);
    nlGetAverageVector(&speed, &D_0c13da7c, 0.5f, 0.5f, &speed);
    D_0c13da7c = speed;
    nlGetAverageVector(&D_0c176e4c[0].pos, &D_0c176e4c[0].oldPos, 0.5f, 0.5f, &pos);
    nlGetAverageVector(&pos, &D_0c13da70, 0.5f, 0.5f, &pos);
    D_0c13da70 = pos;
    D_0c2aa754[0] = pos;
    for (i = 1; i < 35; i++) {
        nlAddVector3op(&D_0c2aa754[i], &D_0c2aa754[i] - 1, &speed);
        nlAddVector(&speed, &accel);
    }
}

void Drv_PickSomeoneUp(void)
{
    if (D_0c1ec4b4 > 600) {
        Drv_StartAction(5, 0, 0);
        Chat_PickSomeoneUp(0);
    }
}
