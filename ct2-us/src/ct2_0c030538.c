/* @unit 0C030538-0C030640 +res00 -macsave=1 -round=zero +r01 +abs=_D_0c127140=0C127140,_D_0c12775c=0C12775C */
/* Crazy Taxi 2 US 0C030538-0C030640: a street object sheds a part when hit
 * Same C as ct1-us/src/ct1_0c037d90.c except for the few numbers that differ here.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

/* names the other files of this repo use for these */
#define setObjPieceExec FUN_0c0300d8
#define nlScaleVector FUN_0c073c40
#define setObjHitShed FUN_0c03052c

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

extern MODEL D_0c127140[];
extern int *D_0c12775c[];
float nlLength(VEC *a, VEC *b);
void nlScaleVector(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
float nlInnerProduct(VEC *a, VEC *b);
EVENT *set_event(int size, void (*func)(EVENT *));
void setObjPieceExec(EVENT *e);
void SetColliObj(SETOBJ *p, int kind);

void setObjHitShed(SETOBJ *p)
{
    VEC v;
    EVENT *e;
    SETOBJ *q;

    if (nlLength(&p->spd, &p->old) > 2.0f || p->hit.y < 0.7f) {
        p->old = p->spd;
        if ((e = set_event(sizeof(EVENT), setObjPieceExec)) != 0) {
            q = &e->obj;
            *q = *p;
            nlScaleVector(&v, &q->hit, -8.0f);
            nlAddVector(&q->pos, &v);
            q->dirp = &q->dir;
            q->model = &D_0c127140[2];
            q->colli = *D_0c12775c[2];
            SetColliObj(q, 21);
            nlScaleVector(&v, &p->hit, 11.0f);
            nlAddVector(&p->pos, &v);
            p->model = &D_0c127140[7];
            p->colli = *D_0c12775c[7];
        }
    } else {
        p->old = p->spd;
    }
}
