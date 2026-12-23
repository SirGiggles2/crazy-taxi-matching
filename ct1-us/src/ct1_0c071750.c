/* Partial, not a build unit yet: 0C071750-0C071FA4, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Crazy Taxi 1 US 0C071750-0C071FA4: the three swimmers and the fish under water
 *
 * One Sega file with 0C0714B8-0C071750 (ct1_0c0714b8.c): breathPut and KeepYourBreath reach breathFrameTime and breathResetOne
 * with bsr. Compiled alone those calls become jsr with two more pool words, so breathPut, KeepYourBreath and
 * ShallWeHaveSomeRelaxation do not score 0 here. Behind that file, in one unit, every function is exact and the link is MATCH.
 * To join: append everything below the prototypes to ct1_0c0714b8.c and drop the two prototypes marked below. */

typedef struct { float x, y, z; } VEC;

/* one of the three swimmers */
typedef struct {
    VEC pos;                    /* 00 */
    int angX;                   /* 0C */
    int angY;                   /* 10 */
    int goalY;                  /* 14: angY goes there */
    float speed;                /* 18 */
    float frame;                /* 1C: motion frame */
    int timer;                  /* 20 */
    int state;                  /* 24: 0 rests, 1 turns, 2 dives and comes up */
} BREATH;

/* one fish */
typedef struct {
    VEC pos;                    /* 00 */
    int ang;                    /* 0C */
    int goal;                   /* 10: ang goes there */
    float speed;                /* 14 */
    int *model;                 /* 18: 0 when the slot is free */
    int state;                  /* 1C: 0 slow, 1 fast */
    int timer;                  /* 20 */
} FISH;

typedef struct {
    char pad00[0x78];
    VEC pos;                    /* 78 */
    char pad84[0x9C];
    int air;                    /* 120 */
    char pad124[0x38];
    float speed;                /* 15C */
} CAR;

typedef struct {
    float x, y, z;
    VEC normal;
    float w;
    int attr;                   /* 1C: -1 for no ground */
} GROUND;

extern VEC vecZero;
extern VEC D_0c0d43b4;          /* 0, 0, 1 */
extern VEC D_0c0d43d8;          /* 0, 0, -1 */
extern VEC D_0c0d4f94[3];       /* where the swimmers start */
extern int *D_0c13e200[7];      /* fish models */
extern unsigned int D_0c13e21c; /* fish made so far */
extern CAR D_0c176e4c[];
extern VEC D_0c1775c0;          /* camera */
extern int D_0c1ec050;          /* frame */
extern VEC D_0c2aa690;
extern BREATH D_0c2abba8[3];
extern FISH D_0c2abc20[30];

int CheckClipping(VEC *p, float r);
void nlPushMatrix(int m);
void nlPushUnitMatrix(void);
void nlPopMatrix(int n);
void nlTranslateV(VEC *v);
void nlRotateAY(int a);
void nlRotateAX(int a);
void nlCalcVector(VEC *in, VEC *out);
void nlScaleVector(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
void nlGetAverageVector(VEC *a, VEC *b, float wa, float wb, VEC *out);
void nlProjectScreen3D(VEC *in, VEC *out);
void nlObjPutUseViewMatrix(int *model);
int nlRand(void);
void FcvPlay(int motion, int no, float frame);
short GetAverageAngle(int a, int b, float rate);
void HomingAngle1(float rate, int goal, int *ang);
GROUND *GetCollision2D(VEC *pos, float h);

/* defined in ct1_0c0714b8.c */
float breathFrameTime(float speed);
void breathResetOne(BREATH *p, VEC *pos);

void breathSteer(BREATH *p, VEC *pos)
{
    switch (p->state) {
    case 0:
        if (p->speed < 0.01f) {
            p->speed = 0.01f;
        } else {
            p->speed *= 0.9f;
        }
        p->angX = GetAverageAngle(p->angX, 16, 0.99f);
        p->timer = 240;
        if (D_0c1ec050 % 120 == 0) {
            p->state = nlRand() % 3;
        }
        break;
    case 1:
        if (D_0c1ec050 % 45 == 1) {
            p->goalY = (float)p->angY + (float)(nlRand() % 5 - 1) * 1274.0f;
        }
        p->angY = GetAverageAngle(p->angY, p->goalY, 0.95f);
        p->angX = GetAverageAngle(p->angX, -182, 0.95f);
        p->timer--;
        if (p->speed < 0.1f) {
            p->speed += 0.01f;
        }
        if (p->timer < -240) {
            p->state = 0;
        }
        break;
    case 2:
        if (p->timer >= 0) {
            p->angX = GetAverageAngle(p->angX, -9102, 0.99f);
            p->timer--;
            if (p->speed < 0.2f) {
                p->speed += 0.01f;
            }
        } else {
            p->angX = GetAverageAngle(p->angX, 12743, 0.99f);
            if (p->speed < 0.4f) {
                p->speed += 0.01f;
            }
            if (p->pos.y >= pos->y - 0.5f) {
                p->state = 0;
            }
        }
        break;
    }
}

void breathMove(BREATH *p, VEC *pos)
{
    VEC dir;
    GROUND *g;

    nlPushMatrix(0);
    nlRotateAY(p->angY);
    nlRotateAX(p->angX);
    nlCalcVector(&D_0c0d43d8, &dir);
    nlPopMatrix(1);
    nlGetAverageVector(&p->pos, &dir, 1.0f, p->speed, &p->pos);
    if (p->pos.x - pos->x > 50.0f) {
        p->pos.x = pos->x + 50.0f;
    } else if (p->pos.x - pos->x < -50.0f) {
        p->pos.x = pos->x + -50.0f;
    }
    if (p->pos.z - pos->z > 50.0f) {
        p->pos.z = pos->z + 50.0f;
    } else if (p->pos.z - pos->z < -50.0f) {
        p->pos.z = pos->z + -50.0f;
    }
    g = GetCollision2D(&p->pos, 0.0f);
    if (p->pos.y < g->y + -2.5f) {
        p->pos.y = g->y + -2.5f;
    }
    if (p->pos.y > pos->y) {
        p->pos.y = pos->y;
    }
}

void breathPut(BREATH *p)
{
    nlPushMatrix(0);
    nlTranslateV(&p->pos);
    nlRotateAY(p->angY);
    nlRotateAX(p->angX);
    FcvPlay(0x0C9F0978, 21, p->frame);
    p->frame += breathFrameTime(p->speed);
    if (p->frame >= 49.0f) {
        p->frame -= 49.0f;
    }
    nlPopMatrix(1);
}

void breathExecOne(BREATH *p, VEC *pos)
{
    if (CheckClipping(&p->pos, 10.0f)) {
        breathSteer(p, pos);
        breathMove(p, pos);
        breathPut(p);
    }
}

void KeepYourBreath(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        breathResetOne(&D_0c2abba8[i], &D_0c0d4f94[i]);
    }
}

void AreYouBreathing(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        breathExecOne(&D_0c2abba8[i], &D_0c0d4f94[i]);
    }
}

void LetsMakeAquarium(void)
{
    int i;

    D_0c13e21c = 0;
    for (i = 0; i < 30; i++) {
        D_0c2abc20[i].pos = vecZero;
        D_0c2abc20[i].ang = 0;
        D_0c2abc20[i].goal = 0;
        D_0c2abc20[i].speed = 0.25f;
        D_0c2abc20[i].model = 0;
        D_0c2abc20[i].state = 0;
        D_0c2abc20[i].timer = 0;
    }
}

void ShallWeHaveSomeRelaxation(float water)
{
    int no = 0;                 /* the address of D_0c176e4c[no] is worked out once, in front of the loop */
    int count = 0;
    int i;
    int rnd;
    GROUND *g;
    float m[16];                /* never used, but it has its place on the stack */
    VEC v;

    for (i = 0; i < 30; i++) {
        if (D_0c2abc20[i].model) {
            nlPushUnitMatrix();
            nlTranslateV(&D_0c2abc20[i].pos);
            nlRotateAY(D_0c2abc20[i].ang);
            nlObjPutUseViewMatrix(D_0c2abc20[i].model);
            nlPopMatrix(1);
            switch (D_0c2abc20[i].state) {
            case 0:
                nlPushUnitMatrix();
                nlRotateAY(D_0c2abc20[i].ang);
                nlCalcVector(&D_0c0d43b4, &v);
                nlPopMatrix(1);
                nlScaleVector(&v, &v, D_0c2abc20[i].speed);
                nlAddVector(&D_0c2abc20[i].pos, &v);
                D_0c2abc20[i].speed += (-D_0c2abc20[i].speed + 0.2f) * 0.075f;
                if (D_0c2abc20[i].timer > 60) {
                    if (nlRand() & 1) {
                        D_0c2abc20[i].state = 1;
                    }
                    D_0c2abc20[i].timer = 0;
                }
                break;
            case 1:
                if (D_0c2abc20[i].timer == 1) {
                    D_0c2abc20[i].goal = nlRand() & (D_0c2abc20[i].ang + 0x3FFF);
                }
                HomingAngle1(0.1f, D_0c2abc20[i].goal, &D_0c2abc20[i].ang);
                nlPushUnitMatrix();
                nlRotateAY(D_0c2abc20[i].ang);
                nlCalcVector(&D_0c0d43b4, &v);
                nlPopMatrix(1);
                nlScaleVector(&v, &v, D_0c2abc20[i].speed);
                nlAddVector(&D_0c2abc20[i].pos, &v);
                D_0c2abc20[i].speed += (-D_0c2abc20[i].speed + 0.5f) * 0.075f;
                if (D_0c2abc20[i].timer > 30) {
                    D_0c2abc20[i].state = 0;
                    D_0c2abc20[i].timer = 0;
                }
                break;
            }
            D_0c2abc20[i].timer++;
            nlProjectScreen3D(&D_0c2abc20[i].pos, &v);
            if (v.z < -300.0f || v.z > 100.0f || v.x < -520.0f || v.x > 520.0f) {
                D_0c2abc20[i].model = 0;
            }
        } else if (count < 5) {
            nlPushUnitMatrix();
            rnd = nlRand();
            nlRotateAY((rnd & 0x3FFF) - 0x2000);
            nlRotateAX((nlRand() & 0x3FFF) - 0x2000);
            nlCalcVector(&D_0c2aa690, &v);
            if (D_0c176e4c[no].air == 0 && D_0c176e4c[no].speed < 0.1f) {
                nlScaleVector(&v, &v, -50.0f);
                nlAddVector3op(&D_0c2abc20[i].pos, &D_0c1775c0, &v);
            } else {
                nlScaleVector(&v, &v, 200.0f);
                nlAddVector3op(&D_0c2abc20[i].pos, &D_0c176e4c[no].pos, &v);
            }
            nlPopMatrix(1);
            if (D_0c2abc20[i].pos.y > water) {
                D_0c2abc20[i].pos.y = water;
            } else {
                g = GetCollision2D(&D_0c2abc20[i].pos, 0.0f);
                if (g->attr != -1) {
                    if (D_0c2abc20[i].pos.y < g->y) {
                        D_0c2abc20[i].pos.y = g->y + 2.5f;
                    }
                }
            }
            D_0c2abc20[i].ang = D_0c2abc20[i].goal = (unsigned short)rnd;
            D_0c2abc20[i].model = D_0c13e200[D_0c13e21c % 7];
            D_0c2abc20[i].state = 0;
            D_0c2abc20[i].timer = 0;
            count++;
            D_0c13e21c++;
        }
    }
}
