/* @unit 0C0301C0-0C030538 @data 0C0A404C-0C0A4058 +res00 -macsave=1 -round=zero +r01 +abs=_D_0c127140=0C127140,_D_0c12775c=0C12775C,_D_0c1277d0=0C1277D0 */
/* Crazy Taxi 2 US 0C0301C0-0C030538: a street object that is hit splits in two or breaks into pieces
 * Same C as ct1-us/src/ct1_0c037a18.c except for the few numbers that differ here.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

/* names the other files of this repo use for these */
#define nlScaleVector FUN_0c073c40
#define setObjPieceExecSleep FUN_0c03010e
#define nlPushUnitMatrix FUN_0c073360
#define nlTranslateV FUN_0c073a60
#define setObjPieceExec FUN_0c0300d8
#define nlGetTranslate FUN_0c072600
#define setObjHitSplitSleep FUN_0c0301b4
#define setObjHitBreakSet FUN_0c0302a2
#define setObjHitBreakCount FUN_0c0303d0

typedef struct { float x, y, z; } VEC;
typedef struct {
    VEC pos;                        /* 00 */
    VEC spd;                        /* 0C */
    int i18[2];
    int parts;                      /* 20: 0 = does not break */
    int i24;
    VEC *dirp;                      /* 28 */
    int i2c;
    VEC dir;                        /* 30 */
    VEC hit;                        /* 3C */
    int i48[3];
    void *model;                    /* 54 */
    VEC old;                        /* 58: spd before */
    int colli;                      /* 64 */
    int state;                      /* 68 */
    int kind;                       /* 6C */
} SETOBJ;
typedef struct { int head[5]; SETOBJ obj; } EVENT;
typedef struct { int i[9]; } MODEL;
typedef struct { VEC pos; int ay; } PIECE;
typedef struct { int no; } COL;

extern MODEL D_0c127140[];
extern COL *D_0c12775c[];
extern PIECE D_0c1277d0[][8];       /* where the pieces of each kind start */
float nlLength(VEC *a, VEC *b);
void nlScaleVector(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
void nlPushUnitMatrix(void);
void nlPushMatrix(int a);
void nlGetPushedMatrix(int a);
void nlPopMatrix(int n);
void nlTranslateV(VEC *v);
void nlRotateAY(int a);
void nlGetTranslate(VEC *v);
void MultiRot4Vec(VEC *v);
void GetRotVec(VEC *v);
EVENT *set_event(int size, void (*func)(EVENT *));
void setObjPieceExec(EVENT *e);
void setObjPieceExecSleep(EVENT *e);
void SetColliObj(SETOBJ *p, int kind);
void KillColliObj(SETOBJ *p);

void setObjHitSplitSleep(SETOBJ *p)
{
    EVENT *e;
    SETOBJ *q;
    VEC v;
    int i;

    if (nlLength(&p->spd, &p->old) > 2.0f) {
        p->old = p->spd;
        for (i = 0; i < 2; i++) {
            if ((e = set_event(sizeof(EVENT), setObjPieceExecSleep)) != 0) {
                q = &e->obj;
                *q = *p;
                if (i != 0) nlScaleVector(&q->dir, &q->dir, -1.0f);
                nlScaleVector(&v, &q->dir, 1.8f);
                nlAddVector(&q->pos, &v);
                q->dirp = &q->dir;
                q->model = &D_0c127140[22];
                q->colli = D_0c12775c[22][p->kind].no;
                SetColliObj(q, 21);
            }
        }
        KillColliObj(p);
        p->state = -2;
    } else {
        p->old = p->spd;
    }
}

void setObjHitBreakSet(SETOBJ *p)
{
    EVENT *e;
    SETOBJ *q;
    int i, n;

    if (p->parts == 0) return;
    if (p->kind < 3) n = 3;
    else n = 8;
    nlPushUnitMatrix();
    nlTranslateV(&p->pos);
    MultiRot4Vec(&p->dir);
    nlPushMatrix(0);
    for (i = 0; i < n; i++) {
        if ((e = set_event(sizeof(EVENT), setObjPieceExec)) != 0) {
            q = &e->obj;
            *q = *p;
            nlGetPushedMatrix(0);
            nlTranslateV(&D_0c1277d0[p->kind][i].pos);
            nlRotateAY(D_0c1277d0[p->kind][i].ay);
            nlGetTranslate(&q->pos);
            GetRotVec(&q->dir);
            q->model = &D_0c127140[0];
            q->colli = D_0c12775c[0]->no;
            SetColliObj(q, 21);
        }
    }
    nlPopMatrix(2);
    KillColliObj(p);
    p->state = -2;
}

void setObjHitBreakCount(SETOBJ *p)
{
    EVENT *e;
    SETOBJ *q;
    int i;

    if (p->parts != 0) {
        int num[3] = { 4, 6, 8 };     /* pieces of each kind */

        nlPushUnitMatrix();
        nlTranslateV(&p->pos);
        MultiRot4Vec(&p->dir);
        nlPushMatrix(0);
        for (i = 0; i < num[p->kind]; i++) {
            if ((e = set_event(sizeof(EVENT), setObjPieceExec)) != 0) {
                q = &e->obj;
                *q = *p;
                nlGetPushedMatrix(0);
                nlTranslateV(&D_0c1277d0[p->kind][i].pos);
                nlGetTranslate(&q->pos);
                q->model = &D_0c127140[13];
                q->colli = D_0c12775c[13]->no;
                SetColliObj(q, 21);
            }
        }
        nlPopMatrix(2);
        KillColliObj(p);
        p->state = -2;
    }
}
