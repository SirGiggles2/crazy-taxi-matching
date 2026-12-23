/* @unit 0C061088-0C06132C @data 0C0D3AD8-0C0D3B54 -macsave=1 -extra=a=400 -round=zero +r01 */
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
extern VEC vecZero;
extern VEC D_0c13da70, D_0c13da7c, D_0c13da88, D_0c13da94;
extern VEC D_0c2aa754[35];
extern JOLT D_0c2aa9c4;
extern int D_0c8e2204[];
extern int D_0c8e4d64[];
extern TRACK D_0c0d3338[];
extern TRACK D_0c0d3340[];

void FcvStoreBuffer(int *motion, float frame, BUFFER *buf);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);

void Drv_StartAction(int no, int a, int b);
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
void Drv_SetMotion(int *motion, float frame);
float Drv_DriveFrame(void);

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
