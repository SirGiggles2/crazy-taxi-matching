/* @unit 0C03793C-0C037A18 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C03793C-0C037A18: flying pieces of street objects, and the broken sign board list
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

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

extern int D_0c273500[10];
extern int D_0c273528;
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
        if (p->kind == 5 && nlScalor(&p->v48) < 0.02f) ChangeColliObj(p, 21);
        SetObjFly(p);
    }
}

void ResetSBoardFlag(void)
{
    int i;

    for (i = 9; i >= 0; i--) D_0c273500[i] = 0;
    D_0c273528 = 9;
}

int ReturnBreakSBoardNum(void)
{
    return D_0c273528;
}

int ReturnBreakSBoard(int n)
{
    return D_0c273500[n];
}
