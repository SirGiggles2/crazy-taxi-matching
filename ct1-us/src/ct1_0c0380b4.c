/* @unit 0C0380B4-0C038260 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0380B4-0C038260: a street object bursts into eight pieces
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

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

extern MODEL D_0c0ec998[];
extern int *D_0c0ecf8c[];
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
extern PIECE D_0c0ed3fc[];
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
                nlTranslateV(&D_0c0ed3fc[i].pos);
                if (i > 3) {
                    nlRotateAZ(0xE0B7);
                    nlRotateAY(D_0c0ed3fc[i].ang);
                    GetRotVec(&q->dir);
                }
                nlGetTranslate(&q->pos);
                q->model = &D_0c0ec998[27];
                q->colli = *D_0c0ecf8c[27];
                q->spd.x += nlRandom() - 0.5f;
                q->spd.y += nlRandom() - 0.5f;
                q->spd.z += nlRandom() - 0.5f;
                SetColliObj(q, 16);
                if (nlRand() < 0x6000) SetEffect(q, &q->spd, 2);
            }
        }
        nlPopMatrix(2);
        KillColliObj(p);
        p->i68 = -2;
    }
}
