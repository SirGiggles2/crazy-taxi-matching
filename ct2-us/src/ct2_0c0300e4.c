/* @unit 0C0300E4-0C0301C0 +res00 -macsave=1 -round=zero +r01 +abs=_D_0c277170=0C277170,_D_0c277198=0C277198 */
/* Crazy Taxi 2 US 0C0300E4-0C0301C0: flying pieces of street objects, and the broken sign board list
 * Based on ct1-us/src/ct1_0c03793c.c; changed: one collision number and the loop in ResetSBoardFlag.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

/* names the other files of this repo use for these */
#define SetObjFly FUN_0c02f6e8
#define nlScalor FUN_0c073c60
#define setObjPieceExec FUN_0c0300d8
#define setObjPieceExecSleep FUN_0c03010e
#define ReturnBreakSBoardNum FUN_0c03017e

typedef struct { float x, y, z; } VEC;
typedef struct {
    VEC pos;                        /* 00 */
    VEC spd;                        /* 0C */
    float y18;                      /* 18 */
    int i1c[3];
    VEC *dirp;                      /* 28 */
    int i2c;
    VEC dir;                        /* 30 */
    VEC hit;                        /* 3C */
    VEC v48;                        /* 48 */
    void *model;                    /* 54 */
    VEC old;                        /* 58: spd before */
    int colli;                      /* 64 */
    int kind;                       /* 68 */
    int i6c;
} SETOBJ;
typedef struct { int head[5]; SETOBJ obj; } EVENT;

extern int D_0c277170[10];
extern int D_0c277198;
void KillColliObj(SETOBJ *p);
void ChangeColliObj(SETOBJ *p, int kind);
void SetObjFly(SETOBJ *p);
void nlCloseEvent(EVENT *e);
float nlScalor(VEC *v);

void setObjPieceExec(EVENT *e)
{
    SETOBJ *p = &e->obj;

    if (p->y18 > 1800.0f) {
        KillColliObj(p);
        p->kind;
        nlCloseEvent(e);
    } else {
        SetObjFly(p);
    }
}

void setObjPieceExecSleep(EVENT *e)
{
    SETOBJ *p = &e->obj;

    if (p->y18 > 1800.0f) {
        KillColliObj(p);
        nlCloseEvent(e);
    } else {
        if (p->kind == 5 && nlScalor(&p->v48) < 0.02f) ChangeColliObj(p, 26);
        SetObjFly(p);
    }
}

void ResetSBoardFlag(void)
{
    int *p = &D_0c277170[10];

    do *--p = 0; while (p >= D_0c277170 + 1);
    D_0c277198 = 9;
}

int ReturnBreakSBoardNum(void)
{
    return D_0c277198;
}

int ReturnBreakSBoard(int n)
{
    return D_0c277170[n];
}
