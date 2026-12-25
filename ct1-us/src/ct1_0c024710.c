/* @unit 0C024710-0C026768 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C024710-0C026768: the customers: where they wait, how they get in and out, the arrow and the
 * brake sign, and the tables of stops for every game mode. One source file.
 * The area tests (0C025B54-0C025FD4) started from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;

typedef struct {                    /* the middle of an area to stop in, 24 bytes */
    int no;
    VEC pos;
    int seg;                        /* nearest part of the course */
    float r;
} STOPPOS;

typedef struct {                    /* a waiting place, 40 bytes */
    int state;                      /* 0 free, 1 used, 3 the taxi is here, 4 and 5 riding, 6 done, -1 closed */
    int kind;                       /* what customer */
    VEC pos;
    int seg;
    char to[4];                     /* areas the customer may want to go to, -1 none */
    float dist[3];                  /* how far that is */
} STOP;

typedef struct {                    /* the taxi, only what is used here */
    char p0[0x54];
    int i54, i58, i5c;
    int seg;                        /* 60 */
    int area;
    char p68[16];
    VEC pos;                        /* 78 */
    short s84, ang;
    char p88[0xd4];
    float speed;                    /* 15C */
    char p160[0x38];
    short handle;                   /* 198 */
} CAR;

typedef struct {
    unsigned int b0 : 9, fare : 2, b11 : 4, in : 1, b16 : 1, b17 : 1, b18 : 1, b19 : 5, go : 1, gone : 1, b26 : 6;
} KFLAG;

typedef struct {                    /* a customer, 584 bytes */
    int i0[5];
    STOP *stop;                     /* 14 */
    CAR *car;
    int kind;                       /* 1C the figure starts here */
    int i20[7];
    int act, act2;                  /* 3C */
    int i44[70];
    int i15c, i160;
    KFLAG f;                        /* 164 */
    int i168[2];
    int i170;
    int step;                       /* 174 */
    float f178, f17c;
    short s180, ang;
    int i184;
    VEC pos;                        /* 188 */
    float mood;                     /* 194 1 is best */
    STOPPOS *dest;                  /* 198 */
    int destNo;
    int area[42];                   /* 1A0 the ring on the ground */
} KYAKU;

typedef struct { int i0[6]; float y; } COLLI;
typedef struct { int num; VEC *pts; } GRIDAREA;

extern int CourseMode, MiniGame_No;
extern int D_0c29f7ec, D_0c1775ac, D_0c1775b0, D_0c1775e0, D_0c1ec50c, D_0c1ec4a8, D_0c1ebf30, D_0c1ec4b4, D_0c177208, D_0c1ec4ec,
    D_0c1ebf54, D_0c177250;
extern VEC *D_0c29f7e8, D_0c130084[10];
extern short D_0c2ab7dc;
extern struct { unsigned int h : 6, b1 : 1, l : 25; } D_0c2aa674;          /* the byte at 0C2AA677 */
extern float D_0c1775a4;
extern int *D_0c0ec7c4[];   /* number of areas */
extern GRIDAREA **D_0c0ec764[];   /* the areas */
extern STOPPOS D_0c177270[34];   /* 0 is the area "none" */
extern VEC D_0c08a484;   /* 0, 0, 0 */
extern char RideonCamFlag;
extern CAR D_0c176e4c[];
extern STOP D_0c0d9e08[], D_0c0dc478[], D_0c0de408[], D_0c0e0a78[], D_0c0e30e8[], D_0c0e3110[], D_0c0e3138[], D_0c0e3160[],
    D_0c0e3188[], D_0c0e3318[], D_0c0e3390[], D_0c0e34d0[], D_0c0e35e8[], D_0c0e3610[], D_0c0e3638[], D_0c0e3750[], D_0c0e3778[];
extern int D_0c17720c;
extern int D_0c17726c;
extern unsigned char D_0c17675f;
extern float D_0c1775a0;
extern int D_0c1775a8;
extern short D_0c1775b4;
extern int D_0c1775b8;
extern short D_0c1775da;
extern int D_0c1ebf64;
extern int D_0c2a2b10, D_0c2a5014;
extern int D_0c0e37dc, D_0c0e37e0;
extern VEC D_0c0e37a0[5];   /* colours of the arrow, near to far */
extern short D_0c0e37e4;
extern int D_0c0e37e8, D_0c0e37ec;
extern int D_0c46bab8;
extern char D_0c08a1a8[];
extern int D_0c08a118[], D_0c2a6df4, D_0c2a6df8;
extern KYAKU *D_0c177254[];

float _builtin_fabsf(float x);
int abs(int x);
int rinRandGetSeed(void);
int Get_Bowling_Gate(void);
int GS_GuestOut(KYAKU *k);
void TOANG2(float x, float z, short *ang);
void HomingAngle1(float f, short to, short *ang);
float nlLength(VEC *a, VEC *b);
void Psg_Execute(KYAKU *k, float dist);
COLLI *GetCollision2D(VEC *pos, float r);
void MakeKyakuTakeArea(int *area, VEC *pos, float r, int no);
void PutKyakuStopArea(int no, float dist, int n);
void getReplayPassenger(int kind, int i, int fare, int seed, VEC *pos);
void navi_GetRouteDataB(VEC *pos, int side);
void SetLandmarkDist(float d);
void kyakuTaskPut(short ang, float dist, int no);
void Drv_StartAction(int a, int b, int c);
int kyakuStopAllowed(KYAKU *k, int no);
int kyakuStopAreaVisible(KYAKU *k);
int kyakuMiniGameAreaOk(KYAKU *k);
int kyakuInDestArea(KYAKU *k);
int kyakuInDestArea2(KYAKU *k);
int IsBoyFriend(int kind, int young);
void Set_StandWaitDist(int mode);
void nlAddVector(VEC *a, VEC *b);
void getNearLineIndex(int n, VEC *pts, int num, int *seg, VEC *pos);
float navi_GetRouteTbl(VEC *from, VEC *to, int side);
void kyakuResetDropCount(void);
void SetLandmark(int n);
void PutLandmark(int no);
void SetKyakuCount(int no);
void Sound_Request(int voice, int n);
void nlLocate(int x, int y);
void nlPrintColor(int color);
void nlPrintf(char *s, ...);
float nlRoundUp(float f);
float nlFraction(float f);
float nlFastSin(int ang);
void nlObjPutSetFadeColor(float r, float g, float b);
int ExecArrow(float dist, int no);
void nlPushMatrix(void *m);
void nlPopMatrix(int n);
void nlTranslate(float x, float y, float z);
void nlRotateAY(int ang);
void nlScale(float x, float y, float z);
void nlSetScaleFactor(float s);
void nlObjPutSetLightDirectionV(VEC *v);
void nlObjPutTrnsl(float alpha, int *obj);
void nlObjPut(int *obj);
void Put_Stop_and_Brake(int on, int kind);
void ResetFadeColor(void);
void ResetLight(void);
void GetStopPosCenter(int no, VEC *out, float *r);
KYAKU *set_event(int size, void (*func)(KYAKU *k));
void Psg_Init(int *psg, int kind, int area);
void Psg_SetPosPtrSet(int *psg, VEC *pos);
void kyakuTaskExec(KYAKU *k);
void kyakuTaskStart(STOP *p, CAR *car, int no);
int CheckNumRideon(void);
int CheckKyakuArea(VEC *pos, int no);

void kyakuResetDropCount(void)
{
    D_0c177250 = 0;
}

void kyakuTaskStart(STOP *p, CAR *car, int no)
{
    VEC unused;                     /* in the original too: 12 bytes of stack */
    KYAKU *k;
    int n;

    k = set_event(584, kyakuTaskExec);
    if (k) {
        k->step = 0;
        k->stop = p;
        k->car = car;
        n = D_0c17726c / 600 % 3;
        k->destNo = n;
        k->dest = &D_0c177270[p->to[n] + 1];
        Psg_Init(&k->kind, D_0c08a118[k->stop->kind], k->dest->no);
        Psg_SetPosPtrSet(&k->kind, &k->stop->pos);
        k->f178 = 0.7f;
        k->f17c = 35.0f;
        k->s180 = 0;
        k->mood = (k->stop->dist[n] + -2000.0f) * 5.88235271e-05f;
        if (k->mood > 1.0f) k->mood = 1.0f;
        if (k->mood < 0.0f) k->mood = 0.0f;
    }
    if (CourseMode == 2) {
        if (MiniGame_No == 8 && no < 5) D_0c177254[no] = k;
        if (MiniGame_No == 8) {
            k->mood = 1.0f;
        } else if (MiniGame_No == 12 || MiniGame_No == 10) {
            k->mood = 0.0f;
        }
        if (MiniGame_No == 11 || MiniGame_No == 8) {
            k->i170 = k->stop->to[0];
        } else {
            k->i170 = 0;
        }
    } else {
        k->i170 = 0;
    }
}

void kyakuTaskExec(KYAKU *k)
{
    VEC b, a;
    int way, d, e, n;
    float dist, reach;
    COLLI *c;
    short ang;

    a = k->car->pos;
    a.y = 0.0f;
    if (k->step <= 1 && k->stop->state != 4) {
        b = k->stop->pos;
        b.y = 0.0f;
    }
    if (k->stop->state == 4 || k->stop->state == 5) {
        if (CourseMode == 1) {
            navi_GetRouteYa(&b);
            way = 3;
        } else if (CourseMode == 2 && MiniGame_No == 6) {
            if (k->car->seg + 60 > D_0c29f7ec) b = *(VEC *)((char *)D_0c29f7e8 + D_0c29f7ec * 12 - 12);
            else b = D_0c29f7e8[(k->car->seg + 60) % D_0c29f7ec];
            way = 0;
            TOANG2(-b.x + a.x, b.z - a.z, &ang);
            b = k->dest->pos;
            b.y = 0.0f;
        } else if (CourseMode == 2 && MiniGame_No == 13) {
            if (k->car->pos.y >= 140.0f) b = *(D_0c29f7e8 + D_0c29f7ec - 1);
            else if (k->car->pos.y < 140.0f && k->car->pos.y > 70.0f && k->car->pos.x < -750.0f) b = D_0c29f7e8[200];
            else if (k->car->pos.y < 70.0f && k->car->pos.y > 0.0f && k->car->pos.z < -500.0f) b = D_0c29f7e8[100];
            else if (k->car->pos.y >= 70.0f) b = D_0c29f7e8[172];
            /* always true; the test is needed for the exact registers */
            else if (70.0f > k->car->pos.y || 1) b = D_0c29f7e8[70];
            way = 0;
            TOANG2(-b.x + a.x, b.z - a.z, &ang);
            b = k->dest->pos;
            b.y = 0.0f;
        } else if (CourseMode == 0) {
            d = k->dest->seg - k->car->seg;
            if (d > D_0c29f7ec / 2) d -= D_0c29f7ec;
            else if (d < -(D_0c29f7ec / 2)) d += D_0c29f7ec;
            way = 0;
            if ((k->dest->no == 1 || k->dest->no == 2) && k->car->area == 1) way = 1;
            if (k->car->area == 17) {
                if (k->dest->no == 25) {
                    way = 2;
                } else if (k->dest->no > 25) {
                    way = 3;
                    b.x = -9372.0f;
                    b.y = -650.0f;
                    b.z = -11589.0f;
                }
            }
            if (k->car->area == 4 && k->dest->no >= 4) {
                way = 3;
                b.x = 6849.0f;
                b.y = -1199.0f;
                b.z = 12186.0f;
            }
            if (k->car->seg >= 130 && k->car->seg <= 140) {
                if (k->dest->no >= 15) {
                    way = 3;
                    b.x = 12122.0f;
                    b.y = -1149.0f;
                    b.z = 718.0f;
                }
            }
            if (way == 0) {
                if (abs(d) >= 10) way = 1;
                else way = 2;
            }
        } else {
            way = 2;
        }
        switch (way) {
        case 1:
            if (d > 0) b = D_0c29f7e8[(k->car->seg + 3) % D_0c29f7ec];
            else if (k->car->seg >= 3) b = D_0c29f7e8[k->car->seg - 3];
            else b = D_0c29f7e8[k->car->seg + D_0c29f7ec - 3];
            TOANG2(-b.x + a.x, b.z - a.z, &ang);
            b = k->dest->pos;
            b.y = 0.0f;
            break;
        case 2:
            if (CourseMode == 2 && MiniGame_No == 3) b = D_0c130084[Get_Bowling_Gate()];
            else b = k->dest->pos;
            b.y = 0.0f;
            TOANG2(-b.x + a.x, b.z - a.z, &ang);
            break;
        case 3:
            TOANG2(-b.x + a.x, b.z - a.z, &ang);
            b = k->dest->pos;
            b.y = 0.0f;
            break;
        }
    }
    HomingAngle1(0.08f, ang, &k->ang);
    dist = nlLength(&b, &a);
    D_0c2ab7dc = ang;
    if (k->stop->state != -1) Psg_Execute(k, dist);
    reach = 59.9999962f;          /* size of the ring */
    switch (k->step) {
    case 0:
        k->pos = k->stop->pos;
        c = GetCollision2D(&k->pos, 20.0f);
        k->pos.y = c->y;
        if (CourseMode == 2) {
            if (MiniGame_No == 8) k->mood = 1.0f;
            else if (MiniGame_No == 12) k->mood = 0.0f;
        }
        dist = k->mood;
        MakeKyakuTakeArea(k->area, &k->pos, -(k->mood * reach) + 100.0f, (int)(dist * 4.0f));
        k->step++;
        break;
    case 1:
        if (k->stop->state != 4 && k->stop->state != 5) {
            if (dist > D_0c1775a4) {
                k->stop->state = 0;
                nlCloseEvent(k);
                break;
            }
            if (dist < 500.0f && k->dest->no != -1) {
                if (dist < -(k->mood * reach) + 130.0f && _builtin_fabsf(k->car->speed) <= 0.15f
                    && _builtin_fabsf(k->stop->pos.y - k->car->pos.y) < 50.0f && kyakuMiniGameAreaOk(k)) {
                    k->stop->state = 3;
                }
            }
            if ((D_0c1775e0 == 0 || D_0c1775e0 == 1 || D_0c1775e0 == 9 || D_0c1775e0 == 10) && k->dest->no != -1 && kyakuStopAreaVisible(k)
                && dist < 450.0f) {
                nlMultiLineUseViewMatrixTrnsl(k->area);
            }
        } else if (k->stop->state == 4) {
            GS_GuestIn(k);
            k->stop->state = 5;
            SetLandmarkDist(dist - k->dest->r);
            if (CourseMode == 1) {
                if (k->dest->no == 26) navi_GetRouteDataB(&k->dest->pos, 1);
                else navi_GetRouteDataB(&k->dest->pos, -1);
            }
            if (!(CourseMode == 2 && (MiniGame_No == 10 || MiniGame_No == 11 || MiniGame_No == 14)) && !(CourseMode == 0 && MiniGame_No == 15)) {
                InitArrow(&k->dest->pos);
            }
        }
        if (k->act == 2) {
            if (k->f.go && !k->f.gone) {
                k->pos = k->dest->pos;
                c = GetCollision2D(&k->pos, 0.0f);
                k->pos.y = c->y;
                if (!(CourseMode == 2 && MiniGame_No == 11) && !(CourseMode == 2 && MiniGame_No == 8)) k->car->i54 = 1;
                k->car->i58 = 1;
                D_0c1775ac = 0;
                k->f.gone = 1;
                getReplayGetOffNo(k->dest->no);
            }
        }
        if (k->act == 2) {
            if (D_0c1775b0 && k->act2 >= 2) kyakuTaskPut(k->ang, dist, 0);
            if (k->f.gone && k->f.b17) {
                k->step++;
                k->f.go = 0;
                k->f.gone = 0;
            }
        }
        if (CourseMode == 2 && MiniGame_No == 8 && !IsBoyFriend(k->kind, 0) && k->f.b18) k->step = 6;
        break;
    case 2:
        if (kyakuInDestArea(k)) {
            k->f.in = 1;
            if (dist < k->dest->r && _builtin_fabsf(k->car->speed) <= 0.15f && abs(k->car->handle) < 16 && D_0c1ec50c != 2) {
                k->car->i58 = 0;
                k->car->i54 = 0;
                D_0c1ec4a8 = 2;
                if (D_0c1ebf30 == 2) {
                    if (D_0c1ec4b4 <= 0) k->f.fare = 2;
                    else k->f.fare = 0;
                } else {
                    k->f.fare = 2 - GS_GuestOut(k);
                }
                if (D_0c177208 < 4) Sound_Request(681, 0);
                else Sound_Request(0x308a9, 0);
                k->step = 4;
                D_0c1775ac = 0;
                if (CourseMode != 2) {
                    End_OverArea();
                    End_ReverseDriving();
                }
                SetKousyaCount(k->dest->no);
                getReplayPassenger(k->kind, k->i15c, k->f.fare, rinRandGetSeed(), &k->dest->pos);
                break;
            }
            if (D_0c1775b0) kyakuTaskPut(k->ang, dist, 1);
        } else {
            if (D_0c1775b0) kyakuTaskPut(k->ang, dist, 0);
            k->f.in = 0;
            if (dist > k->dest->r + 120.0f) {
                if (D_0c1ec4ec <= 0) {
                    k->car->i58 = 2;
                    k->step = 3;
                    break;
                }
            }
        }
        if (D_0c1775e0 == 0 || D_0c1775e0 == 1) {
            if (dist < 2000.0f) {
                nlPushMatrix(0);
                if (kyakuStopAllowed(k, k->dest->no)) PutKyakuStopArea(k->dest->no, dist, 5);
                nlPopMatrix(1);
            }
            if (D_0c1ebf54 == 1) {
                if (dist > k->dest->r) {
                    if ((k->car->speed >= 0.0f && ((short)(k->car->ang - k->ang) < -20480 || (short)(k->car->ang - k->ang) > 20480))
                        || (k->car->speed < 0.0f && (short)(k->car->ang - k->ang) > -12288 && (short)(k->car->ang - k->ang) < 12288)) {
                        D_0c1775ac++;
                        n = D_0c1775ac;
                        if (n >= 150 && (n == 150 || (n - 149) % 360 == 0)) {
                            d = k->dest->seg - k->car->seg;
                            if (d > D_0c29f7ec / 2) d = D_0c29f7ec - d;
                            else if (d < -(D_0c29f7ec / 2)) d += D_0c29f7ec;
                            e = k->dest->seg - k->stop->seg;
                            if (e > D_0c29f7ec / 2) e = D_0c29f7ec - e;
                            else if (e < -(D_0c29f7ec / 2)) e += D_0c29f7ec;
                            if (CourseMode != 2) {
                                if ((d >= 0 && e >= 0) || (d <= 0 && e <= 0)) Start_ReverseDriving();
                                else Start_OverArea();
                            }
                        }
                    } else {
                        D_0c1775ac = 0;
                        if (CourseMode != 2) {
                            End_OverArea();
                            End_ReverseDriving();
                        }
                    }
                    SetLandmarkDist(dist - k->dest->r);
                } else {
                    D_0c1775ac = 0;
                    if (CourseMode != 2) {
                        End_OverArea();
                        End_ReverseDriving();
                    }
                }
            }
        }
        break;
    case 3:
        if (kyakuInDestArea2(k)) {
            way = D_0c1775b0;
            if (way) kyakuTaskPut(k->ang, dist, 1);
        }
        if (k->f.b18) {
            GS_GuestEject(k);
            k->step = 6;
            k->stop->state = 6;
            k->car->i58 = 0;
            D_0c1ec4a8 = 1;
            D_0c1775ac = 0;
            if (CourseMode != 2) {
                End_OverArea();
                End_ReverseDriving();
            }
        }
        break;
    case 4:
        if (k->act == 4 && k->f.go && !k->f.gone) {
            k->car->i54 = 1;
            k->stop->state = 6;
            D_0c1ec4a8 = 1;
            k->step++;
            k->f.gone = 1;
            D_0c177250++;
        }
        break;
    case 5:
        if (k->act == 4 && k->f.b18) k->step++;
        break;
    case 6:
        k->stop->state = -1;
        nlCloseEvent(k);
        D_0c2aa674.b1 = 0;
        Drv_StartAction(0, 0, 0);
        break;
    }
}

void kyakuInitStops(void)
{
    STOPPOS *s;
    STOP *p;
    int mini, order;
    int i, j, n, d;
    float f;
    VEC v;

    s = D_0c177270;
    for (i = -1; i < D_0c0ec7c4[D_0c1ebf30][MiniGame_No]; s++, i++) {
        s->no = i;
        if (i != -1) {
            GetStopPosCenter(s->no, &s->pos, &s->r);
            getNearLineIndex(0, D_0c29f7e8, D_0c29f7ec, &s->seg, &s->pos);
        } else {
            s->pos = D_0c08a484;
            s->r = 0.0f;
            s->seg = 0;
        }
    }
    mini = MiniGame_No;
    order = D_0c17720c;
    switch (CourseMode) {
    case 0:
        if (mini == 15) {
            p = D_0c0e3750;
            n = 1;
        } else if (order == 1) {
            p = D_0c0dc478;
            n = 202;
        } else {
            p = D_0c0d9e08;
            n = 246;
        }
        break;
    case 1:
        if (order == 1) {
            p = D_0c0e0a78;
            n = 246;
        } else {
            p = D_0c0de408;
            n = 246;
        }
        break;
    case 2:
        switch (mini) {
        case 12:
            p = D_0c0e35e8;
            n = 1;
            break;
        case 7:
        case 11:
            if (mini == 11) {
                p = D_0c0e34d0;
                n = 7;
            } else {
                p = D_0c0e3160;
                n = 1;
            }
            break;
        case 9:
            p = D_0c0e3318;
            n = 3;
            break;
        case 6:
            p = D_0c0e3138;
            n = 1;
            break;
        case 10:
            p = D_0c0e3390;
            n = 8;
            break;
        case 5:
            p = D_0c0e3110;
            n = 1;
            break;
        case 3:
            p = D_0c0e3778;
            n = 1;
            break;
        case 8:
            p = D_0c0e3188;
            n = 10;
            break;
        case 14:
            p = D_0c0e3638;
            n = 7;
            break;
        case 13:
            p = D_0c0e3610;
            n = 1;
            break;
        case 4:
            p = D_0c0e30e8;
            n = 1;
            break;
        default:
            p = D_0c0dc478;
            n = 246;
            break;
        }
        break;
    }
    for (i = 0; i < n; p++, i++) {
        if (p->kind != -1) {
            p->state = 0;
            if (CourseMode == 1) {
                getNearLineIndex(0, D_0c29f7e8, D_0c29f7ec, &p->seg, &p->pos);
                for (j = 0; j < 3; j++) {
                    if (p->to[j] != -1) {
                        if (p->to[j] == 26) {
                            f = navi_GetRouteTbl(&p->pos, &D_0c177270[p->to[j] + 1].pos, 1);
                        } else {
                            f = navi_GetRouteTbl(&p->pos, &D_0c177270[p->to[j] + 1].pos, -1);
                        }
                        p->dist[j] = f;
                    } else {
                        p->dist[j] = 0.0f;
                    }
                }
            } else {
                getNearLineIndex(0, D_0c29f7e8, D_0c29f7ec, &p->seg, &p->pos);
                for (j = 0; j < 3; j++) {
                    if (p->to[j] != -1) {
                        d = D_0c177270[p->to[j] + 1].seg - p->seg;
                        if (d > D_0c29f7ec / 2) {
                            d -= D_0c29f7ec;
                        } else if (d < -(D_0c29f7ec / 2)) {
                            d += D_0c29f7ec;
                        }
                        f = (float)abs(d) * 300.0f;
                        v = D_0c29f7e8[D_0c177270[p->to[j] + 1].seg];
                        f += nlLength(&v, &D_0c177270[p->to[j] + 1].pos);
                        v = D_0c29f7e8[p->seg];
                        f += nlLength(&v, &p->pos);
                        p->dist[j] = f;
                    } else {
                        p->dist[j] = 0.0f;
                    }
                }
            }
        } else {
            p->state = -1;
        }
    }
}

void GetStopPosCenter(int no, VEC *out, float *r)
{
    int i, n;
    VEC *q;
    VEC v;
    float f, d, max;

    n = D_0c0ec764[D_0c1ebf30][MiniGame_No][no].num;
    q = D_0c0ec764[D_0c1ebf30][MiniGame_No][no].pts;
    v = D_0c08a484;
    for (i = 0; i < n; i++, q++) nlAddVector(&v, q);
    f = 1.0f / n;
    max = 0.0f;
    out->x = v.x *= f;
    out->y = v.y *= f;
    out->z = v.z *= f;
    q = D_0c0ec764[D_0c1ebf30][MiniGame_No][no].pts;
    for (i = 0; i < n; i++) {
        d = nlLength(out, q);
        if (d > max) {
            max = d;
        }
        q += 1;
    }
    *r = max * 1.2f;
}

int kyakuStopAllowed(KYAKU *k, int no)
{
    return (CourseMode == 2 && (MiniGame_No == 11 || MiniGame_No == 10) && D_0c2a6df4 == no)
        || (CourseMode == 2 && MiniGame_No == 14 && D_0c2a6df4 == no && CheckNumRideon() == D_0c2a6df8)
        || (CourseMode == 0 && MiniGame_No == 15 && D_0c2a6df4 == 7)
        || (!(CourseMode == 2 && (MiniGame_No == 11 || MiniGame_No == 10 || MiniGame_No == 14)) && !(CourseMode == 0 && MiniGame_No == 15));
}

int kyakuStopAreaVisible(KYAKU *k)
{
    return (CourseMode == 2 && (MiniGame_No == 10 || MiniGame_No == 14))
        || (CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(k->stop->kind, 1))
        || (!(CourseMode == 2 && (MiniGame_No == 10 || MiniGame_No == 14 || MiniGame_No == 8)) && D_0c1775a8 != 1);
}

int kyakuMiniGameAreaOk(KYAKU *k)
{
    return !(CourseMode == 2 && (MiniGame_No == 10 || MiniGame_No == 8))
        || (D_0c1ec4a8 == 1 && CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(k->stop->kind, 1))
        || (D_0c1ec4a8 != 1 && CourseMode == 2 && MiniGame_No == 10)
        || (D_0c1ec4a8 == 1 && CourseMode == 2 && MiniGame_No == 10 && 0.15f > _builtin_fabsf(D_0c176e4c[0].speed) && 16.0f > _builtin_fabsf((float)D_0c176e4c[0].handle) && CheckKyakuArea(&D_0c176e4c[0].pos, D_0c2a6df4));
}

int kyakuInDestArea(KYAKU *k)
{
    return (((CourseMode == 2 && MiniGame_No == 11 && D_0c2a6df4 == k->dest->no)
          || (CourseMode == 2 && MiniGame_No == 14 && D_0c2a6df4 == k->dest->no && CheckNumRideon() == D_0c2a6df8)
          || (!(CourseMode == 2 && (MiniGame_No == 11 || MiniGame_No == 10 || MiniGame_No == 14 || MiniGame_No == 13)) && !(CourseMode == 0 && MiniGame_No == 15)))
         && CheckKyakuArea(&k->car->pos, k->dest->no))
        || (CourseMode == 0 && MiniGame_No == 15 && D_0c2a6df4 == 7 && CheckKyakuArea(&k->car->pos, 7))
        || (CourseMode == 2 && MiniGame_No == 10 && CheckKyakuArea(&k->car->pos, D_0c2a6df4))
        || (CourseMode == 2 && MiniGame_No == 13 && k->car->pos.y > 130.0f);
}

int kyakuInDestArea2(KYAKU *k)
{
    return (((CourseMode == 2 && MiniGame_No == 11 && D_0c2a6df4 == k->dest->no)
          || (CourseMode == 2 && MiniGame_No == 14 && D_0c2a6df4 == k->dest->no && CheckNumRideon() == D_0c2a6df8)
          || (!(CourseMode == 2 && (MiniGame_No == 11 || MiniGame_No == 10 || MiniGame_No == 14)) && !(CourseMode == 0 && MiniGame_No == 15)))
         && CheckKyakuArea(&k->car->pos, k->dest->no))
        || (CourseMode == 2 && MiniGame_No == 10 && CheckKyakuArea(&k->car->pos, D_0c2a6df4))
        || (CourseMode == 0 && MiniGame_No == 15 && CheckKyakuArea(&k->car->pos, 7));
}

int IsBoyFriend(int kind, int young)
{
    int base = 0;

    if (young) base = -23;
    return kind == base + 26 || kind == base + 33 || kind == base + 32 || kind == base + 52 || kind == base + 38;
}

void init_KyakuMain(void)
{
    Set_StandWaitDist(CourseMode);
    kyakuInitStops();
    D_0c1775a8 = 0;
    D_0c1775b4 = 0;
    D_0c1775b8 = 0;
    D_0c1775b0 = (CourseMode != 2 || (MiniGame_No != 11 && MiniGame_No != 10 && MiniGame_No != 4 && MiniGame_No != 14 && MiniGame_No != 12))
        && (CourseMode != 0 || MiniGame_No != 15) && D_0c2a5014 == 0;
    kyakuResetDropCount();
    D_0c17726c = 0;
    SetLandmark(3);
    RideonCamFlag = 0;
    if (CourseMode == 1) {
        D_0c1775a0 = 700.0f;
        D_0c1775a4 = 750.0f;
    } else {
        D_0c1775a0 = 1100.0f;
        D_0c1775a4 = 1200.0f;
    }
}

void exec_KyakuMain(void)
{
    CAR *car;
    STOP *p;
    int i, n, d;
    VEC a, b;
    float dist;

    switch (CourseMode) {
    case 0:
        if (MiniGame_No == 15) {
            p = D_0c0e3750;
            n = 1;
        } else {
            switch (D_0c17720c) {
            case 1:
                p = D_0c0dc478;
                n = 202;
                break;
            default:
                p = D_0c0d9e08;
                n = 246;
                break;
            }
        }
        break;
    case 1:
        switch (D_0c17720c) {
        case 1:
            p = D_0c0e0a78;
            n = 246;
            break;
        default:
            p = D_0c0de408;
            n = 246;
            break;
        }
        break;
    case 2:
        switch (MiniGame_No) {
        case 12:
            p = D_0c0e35e8;
            n = 1;
            break;
        case 7:
        case 11:
            if (MiniGame_No == 11) {
                p = D_0c0e34d0;
                n = 7;
            } else {
                p = D_0c0e3160;
                n = 1;
            }
            break;
        case 9:
            p = D_0c0e3318;
            n = 3;
            break;
        case 6:
            p = D_0c0e3138;
            n = 1;
            break;
        case 10:
            p = D_0c0e3390;
            n = 8;
            break;
        case 5:
            p = D_0c0e3110;
            n = 1;
            break;
        case 3:
            p = D_0c0e3778;
            n = 1;
            break;
        case 8:
            p = D_0c0e3188;
            n = 10;
            break;
        case 14:
            p = D_0c0e3638;
            n = 7;
            break;
        case 13:
            p = D_0c0e3610;
            n = 1;
            break;
        case 4:
            p = D_0c0e30e8;
            n = 1;
            break;
        default:
            p = D_0c0dc478;
            n = 246;
            break;
        }
        break;
    }
    car = D_0c176e4c;
    for (i = 0; i < n; i++, p++) {
        switch (p->state) {
        case -1:
            break;
        case 0:
            if (CourseMode != 1) {
                d = car->seg - p->seg;
                if (d > D_0c29f7ec / 2) {
                    d -= D_0c29f7ec;
                } else if (d < -(D_0c29f7ec / 2)) {
                    d += D_0c29f7ec;
                }
            } else {
                d = i & 1;
                if ((d && (D_0c1775b8 & 1)) || (!d && !(D_0c1775b8 & 1))) break;
                d = 4;
            }
            if (d >= 8) break;
            a = p->pos;
            b = car->pos;
            a.y = b.y = 0.0f;
            dist = nlLength(&a, &b);
            if ((CourseMode == 2 && MiniGame_No == 8 && dist < 1500.0f)
                || (((CourseMode == 2 && MiniGame_No != 8) || CourseMode != 2) && dist < D_0c1775a0)) {
                p->state = 1;
                kyakuTaskStart(p, car, i);
            }
            break;
        case 1:
            break;
        case 3:
            if ((CourseMode == 2 && (MiniGame_No == 10 || MiniGame_No == 11 || MiniGame_No == 14) && D_0c1ec50c != 2)
                || (CourseMode == 2 && MiniGame_No != 10 && MiniGame_No != 11 && MiniGame_No != 14 && D_0c1775a8 == 0 && D_0c1ec50c != 2)
                || (CourseMode != 2 && D_0c1775a8 == 0 && D_0c1ec50c != 2)) {
                p->state = 4;
                car->i54 = 0;
                Sound_Request(681, 0);
                D_0c1775a8 = 1;
                SetKyakuCount(i);
            } else {
                p->state = 1;
            }
            break;
        case 4:
        case 5:
            if (D_0c17675f == 1) {
                nlLocate(2, 1);
                nlPrintColor(0xffffff00);
                nlPrintf(D_0c08a1a8, i);
                nlPrintColor(-1);
            }
            break;
        case 6:
            D_0c1775a8 = 0;
            p->state = 7;
            break;
        case 7:
            break;
        }
    }
    D_0c17726c++;
    D_0c1775b8++;
    PutLandmark(D_0c0e37dc);
    D_0c0e37e0++;
}

void kyakuTaskPut(short ang, float dist, int no)
{
    VEC c, a;
    int solid, n;
    float f, t, s;

    if (D_0c2a2b10 == 1) return;
    if (D_0c1ebf54 == 0 && D_0c1775e0 != 0) return;
    if (D_0c0e37e8 != no) {
        D_0c0e37ec = 0;
        D_0c0e37e4 = 0;
    }
    D_0c0e37e8 = no;
    if (dist >= 1800.0f) {
        c = D_0c0e37a0[4];
        s = 1.0f;
    } else {
        f = (dist + -200.0f) / 1600.0f * 4.0f;
        if (f < 0.0f) {
            f = 0.0f;
            a = D_0c0e37a0[0];
        } else {
            a = D_0c0e37a0[(char)(int)nlRoundUp(f)];
        }
        t = nlFraction(f);
        c = D_0c0e37a0[(char)f];
        c.x += (a.x - c.x) * t;
        c.y += (a.y - c.y) * t;
        c.z += (a.z - c.z) * t;
        D_0c0e37e4 += (int)(1800.0f - dist) + 288;
        s = nlFastSin((unsigned short)D_0c0e37e4) * 0.27f + 1.2f;
    }
    nlObjPutSetFadeColor(c.x, c.y, c.z);
    solid = ExecArrow(dist, no);
    if (no == 0) {
        nlPushMatrix(0);
        nlTranslate(0.0f, 0.2f, -0.7f);
        if (0) nlPushMatrix(0);     /* no code, but it starts a new block as the original does */
        n = -(unsigned short)D_0c1775da;
        n += (unsigned short)ang;
        n += -0x8000;
        nlRotateAY(n);
        c.x = -0.15f;
        c.y = -0.4f;
        c.z = 0.5f;
        nlObjPutSetLightDirectionV(&c);
        nlScale(s, s, s);
        nlSetScaleFactor(s);
        if (solid) {
            nlObjPutTrnsl(0.5f, (int *)&D_0c46bab8);
        } else {
            nlObjPut((int *)&D_0c46bab8);
        }
        nlPopMatrix(1);
    } else {
        n = D_0c0e37ec;
        if ((n & 31) < 27) {
            if ((n & 127) < 63) Put_Stop_and_Brake(0, D_0c1ebf64);
            else Put_Stop_and_Brake(1, D_0c1ebf64);
        }
        D_0c0e37ec++;
    }
    ResetFadeColor();
    ResetLight();
}
