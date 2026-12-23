/* Partial, not a build unit yet: 0C06AFFC-0C06BAD8, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Customers (tagPASSENGER): the entry of state 3 (the ride). Its tables are 0C0D4A28-0C0D4B20.
 * The code is there; open is which addresses and numbers live in registers (Sega: &combo in r4, 0x8000 in r6, 0x2000 in r7). */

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
extern int MiniGame_No;
extern int D_0c1ebf30;
extern int D_0c2ab7d8;
extern int D_0c0e37e0;
extern int D_0c0d1ec8[];
extern int D_0c0d1ee0[];
extern int D_0c0d4580[];
extern int D_0c0d4588[];
extern int D_0c0d4590[];
extern int D_0c0d45a0[];
extern int D_0c0d45b0[];
extern int D_0c0d45c0[];
extern int D_0c0d45d0[];
extern int D_0c0d45e0[];
extern int D_0c0d45f0[];
extern int D_0c0d4600[];
extern int D_0c0d4610[];
extern int D_0c0d4620[];
extern int D_0c0d4630[];
extern int D_0c0d4658[];
extern int D_0c0d4670[];
extern int D_0c0d4688[];
extern int D_0c0d46a0[];
extern int D_0c0d46b0[];
extern int D_0c0d46c0[];
extern int D_0c0d46d0[];
extern int D_0c0d46e0[];
extern int D_0c0d46f0[];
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
extern int mot_0c9726f4[];
extern int mot_0c972e68[];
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

#define COUNT(a) (sizeof(a) / sizeof(a[0]))

int extRand(void);
void FcvStoreBuffer(int *motion, float t, void *buf);
void Drv_StartAction(int no, int a, int b);
void Chat_TellDestination(tagPASSENGER *p);
void Chat_Direction(tagPASSENGER *p);
void Chat_Iraira(tagPASSENGER *p, int a, int b);
void psgEnterState3(tagPASSENGER *p, int arg)
{
    int *sit[4] = { mot_0c9726f4, mot_0c91bd48, mot_0c973fb0, mot_0c974724 };
    int *sit1[4] = { D_0c0d4580, D_0c0d1ee0, D_0c0d1ee0, D_0c0d4580 };
    int *sit2[4] = { D_0c0d4580, D_0c0d1ee0, D_0c0d4580, D_0c0d1ee0 };     /* not used */
    int *angry[2] = { mot_0c91e924, mot_0c91fd28 };
    int *late[2] = { mot_0c92160c, mot_0c923610 };
    int *late1[2] = { D_0c0d4580, D_0c0d4670 };
    int *late2[2] = { D_0c0d4588, D_0c0d4688 };
    int *look[1] = { mot_0c91d170 };
    int *look1[1] = { D_0c0d4580 };
    int *look2[1] = { D_0c0d4588 };
    int *nod[1] = { mot_0c91c4bc };
    int *nod1[1] = { D_0c0d4580 };
    int *nod2[1] = { D_0c0d4588 };
    int *shake[4] = { mot_0c92fc64, mot_0c934ccc, mot_0c93a1a4, mot_0c93f94c };     /* not used */
    int *rage[4] = { mot_0c9323f8, mot_0c937750, mot_0c93cd68, mot_0c9424c0 };
    int *scare[5] = { mot_0c8f3a6c, mot_0c8f5680, mot_0c8f7644, mot_0c8f96e8, mot_0c8faeec };
    int *joy[11] = { mot_0c8fc580, mot_0c8fd474, mot_0c9735dc, mot_0c974e98, mot_0c9756dc, mot_0c976110, mot_0c976ba4, mot_0c9777e8, mot_0c97842c, mot_0c979010, mot_0c97ad18 };
    int *combo[4] = { mot_0c97b9cc, mot_0c97dd54, mot_0c97c860, mot_0c8f2698 };
    int *combo1[4] = { D_0c0d46a0, D_0c0d46c0, D_0c0d46e0, D_0c0d4580 };
    int *combo2[4] = { D_0c0d46b0, D_0c0d46d0, D_0c0d46f0, D_0c0d4588 };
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
        ang = *p->f028 - D_0c176e4c[0].dir + 0x1000;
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
        ang = *p->f028 - D_0c176e4c[0].dir + 0x1000;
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
