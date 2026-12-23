/* Partial, not a build unit yet: 0C06BAD8-0C06CB98, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Customers (tagPASSENGER): the entries of states 4 (getting off), 5 (Chat_Iraira) and 6 (Chat_DamnIt).
 * States 5 and 6 are exact. State 4 has the right size; 62 instructions differ, in three places:
 *   1. r9 and r10 are swapped (D_0c1ebf30 and D_0c0d1ec8);
 *   2. r8 holds &bagL1, Sega keeps &bagL2 there;
 *   3. r2 and r3 are swapped in the two runSpeed sums.
 * The three functions share their pools, so none can be linked before state 4 is exact. The extra literals in state 5's
 * first pool (psgenter56.c took them for removed code) are the ones of the end of state 4. */

typedef struct tagNLpoint3 { float x, y, z; } NLpoint3;

typedef struct tagPASSENGER {
    int chara;              /* 0x000 */
    NLpoint3 pos;           /* 0x004 */
    int f010;               /* 0x010 */
    NLpoint3 dir;           /* 0x014 */
    int state;              /* 0x020 */
    int substate;           /* 0x024 */
    int f028;               /* 0x028 */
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
    unsigned int b9 : 2;    /* picks the set of motions in state 4 */
    unsigned int b11 : 1;
    unsigned int b12 : 2;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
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
} CAR;

extern CAR D_0c176e4c[];            /* Car_Data */
extern NLpoint3 D_0c2aa678;         /* TaxiDriver + 0x1e0 */
extern struct { int mode; } TaxiDriver;
extern int CourseMode;
extern int MiniGame_No;
extern int D_0c1ebf30;
extern int D_0c177208;
extern int D_0c13dbec;
extern int *D_0c2ab7e0[2];          /* body motion: getting off, then standing */
extern int *D_0c2ab7e8[2];          /* part tracks of both */
extern int *D_0c2ab7f0[2];
extern int *D_0c0d44f0[];           /* walking motion, first kind is 23 */
extern int D_0c0d1ec8[];
extern int D_0c0d4580[];
extern int D_0c0d4588[];
extern int D_0c0d4720[];
extern int D_0c0d4738[];
extern int D_0c0d4750[];
extern int D_0c0d4798[];
extern int D_0c0d47b0[];
extern int D_0c0d47c8[];
extern int D_0c0d47e0[];
extern int D_0c0d47f8[];
extern int D_0c0d4808[];
extern int D_0c0d4820[];
extern int D_0c0d4838[];
extern int D_0c0d4850[];
extern int D_0c0d4868[];
extern int D_0c0d4880[];
extern int D_0c0d4898[];
extern int D_0c0d48b0[];
extern int D_0c0d48c8[];
extern int D_0c0d48e0[];
extern int mot_0c91d170[];
extern int mot_0c91e924[];
extern int mot_0c91fd28[];
extern int mot_0c92fc64[];
extern int mot_0c9323f8[];
extern int mot_0c934ccc[];
extern int mot_0c937750[];
extern int mot_0c93a1a4[];
extern int mot_0c93cd68[];
extern int mot_0c945094[];
extern int mot_0c94aa20[];
extern int mot_0c94c2d4[];
extern int mot_0c94db88[];
extern int mot_0c94f70c[];
extern int mot_0c951290[];
extern int mot_0c952ff4[];
extern int mot_0c956fcc[];
extern int mot_0c95a230[];
extern int mot_0c95d7c4[];
extern int mot_0c960308[];
extern int mot_0c962f0c[];
extern int mot_0c9659c0[];
extern int mot_0c9684a4[];
extern int mot_0c96b138[];
extern int mot_0c96de8c[];
extern int mot_0c9702c0[];
extern int mot_0c97fcd8[];
extern int mot_0c9812bc[];
extern int mot_0c9828a0[];
extern int mot_0c9840f4[];
extern int mot_0c985948[];
extern int mot_0c98757c[];
extern int mot_0c9891b0[];
extern int mot_0c98b054[];
extern int mot_0c98cef8[];
extern int mot_0c98e9ac[];
extern int mot_0c990460[];
extern int mot_0c992634[];
extern int mot_0c9944d8[];
extern int mot_0c99697c[];
extern int mot_0c998e20[];
extern int mot_0c99ad04[];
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
extern int mot_0c9bbd68[];
extern int mot_0c9be3cc[];
extern int mot_0c9c0a30[];
extern int mot_0c9c20a4[];
extern int mot_0c9c6c40[];
extern int mot_0c9c8c54[];
extern int mot_0c9ef530[];
extern int mot_0c9f2090[];
extern int mot_0c9f33e4[];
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

unsigned int extRand(void);
int nlRand(void);
int rinRand(void);
int psgPickExitSide(tagPASSENGER *p);
void FcvStoreBuffer(void *motion, float t, void *buf);
void Psg_SetMoveSpeed(tagPASSENGER *p, float speed);
void nlSubVector3op(NLpoint3 *out, NLpoint3 *a, NLpoint3 *b);
void nlUnitVector(NLpoint3 *v);
float nlInnerProduct(NLpoint3 *a, NLpoint3 *b);
float nlLength(NLpoint3 *a, NLpoint3 *b);
void Chat_Getoff(tagPASSENGER *p);
void Chat_Iraira(tagPASSENGER *p, int a, int b);
void Chat_DamnIt(tagPASSENGER *p);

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
    int *okL1[3] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int *okL2[3] = { D_0c0d4738, D_0c0d1ec8, D_0c0d1ec8 };
    int *okR0[3] = { mot_0c9f33e4, mot_0c9a0194, mot_0c9c8c54 };
    int *okR1[3] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int *okR2[3] = { D_0c0d4750, D_0c0d1ec8, D_0c0d1ec8 };
    int *bagL0[2] = { mot_0c9a9d40, mot_0c9adec8 };
    int *bagL1[2] = { D_0c0d4798, D_0c0d47c8 };
    int *bagL2[2] = { D_0c0d1ec8, D_0c0d1ec8 };
    int *bagR0[2] = { mot_0c9abe04, mot_0c9af81c };
    int *bagR1[2] = { D_0c0d1ec8, D_0c0d47e0 };
    int *bagR2[2] = { D_0c0d47b0, D_0c0d1ec8 };
    int *badL0[4] = { mot_0c99cc18, mot_0c9b6078, mot_0c9a5d30, mot_0c9a7d18 };
    int *badL1[4] = { D_0c0d1ec8, D_0c0d4808, D_0c0d4808, D_0c0d4820 };
    int *badL2[4] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int *badR0[4] = { mot_0c99dbbc, mot_0c9b700c, mot_0c9a6d24, mot_0c9a8d2c };
    int *badR1[4] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int *badR2[4] = { D_0c0d1ec8, D_0c0d4808, D_0c0d4808, D_0c0d4820 };
    int *goodL0[9] = { mot_0c97fcd8, mot_0c9828a0, mot_0c985948, mot_0c9891b0, mot_0c98cef8, mot_0c990460, mot_0c998e20, mot_0c9c0a30, mot_0c9bbd68 };
    int *goodL1[9] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d4868, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int *goodL2[9] = { D_0c0d4838, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d4880, D_0c0d4898, D_0c0d48c8, D_0c0d1ec8, D_0c0d1ec8 };
    int *goodR0[9] = { mot_0c9812bc, mot_0c9840f4, mot_0c98757c, mot_0c98b054, mot_0c98e9ac, mot_0c992634, mot_0c99ad04, mot_0c9c20a4, mot_0c9be3cc };
    int *goodR1[9] = { D_0c0d4850, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d4868, D_0c0d48b0, D_0c0d48e0, D_0c0d1ec8, D_0c0d1ec8 };
    int *goodR2[9] = { D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d4880, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8, D_0c0d1ec8 };
    int nOk = 3;
    int nGood = 9;
    float rate[3] = { 185.0f, 115.0f, 105.0f };
    int rnd, mode, n;
    NLpoint3 v;                     /* not used, but Sega's stack frame has room for it below rate[] */

    switch (arg) {
    case 0:
        D_0c13dbec = 0;
        if (CourseMode == 2 && MiniGame_No == 14) {
            n = p->rideon;
            if (n == 0 || n == 1 || n == 3 || n == 5)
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
                    mode = TaxiDriver.mode;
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
                p->runSpeed += (float)*mot_0c9c0a30;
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
        FcvStoreBuffer(mot_0c9ef530, 0.0f, p->fcv);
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
    int *part1[3] = { D_0c0d4580, D_0c0d4580, D_0c0d4580 };
    int *part2[3] = { D_0c0d4588, D_0c0d4588, D_0c0d4588 };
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
        i = extRand() % 3;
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
        i = extRand() % 3;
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
