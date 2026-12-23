/* @unit 0C036A40-0C036ED0 +r01 -round=zero -extra=a=400 -macsave=1 */
/* Crazy Taxi 1 US 0C036A40-0C036ED0: sparks */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC pos; VEC n; float y; int hit; } COL;

typedef struct {                /* one spark */
    VEC pos;                    /* 00 */
    VEC vel;                    /* 0C */
    int cnt;                    /* 18: frames left, -1 when free */
} SPARK;

typedef struct {                /* one line to draw */
    int next;                   /* 00: 0 ends the list */
    int color;                  /* 04 */
    VEC p[2];                   /* 08 */
} LINE;

extern LINE D_0c271fa0[91];
extern SPARK D_0c272b00[90];
extern int D_0c2734d8;                          /* how many */
extern int D_0c2734dc;                          /* the oldest */
extern int D_0c2734e0;                          /* the next free one */
extern int D_0c2734e4;                          /* 0 or 1, every other frame */
extern int D_0c2734e8;                          /* skip drawing once */
extern int D_0c0ec918[];                        /* colour for each frame left */

COL *GetCollisionFirst(VEC *pos, VEC *vel, float r);
void nlLineBlendFunc(int src, int dst);
void nlLineSetThickness(float w);
void nlLineSetDiv(float n);
void nlMultiLineTrnsl(LINE *line);
void nlCalcPoint(VEC *in, VEC *out);
void nlPushUnitMatrix(void);
void nlMultiViewMatrix(void);
void nlPopMatrix(int n);
void nlAddVector(VEC *a, VEC *b);
float nlInnerProduct(VEC *a, VEC *b);
void nlScaleVector(VEC *out, VEC *in, float s);
float nlScalor(VEC *v);
float nlRandom(void);

void InitSpark(void)
{
    int i;

    for (i = 0; i < 90; i++) {
        D_0c272b00[i].cnt = -1;
    }
    D_0c2734d8 = D_0c2734dc = D_0c2734e0 = D_0c2734e4 = D_0c2734e8 = 0;
    nlLineBlendFunc(1, 4);
    nlLineSetThickness(2.0f);
    nlLineSetDiv(128.0f);
}

void ExecSpark(void)
{
    VEC v;
    int i, n;
    SPARK *s;
    COL *col;

    if (D_0c2734d8 < 1) {
        return;
    }
    nlPushUnitMatrix();
    nlMultiViewMatrix();
    for (n = D_0c2734d8, i = D_0c2734dc, s = &D_0c272b00[D_0c2734dc]; n != 0; n--) {
        if (--s->cnt < 0) {
            D_0c2734d8--;
            if (++D_0c2734dc >= 90) {
                D_0c2734dc = 0;
            }
            goto next;
        }
        col = GetCollisionFirst(&s->pos, &s->vel, 0.0f);
        if (col->hit == -1) {
            nlAddVector(&s->pos, &s->vel);
        } else {
            nlScaleVector(&v, &s->vel, col->y);
            nlAddVector(&s->pos, &v);
            nlScaleVector(&v, &col->n, -(nlInnerProduct(&s->vel, &col->n) * 1.8f));
            nlAddVector(&s->vel, &v);
        }
        nlCalcPoint(&s->pos, &D_0c271fa0[i].p[D_0c2734e4]);
        s->vel.y -= 0.1366666f;
        nlScaleVector(&s->vel, &s->vel, 0.95f);
        D_0c271fa0[i].color = D_0c0ec918[s->cnt];
next:
        if (++i >= 90) {
            i = 0;
            s = D_0c272b00;
        } else {
            s++;
        }
    }
    nlPopMatrix(1);
    if (D_0c2734d8 > 0) {
        if (D_0c2734e8 == 0) {
            nlLineBlendFunc(1, 4);
            nlLineSetThickness(2.0f);
            nlLineSetDiv(128.0f);
            if (D_0c2734d8 == 90) {
                D_0c271fa0[90].next = 0;
                nlMultiLineTrnsl(D_0c271fa0);
            } else {
                D_0c271fa0[D_0c2734e0].next = 0;
                if (D_0c2734dc > D_0c2734e0) {
                    D_0c271fa0[90].next = 0;
                    nlMultiLineTrnsl(D_0c271fa0);
                }
                nlMultiLineTrnsl(&D_0c271fa0[D_0c2734dc]);
            }
        }
    } else {
        D_0c2734d8 = D_0c2734dc = D_0c2734e0 = 0;
    }
    D_0c2734e4 ^= 1;
    D_0c2734e8 = 0;
}

void SetSpark(VEC *pos, VEC *vel, int n)
{
    VEC v;
    register int room, i;
    float speed;

    room = 90 - D_0c2734d8;
    speed = nlScalor(vel) * 0.5f;
    if (speed < 0.2f) {
        return;
    }
    if (n > room) {
        n = (n + 1) >> 1;
        if (n > room) {
            D_0c2734d8 = 90;
            D_0c2734dc += n - room;
            if (D_0c2734dc >= 90) {
                D_0c2734dc -= 90;
            }
        } else {
            D_0c2734d8 += n;
        }
    } else {
        D_0c2734d8 += n;
    }
    nlPushUnitMatrix();
    nlMultiViewMatrix();
    for (i = n; i != 0; i--) {
        D_0c272b00[D_0c2734e0].pos = *pos;
        D_0c272b00[D_0c2734e0].vel.x = vel->x + (nlRandom() + -0.5f) * speed;
        D_0c272b00[D_0c2734e0].vel.y = vel->y + (nlRandom() + -0.5f) * speed;
        D_0c272b00[D_0c2734e0].vel.z = vel->z + (nlRandom() + -0.5f) * speed;
        D_0c272b00[D_0c2734e0].cnt = 30;
        nlCalcPoint(pos, &v);
        D_0c271fa0[D_0c2734e0].next = 1;
        D_0c271fa0[D_0c2734e0].p[0] = D_0c271fa0[D_0c2734e0].p[1] = v;
        if (++D_0c2734e0 >= 90) {
            D_0c2734e0 = 0;
        }
    }
    nlPopMatrix(1);
}

void ResetSpark(void)
{
    D_0c2734e8 = 1;
}
