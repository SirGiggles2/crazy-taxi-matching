/* @unit 0C03076C-0C03085C +res00 -macsave=1 -round=zero +r01 +abs=_D_0c127164=0C127164,_D_0c127760=0C127760 */
/* Crazy Taxi 2 US 0C03076C-0C03085C: a street object breaks off its base
 * Same C as ct1-us/src/ct1_0c037fc4.c except for the few numbers that differ here.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

/* names the other files of this repo use for these */
#define setObjPieceExec FUN_0c0300d8
#define nlScaleVector FUN_0c073c40
#define setObjHitBreakOff FUN_0c030760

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

void setObjHitBreakOff(SETOBJ *p)
{
    EVENT *e;
    VEC v, side;
    SETOBJ *q;

    if (nlLength(&p->spd, &p->old) > 2.0f) {
        if ((e = set_event(sizeof(EVENT), setObjPieceExec)) != 0) {
            q = &e->obj;
            *q = *p;
            nlScaleVector(&v, &q->hit, 8.0f);
            nlAddVector(&q->pos, &v);
            q->dirp = &q->dir;
            q->model = &D_0c127164[25];
            q->colli = *D_0c127760[25];
            SetColliObj(q, 21);
            nlScaleVector(&v, &q->hit, -8.0f);
            nlAddVector(&p->pos, &v);
            p->model = &D_0c127164[26];
            p->colli = *D_0c127760[26];
        }
        p->old = p->spd;
    }
}
