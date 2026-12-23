/* @unit 0C06FDBC-0C070150 @data 0C0D4E34-0C0D4EDC -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C06FDBC-0C070150: passenger: walking speed, which motions and look a kind of passenger has, the side to get out,
 * buffers for blending motions, shadow. Part of the file drafted as a whole in ct1_0c06f8b0.c.
 * First draft of the front from consolesplayingconsoles/crazy-taxi-decomp (European release). */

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

extern CAR D_0c176e4c[];            /* Car_Data */
extern NLpoint3 D_0c2aa678, D_0c2aa684, D_0c2aa690;     /* TaxiDriver: axes of the car */
extern NLpoint3 **D_0c13e0b8[];
extern int MiniGame_No;
extern int D_0c1ebf30;

void nlPushMatrix(int m);
void nlPopMatrix(int n);
void nlRotateAY(int a);
void nlTranslateV(NLpoint3 *v);
void nlCalcPoint(NLpoint3 *in, NLpoint3 *out);
void nlCalcVector(NLpoint3 *in, NLpoint3 *out);
float nlLength(NLpoint3 *a, NLpoint3 *b);
float nlInnerProduct(NLpoint3 *a, NLpoint3 *b);
void nlSubVector(NLpoint3 *a, NLpoint3 *b);
void nlAddVector(NLpoint3 *a, NLpoint3 *b);
void nlScaleVector(NLpoint3 *out, NLpoint3 *in, float s);
void nlSubVector3op(NLpoint3 *out, NLpoint3 *a, NLpoint3 *b);
void nlAddVector3op(NLpoint3 *out, NLpoint3 *a, NLpoint3 *b);
void nlGetAverageVector(NLpoint3 *a, NLpoint3 *b, float wa, float wb, NLpoint3 *out);
short GetAverageAngle(int a, unsigned int b, float rate);
GROUND *GetCollision2D(NLpoint3 *pos, float h);
void FcvPlay(int *motion, int chara, float frame);
void FcvStoreBuffer(int *motion, float frame, tagFCVIPBUFFER *buf);
void FcvPlayBuffer(tagFCVIPBUFFER *buf, int chara);
void humanDraw(int *motion, int chara, int frame, int a);
int IsBoyFriend(int kind, int n);
void Drv_StartAction(int no, int a, int b);
void Sound_Request(int no, int ch);
void SetEffect(NLpoint3 *pos, NLpoint3 *vel, int kind);
void carSpreadWheelLoad(float side, float front, float load);
void ndPuru2Start(int port, int kind, int n);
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
void psgPlayBlend(tagPASSENGER *p, int a);
float psgRunToPoint(tagPASSENGER *p, NLpoint3 *to);
void psgPutMarker(tagPASSENGER *p, int on);

/* the place of the root joint in one frame of a motion: frames, joints, table */
#define ROOT(p, k) (((NLpoint3 *)*(int *)((int)(p)->f034 + 8))[((int)(p)->f038 - (k)) * ((*(int *)((int)(p)->f034 + 4) + 1) * 2 + 1)])

extern NLpoint3 D_0c13dbf0[102];
extern NLpoint3 D_0c2aa69c[];       /* TaxiDriver: place of the car */
extern tagPASSENGER *D_0c2aaa2c[9]; /* who has which buffer */
extern tagFCVIPBUFFER D_0c2aaa50[9];
extern int D_0c5aa038[], D_0c0ea510[], D_0c0e9a10[], D_0c0ea130[];

void Psg_SetMoveSpeed(tagPASSENGER *p, float speed);
GROUND *GetCollisionFirst(NLpoint3 *pos, NLpoint3 *vec, float r);
void nlObjPutUseViewMatrix(int *model);
void nlObjPutSetFadeColor(float r, float g, float b);
void CalcShadow2Matrix(NLpoint3 *shadow);
void VSklIpPlay(float rate, int *from, int frame, int *to, int frame2, int chara, int a);
void FcvInterpolateBuffer(tagFCVIPBUFFER *a, tagFCVIPBUFFER *b, float rate);
void PTime_Color_Set(float r, float g, float b);
int CheckKyakuArea(NLpoint3 *pos, int area);
void Psg_Init(tagPASSENGER *p, int chara, int b);
void Chat_Choin(tagPASSENGER *p, int n);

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
