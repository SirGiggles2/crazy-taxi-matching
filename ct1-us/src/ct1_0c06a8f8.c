/* @unit 0C06A8F8-0C06AFFC @data 0C0D4990-0C0D4A28 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Customers (tagPASSENGER): the entries of states 1 (running away or not picked up) and 2 (getting on).
 * One source file with ct1_0c06a3d4.c in front and ct1_0c06a3d4_all.c and ct1_0c06bad8.c behind. */

typedef struct tagNLpoint3 { float x, y, z; } NLpoint3;

typedef struct tagPASSENGER {
    int chara;              /* 0x000 */
    NLpoint3 pos;           /* 0x004 */
    int f010;               /* 0x010 */
    NLpoint3 dir;           /* 0x014 */
    int state;              /* 0x020 */
    int substate;           /* 0x024 */
    short *f028;            /* 0x028, state 3: direction of the goal */
    int f02c;               /* 0x02c */
    int f030;               /* 0x030 */
    int *f034;              /* 0x034 */
    float f038;             /* 0x038 */
    char fcv[0xCC];         /* 0x03c tagFCVIPBUFFER */
    float f108;             /* 0x108 */
    float f10c;             /* 0x10c */
    int *f110;              /* 0x110 */
    float f114;             /* 0x114 */
    void *f118;             /* 0x118 */
    float walkSpeed;        /* 0x11c */
    float runSpeed;         /* 0x120 */
    int *f124;              /* 0x124 */
    int *f128;              /* 0x128 */
    int f12c;               /* 0x12c */
    int f130;               /* 0x130 */
    NLpoint3 f134;          /* 0x134 */
    int f140;               /* 0x140 */
    int f144;               /* 0x144 */
    unsigned int kind : 3;  /* 0x148, from the most significant bit */
    unsigned int motA : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;    /* side of the car */
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 2;
    unsigned int b11 : 1;
    unsigned int b12 : 2;   /* way of sitting */
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;   /* moving over to the next motion */
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 2;
    unsigned int b23 : 1;
    unsigned int b24 : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 6;
    int f14c;               /* 0x14c */
    unsigned int f150 : 32; /* 0x150 */
    int rideon;             /* 0x154 */
} tagPASSENGER;

typedef struct {
    char pad000[0x78];
    NLpoint3 pos;           /* 0x078 */
    short f084;             /* 0x084 */
    short dir;              /* 0x086 */
    char pad088[0xb4 - 0x88];
    float mat[16];          /* 0x0b4 */
} CAR;

typedef struct {
    NLpoint3 pos;           /* 0x00 */
    NLpoint3 vec;           /* 0x0c */
    float dist;             /* 0x18 */
    int flag;               /* 0x1c */
} GROUND;

typedef struct {
    char pad000[0x10];
    int mode;               /* 0x010 */
    char pad014[0x1df - 0x14];
    unsigned char b1df_0 : 6;  /* 0x1df */
    unsigned char hold : 1;
    unsigned char b1df_7 : 1;
} TAXIDRIVER;

extern CAR D_0c176e4c[];            /* Car_Data */
extern TAXIDRIVER TaxiDriver;
extern NLpoint3 D_0c2aa678;         /* TaxiDriver + 0x1e0, side of the car */
extern NLpoint3 D_0c0d43e8[5];      /* where the customer gets on */
extern NLpoint3 D_0c0d44b4[5];      /* the same, for each car */
extern int *D_0c0d44f0[];           /* walking motion, first kind is 23 */
extern int CourseMode;
extern int MiniGame_No;
extern int D_0c1ebf30;
extern int D_0c1ec4a8;
extern int D_0c177208;              /* car */
extern int D_0c2ab7d4;              /* way of getting on */
extern int D_0c0d4580[];
extern int D_0c0d4588[];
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
extern int mot_0ca80184[];
extern int mot_0ca8bcbc[];
extern int mot_0ca977f4[];
extern int mot_0caa143c[];
extern int mot_0caab084[];
extern int mot_0cab6bbc[];
extern int mot_0cac26f4[];
extern int mot_0cad674c[];
extern int mot_0cadacf4[];
extern int mot_0cadb018[];
extern int mot_0cadb33c[];
extern int mot_0cadb660[];
extern int mot_0cadbca8[];
extern int mot_0caebf38[];
extern int mot_0caec580[];
extern int mot_0caf04f8[];
extern int mot_0caf081c[];
extern int mot_0caf4794[];
extern int mot_0caf4ab8[];
extern int mot_0cb32654[];
extern int mot_0cb38c78[];

#define COUNT(a) (sizeof(a) / sizeof(a[0]))

int nlRand(void);
int extRand(void);
int IsBoyFriend(int chara, int a);
void FcvStoreBuffer(int *motion, float t, void *buf);
void psgAllocIpBuff(tagPASSENGER *p);
void nlPushMatrix(float *m);
void nlPopMatrix(int n);
void nlTranslate(float x, float y, float z);
void nlTranslateV(NLpoint3 *v);
void nlGetTranslate(NLpoint3 *v);
void nlScaleVector(NLpoint3 *out, NLpoint3 *in, float s);
void nlSubVector3op(NLpoint3 *out, NLpoint3 *a, NLpoint3 *b);
void nlUnitVector(NLpoint3 *v);
float nlInnerProduct(NLpoint3 *a, NLpoint3 *b);
float nlLength(NLpoint3 *a, NLpoint3 *b);
GROUND *GetCollisionFirst(NLpoint3 *pos, NLpoint3 *vec, float r);
void Chat_DontPass(tagPASSENGER *p);
void Chat_DamnIt(tagPASSENGER *p);
void Chat_Geton(tagPASSENGER *p);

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
            && (TaxiDriver.hold || p->f140 < 0)) {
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
        FcvStoreBuffer(p->f034, p->f038, p->fcv);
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
        if (D_0c1ebf30 != 2 || (D_0c1ebf30 == 2 && D_0c1ec4a8 == 1))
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
