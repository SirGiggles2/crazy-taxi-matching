/* @unit 0C0487FC-0C048984 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0487FC-0C048984: set up the traffic lights at a crossing
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct {
    int head[5];
    int flag;                       /* 14: low 4 bits phase, 0x10 changing, 0x1000 waits for the car */
    int id[12];                     /* 18 */
    int pt[12];                     /* 48 */
    VEC pos;                        /* 78 */
    int time;                       /* 84 */
    int count;                      /* 88 */
} SIGNAL;
typedef struct { VEC *pos; int *num; int i8; } COURSE;

typedef struct { int id[12]; } PATTERN;
extern PATTERN *D_0c0f18c8[];
extern COURSE *D_0c2a4350;
SIGNAL *set_event(int size, void (*func)(SIGNAL *));
void nlAddVector(VEC *a, VEC *b);
void nlScaleVector(VEC *out, VEC *in, float s);
void signalExec(SIGNAL *p);

void signalInit(int course, int kind)
{
    SIGNAL *p;
    int i;
    PATTERN *tbl;

    p = set_event(sizeof(SIGNAL), signalExec);
    if (p == 0) return;
    if (kind & 1) {
        p->flag = 0;
    } else {
        p->flag = 0x1000;
    }
    p->time = 600;
    p->count = p->time;
    tbl = &D_0c0f18c8[course][kind];
    for (i = 0; i < 12; i++) {
        p->id[i] = tbl->id[i];
        if (p->id[i] >= 0) {
            p->pt[i] = *D_0c2a4350[p->id[i]].num - 2;
        } else {
            p->pt[i] = -p->id[i];
            if ((i & 1) == 0) {
                p->id[i] = 288;
            } else {
                p->id[i] = 289;
            }
        }
    }
    p->pos = D_0c2a4350[p->id[0]].pos[p->pt[0]];
    nlAddVector(&p->pos, &D_0c2a4350[p->id[6]].pos[p->pt[6]]);
    nlScaleVector(&p->pos, &p->pos, 0.5f);
}
