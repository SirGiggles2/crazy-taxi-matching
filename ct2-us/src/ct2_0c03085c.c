/* @unit 0C03085C-0C030A08 +res00 -macsave=1 -round=zero +r01 +abs=_D_0c127164=0C127164,_D_0c127760=0C127760,_D_0c127bd0=0C127BD0 */
/* Crazy Taxi 2 US 0C03085C-0C030A08: a street object bursts into eight pieces
 * Same C as ct1-us/src/ct1_0c0380b4.c except for the few numbers that differ here.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

/* names the other files of this repo use for these */
#define nlPushUnitMatrix FUN_0c073360
#define nlTranslateV FUN_0c073a60
#define nlRandom FUN_0c070e80
#define setObjPieceExecSleep FUN_0c03010e
#define nlGetTranslate FUN_0c072600
#define nlRand FUN_0c070e60
#define SetEffect FUN_0c02e42a
#define setObjHitScatter FUN_0c030850

typedef struct { float x, y, z; } VEC;
typedef struct {
    VEC pos;                        /* 00 */
    VEC spd;                        /* 0C */
    int i18[4];
    VEC *dirp;                      /* 28 */
    int i2c;
    VEC dir;                        /* 30 */
    VEC hit;                        /* 3C */
    int i48[3];
    void *model;                    /* 54 */
    VEC old;                        /* 58: spd before */
    int colli;                      /* 64 */
    int i68, i6c;
} SETOBJ;
typedef struct { int head[5]; SETOBJ obj; } EVENT;
typedef struct { int i[9]; } MODEL;

extern MODEL D_0c127164[];
extern int *D_0c127760[];
float nlLength(VEC *a, VEC *b);
void nlScaleVector(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
float nlInnerProduct(VEC *a, VEC *b);
EVENT *set_event(int size, void (*func)(EVENT *));
void setObjPieceExec(EVENT *e);
void SetColliObj(SETOBJ *p, int kind);

typedef struct { VEC pos; int ang; } PIECE;
extern PIECE D_0c127bd0[];
void nlPushUnitMatrix(void);
void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlTranslateV(VEC *v);
void nlGetTranslate(VEC *v);
void nlGetPushedMatrix(int n);
void nlRotateAZ(int a);
void nlRotateAY(int a);
float nlRandom(void);
int nlRand(void);
void MultiRot4Vec(VEC *v);
void GetRotVec(VEC *v);
void setObjPieceExecSleep(EVENT *e);
void SetEffect(SETOBJ *p, VEC *spd, int kind);
void KillColliObj(SETOBJ *p);

void setObjHitScatter(SETOBJ *p)
{
    int i;
    EVENT *e;
    SETOBJ *q;

    if (nlLength(&p->spd, &p->old) > 2.0f) {
        nlPushUnitMatrix();
        nlTranslateV(&p->pos);
        MultiRot4Vec(&p->dir);
        nlPushMatrix(0);
        for (i = 0; i < 8; i++) {
            if ((e = set_event(sizeof(EVENT), setObjPieceExecSleep)) != 0) {
                q = &e->obj;
                *q = *p;
                nlGetPushedMatrix(0);
                nlTranslateV(&D_0c127bd0[i].pos);
                if (i > 3) {
                    nlRotateAZ(0xE0B7);
                    nlRotateAY(D_0c127bd0[i].ang);
                    GetRotVec(&q->dir);
                }
                nlGetTranslate(&q->pos);
                q->model = &D_0c127164[27];
                q->colli = *D_0c127760[27];
                q->spd.x += nlRandom() - 0.5f;
                q->spd.y += nlRandom() - 0.5f;
                q->spd.z += nlRandom() - 0.5f;
                SetColliObj(q, 21);
                if (nlRand() < 0x6000) SetEffect(q, &q->spd, 2);
            }
        }
        nlPopMatrix(2);
        KillColliObj(p);
        p->i68 = -2;
    }
}
