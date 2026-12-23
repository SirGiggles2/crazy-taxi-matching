/* @unit 0C035884-0C036A40 +r01 -round=zero -extra=a=400 */
/* Crazy Taxi 1 US 0C035884-0C036A40: tyre smoke, spray and bubble effects, and the helicopter */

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
    char p5c[0x8];
    int grid;                   /* 64 */
    char p68[0x10];
    VEC pos;                    /* 78 */
    char p84[2];
    short ang;                  /* 86 */
    unsigned short f88;         /* 88 */
    char p8a[0x6a];
    short yaw;                  /* F4 */
    char pf6[0x8a];
    float f180;                 /* 180 */
    char p184[8];
    float f18c;                 /* 18C */
} CAR;

typedef struct { char p0[0x2c]; unsigned char port; } PAD;

extern int CourseMode;
extern int MiniGame_No;
extern CAR D_0c176e4c[];
extern PAD D_0c1ebf6c[];
extern int D_0c0ec828[4];
extern int D_0c0ec838[4];
extern int D_0c0ec848;
extern int D_0c0ec84c;
extern int D_0c0ec850;
extern int D_0c0ec854;
extern OBJ *D_0c0ec868[5];
extern OBJ *D_0c0ec888[4];
extern int D_0c0ec898;
extern int D_0c0ec89c[8];
extern int D_0c0ec8bc[8];
extern int D_0c148870[];
extern float D_0c271f60;
extern int D_0c271f64;
extern int D_0c271f68;
extern int D_0c271f6c;
extern int D_0c271f70;
extern int D_0c271f74;
extern int D_0c271f78;
extern VEC D_0c271f7c;
extern VEC D_0c271f88;
extern HELI *D_0c271f94;
extern int D_0c271f98;
extern OBJ D_0c463460;
extern float D_0c4634a4;
extern OBJ D_0c462a78;
extern float D_0c462abc;
extern OBJ D_0c55f218;
extern OBJ D_0c627f40;
extern OBJ D_0c629978;
extern VEC D_0c095b68;
extern ROT D_0c095b80;
extern VEC D_0c095bbc;

void *set_event(int size, void (*func)());
void nlCloseEvent(void *e);
void SetFadeColorBaseMulti(float r, float g, float b);
void ResetFadeColor(void);
COL *GetCollision2D(VEC *pos, float r);
void MultiRot4Vec(ROT *rot);
void GetRotVec(ROT *rot);
void CalcShadow4Normal(VEC *out, VEC *n);
void CalcShadow2Matrix(VEC *v);
void SetSpark(VEC *pos, VEC *vel, int n);
void setTechnicalBonus(int a, int b);
void nlLocate(int a, int b);
void ndPuru2Start(int port, int a, int b);
void Sound_Request(int no, int a);
int nlRand(void);
float nlRandom(void);
int nlArcTan2(float y, float x);
void nlCalcPoint(VEC *in, VEC *out);
void nlGetTranslate(VEC *v);
void nlPushMultiViewMatrix(void);
void nlPopMatrix(int n);
void nlPushMatrix(float *m);
void nlPushUnitMatrix(void);
void nlQuickInvertMatrix(void);
void nlRotate(VEC *v, int ang);
void nlRotateAY(int ang);
void nlScale(float x, float y, float z);
void nlTranslate(float x, float y, float z);
void nlTranslateV(VEC *v);
void nlUnitMatrix(void);
void nlUnitRotation(void);
void nlAddVector(VEC *a, VEC *b);
float nlInnerProduct(VEC *a, VEC *b);
float nlLength(VEC *a, VEC *b);
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
void nlScaleVector(VEC *out, VEC *in, float s);
float nlScalor(VEC *v);
void nlSubVector(VEC *a, VEC *b);
void nlSubVector3op(VEC *a, VEC *b, VEC *out);
float nlUnitVector(VEC *v);
void nlSetScaleFactor(float s);
void nlObjPutSetFadeColorBase(float r, float g, float b);
void nlObjPut(OBJ *obj);
void nlObjPutUseViewMatrix(OBJ *obj);

void InitEffect(void)
{
    int i, mode;

    for (i = 0; i < 5; i++) {
        D_0c0ec868[i]->attr &= 0x3f;
        D_0c0ec868[i]->attr |= 0x941604c0;
    }
    for (i = 0; i < 4; i++) {
        D_0c0ec828[i] = D_0c0ec838[i] = 0;
    }
    D_0c0ec848 = D_0c0ec84c = D_0c0ec850 = D_0c0ec854 = 0;
    D_0c271f64 = 30;
    D_0c271f68 = 0;
    D_0c271f70 = 30;
    D_0c271f6c = D_0c271f74 = 1;
    if (mode = CourseMode, mode == 0) {
        D_0c271f60 = -1237.0f;
    } else if (mode == 1) {
        D_0c271f60 = -30.0f;
    } else if (MiniGame_No == 1) {
        D_0c271f60 = -9.8f;
    } else {
        D_0c271f60 = 0.0f;
    }
    D_0c148870[0] |= 0x400000;
}

void Put2DObj(OBJ *obj, float x, float y)
{
    nlPushMultiViewMatrix();
    nlUnitRotation();
    nlScale(x, y, 1.0f);
    nlObjPut(obj);
    nlPopMatrix(1);
}

void Put2DObjUp(OBJ *obj, float x, float y, float z)
{
    VEC v;
    float s;

    nlPushMultiViewMatrix();
    nlGetTranslate(&v);
    if (-z > v.z) {
        s = (v.z + z) / v.z;
        nlUnitMatrix();
        nlScale(s, s, s);
        nlTranslateV(&v);
        nlScale(x, y, 1.0f);
        nlObjPut(obj);
    }
    nlPopMatrix(1);
}

void ExecEffectSmoke(EFF *e)
{
    OBJ *obj;
    float *alpha;

    obj = D_0c0ec888[e->no];
    alpha = &obj->alpha;
    *alpha = e->cnt / 30.0f;
    nlPushUnitMatrix();
    nlTranslateV(&e->pos);
    if (e->kind == 2) {
        SetFadeColorBaseMulti(0.8f, 0.6f, 0.3f);
        Put2DObjUp(obj, e->size, e->size * 0.7f, 4.0f);
        ResetFadeColor();
    } else if (e->kind == 1) {
        nlObjPutSetFadeColorBase(0.8f, 0.8f, 1.0f);
        Put2DObjUp(obj, e->size, e->size * 0.7f, 4.0f);
        ResetFadeColor();
    } else {
        Put2DObjUp(obj, e->size, e->size * 0.6f, 4.0f);
    }
    nlPopMatrix(1);
    if (--e->cnt <= 0) {
        nlCloseEvent(e);
        return;
    }
    nlAddVector(&e->pos, &e->vel);
    nlScaleVector(&e->vel, &e->vel, 0.95f);
    e->pos.y += 0.05f;
    if (e->kind == 0) {
        e->size += 0.08f;
    } else {
        e->size += 0.09f;
    }
}

void ExecEffectSpray(EFF *e)
{
    D_0c462abc = e->cnt / 10.0f;
    if (D_0c462abc > 1.0f) {
        D_0c462abc = 1.0f;
    }
    nlPushUnitMatrix();
    nlTranslateV(&e->pos);
    nlObjPutSetFadeColorBase(1.0f, 1.0f, 1.0f);
    Put2DObjUp(&D_0c462a78, e->size, e->size, 4.0f);
    ResetFadeColor();
    nlPopMatrix(1);
    if (--e->cnt <= 0) {
        nlCloseEvent(e);
        return;
    }
    nlAddVector(&e->pos, &e->vel);
    nlScaleVector(&e->vel, &e->vel, 0.95f);
    e->vel.y -= 0.166666f;
    e->size += 0.08f;
}

void SetEffect(VEC *pos, VEC *vel, int kind)
{
    EFF *e;
    float len;

    if (kind == 3) {
        e = set_event(sizeof(EFF), ExecEffectSpray);
    } else {
        e = set_event(sizeof(EFF), ExecEffectSmoke);
    }
    if (e == 0) {
        return;
    }
    e->pos = *pos;
    e->pos.y -= 2.0f;
    e->vel = *vel;
    e->size = nlRandom() * 0.2f + 0.2f;
    e->no = nlRand() & 3;
    e->cnt = 30;
    e->kind = kind;
    switch (kind) {
    case 1:
        e->size *= 1.5f;
        ndPuru2Start(D_0c1ebf6c[0].port, 0x10000, 0);
        break;
    case 2:
        e->size *= 2.0f;
        ndPuru2Start(D_0c1ebf6c[0].port, 0x10000, 1);
        break;
    case 3:
        len = nlScalor(vel);
        len += -0.4f;
        e->vel.x += nlRandom() + -0.5f;
        e->vel.y += nlRandom() + len * 0.1f + 0.3f;
        e->vel.z += nlRandom() + -0.5f;
        e->cnt = 20;
        ndPuru2Start(D_0c1ebf6c[0].port, 0x10000, 2);
        break;
    }
}

void ExecBubble(EFF *e)
{
    D_0c4634a4 = e->cnt / 10.0f;
    if (D_0c4634a4 > 1.0f) {
        D_0c4634a4 = 1.0f;
    }
    nlPushUnitMatrix();
    nlTranslateV(&e->pos);
    nlObjPutSetFadeColorBase(1.0f, 1.0f, 1.0f);
    Put2DObjUp(&D_0c463460, e->size, e->size, 4.0f);
    ResetFadeColor();
    nlPopMatrix(1);
    nlAddVector(&e->pos, &e->vel);
    if (e->pos.y >= D_0c271f60) {
        nlCloseEvent(e);
        return;
    }
    nlScaleVector(&e->vel, &e->vel, 0.9f);
    e->vel.x += (nlRandom() + -0.5f) * 0.1f;
    e->vel.y += 0.05f;
    e->vel.z += (nlRandom() + -0.5f) * 0.1f;
    e->size += 0.01f;
}

void SetBubble(VEC *pos, VEC *vel)
{
    EFF *e;

    e = set_event(sizeof(EFF), ExecBubble);
    if (e != 0) {
        e->pos = *pos;
        e->vel = *vel;
        e->size = nlRandom() * 0.2f + 0.2f;
    }
}

void ExecEffect(WHEEL *w, VEC *vel)
{
    int slip, wet, air, i, fx;
    float spd, v;
    int a;
    int hit, hit2, on;

    spd = nlScalor(vel);
    nlLocate(3, 50);
    a = (unsigned short)((*D_0c176e4c).ang - (*D_0c176e4c).yaw);
    if (CourseMode != 2
        || (CourseMode == 2 && MiniGame_No != 4 && MiniGame_No != 5 && MiniGame_No != 6 && MiniGame_No != 7
            && MiniGame_No != 11 && MiniGame_No != 12)
        || (CourseMode == 2 && (MiniGame_No == 12 || MiniGame_No == 4)
            && (((*D_0c176e4c).f88 >= 0 && (*D_0c176e4c).f88 < 0x800)
                || ((*D_0c176e4c).f88 > 0xf800 && (*D_0c176e4c).f88 <= 0xffff)))) {
        if (a > 0x1800 && a < 0xe800 && spd > 2.0f) {
            slip = 2;
        } else if (a > 0x1000 && a < 0xf000 && spd > 1.0f) {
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
            D_0c0ec828[i] = 100;
            if (CourseMode != 2
                || (CourseMode == 2 && MiniGame_No != 4 && MiniGame_No != 5 && MiniGame_No != 6 && MiniGame_No != 7
                    && MiniGame_No != 11 && MiniGame_No != 12 && MiniGame_No != 14)) {
                air++;
            }
        } else {
            if (w->kind == 3 || w->kind == 8 || w->kind == 9 || w->kind == 14) {
                fx = 2;
            } else if (w->kind == 5) {
                fx = 3;
                wet++;
            } else {
                fx = 0;
            }
            if (D_0c0ec838[i] != w->kind && fx != 0) {
                D_0c0ec828[i] = 100;
            }
            if (i < 2) {
                v = (*D_0c176e4c).f180 + -0.6f;
            } else {
                v = (*D_0c176e4c).f18c + -0.4f;
            }
            if (slip != 0) {
                if (fx == 0) {
                    v = 1.0f;
                    fx = 1;
                }
            }
            if (v > 0.0f || (fx != 0 && spd > 1.0f)) {
                D_0c0ec828[i]++;
            }
            if (fx == 3) {
                if (D_0c0ec828[i] > 0 && spd > 0.4f) {
                    SetEffect(&w->pos, vel, 3);
                    D_0c0ec828[i] = 0;
                }
            } else {
                if (D_0c0ec828[i] > 5) {
                    SetEffect(&w->pos, vel, fx);
                    D_0c0ec828[i] = 0;
                    if (w->kind == 14) {
                        SetBubble(&w->pos, vel);
                    }
                }
            }
            D_0c0ec838[i] = w->kind;
        }
    }
    if ((*D_0c176e4c).f58 == 1) {
        if (air == 4) {
            if (--D_0c271f64 == 0 && D_0c271f68 == 0) {
                setTechnicalBonus(1, D_0c271f6c);
                D_0c271f64 = 20;
                D_0c271f6c++;
            }
            if ((*D_0c176e4c).flag & 0x80007ffe) {
                D_0c271f68 = 1;
            }
        } else {
            D_0c271f64 = 30;
            D_0c271f68 = 0;
            D_0c271f6c = 1;
            if (slip == 2) {
                if (--D_0c271f70 == 0) {
                    setTechnicalBonus(2, D_0c271f74);
                    D_0c271f70 = 15;
                    D_0c271f74++;
                }
            } else {
                D_0c271f70 = 20;
                D_0c271f74 = 1;
            }
        }
    } else {
        D_0c271f64 = 30;
        D_0c271f68 = 0;
        D_0c271f70 = 30;
        D_0c271f6c = D_0c271f74 = 1;
    }
    if (wet != 0 && D_0c271f78 == 0) {
        Sound_Request(0x20ca9, 0);
        Sound_Request(0xca9, 1);
        D_0c0ec898 = 1;
    } else if (wet == 0 && D_0c271f78 != 0) {
        Sound_Request(0x30ca9, 0);
        Sound_Request(0x10ca9, 1);
        D_0c0ec898 = 0;
    } else if (wet != 0) {
        on = D_0c0ec898;
        if (on != 0 && spd < 0.4f) {
            Sound_Request(0x30ca9, 0);
            Sound_Request(0x40ca9, 0);
            D_0c0ec898 = 0;
        } else if (on == 0 && spd > 0.4f) {
            Sound_Request(0x20ca9, 0);
            D_0c0ec898 = 1;
        }
    }
    D_0c271f78 = wet;
    if (hit = D_0c0ec848, D_0c0ec84c != 0) {
        if (hit == 0) {
            D_0c0ec84c--;
        }
    } else if (hit != 0) {
        D_0c0ec84c = 6;
        Sound_Request(D_0c0ec89c[nlRand() & 7], 0);
    }
    if (hit2 = D_0c0ec850, D_0c0ec854 != 0) {
        if (hit2 == 0) {
            D_0c0ec854--;
        }
    } else if (hit2 != 0 && D_0c0ec84c == 0) {
        D_0c0ec854 = 6;
        Sound_Request(D_0c0ec8bc[nlRand() & 7], 0);
    }
    D_0c0ec848 = D_0c0ec850 = 0;
}

void PutCollisionEffect(VEC *pos, VEC *vel, int flag)
{
    if (!(flag & 1)) {
        SetSpark(pos, vel, 4);
        ndPuru2Start(D_0c1ebf6c[0].port, 0x1000000, 0);
        D_0c0ec848++;
    } else {
        D_0c0ec850++;
    }
}

void FUN_0c036450(void)
{
}

void MoveHelicopter(HELI *h)
{
    VEC v, s;
    COL *col;
    float len;
    short ang;

    nlScaleVector(&v, &h->vel, 120.0f);
    nlAddVector(&v, &h->pos);
    nlSubVector3op(&v, &D_0c271f7c, &v);
    v.y = 0.0f;
    len = nlUnitVector(&v);
    if (D_0c271f7c.y > h->pos.y) {
        h->speed += 0.005f;
    } else if (h->pos.y > D_0c271f7c.y + 50.0f) {
        h->speed -= 0.005f;
    }
    h->speed += (-h->speed + 0.1666666f) * 0.1f;
    if (h->speed < 0.0f) {
        h->speed = 0.0f;
    }
    if (len > 500.0f) {
        if (nlInnerProduct(&v, &h->rot.v[0]) > 0.7f) {
            nlAddVector(&h->vel, &h->rot.v[0]);
        }
        h->speed += 0.005f;
        len = 500.0f;
    }
    nlScaleVector(&v, &v, len * 0.002f);
    nlAddVector(&v, &D_0c095bbc);
    nlSubVector(&v, &h->rot.v[1]);
    nlOuterProduct(&h->rot.v[1], &v, &v);
    len = nlScalor(&v);
    nlPushUnitMatrix();
    nlTranslateV(&h->pos);
    if (len > 0.0f) {
        nlRotate(&v, (int)(len * 50.0f));
    }
    MultiRot4Vec(&h->rot);
    nlRotateAY(h->yaw);
    nlObjPutUseViewMatrix(&D_0c627f40);
    GetRotVec(&h->rot);
    nlPushMatrix(0);
    nlQuickInvertMatrix();
    nlCalcPoint(&D_0c271f88, &v);
    nlPopMatrix(1);
    nlRotateAY(h->rotor);
    nlObjPutUseViewMatrix(&D_0c629978);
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
    nlScaleVector(&h->vel, &h->vel, 0.98f);
    h->vel.y -= 0.1666666f;
    nlScaleVector(&v, &h->rot.v[1], h->speed);
    nlAddVector(&h->vel, &v);
    nlAddVector(&h->pos, &h->vel);
    col = GetCollision2D(&h->pos, 40.0f);
    if (col->hit != -1) {
        if (col->y + 100.0f > h->pos.y) {
            h->speed += 0.01f;
        }
        if (col->y > h->pos.y + -15.0f) {
            h->pos.y = col->y + 15.0f;
            if (h->vel.y < 0.0f) {
                h->vel.y *= -0.6f;
            }
            nlScaleVector(&h->vel, &h->vel, 0.9f);
        }
        CalcShadow4Normal(&s, &col->n);
        nlPushUnitMatrix();
        nlTranslateV(&col->pos);
        CalcShadow2Matrix(&s);
        nlScale(20.0f, 20.0f, 20.0f);
        nlTranslate(0.0f, 0.1f, 0.0f);
        nlSetScaleFactor(20.0f);
        nlObjPutUseViewMatrix(&D_0c55f218);
        nlPopMatrix(1);
    }
    h->rotor += h->speed * 1000.0f + 8225.0f;
    len = nlLength(&h->pos, &D_0c176e4c[0].pos);
    if (len > 2000.0f && D_0c271f98 != 0) {
        Sound_Request(0x511a9, 0);
    }
    if (len > 4000.0f) {
        nlCloseEvent(h);
        D_0c271f94 = 0;
    }
}

void SetHelicopter(void)
{
    HELI *h;

    h = D_0c271f94 = set_event(sizeof(HELI), MoveHelicopter);
    if (h != 0) {
        h->pos.x = 8860.0f;
        h->pos.y = -200.0f;
        h->pos.z = -3487.0f;
        h->vel = D_0c095b68;
        h->yaw = 0;
        h->rot = D_0c095b80;
        h->speed = 0.16666666f;
        h->rotor = 0;
        D_0c271f7c = h->pos;
    }
}

void InitHelicopter(void)
{
    D_0c271f94 = 0;
    D_0c271f98 = 0;
}

void ExecHelicopter(void)
{
    if (D_0c271f94 == 0) {
        if (D_0c271f98 == 0 && D_0c176e4c[0].grid == 8) {
            SetHelicopter();
            Sound_Request(0x411a9, 0);
        }
    } else if (D_0c271f98 == 0) {
        nlScaleVector(&D_0c271f7c, &(*D_0c176e4c).dir, 1000.0f);
        D_0c271f7c.y += 200.0f;
        nlAddVector(&D_0c271f7c, &(*D_0c176e4c).pos);
        D_0c271f88 = (*D_0c176e4c).pos;
        if ((*D_0c176e4c).grid != 8) {
            D_0c271f98++;
            D_0c271f7c = D_0c095b68;
            D_0c271f7c.y += 2000.0f;
        }
    }
}
