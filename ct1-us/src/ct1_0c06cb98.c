/* Partial, not a build unit yet: 0C06CB98-0C06D4AC, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Crazy Taxi 1 US 0C06CB98-0C06D4AC: customers (tagPASSENGER): the event of a customer (Psg_Execute) and the choice of the frame state.
 * psgSetCurrent, GetPsgPos and psgFrame are exact. Psg_Execute is not: 61 lines differ. Two places in case 2 are open (13 and 14 kept in
 * r4 and r5 in front of both arms; D_0c1ec4f4 read again in the late branch). The other lines are r1 to r3 turned; r8 to r14 and the stack are right.
 * The file cannot link alone: psgSetState, psgCallEnter and psgEnterState3 must be DEFINED in front of it (263 when only declared, 61 with
 * stand-in bodies), so it waits for 0C06A3D4-0C06CB98 in one file. One `if` per test of substate, and the test of TaxiDriver.mode in an
 * `if` of its own, are needed: SHC counts only the first operand of an && chain when it hands out r8 to r14. */

typedef struct tagNLpoint3 { float x, y, z; } NLpoint3;
typedef struct { int x, y, z; } ANGLE;

typedef struct {                    /* 0xCC, one pose */
    NLpoint3 pos[5];
    ANGLE ang[12];                  /* 0x3c */
} tagFCVIPBUFFER;

typedef struct { int no; float time; } TRACK;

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
    void *f144;                     /* 0x144 */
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

typedef struct {
    char pad000[0x20];
    int hit;                        /* 0x020, bits: what the car ran into */
} CAR;

typedef struct {
    char pad000[0x10];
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
} DRIVER;

typedef struct {
    char pad00[0x3c];
    int state;                      /* 0x3c */
    int substate;                   /* 0x40 */
} BOYFRIEND;

typedef struct { float f0; int i4, i8, ic, i10, i14, i18; } SWING;
typedef struct { char pad00[33]; char f21; char pad22[14]; } PAD;

extern CAR D_0c176e4c[];             /* Car_Data */
extern DRIVER TaxiDriver;
extern int D_0c2aa4a8;              /* TaxiDriver.mode */
extern int D_0c2aaa28;              /* TaxiDriver: requests */
extern PAD D_0c1ebf6c[];
extern SWING D_0c2ab710[7];
extern int D_0c2ab7dc[];
extern tagPASSENGER *D_0c2ab7f8;    /* the customer of now */
extern BOYFRIEND *D_0c177254[5];
extern unsigned char RideonCamFlag; /* one bit per customer: the camera has shown him getting on */
extern int D_0c2a6e00[];
extern int D_0c0e37dc;
extern int D_0c1775e0;              /* camera mode */
extern int D_0c2a2b10;
extern float D_0c13dbdc, D_0c13dbe0, D_0c13dbe4, D_0c13dbe8;    /* stand-wait distances, far to near */
extern int CourseMode;
extern int MiniGame_No;
extern int D_0c1ebf54;
extern int D_0c1ec4b4;              /* time left */
extern int D_0c1ec4ec;              /* time left of the customer */
extern int D_0c1ec4f4;

int IsBoyFriend(int kind, int n);
void nlProjectScreen3D(NLpoint3 *pos, NLpoint3 *out);
void Start_Proposal(int no, int a, NLpoint3 pos);
void camRestore(void);
void camPlayScript(tagPASSENGER *p, int no);
void Drv_StartAction(int no, tagPASSENGER *p, int b);
void SetLandmark(int m);
void Start_Party_Remain_Voice(void);
void Start_Remain_Icon_Flash(void);
void Chat_Crush(tagPASSENGER *p, int n);
float drvAccelDot(void);
void psgTimeDispInit(tagPASSENGER *p);
void psgTimeDispExec(tagPASSENGER *p);
void psgFreeIpBuff(tagPASSENGER *p);
void Psg_SetPosPtr(tagPASSENGER *p, NLpoint3 *pos);
void psgRoadCheck(tagPASSENGER *p);
void psgSetState(tagPASSENGER *p, int state, void *a, int b);
void psgCallEnter(tagPASSENGER *p, int state, int arg);
void psgEnterState3(tagPASSENGER *p, int arg);
void psgFrameState0(tagPASSENGER *p);
void psgFrameState1(tagPASSENGER *p);
void psgFrameState2(tagPASSENGER *p);
void psgFrameState3(tagPASSENGER *p);
void psgFrameState4(tagPASSENGER *p);
void psgFrameState5(tagPASSENGER *p);
void psgFrameState6(tagPASSENGER *p);
void psgSetCurrent(tagPASSENGER *p);
void psgFrame(tagPASSENGER *p);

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
            p->f144 = task;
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
                    psgSetState(p, 1, &e->stop->pos, 0);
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
                    Drv_StartAction(2, p, 0);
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
            D_0c2ab710[(char)p->rideon].f0 = 0.0f;
            D_0c2ab710[(char)p->rideon].i4 = 0;
            D_0c2ab710[(char)p->rideon].i8 = D_0c2ab710[(char)p->rideon].ic = D_0c2ab710[(char)p->rideon].i10 = 0;
            D_0c2ab710[(char)p->rideon].i14 = D_0c2ab710[(char)p->rideon].i18 = 0;
            psgSetState(p, 3, D_0c2ab7dc, 0);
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
            psgSetState(p, 5, D_0c2ab7dc, 0);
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
            psgSetState(p, 4, &e->goal->pos, 0);
            Drv_StartAction(4, p, 0);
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
