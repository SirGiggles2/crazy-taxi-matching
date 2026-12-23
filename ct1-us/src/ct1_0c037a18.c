/* @unit 0C037A18-0C037D90 @data 0C096788-0C096794 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C037A18-0C037D90: a street object that is hit splits in two or breaks into pieces
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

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

extern MODEL D_0c0ec998[];
extern COL *D_0c0ecf8c[];
extern PIECE D_0c0ecffc[][8];       /* where the pieces of each kind start */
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
                q->model = &D_0c0ec998[21];
                q->colli = D_0c0ecf8c[21][p->kind].no;
                SetColliObj(q, 16);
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
            nlTranslateV(&D_0c0ecffc[p->kind][i].pos);
            nlRotateAY(D_0c0ecffc[p->kind][i].ay);
            nlGetTranslate(&q->pos);
            GetRotVec(&q->dir);
            q->model = &D_0c0ec998[0];
            q->colli = D_0c0ecf8c[0]->no;
            SetColliObj(q, 16);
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
                nlTranslateV(&D_0c0ecffc[p->kind][i].pos);
                nlGetTranslate(&q->pos);
                q->model = &D_0c0ec998[13];
                q->colli = D_0c0ecf8c[13]->no;
                SetColliObj(q, 16);
            }
        }
        nlPopMatrix(2);
        KillColliObj(p);
        p->state = -2;
    }
}
