/* @unit 0C02DFA8-0C02F1C8 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C02DFA8-0C02F1C8: tyre smoke, spray and bubble effects, and the helicopter (names from Crazy Taxi 1 where the twin has one) */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC v[3]; } ROT;
typedef struct { char p0[0x20]; unsigned int attr; char p24[0x20]; float alpha; } OBJ;

typedef struct {                /* one puff */
    char p0[0x14];
    VEC pos;                    /* 14 */
    VEC vel;                    /* 20 */
    float size;                 /* 2C */
    int cnt;                    /* 30 */
    int no;                     /* 34 */
    int kind;                   /* 38 */
} EFF;

typedef struct {                /* the helicopter */
    char p0[0x14];
    VEC pos;                    /* 14 */
    VEC vel;                    /* 20 */
    ROT rot;                    /* 2C */
    float speed;                /* 50 */
    int rotor;                  /* 54 */
    int yaw;                    /* 58 */
} HELI;

typedef struct { VEC pos; VEC n; float y; int hit; } COL;
typedef struct { int kind; char p4[0x58]; VEC pos; char p68[0x1c]; } WHEEL;

typedef struct {
    char p0[0x20];
    int flag;                   /* 20 */
    char p24[0xc];
    VEC dir;                    /* 30 */
    char p3c[0x1c];
    int f58;                    /* 58 */
    char p5c[0xc];
    int grid;                   /* 68 */
    char p6c[0x10];
    VEC pos;                    /* 7C */
    char p88[2];
    short ang;                  /* 8A */
    unsigned short f8c;         /* 8C */
    char p8e[0x6a];
    short yaw;                  /* F8 */
    char pfa[6];
    VEC vel;                    /* 100 */
    char p10c[0x78];
    float f184;                 /* 184 */
    char p188[8];
    float f190;                 /* 190 */
} CAR;

typedef struct { char p0[0x2c]; unsigned char port; } PAD;

extern int D_0c1ea81c;
extern CAR D_0c1739b4[];
extern PAD D_0c1ea858[];
extern int D_0c127020[4];
extern int D_0c127010[4];
extern int D_0c127030;
extern int D_0c127034;
extern int D_0c127038;
extern int D_0c12703c;
extern int D_0c127040;
extern OBJ *D_0c127054[5];
extern OBJ *D_0c127074[4];
extern int D_0c127084[8];
extern int D_0c1270a4[8];
extern int D_0c145730[];
extern float D_0c275904;
extern int D_0c275908;
extern int D_0c27590c;
extern int D_0c275910;
extern int D_0c275914;
extern int D_0c275918;
extern int D_0c27591c;
extern VEC D_0c275920;
extern VEC D_0c27592c;
extern HELI *D_0c275938;
extern int D_0c27593c;
extern OBJ D_0c3bf138;
extern float D_0c3bf17c;
extern OBJ D_0c3f98b8;
extern float D_0c3f98fc;
extern OBJ D_0c4f4890;
extern VEC D_0c0a33cc;
extern ROT D_0c0a33e4;
extern VEC D_0c0a3420;

void *set_event(int size, void (*func)());
void nlCloseEvent(void *e);
void FUN_0c026c82(float r, float g, float b);
void FUN_0c026ce6(void);
COL *FUN_0c029b12(VEC *pos, float r);
void MultiRot4Vec(ROT *rot);
void GetRotVec(ROT *rot);
void CalcShadow4Normal(VEC *out, VEC *n);
void CalcShadow2Matrix(VEC *v);
void FUN_0c02f4ca(VEC *pos, VEC *vel, int n);
void FUN_0c040704(int a, int b);
void FUN_0c040bec(int a, int b);
void FUN_0c057aec(int port, int a, int b);
void FUN_0c058ca6(int no, int a);
int FUN_0c070e60(void);
float FUN_0c070e80(void);
int nlArcTan2(float y, float x);
void FUN_0c072230(VEC *in, VEC *out);
void FUN_0c072600(VEC *v);
void FUN_0c073000(void);
void nlPopMatrix(int n);
void nlPushMatrix(float *m);
void FUN_0c073360(void);
void nlQuickInvertMatrix(void);
void nlRotate(VEC *v, int ang);
void nlRotateAY(int ang);
void nlScale(float x, float y, float z);
void FUN_0c073a30(float x, float y, float z);
void FUN_0c073a60(VEC *v);
void nlUnitMatrix(void);
void FUN_0c073ab0(void);
void nlAddVector(VEC *a, VEC *b);
float FUN_0c073b40(VEC *a, VEC *b);
float nlLength(VEC *a, VEC *b);
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
void FUN_0c073c40(VEC *out, VEC *in, float s);
float FUN_0c073c60(VEC *v);
void nlSubVector(VEC *a, VEC *b);
void nlSubVector3op(VEC *a, VEC *b, VEC *out);
float FUN_0c073e10(VEC *v);
void FUN_0c074f20(float s);
void FUN_0c076250(float r, float g, float b);
void nlObjPut(OBJ *obj);
void nlObjPutUseViewMatrix(OBJ *obj);

/* InitEffect */
void FUN_0c02df9c(void)
{
    int *q, *p;
    int mode, i;

    for (i = 0; i < 5; i++) {
        D_0c127054[i]->attr &= 0x3f;
        D_0c127054[i]->attr |= 0x941604c0;
    }
    i = 0;
    do {
        D_0c127010[i] = D_0c127020[i] = 0;
        i++;
    } while (i < 4);
    D_0c127030 = D_0c127034 = D_0c127038 = D_0c12703c = 0;
    D_0c275908 = 30;
    D_0c27590c = 0;
    D_0c275914 = 30;
    D_0c275910 = D_0c275918 = 1;
    if ((mode = D_0c1ea81c) == 0) {
        D_0c275904 = -1237.0f;
    } else if (mode == 1) {
        D_0c275904 = -30.0f;
    } else {
        D_0c275904 = 0.0f;
    }
    D_0c145730[0] |= 0x800000;
    D_0c127040 = D_0c27591c = 0;
}

void Put2DObj(OBJ *obj, float x, float y)
{
    FUN_0c073000();
    FUN_0c073ab0();
    nlScale(x, y, 1.0f);
    nlObjPut(obj);
    nlPopMatrix(1);
}

void Put2DObjUp(OBJ *obj, float x, float y, float z)
{
    VEC v;
    float s;

    FUN_0c073000();
    FUN_0c072600(&v);
    if (-z > v.z) {
        s = (v.z + z) / v.z;
        nlUnitMatrix();
        nlScale(s, s, s);
        FUN_0c073a60(&v);
        nlScale(x, y, 1.0f);
        nlObjPut(obj);
    }
    nlPopMatrix(1);
}

/* ExecEffectSmoke */
void FUN_0c02e0d6(EFF *e)
{
    OBJ *obj;
    float *alpha;

    obj = D_0c127074[e->no];
    alpha = &obj->alpha;
    *alpha = e->cnt * 0.033333335f;
    FUN_0c073360();
    FUN_0c073a60(&e->pos);
    if (e->kind == 2) {
        FUN_0c026c82(0.8f, 0.6f, 0.3f);
        Put2DObjUp(obj, e->size, e->size * 0.7f, 4.0f);
        FUN_0c026ce6();
    } else if (e->kind == 1) {
        FUN_0c076250(0.8f, 0.8f, 1.0f);
        Put2DObjUp(obj, e->size, e->size * 0.7f, 4.0f);
        FUN_0c026ce6();
    } else if (e->kind == 3) {
        FUN_0c076250(1.0f, 0.9f, 0.9f);
        *alpha = e->cnt * 0.05f;
        Put2DObjUp(obj, e->size * 1.2f, e->size * 0.56f, 2.0f);
        nlAddVector(&e->pos, &D_0c1739b4[0].vel);
        FUN_0c026ce6();
        nlAddVector(&e->pos, &e->vel);
        e->vel.x *= 0.95f;
        e->vel.z *= 0.95f;
        e->vel.y += 0.05f;
    } else if (e->kind == 4) {
        FUN_0c076250(1.0f, 0.9f, 0.9f);
        *alpha = e->cnt * 0.05f;
        Put2DObjUp(obj, e->size * 0.8f, e->size * 0.84000003f, 2.0f);
        FUN_0c026ce6();
    } else {
        Put2DObjUp(obj, e->size, e->size * 0.6f, 4.0f);
    }
    nlPopMatrix(1);
    if (--e->cnt <= 0) {
        nlCloseEvent(e);
        return;
    }
    if (e->kind != 3) {
        nlAddVector(&e->pos, &e->vel);
        FUN_0c073c40(&e->vel, &e->vel, 0.95f);
        e->pos.y += 0.05f;
    }
    if (e->kind == 0) {
        e->size += 0.08f;
    } else {
        e->size += 0.09f;
    }
}

void ExecEffectSpray(EFF *e)
{
    D_0c3f98fc = e->cnt * 0.1f;
    if (D_0c3f98fc > 1.0f) {
        D_0c3f98fc = 1.0f;
    }
    FUN_0c073360();
    FUN_0c073a60(&e->pos);
    FUN_0c076250(1.0f, 1.0f, 1.0f);
    Put2DObjUp(&D_0c3f98b8, e->size, e->size, 4.0f);
    FUN_0c026ce6();
    nlPopMatrix(1);
    if (--e->cnt <= 0) {
        nlCloseEvent(e);
        return;
    }
    nlAddVector(&e->pos, &e->vel);
    FUN_0c073c40(&e->vel, &e->vel, 0.95f);
    e->vel.y -= 0.166666f;
    e->size += 0.08f;
}

/* SetEffect */
void FUN_0c02e42a(VEC *pos, VEC *vel, int kind)
{
    EFF *e;
    float len;

    e = set_event(sizeof(EFF), kind == 5 ? ExecEffectSpray : FUN_0c02e0d6);
    if (e == 0) {
        return;
    }
    e->pos = *pos;
    e->pos.y -= 2.0f;
    e->vel = *vel;
    e->size = FUN_0c070e80() * 0.2f + 0.2f;
    e->no = FUN_0c070e60() & 3;
    e->cnt = 30;
    e->kind = kind;
    switch (kind) {
    case 1:
        e->size *= 1.5f;
        FUN_0c057aec(D_0c1ea858[0].port, 0x1000, 0);
        break;
    case 2:
        e->size *= 2.0f;
        FUN_0c057aec(D_0c1ea858[0].port, 0x1000, 1);
        break;
    case 3:
        e->size *= 3.0f;
        e->cnt = 20;
        break;
    case 4:
        e->size *= 1.6f;
        e->cnt = 20;
        break;
    case 5:
        len = FUN_0c073c60(vel) + -0.4f;
        e->vel.x += FUN_0c070e80() + -0.5f;
        e->vel.y += FUN_0c070e80() + len * 0.1f + 0.3f;
        e->vel.z += FUN_0c070e80() + -0.5f;
        e->cnt = 20;
        FUN_0c057aec(D_0c1ea858[0].port, 0x1000, 2);
        break;
    }
}

/* ExecBubble */
void FUN_0c02e604(EFF *e)
{
    D_0c3bf17c = e->cnt * 0.1f;
    if (D_0c3bf17c > 1.0f) {
        D_0c3bf17c = 1.0f;
    }
    FUN_0c073360();
    FUN_0c073a60(&e->pos);
    FUN_0c076250(1.0f, 1.0f, 1.0f);
    Put2DObjUp(&D_0c3bf138, e->size, e->size, 4.0f);
    FUN_0c026ce6();
    nlPopMatrix(1);
    nlAddVector(&e->pos, &e->vel);
    if (e->pos.y >= D_0c275904 || e->cnt < 0) {
        nlCloseEvent(e);
        return;
    }
    FUN_0c073c40(&e->vel, &e->vel, 0.9f);
    e->vel.x += (FUN_0c070e80() + -0.5f) * 0.1f;
    e->vel.y += 0.05f;
    e->vel.z += (FUN_0c070e80() + -0.5f) * 0.1f;
    e->size += 0.01f;
    e->cnt--;
}

void SetBubble(VEC *pos, VEC *vel)
{
    EFF *e;

    if ((FUN_0c070e60() & 3) == 1) {
        e = set_event(sizeof(EFF), FUN_0c02e604);
        if (e != 0) {
            e->pos = *pos;
            e->vel = *vel;
            e->size = FUN_0c070e80() * 0.2f + 0.2f;
            e->cnt = 160;
        }
    }
}

/* ExecEffect */
void FUN_0c02e7a6(WHEEL *w, VEC *vel)
{
    int slip, wet, air, i, fx;
    float spd, v;
    float slipSpeed, wheelSpeed, waterSpeed;
    int a, b;
    int hit, hit2, on;

    spd = FUN_0c073c60(vel);
    /* Separate names for the three speed checks keep SHC from swapping fr12 and fr13. */
    slipSpeed = spd;
    wheelSpeed = spd;
    waterSpeed = spd;

    a = (unsigned short)((*D_0c1739b4).ang - (*D_0c1739b4).yaw);
    b = (*D_0c1739b4).f8c;
    if ((b >= 0 && b < 0x800) || (b > 0xf800 && b <= 0xffff)) {
        if (a > 0x1800 && a < 0xe800 && slipSpeed > 2.0f) {
            slip = 2;
        } else if (a > 0x1000 && a < 0xf000 && slipSpeed > 1.0f) {
            slip = 1;
        } else {
            slip = 0;
        }
    } else {
        slip = 0;
    }
    i = wet = air = 0;
    for (; i < 4; w++, i++) {
        if (w->kind < 0) {
            D_0c127010[i] = 100;
            if (D_0c1ea81c != 2) {
                air++;
            }
        } else {
            if (w->kind == 3 || w->kind == 23 || w->kind == 8 || w->kind == 9 || w->kind == 14) {
                fx = 2;
            } else if (w->kind == 5) {
                fx = 5;
                wet++;
            } else {
                fx = 0;
            }
            if (D_0c127020[i] != w->kind && fx != 0) {
                D_0c127010[i] = 100;
            }
            if (i < 2) {
                v = (*D_0c1739b4).f184 + -0.6f;
            } else {
                v = (*D_0c1739b4).f190 + -0.4f;
            }
            if (slip != 0) {
                if (fx == 0) {
                    v = 1.0f;
                    fx = 1;
                }
            }
            if (v > 0.0f || (fx != 0 && wheelSpeed > 1.0f)) {
                D_0c127010[i]++;
            }
            if (fx == 5) {
                if (D_0c127010[i] > 0 && waterSpeed > 0.4f) {
                    FUN_0c02e42a(&w->pos, vel, 5);
                    D_0c127010[i] = 0;
                }
            } else {
                if (D_0c127010[i] > 5) {
                    FUN_0c02e42a(&w->pos, vel, fx);
                    D_0c127010[i] = 0;
                    if (w->kind == 14) {
                        SetBubble(&w->pos, vel);
                    }
                }
            }
            D_0c127020[i] = w->kind;
        }
    }
    if (air == 4) {
        D_0c275914 = 30;
        D_0c275918 = 1;
        if (--D_0c275908 == 0 && D_0c27590c == 0) {
            FUN_0c040bec(6, D_0c275910);
            if ((*D_0c1739b4).f58 == 2) {
                FUN_0c040704(1, D_0c275910);
            }
            D_0c275908 = 20;
            D_0c275910++;
        }
        if ((*D_0c1739b4).flag & 0x800ffffe) {
            D_0c27590c = 1;
        }
    } else {
        D_0c275908 = 30;
        D_0c27590c = 0;
        D_0c275910 = 1;
        if (slip == 2) {
            if (--D_0c275914 == 0) {
                FUN_0c040bec(5, D_0c275918);
                if ((*D_0c1739b4).f58 == 2) {
                    FUN_0c040704(2, D_0c275918);
                }
                D_0c275914 = 15;
                D_0c275918++;
            }
        } else {
            D_0c275914 = 20;
            D_0c275918 = 1;
        }
    }
    if (wet != 0 && D_0c27591c == 0) {
        FUN_0c058ca6(0x306a9, 0);
        FUN_0c058ca6(0x6a9, 1);
        D_0c127040 = 1;
    } else if (wet == 0 && D_0c27591c != 0) {
        FUN_0c058ca6(0x406a9, 0);
        FUN_0c058ca6(0x206a9, 1);
        D_0c127040 = 0;
    } else if (wet != 0) {
        on = D_0c127040;
        if (on != 0 && waterSpeed < 0.4f) {
            FUN_0c058ca6(0x406a9, 0);
            FUN_0c058ca6(0x106a9, 0);
            D_0c127040 = 0;
        } else if (on == 0 && waterSpeed > 0.4f) {
            FUN_0c058ca6(0x306a9, 0);
            D_0c127040 = 1;
        }
    }
    D_0c27591c = wet;
    if (hit = D_0c127030, D_0c127034 != 0) {
        if (hit == 0) {
            D_0c127034--;
        }
    } else if (hit != 0) {
        D_0c127034 = 6;
        FUN_0c058ca6(D_0c127084[FUN_0c070e60() & 7], 0);
    }
    if (hit2 = D_0c127038, D_0c12703c != 0) {
        if (hit2 == 0) {
            D_0c12703c--;
        }
    } else if (hit2 != 0 && D_0c127034 == 0) {
        D_0c12703c = 6;
        FUN_0c058ca6(D_0c1270a4[FUN_0c070e60() & 7], 0);
    }
    D_0c127030 = D_0c127038 = 0;
}

void PutCollisionEffect(VEC *pos, VEC *vel, int flag)
{
    if (!(flag & 1)) {
        FUN_0c02f4ca(pos, vel, 4);
        FUN_0c057aec(D_0c1ea858[0].port, 0x1000000, 0);
        D_0c127030++;
    } else {
        D_0c127038++;
    }
}

/* MoveHelicopter */
void FUN_0c02ebf0(HELI *h)
{
    VEC v, s;
    COL *col;
    float len;
    short ang;

    FUN_0c073c40(&v, &h->vel, 120.0f);
    nlAddVector(&v, &h->pos);
    nlSubVector3op(&v, &D_0c275920, &v);
    v.y = 0.0f;
    len = FUN_0c073e10(&v);
    if (D_0c275920.y > h->pos.y) {
        h->speed += 0.005f;
    } else if (h->pos.y > D_0c275920.y + 50.0f) {
        h->speed -= 0.005f;
    }
    h->speed += (-h->speed + 0.1666666f) * 0.1f;
    if (h->speed < 0.0f) {
        h->speed = 0.0f;
    }
    if (len > 500.0f) {
        if (FUN_0c073b40(&v, &h->rot.v[0]) > 0.7f) {
            nlAddVector(&h->vel, &h->rot.v[0]);
        }
        h->speed += 0.005f;
        len = 500.0f;
    }
    FUN_0c073c40(&v, &v, len * 0.002f);
    nlAddVector(&v, &D_0c0a3420);
    nlSubVector(&v, &h->rot.v[1]);
    nlOuterProduct(&h->rot.v[1], &v, &v);
    len = FUN_0c073c60(&v);
    FUN_0c073360();
    FUN_0c073a60(&h->pos);
    if (len > 0.0f) {
        nlRotate(&v, (int)(len * 50.0f));
    }
    MultiRot4Vec(&h->rot);
    nlRotateAY(h->yaw);
    GetRotVec(&h->rot);
    nlPushMatrix(0);
    nlQuickInvertMatrix();
    FUN_0c072230(&D_0c27592c, &v);
    nlPopMatrix(1);
    nlRotateAY(h->rotor);
    nlPopMatrix(1);
    ang = nlArcTan2(-v.x, v.z);
    if (ang > 0x1000) {
        ang = 0x1000;
    }
    if (ang < -0x1000) {
        ang = -0x1000;
    }
    h->yaw -= ang >> 10;
    h->yaw *= 0.98f;
    FUN_0c073c40(&h->vel, &h->vel, 0.98f);
    h->vel.y -= 0.1666666f;
    FUN_0c073c40(&v, &h->rot.v[1], h->speed);
    nlAddVector(&h->vel, &v);
    nlAddVector(&h->pos, &h->vel);
    col = FUN_0c029b12(&h->pos, 40.0f);
    if (col->hit != -1) {
        if (col->y + 100.0f > h->pos.y) {
            h->speed += 0.01f;
        }
        if (col->y > h->pos.y + -15.0f) {
            h->pos.y = col->y + 15.0f;
            if (h->vel.y < 0.0f) {
                h->vel.y *= -0.6f;
            }
            FUN_0c073c40(&h->vel, &h->vel, 0.9f);
        }
        CalcShadow4Normal(&s, &col->n);
        FUN_0c073360();
        FUN_0c073a60(&col->pos);
        CalcShadow2Matrix(&s);
        nlScale(20.0f, 20.0f, 20.0f);
        FUN_0c073a30(0.0f, 0.1f, 0.0f);
        FUN_0c074f20(20.0f);
        nlObjPutUseViewMatrix(&D_0c4f4890);
        nlPopMatrix(1);
    }
    h->rotor += h->speed * 1000.0f + 8225.0f;
    len = nlLength(&h->pos, &D_0c1739b4[0].pos);
    if (len > 2000.0f && D_0c27593c != 0) {
        FUN_0c058ca6(0x108a9, 0);
    }
    if (len > 4000.0f) {
        nlCloseEvent(h);
        D_0c275938 = 0;
    }
}

void SetHelicopter(void)
{
    HELI *h;

    h = D_0c275938 = set_event(sizeof(HELI), FUN_0c02ebf0);
    if (h != 0) {
        h->pos.x = 8860.0f;
        h->pos.y = -200.0f;
        h->pos.z = -3487.0f;
        h->vel = D_0c0a33cc;
        h->yaw = 0;
        h->rot = D_0c0a33e4;
        h->speed = 0.16666666f;
        h->rotor = 0;
        D_0c275920 = h->pos;
    }
}

/* InitHelicopter */
void FUN_0c02f096(void)
{
    D_0c275938 = 0;
    D_0c27593c = 0;
}

/* ExecHelicopter */
void FUN_0c02f0a2(void)
{
    if (D_0c275938 == 0) {
        if (D_0c27593c == 0 && D_0c1739b4[0].grid == 8) {
            SetHelicopter();
            FUN_0c058ca6(0x8a9, 0);
        }
    } else if (D_0c27593c == 0) {
        FUN_0c073c40(&D_0c275920, &(*D_0c1739b4).dir, 1000.0f);
        D_0c275920.y += 200.0f;
        nlAddVector(&D_0c275920, &(*D_0c1739b4).pos);
        D_0c27592c = (*D_0c1739b4).pos;
        if ((*D_0c1739b4).grid != 8) {
            D_0c27593c++;
            D_0c275920 = D_0c0a33cc;
            D_0c275920.y += 2000.0f;
        }
    }
}
