/* @unit 0C0636A0-0C06381C -macsave=1 -extra=a=400 -round=zero +r01 */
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

extern CAR D_0c176e4c[];
extern int D_0c1ec4b4;
extern VEC D_0c13da70, D_0c13da7c, D_0c13da88, D_0c13da94;
extern VEC D_0c2aa754[35];

void Chat_PickSomeoneUp(int no);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
void nlAddVector(VEC *a, VEC *b);
void nlGetAverageVector(VEC *a, VEC *b, float fa, float fb, VEC *out);

void Drv_StartAction(int no, int a, int b);
void drvPredictPath(void);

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
