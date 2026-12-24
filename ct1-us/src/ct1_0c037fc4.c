/* @unit 0C037FC4-0C0380B4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C037FC4-0C0380B4: a street object breaks off its base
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
            q->model = &D_0c0ec998[25];
            q->colli = *D_0c0ecf8c[25];
            SetColliObj(q, 16);
            nlScaleVector(&v, &q->hit, -8.0f);
            nlAddVector(&p->pos, &v);
            p->model = &D_0c0ec998[26];
            p->colli = *D_0c0ecf8c[26];
        }
        p->old = p->spd;
    }
}
