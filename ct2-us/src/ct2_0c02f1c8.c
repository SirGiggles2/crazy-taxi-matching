/* @unit 0C02F1C8-0C02F6F4 +res00 */
/* Crazy Taxi 2 US 0C02F1C8-0C02F6F4: sparks (names from Crazy Taxi 1) */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC pos; VEC n; float y; int hit; } COL;

typedef struct {                /* one spark */
    VEC pos;                    /* 00 */
    VEC vel;                    /* 0C */
    int cnt;                    /* 18: frames left, -1 when free */
    int turn;                   /* 1C: moves in frames of this kind only */
    int p20;
} SPARK;

typedef struct {                /* one line to draw */
    int next;                   /* 00: 0 ends the list */
    int color;                  /* 04 */
    VEC p[2];                   /* 08 */
} LINE;

extern LINE D_0c275940[91];
extern SPARK D_0c2764a0[90];
extern int D_0c277148;                          /* how many */
extern int D_0c27714c;                          /* the oldest */
extern int D_0c277150;                          /* the next free one */
extern int D_0c277154;                          /* 0 or 1, every other frame */
extern int D_0c277158;                          /* skip drawing once */
extern int D_0c27715c;                          /* 0 or 1, every other spark */
extern int D_0c1270c4[];                        /* colour for each frame left */

void nlLineBlendFunc(int src, int dst);
void FUN_0c078890(float w);                     /* nlLineSetThickness */
void FUN_0c078880(float n);                     /* nlLineSetDiv */
void FUN_0c078860(LINE *line);                  /* nlMultiLineTrnsl */
void FUN_0c0702f0(void);
void FUN_0c073360(void);                        /* nlPushUnitMatrix */
void FUN_0c072ff0(void);                        /* nlMultiViewMatrix */
COL *FUN_0c0297f4(VEC *pos, VEC *vel, float r); /* GetCollisionFirst */
void FUN_0c073c40(VEC *out, VEC *in, float s);  /* nlScaleVector */
void nlAddVector(VEC *a, VEC *b);
float FUN_0c073b40(VEC *a, VEC *b);             /* nlInnerProduct */
void FUN_0c072230(VEC *in, VEC *out);           /* nlCalcPoint */
float FUN_0c073c60(VEC *v);                     /* nlScalor */
float FUN_0c070e80(void);                       /* nlRandom */
void nlPopMatrix(int n);

/* InitSpark */
void FUN_0c02f1bc(void)
{
    int i;

    for (i = 0; i < 90; i++) {
        D_0c2764a0[i].cnt = -1;
    }
    D_0c277148 = D_0c27714c = D_0c277150 = D_0c277154 = D_0c277158 = 0;
    nlLineBlendFunc(1, 4);
    FUN_0c078890(2.0f);
    FUN_0c078880(128.0f);
    D_0c27715c = 0;
}

/* ExecSpark */
void FUN_0c02f208(void)
{
    VEC v;
    int i, n;
    SPARK *s;
    COL *col;

    FUN_0c0702f0();
    if (D_0c277148 < 1) {
        return;
    }
    FUN_0c073360();
    FUN_0c072ff0();
    for (n = D_0c277148, i = D_0c27714c, s = &D_0c2764a0[D_0c27714c]; n != 0; n--) {
        if (--s->cnt < 0) {
            D_0c277148--;
            if (++D_0c27714c >= 90) {
                D_0c27714c = 0;
            }
            goto next;
        }
        if (s->turn == D_0c277154) {
            col = FUN_0c0297f4(&s->pos, &s->vel, 0.0f);
            if (col->hit == -1) {
                nlAddVector(&s->pos, &s->vel);
            } else {
                FUN_0c073c40(&v, &s->vel, col->y);
                nlAddVector(&s->pos, &v);
                FUN_0c073c40(&v, &col->n, -(FUN_0c073b40(&s->vel, &col->n) * 1.8f));
                nlAddVector(&s->vel, &v);
            }
            FUN_0c072230(&s->pos, &D_0c275940[i].p[D_0c277154]);
            s->vel.y -= 0.1366666f * 2.1f;
            FUN_0c073c40(&s->vel, &s->vel, 0.9025f);
            D_0c275940[i].color = D_0c1270c4[s->cnt];
        } else {
            FUN_0c073c40(&v, &s->vel, 0.5f);
            nlAddVector(&v, &s->pos);
            FUN_0c072230(&v, &D_0c275940[i].p[D_0c277154]);
            D_0c275940[i].color = D_0c1270c4[s->cnt];
        }
next:
        if (++i >= 90) {
            i = 0;
            s = D_0c2764a0;
        } else {
            s++;
        }
    }
    nlPopMatrix(1);
    if (D_0c277148 > 0) {
        if (D_0c277158 == 0) {
            nlLineBlendFunc(1, 4);
            FUN_0c078890(2.0f);
            FUN_0c078880(128.0f);
            if (D_0c277148 == 90) {
                D_0c275940[90].next = 0;
                FUN_0c078860(D_0c275940);
            } else {
                D_0c275940[D_0c277150].next = 0;
                if (D_0c27714c > D_0c277150) {
                    D_0c275940[90].next = 0;
                    FUN_0c078860(D_0c275940);
                }
                FUN_0c078860(&D_0c275940[D_0c27714c]);
            }
        }
    } else {
        D_0c277148 = D_0c27714c = D_0c277150 = 0;
    }
    D_0c277154 ^= 1;
    D_0c277158 = 0;
}

/* SetSpark */
void FUN_0c02f4ca(VEC *pos, VEC *vel, int n)
{
    VEC v;
    register int room, i;
    float speed;

    room = 90 - D_0c277148;
    speed = FUN_0c073c60(vel) * 0.5f;
    if (speed < 0.2f) {
        return;
    }
    if (n > room) {
        n = (n + 1) >> 1;
        if (n > room) {
            D_0c277148 = 90;
            D_0c27714c += n - room;
            if (D_0c27714c >= 90) {
                D_0c27714c -= 90;
            }
        } else {
            D_0c277148 += n;
        }
    } else {
        D_0c277148 += n;
    }
    FUN_0c073360();
    FUN_0c072ff0();
    for (i = n; i != 0; i--) {
        D_0c2764a0[D_0c277150].pos = *pos;
        D_0c2764a0[D_0c277150].vel.x = (vel->x + (FUN_0c070e80() + -0.5f) * speed) * 2.0f;
        D_0c2764a0[D_0c277150].vel.y = (vel->y + (FUN_0c070e80() + -0.5f) * speed) * 2.0f;
        D_0c2764a0[D_0c277150].vel.z = (vel->z + (FUN_0c070e80() + -0.5f) * speed) * 2.0f;
        D_0c2764a0[D_0c277150].cnt = 30;
        D_0c2764a0[D_0c277150].turn = D_0c27715c;
        D_0c27715c ^= 1;
        FUN_0c072230(pos, &v);
        D_0c275940[D_0c277150].next = 1;
        D_0c275940[D_0c277150].p[0] = D_0c275940[D_0c277150].p[1] = v;
        if (++D_0c277150 >= 90) {
            D_0c277150 = 0;
        }
    }
    nlPopMatrix(1);
}

/* ResetSpark */
void FUN_0c02f698(void)
{
    D_0c277158 = 1;
}
