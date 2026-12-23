/* @unit 0C04E298-0C04F410 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C04E298-0C04F410: pedestrians and crowds */

typedef struct {
    float x;
    float y;
    float z;
} VEC;

typedef struct {
    VEC pos;            /* 0x00 */
    unsigned short rotY;/* 0x0C */
    unsigned short rad; /* 0x0E */
    short count;        /* 0x10 */
    short pad12;        /* 0x12 */
} CROWD_DATA;           /* 0x14 = 20 bytes */

typedef struct {
    VEC basePos;        /* 0x00 */
    VEC pos;            /* 0x0C */
    unsigned short baseAng; /* 0x18 */
    unsigned short ang; /* 0x1A */
    int dir;            /* 0x1C */
    int animFrame;      /* 0x20 */
    int modelType;      /* 0x24 */
    int motionIdx;      /* 0x28 */
    VEC dodgeVel;       /* 0x2C */
    unsigned short dodgeAng; /* 0x38 */
    short pad3A;        /* 0x3A */
    float dodgeSpeed;   /* 0x3C */
    VEC dodgePos;       /* 0x40 */
    int unk4C;          /* 0x4C */
    int state;          /* 0x50 */
    VEC shadowNrm;      /* 0x54 */
    short isSpecial;    /* 0x60 */
    short pad62;        /* 0x62 */
} PED;                  /* 0x64 = 100 bytes */

typedef struct {
    int *buf;           /* 0x00 */
    int hdr[4];         /* 0x04 */
    short count;        /* 0x14 */
    short spawned;      /* 0x16 */
    CROWD_DATA *data;   /* 0x18 */
    int id;             /* 0x1C */
    PED *peds;          /* 0x20 */
} CROWD;                /* 0x24 = 36 bytes */

typedef struct {
    float unk00;        /* 0x00 */
    float y;            /* 0x04 */
    float unk08;        /* 0x08 */
    VEC normal;         /* 0x0C */
    float groundY;      /* 0x18 */
    int attr;           /* 0x1C */
} COL2D;

typedef struct {
    char pad00[0x60];
    int splinePos;      /* 0x60 */
    int area;           /* 0x64 */
    char pad68[0x10];
    VEC pos;            /* 0x78 */
    char pad84[0x70];
    unsigned short rotY;/* 0xF4 */
    char padF6[6];
    VEC forward;        /* 0xFC */
    char pad108[0x0C];
    short steer;        /* 0x114 */
    char pad116[0x46];
    float speed;        /* 0x15C */
} CAR_DATA;

typedef struct {
    unsigned int frames;
} MOT;

extern int D_0c1ebf2c;          /* CourseMode */
extern CAR_DATA D_0c176e4c[];
extern VEC D_0c1775c0;
extern unsigned short D_0c1775da;
extern int D_0c1775e0;

extern CROWD_DATA D_0c0c7280[];
extern int D_0c0c9f30;
extern CROWD_DATA D_0c0c9f34[];
extern int D_0c0ce150[];
extern int D_0c0ce1d4[];
extern int D_0c0ce1d8[];
extern int D_0c0ce25c[];
extern int D_0c0ce260[];
extern VEC D_0c0ce3e4;

extern MOT *D_0c0d4fb8[];
extern int D_0c0d5008;
extern MOT *D_0c0d500c[];
extern int D_0c0d501c;

extern int D_0c123208[100][50];
extern VEC D_0c12ec08;
extern VEC D_0c12ec14;
extern VEC D_0c12ec20;
extern float D_0c12ec2c[];
extern void *D_0c12ec44[];
extern int D_0c12ec84[];
extern int D_0c12ecc4;

extern float D_0c2a4788;
extern int D_0c2a4c98;
extern int D_0c2a4c9c;
extern int D_0c2a4ca0;
extern float D_0c2a4ca4[16];
extern int D_0c2a4d24[100];
extern int D_0c2a4eb4;
extern int D_0c2a4eb8;
extern int D_0c2a4ebc;
extern int D_0c2a4ec0;
extern float D_0c2a4ec4;

extern int D_0c5aa038;

void *nlMalloc(int);
void *set_event(int, void (*)(CROWD *));
void nlCloseEvent(void *);
COL2D *GetCollision2D(VEC *, float);
void CalcShadow4Normal(VEC *, VEC *);
void CalcShadow2Matrix(VEC *);
int findSplineSection(int *, int *, int *);
void getPieceWindow(int *, int *, int *, int *, int, int *, int *, int *);
void humanDraw(MOT *, int, int, int);
int CheckClipping();
void Sound_Request(int, int);
int nlRand(void);
void nlCalcPoint(VEC *, VEC *);
void nlCalcVector(VEC *, VEC *);
void nlGetMatrix(float *);
void nlLoadMatrix(float *);
void nlPopMatrix(int);
void nlPushMatrix(int);
void nlPushUnitMatrix(void);
void nlRotateAY(int);
void nlRotateV(VEC *, VEC *);
void nlTranslateNV(VEC *);
void nlTranslateV(VEC *);
void nlAddVector(VEC *, VEC *);
void nlAddVector3op(VEC *, VEC *, VEC *);
float nlLength(VEC *, VEC *);
void nlOuterProduct(VEC *, VEC *, VEC *);
void nlScaleVector(VEC *, VEC *, float);
void nlSubVector3op(VEC *, VEC *, VEC *);
void nlUnitVector(VEC *);
void nlProjectScreen3D(VEC *, VEC *);
void nlObjPutUseViewMatrix(void *);

int crowdCreate(CROWD_DATA *, int);
void crowdTask(CROWD *);
int pedSpawn(CROWD *, int);
void pedInit(PED *, int);
void pedUpdate(PED *);
void pedDodgeCheck(PED *, float, float);
int pedGetSubwayFlag(void);
int pedCarNotInSubway(void);
int pedIsSpecialModel(int);
void pedDraw(PED *, float, float);
void pedStand(PED *);
void pedPickIdle(PED *);

void nd_peopleInitialize(int x)
{
    int i;

    D_0c2a4ca0 = 0;
    D_0c2a4c9c = x;
    D_0c2a4eb4 = 0;
    D_0c2a4eb8 = 0;
    D_0c2a4ebc = 12;
    for (i = 0; i < 100; i++) {
        D_0c2a4d24[i] = 0;
    }
    D_0c2a4ec0 = 0;
    D_0c2a4ec4 = 0.0f;
    D_0c2a4c98 = 0;
}

void crowdSpawn(void)
{
    VEC unused1;
    VEC unused2;
    VEC fwd;
    VEC pt;
    int sec;
    int winLen;
    int a;
    int endIdx;
    int startIdx;
    int j;
    int rem;
    int idx;
    int bit;
    int mask;
    int n;
    float dist;
    CROWD_DATA *tbl;
    CAR_DATA *car;

    pt = D_0c0ce3e4;
    j = 0;
    a = 0;
    car = D_0c176e4c;
    D_0c2a4c98 = pedGetSubwayFlag();
    if (car->area < 0)
        return;
    if (D_0c1ebf2c == 0) {
        tbl = D_0c0c7280;
    } else if (D_0c1ebf2c == 1) {
        tbl = D_0c0c9f34;
    } else {
        return;
    }
    rem = D_0c2a4c9c - D_0c2a4ca0;
    nlPushUnitMatrix();
    fwd = car->forward;
    nlUnitVector(&fwd);
    nlRotateV(&fwd, &D_0c12ec20);
    nlTranslateNV(&car->pos);
    nlGetMatrix(D_0c2a4ca4);
    if (rem > 3)
        rem = 3;
    if (rem <= 0) {
        nlPopMatrix(1);
        return;
    }
    if (D_0c1ebf2c == 0) {
        sec = findSplineSection(D_0c0ce150, D_0c0ce1d4, &car->splinePos);
        if (sec != -1) {
            getPieceWindow(&sec, D_0c0ce1d8, D_0c0ce1d4, D_0c0ce25c, D_0c0c9f30, &startIdx, &endIdx, &winLen);
            for (; j < winLen; j++) {
                idx = (startIdx + j) % D_0c0c9f30;
                nlCalcPoint(&tbl[idx].pos, &pt);
                dist = nlLength(&car->pos, &tbl[idx].pos);
                if (dist > 1000.0f && dist < 1500.0f && pt.z < 0.0f) {
                    if (CheckClipping(&tbl[idx].pos, (float)tbl[idx].rad * D_0c2a4788)) {
                        bit = idx % 32;
                        if (bit > 0)
                            mask = 1 << (bit - 1);
                        else
                            mask = 0;
                        if (mask != (D_0c2a4d24[idx >> 5] & mask)) {
                            n = crowdCreate(&tbl[idx], idx);
                            rem -= n;
                            if (rem <= 0)
                                break;
                        }
                    }
                }
            }
        }
    } else if (D_0c1ebf2c == 1) {
        while (D_0c123208[(short)car->area][a] != -1) {
            if (D_0c123208[(short)car->area][a] == 0) {
                startIdx = 0;
            } else {
                startIdx = D_0c0ce260[(D_0c123208[(short)car->area][a] - 1) % 96] + 1;
            }
            endIdx = D_0c0ce260[D_0c123208[(short)car->area][a]];
            for (idx = startIdx; idx <= endIdx; idx++) {
                nlCalcPoint(&tbl[idx].pos, &pt);
                dist = nlLength(&car->pos, &tbl[idx].pos);
                if (dist > 1000.0f && dist < 1500.0f && pt.z < 0.0f) {
                    if (CheckClipping(&tbl[idx].pos, tbl[idx].rad)) {
                        bit = idx % 32;
                        if (bit > 0)
                            mask = 1 << (bit - 1);
                        else
                            mask = 0;
                        if (mask != (D_0c2a4d24[idx >> 5] & mask)) {
                            n = crowdCreate(&tbl[idx], idx);
                            rem -= n;
                            if (rem <= 0)
                                break;
                        }
                    }
                }
            }
            a++;
        }
    }
    nlPopMatrix(1);
}

int crowdCreate(CROWD_DATA *data, int id)
{
    CROWD *ev;
    int bit;
    int mask;
    int *buf;
    int i;

    if ((ev = (CROWD *)set_event(36, crowdTask)) != 0) {
        bit = id % 32;
        if (bit > 0)
            mask = 1 << (bit - 1);
        else
            mask = 0;
        if ((buf = (int *)nlMalloc(data->count * 100 + 4)) != 0) {
            D_0c2a4d24[id >> 5] |= mask;
            ev->buf = buf;
            *buf = 0;
            ev->data = data;
            ev->peds = (PED *)(buf + 1);
            ev->count = data->count;
            ev->id = id;
            ev->spawned = 0;
            for (i = 0; i < data->count; i++) {
                ev->peds[i].state = -1;
            }
        } else {
            D_0c2a4d24[id >> 5] &= ~mask;
            nlCloseEvent(ev);
            return 0;
        }
        return ev->count;
    }
    return 0;
}

void crowdTask(CROWD *ev)
{
    VEC pt;
    CAR_DATA *car;
    int i;
    int empty;
    int spawned;
    int tries;
    float dist;

    spawned = 0;
    car = D_0c176e4c;
    for (i = empty = 0; i < ev->data->count; i++) {
        if (ev->peds[i].state >= 0) {
            if (ev->peds[i].state != 0) {
                pedUpdate(&ev->peds[i]);
            }
        } else {
            empty++;
        }
    }
    nlPushUnitMatrix();
    nlLoadMatrix(D_0c2a4ca4);
    nlCalcPoint(&ev->data->pos, &pt);
    nlPopMatrix(1);
    dist = nlLength(&ev->data->pos, &car->pos);
    if (dist < 1000.0f && pt.z < 0.0f) {
        for (tries = 0; tries < 6 && empty > 0 && spawned < ev->data->count; tries++) {
            if (ev->peds[spawned].state == -1) {
                if (pedSpawn(ev, spawned) == 1) {
                    empty--;
                    spawned++;
                    ev->spawned++;
                }
            }
        }
    } else {
        dist = 1200.0f;
        if (pt.z > dist) {
            int bit;
            int mask;
            bit = ev->id % 32;
            if (bit > 0)
                mask = 1 << (bit - 1);
            else
                mask = 0;
            D_0c2a4d24[ev->id >> 5] &= ~mask;
            D_0c2a4ca0 -= ev->spawned;
            nlCloseEvent(ev);
        }
    }
}

int pedSpawn(CROWD *ev, int idx)
{
    VEC off;
    VEC pos;
    COL2D *col;

    pos = ev->data->pos;
    if (D_0c1ebf2c == 1) {
        off.x = (float)(nlRand() % (ev->data->rad * 2) - ev->data->rad);
        off.z = (float)(nlRand() % (ev->data->rad * 2) - ev->data->rad);
    } else {
        off.x = (float)(nlRand() % 200 - 100);
        off.z = (float)(nlRand() % 200 - 100);
    }
    nlAddVector(&pos, &off);
    col = GetCollision2D(&pos, 16.5f);
    if ((D_0c1ebf2c == 1 && ((pedIsSpecialModel(ev->id) && col->attr >= 17 && col->attr != 21) ||
                             (!pedIsSpecialModel(ev->id) && (col->attr == 3 || col->attr == 5 || col->attr == 9 || col->attr == 10)))) ||
        (D_0c1ebf2c == 0 && (col->attr == 3 || col->attr == 5 || col->attr == 9 || col->attr == 10))) {
        pedInit(&ev->peds[idx], ev->id);
        ev->peds[idx].basePos = pos;
        ev->peds[idx].pos = pos;
        ev->peds[idx].basePos.y = col->groundY;
        ev->peds[idx].pos.y = col->groundY;
        ev->peds[idx].ang = ev->data->rotY;
        ev->peds[idx].baseAng = ev->peds[idx].ang;
        CalcShadow4Normal(&ev->peds[idx].shadowNrm, &col->normal);
        D_0c2a4ca0++;
        return 1;
    }
    return 0;
}

void pedInit(PED *p, int id)
{
    if (D_0c1ebf2c == 0)
        goto ok;
    if (D_0c1ebf2c != 1)
        return;
ok:
    p->dir = nlRand() % 2;
    if (p->dir == 0)
        p->dir = -1;
    p->modelType = D_0c2a4eb4;
    if (D_0c1ebf2c == 0 && id >= 161 && id <= 182) {
        D_0c2a4eb4 = nlRand() % 4 + 12;
    } else {
        D_0c2a4eb4 = (D_0c2a4eb4 + 1) % 9;
    }
    pedPickIdle(p);
    p->animFrame = 0;
    p->dodgeVel = D_0c12ec08;
    p->dodgeAng = 0;
    p->dodgeSpeed = 0.0f;
    p->dodgePos = D_0c12ec08;
    p->unk4C = 0;
    p->state = 1;
    if (D_0c1ebf2c == 1 && pedIsSpecialModel(id)) {
        p->isSpecial = 1;
    } else {
        p->isSpecial = 0;
    }
}

void pedUpdate(PED *p)
{
    VEC pos;
    VEC scr;
    float distCar;
    float distCam;
    CAR_DATA *car;

    car = D_0c176e4c;
    if (p->state == 2) {
        pos = p->dodgePos;
    } else {
        pos = p->pos;
    }
    nlPushUnitMatrix();
    nlLoadMatrix(D_0c2a4ca4);
    nlCalcPoint(&pos, &scr);
    nlPopMatrix(1);
    distCar = nlLength(&car->pos, &pos);
    pedDodgeCheck(p, distCar, scr.x);
    distCam = nlLength(&D_0c1775c0, &pos);
    nlProjectScreen3D(&pos, &scr);
    if (CheckClipping(&pos, 5.0f)) {
        if (D_0c1ebf2c == 0 || (D_0c1ebf2c == 1 && ((p->isSpecial && pedGetSubwayFlag() >= 1) || (!p->isSpecial && pedCarNotInSubway())))) {
            pedDraw(p, distCam, distCar);
        }
    }
    if (p->state == 2) {
        p->animFrame += 2;
        if (D_0c0d500c[p->motionIdx]->frames <= (unsigned int)(p->animFrame + 1)) {
            p->animFrame = D_0c0d500c[p->motionIdx]->frames - 1;
        }
    } else {
        p->animFrame++;
    }
    if (p->state == 2 && D_0c0d500c[p->motionIdx]->frames <= (unsigned int)(p->animFrame + 1)) {
        p->state = 1;
        p->animFrame = 0;
        pedPickIdle(p);
        p->dodgeAng = 0;
        p->dodgeSpeed = 0.0f;
        p->pos.x = p->dodgePos.x;
        p->pos.z = p->dodgePos.z;
        p->dodgePos = D_0c12ec08;
        p->unk4C = 0;
        p->ang = car->rotY;
    } else if (distCar > 1500.0f) {
        p->state = 0;
    } else if (distCar > 1200.0f) {
        pedStand(p);
    }
}

void pedDodgeCheck(PED *p, float dist, float dy)
{
    VEC diff;
    VEC cross;
    VEC curPos;
    VEC push;
    VEC unused;
    VEC step;
    VEC carDir;
    CAR_DATA *car;
    COL2D *col;

    car = D_0c176e4c;
    if (p->state == 2) {
        curPos = p->dodgePos;
    } else {
        curPos = p->pos;
    }
    if (dist < _builtin_fabsf(car->speed) * 15.0f + 50.0f && p->state != 2 && _builtin_fabsf(dy) < 20.0f && p->state != 2) {
        nlSubVector3op(&diff, &curPos, &car->pos);
        nlUnitVector(&diff);
        p->animFrame = 0;
        p->state = 2;
        Sound_Request(D_0c12ec84[p->modelType], 1);
        p->ang = car->rotY;
        if (p->unk4C == 0) {
            nlPushUnitMatrix();
            nlRotateAY((int)((float)car->steer / car->speed));
            nlCalcVector(&car->forward, &carDir);
            nlPopMatrix(1);
            nlOuterProduct(&diff, &carDir, &cross);
            if (cross.y * car->speed > 0.0f) {
                p->motionIdx = (nlRand() % (D_0c0d501c / 2)) * 2;
                p->dodgeAng = 0xC000;
            } else {
                p->motionIdx = (nlRand() % (D_0c0d501c / 2)) * 2 + 1;
                p->dodgeAng = 0x4000;
            }
        }
        p->dodgeSpeed = D_0c12ec2c[p->motionIdx] / (float)D_0c0d500c[p->motionIdx]->frames;
        p->dodgePos = p->pos;
    }
    if (p->state == 2) {
        nlPushUnitMatrix();
        nlRotateAY(p->dodgeAng + car->rotY);
        nlCalcPoint(&D_0c12ec14, &p->dodgeVel);
        nlPopMatrix(1);
        nlScaleVector(&step, &p->dodgeVel, p->dodgeSpeed * 2.0f);
        nlAddVector(&p->dodgePos, &step);
        col = GetCollision2D(&p->dodgePos, 16.5f);
        if (col->attr != -1 && col->attr != 2 && ((p->isSpecial && col->attr != 21) || !p->isSpecial)) {
            p->dodgePos.y = col->groundY;
            p->pos.y = col->groundY;
            CalcShadow4Normal(&p->shadowNrm, &col->normal);
        } else {
            p->state = 0;
        }
    }
    if (dist < 25.0f && _builtin_fabsf(dy) < 35.0f) {
        if (p->state == 2) {
            curPos = p->dodgePos;
        } else {
            curPos = p->pos;
        }
        nlSubVector3op(&diff, &curPos, &car->pos);
        nlUnitVector(&diff);
        nlScaleVector(&push, &diff, 25.0f);
        if (p->state == 2) {
            nlAddVector3op(&p->dodgePos, &car->pos, &push);
        } else {
            nlAddVector3op(&p->pos, &car->pos, &push);
        }
        col = GetCollision2D(&curPos, 16.5f);
        if (col->attr != -1 && col->attr != 2 && ((p->isSpecial && col->attr != 21) || !p->isSpecial)) {
            if (p->state == 2) {
                p->dodgePos.y = col->groundY;
            } else {
                p->pos.y = col->groundY;
            }
        } else {
            p->state = 0;
        }
    }
}

int pedGetSubwayFlag(void)
{
    COL2D *col;
    int attr;

    col = GetCollision2D(&D_0c176e4c[0].pos, 20.0f);
    if (col->attr != -1 && _builtin_fabsf(col->y - D_0c176e4c[0].pos.y) <= 80.0f) {
        attr = col->attr;
        D_0c12ecc4 = attr;
    } else {
        attr = D_0c12ecc4;
    }
    if (attr == 21)
        return 2;
    else if (attr >= 17)
        return 1;
    else
        return 0;
}

int pedCarNotInSubway(void)
{
    COL2D *col = GetCollision2D(&D_0c176e4c[0].pos, 20.0f);
    return col->attr != 21;
}

int pedIsSpecialModel(int id)
{
    return (id >= 486 && id <= 490) ||
        (id >= 502 && id <= 504) ||
        (id >= 630 && id <= 639) ||
        (id >= 733 && id <= 736) ||
        (id >= 786 && id <= 788) ||
        id == 590 || id == 591 || id == 687 || id == 752;
}

/* The near arm is written out twice and three arms end in their own return: SHC merges the
   copies, and this is what puts Sega's loads at the top in their order. */
void pedDraw(PED *p, float distCam, float distCar)
{
    VEC pad;
    float d1 = 300.0f;

    if (distCam < d1) {
        nlPushMatrix(0);
        if (p->state == 1) {
            nlTranslateV(&p->pos);
            if (p->dir == 1) {
                nlRotateAY(p->ang);
            } else {
                nlRotateAY(p->ang + 0x8000);
            }
            humanDraw(D_0c0d4fb8[p->motionIdx], p->modelType + 5, p->animFrame, 0);
            CalcShadow2Matrix(&p->shadowNrm);
            nlObjPutUseViewMatrix(&D_0c5aa038);
        } else if (p->state == 2) {
            nlTranslateV(&p->dodgePos);
            nlRotateAY(p->ang);
            humanDraw(D_0c0d500c[p->motionIdx], p->modelType + 5, p->animFrame, 1);
            CalcShadow2Matrix(&p->shadowNrm);
            nlObjPutUseViewMatrix(&D_0c5aa038);
        }
        nlPopMatrix(1);
        return;
    } else if (D_0c1775e0 == 6) {
        if (distCar < 300.0f) {
            nlPushMatrix(0);
            if (p->state == 1) {
                nlTranslateV(&p->pos);
                if (p->dir == 1) {
                    nlRotateAY(p->ang);
                } else {
                    nlRotateAY(p->ang + 0x8000);
                }
                humanDraw(D_0c0d4fb8[p->motionIdx], p->modelType + 5, p->animFrame, 0);
                CalcShadow2Matrix(&p->shadowNrm);
                nlObjPutUseViewMatrix(&D_0c5aa038);
            } else if (p->state == 2) {
                nlTranslateV(&p->dodgePos);
                nlRotateAY(p->ang);
                humanDraw(D_0c0d500c[p->motionIdx], p->modelType + 5, p->animFrame, 1);
                CalcShadow2Matrix(&p->shadowNrm);
                nlObjPutUseViewMatrix(&D_0c5aa038);
            }
            nlPopMatrix(1);
            return;
        } else {
            nlPushMatrix(0);
            nlTranslateV(&p->pos);
            nlRotateAY(D_0c1775da + 0x8000);
            nlObjPutUseViewMatrix(D_0c12ec44[p->modelType]);
            nlPopMatrix(1);
            return;
        }
    } else {
        nlPushMatrix(0);
        nlTranslateV(&p->pos);
        nlRotateAY(D_0c1775da + 0x8000);
        nlObjPutUseViewMatrix(D_0c12ec44[p->modelType]);
    }
    nlPopMatrix(1);
}

void pedStand(PED *p)
{
    p->state = 1;
    p->animFrame = 0;
    p->pos = p->basePos;
    p->ang = p->baseAng;
}

void pedPickIdle(PED *p)
{
    int n = D_0c0d5008;
    int m = p->modelType;

    if (m == 7 || m == 8 || m == 12 || m == 13 || m == 14 || m == 15) {
        D_0c2a4ebc = (D_0c2a4ebc + 1) % n;
        if (D_0c2a4ebc == 4) {
            D_0c2a4ebc = 12;
        }
        p->motionIdx = D_0c2a4ebc;
    } else {
        D_0c2a4eb8 = (D_0c2a4eb8 + 1) % (n - 6);
        p->motionIdx = D_0c2a4eb8;
    }
}
