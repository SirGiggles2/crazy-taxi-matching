/* @unit 0C070770-0C070C50 @data 0C0D4EDC-0C0D4F04 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C070770-0C070C50: passenger: the time left on the screen, and whether the road is near.
 * Part of the file drafted as a whole in ct1_0c06f8b0.c. */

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
    NLpoint3 pos;                   /* 0x00 */
    NLpoint3 vec;                   /* 0x0c */
    float dist;                     /* 0x18 */
    int flag;                       /* 0x1c */
} GROUND;

extern int D_0c1ebf30;

float _builtin_sqrtf(float x);
void nlPopMatrix(int n);
void nlTranslate(float x, float y, float z);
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
void Sound_Request(int no, int ch);
void SetEffect(NLpoint3 *pos, NLpoint3 *vel, int kind);
void Start_Proposal(int no, int a, NLpoint3 pos);

void psgSetState(tagPASSENGER *p, int state, int a, int b);
void psgEnterState1(tagPASSENGER *p, int arg);
void psgEnterState2(tagPASSENGER *p, int arg);
void psgEnterState3(tagPASSENGER *p, int arg);
void psgEnterState4(tagPASSENGER *p, int arg);
void psgEnterState5(tagPASSENGER *p, int arg);
void psgJolt(tagPASSENGER *p, float rate, tagFCVIPBUFFER *buf);
void Psg_SetPosPtr(tagPASSENGER *p, NLpoint3 *pos);
void psgPlayBlend(tagPASSENGER *p, int a);
float psgRunToPoint(tagPASSENGER *p, NLpoint3 *to);
void psgPutMarker(tagPASSENGER *p, int on);

/* the place of the root joint in one frame of a motion: frames, joints, table */
#define ROOT(p, k) (((NLpoint3 *)*(int *)((int)(p)->f034 + 8))[((int)(p)->f038 - (k)) * ((*(int *)((int)(p)->f034 + 4) + 1) * 2 + 1)])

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

extern GAMETIME D_0c1ec4a8;
extern TIMEDISP D_0c2ab7fc;
extern NLpoint3 D_0c13daac, D_0c13dab8;
extern NLpoint3 D_0c2aa754[35];     /* TaxiDriver: the way the car will take */

void Psg_SetMoveSpeed(tagPASSENGER *p, float speed);
GROUND *GetCollisionFirst(NLpoint3 *pos, NLpoint3 *vec, float r);
void nlPushUnitMatrix(void);
void nlMakeFastModelProjectMatrixVM(void);
void nlFastScreenPoint(NLpoint3 *in, NLpoint3 *out);
void nlScale(float x, float y, float z);
void nlObjPutSetFadeColor(float r, float g, float b);
float nlScalor2(NLpoint3 *v);
void VSklIpPlay(float rate, int *from, int frame, int *to, int frame2, int chara, int a);
void FcvInterpolateBuffer(tagFCVIPBUFFER *a, tagFCVIPBUFFER *b, float rate);
void PTime_Pos_Set(float x, float y);
void PTime_Scale_Set(float x, float y);
void PTime_Color_Set(float r, float g, float b);
void Start_Pass_Default_Sprite(int *time);
void *set_event(int size, void (*func)());
int CheckKyakuArea(NLpoint3 *pos, int area);
void Psg_Init(tagPASSENGER *p, int chara, int b);
void Chat_Choin(tagPASSENGER *p, int n);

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
