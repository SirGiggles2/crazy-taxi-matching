/* @unit 0C030640-0C03076C +res00 -macsave=1 -round=zero +r01 +abs=_D_0c127140=0C127140,_D_0c12775c=0C12775C */
/* Crazy Taxi 2 US 0C030640-0C03076C: a street object breaks to the side it was hit from
 * Same C as ct1-us/src/ct1_0c037e98.c except for the few numbers that differ here.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

/* names the other files of this repo use for these */
#define setObjPieceExec FUN_0c0300d8
#define nlScaleVector FUN_0c073c40
#define nlInnerProduct FUN_0c073b40
#define setObjHitBreakSide FUN_0c030634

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

void setObjHitBreakSide(SETOBJ *p)
{
    VEC v, side;
    EVENT *e;
    SETOBJ *q;

    if (nlLength(&p->spd, &p->old) > 2.0f) {
        if ((e = set_event(sizeof(EVENT), setObjPieceExec)) != 0) {
            q = &e->obj;
            *q = *p;
            nlScaleVector(&v, &q->hit, 12.0f);
            nlAddVector(&q->pos, &v);
            q->dirp = &q->dir;
            q->model = &D_0c127140[23];
            q->colli = *D_0c12775c[23];
            SetColliObj(q, 21);
            nlSubVector3op(&v, &p->spd, &p->old);
            nlOuterProduct(&p->hit, &p->dir, &side);
            if (nlInnerProduct(&v, &side) > 0.0f) {
                p->model = &D_0c127140[24];
                p->colli = *D_0c12775c[24];
            } else {
                p->model = &D_0c127140[25];
                p->colli = *D_0c12775c[25];
            }
        }
        p->old = p->spd;
    }
}
