/* @unit 0C031BEC-0C033374 -macsave=1 +r01 -round=zero -extra=a=400 +abs=_D_0c095ba4=0C095BA4,_D_0c095bb0=0C095BB0,_D_0c095bd4=0C095BD4,_D_0c095be0=0C095BE0 +asmfunc=colliSphereSphere,ExecColliObj,colliBoxSphere */
/* The original instructions stay in place for the functions named in +asmfunc. ExecColliObj has other branches and extra
   loads; colliBoxSphere differs in the order of instructions and in registers. colliSphereSphere is exact, but its pool stands behind
   ExecColliObj. */
/* Collision between objects: every kind of object has a list; the lists are tested against each other as boxes or spheres. */
typedef struct { float x, y, z; } VEC;
typedef struct { int on; float dist; float ang; } NEAR;
typedef struct { VEC dir; char p0c[12]; VEC spin; NEAR near; } ROT;
typedef struct COLLINODE NODE;
typedef struct { VEC pos; VEC vel; float dist; float push; int hit; int ahead; ROT *rot; NODE *node; } OBJ;
struct COLLINODE { OBJ *obj; int kind; NODE *prev; NODE *next; };
typedef struct { VEC corner[8]; VEC center; VEC half; } BOX;
typedef struct { float front, radius, mass, bounce, turn, slip; int mask; } TYPE;
typedef struct { VEC pos; VEC vel; VEC n; float depth; } HIT;
typedef void (*FUNC)(OBJ *a, OBJ *b);

extern VEC D_0c08f818[8];
extern VEC D_0c095b68;                  /* 0, 0, 0 */
extern VEC D_0c095ba4;
extern VEC D_0c095bb0;
extern VEC D_0c095bbc;
extern VEC D_0c095bd4;
extern VEC D_0c095be0;
extern TYPE D_0c0ec230[21];
extern float D_0c0ec47c[15][4];
extern float D_0c0ec56c[8][4];
extern FUNC D_0c0ec5ec[2][2];
extern int D_0c0ec5fc;
extern FUNC D_0c26c1f0[21][21];
extern NODE *D_0c26c8d4[22];
extern NODE *D_0c26c92c[22];
extern int D_0c26c984[22];
extern int D_0c26c9dc;
extern int D_0c26c9e0;                  /* kind of the first object */
extern int D_0c26c9e4;                  /* kind of the second */
extern float D_0c26c9e8;                /* distance */
extern float D_0c26c9ec;                /* largest distance that counts */
extern float D_0c26c9f0;                /* distance for a hit */
extern float D_0c26c9f4;
extern float D_0c26c9f8;
extern float D_0c26c9fc;                /* share of the push the first object takes */
extern BOX *D_0c26ca00;
extern BOX *D_0c26ca04;
extern BOX D_0c26ca08[15];
extern NODE D_0c26d110[256];
extern HIT D_0c26e110;
extern HIT D_0c26e138;

float _builtin_fabsf(float x);
float _builtin_sqrtf(float x);
void nlFree(void *p);
void nlPushUnitMatrix(void);
void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlQuickInvertMatrix(void);
void nlTranslateV(VEC *v);
void nlGetTranslate(VEC *v);
void nlCalcPoint(VEC *in, VEC *out);
void nlCalcVector(VEC *in, VEC *out);
void nlAddVector(VEC *a, VEC *b);
void nlSubVector(VEC *a, VEC *b);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlScaleVector(VEC *out, VEC *in, float s);
void nlGetAverageVector(VEC *a, VEC *b, float wa, float wb, VEC *out);
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
float nlInnerProduct(VEC *a, VEC *b);
float nlScalor(VEC *v);
float nlScalor2(VEC *v);
float nlLength(VEC *a, VEC *b);
void nlUnitVector(VEC *v);
float nlUnitVectorsd(VEC *in, VEC *out);
void MultiRot4Vec(ROT *rot);
void SetSpark(VEC *pos, VEC *vel, int n);
int CheckColliWallBox(OBJ *body, int type, float radius);

void colliBoxShapeInit(int kind, float *shape)
{
    int i;
    VEC v;
    float len;

    D_0c26ca08[kind].half.x = shape[0];
    D_0c26ca08[kind].half.y = shape[1];
    D_0c26ca08[kind].half.z = (shape[2] - shape[3]) * 0.5f;
    D_0c26ca08[kind].center.x = 0.0f;
    if (kind == 0) {
        D_0c26ca08[kind].center.y = -3.0f;
    } else {
        D_0c26ca08[kind].center.y = 0.0f;
    }
    D_0c26ca08[kind].center.z = (shape[2] + shape[3]) * 0.5f;
    v.x = D_0c26ca08[kind].half.x + -2.0f;
    v.y = D_0c26ca08[kind].half.y;
    v.z = D_0c26ca08[kind].half.z + -2.0f;
    for (i = 0; i < 8; i++) {
        D_0c26ca08[kind].corner[i].x = v.x * D_0c08f818[i].x;
        D_0c26ca08[kind].corner[i].y = v.y * D_0c08f818[i].y;
        D_0c26ca08[kind].corner[i].z = v.z * D_0c08f818[i].z;
    }
    D_0c0ec230[kind].radius = 0.0f;
    for (i = 0; i < 8; i++) {
        nlAddVector3op(&v, &D_0c26ca08[kind].corner[i], &D_0c26ca08[kind].center);
        len = nlScalor(&v);
        if (len > D_0c0ec230[kind].radius) {
            D_0c0ec230[kind].radius = len;
        }
    }
    D_0c0ec230[kind].turn /= D_0c0ec230[kind].mass;
}

void InitColliObj(int car)
{
    int i, j;

    if (D_0c0ec5fc) {
        for (i = 0; i < 15; i++) {
            colliBoxShapeInit(i, D_0c0ec47c[i]);
        }
        for (i = 0; i < 21; i++) {
            for (j = 0; j < 21; j++) {
                D_0c26c1f0[i][j] = D_0c0ec5ec[i < 15 ? 1 : 0][j < 15 ? 1 : 0];
            }
        }
        D_0c0ec5fc = 0;
    }
    colliBoxShapeInit(0, D_0c0ec56c[car]);
    for (i = 0; i < 22; i++) {
        D_0c26c8d4[i] = D_0c26c92c[i] = 0;
        D_0c26c984[i] = 0;
    }
    D_0c26c9dc = 0;
    for (i = 0; i < 256; i++) {
        D_0c26d110[i].kind = -1;
    }
}

void CleanColliObj(void)
{
    int i;
    NODE *p, *next;

    for (i = 0; i < 22; i++) {
        for (p = D_0c26c8d4[i]; p; p = next) {
            p->obj->node = 0;
            next = p->next;
            nlFree(p);
        }
    }
    for (i = 0; i < 22; i++) {
        D_0c26c8d4[i] = D_0c26c92c[i] = 0;
        D_0c26c984[i] = 0;
    }
    D_0c26c9dc = 0;
}

NODE *colliNodeAlloc(void)
{
    int i;
    NODE *p;

    p = D_0c26d110;
    for (i = 256; i != 0; i--, p++) {
        if (p->kind == -1) {
            return p;
        }
    }
    return 0;
}

void ExecColliObj(void)
{
    NODE *p;
    NODE *q;
    NODE *next;
    register OBJ *a;
    OBJ *b;
    int mask;
    FUNC func;
    TYPE *type;

    for (D_0c26c9e0 = 0; D_0c26c9e0 < 22; D_0c26c9e0++) {
        if (D_0c26c984[D_0c26c9e0]) {
            for (p = D_0c26c8d4[D_0c26c9e0]; p; p = p->next) {
                p->obj->hit = p->obj->ahead = 0;
            }
        }
    }
    if (D_0c26c984[0]) {
        D_0c26c9e0 = 0;
        D_0c26ca00 = &D_0c26ca08[0];
        a = D_0c26c8d4[0]->obj;
        type = D_0c0ec230;
        for (D_0c26c9e4 = 1; D_0c26c9e4 < 21; D_0c26c9e4++) {
            if (D_0c26c984[D_0c26c9e4] == 0) {
                continue;
            }
            mask = D_0c0ec230[D_0c26c9e0].mask & D_0c0ec230[D_0c26c9e4].mask;
            if ((mask & 0xFFFF0000) || (mask & 0xFFFF) == 0) {
                continue;
            }
            D_0c26ca04 = &D_0c26ca08[D_0c26c9e4];
            D_0c26c9f4 = type->front + D_0c0ec230[D_0c26c9e4].radius;
            D_0c26c9f8 = D_0c0ec230[D_0c26c9e4].front + type->radius;
            if (D_0c26c9f4 > D_0c26c9f8) {
                D_0c26c9ec = D_0c26c9f4;
            } else {
                D_0c26c9ec = D_0c26c9f8;
            }
            D_0c26c9f0 = D_0c0ec230[D_0c26c9e0].radius + D_0c0ec230[D_0c26c9e4].radius;
            if (D_0c26c9f0 > D_0c26c9ec) {
                D_0c26c9ec = D_0c26c9f0;
            }
            D_0c26c9fc = D_0c0ec230[D_0c26c9e4].mass / (D_0c0ec230[D_0c26c9e0].mass + D_0c0ec230[D_0c26c9e4].mass);
            func = D_0c26c1f0[D_0c26c9e0][D_0c26c9e4];
            for (p = D_0c26c8d4[D_0c26c9e4]; p; p = p->next) {
                D_0c26c9e8 = nlLength(&a->pos, &p->obj->pos);
                if (D_0c26c9ec > D_0c26c9e8) {
                    func(a, p->obj);
                }
                p->obj->dist = D_0c26c9e8;
            }
        }
        for (p = D_0c26c8d4[21]; p; p = p->next) {
            b = p->obj;
            b->dist = nlLength(&a->pos, &b->pos);
        }
    }
    for (D_0c26c9e0 = 1; D_0c26c9e0 < 21; D_0c26c9e0++) {
        if (D_0c26c984[D_0c26c9e0] == 0) {
            continue;
        }
        D_0c26ca00 = &D_0c26ca08[D_0c26c9e0];
        for (D_0c26c9e4 = D_0c26c9e0 + 1; D_0c26c9e4 < 21; D_0c26c9e4++) {
            if (D_0c26c984[D_0c26c9e4] == 0) {
                continue;
            }
            mask = D_0c0ec230[D_0c26c9e0].mask & D_0c0ec230[D_0c26c9e4].mask;
            if ((mask & 0xFFFF0000) || (mask & 0xFFFF) == 0) {
                continue;
            }
            D_0c26ca04 = &D_0c26ca08[D_0c26c9e4];
            D_0c26c9f4 = D_0c0ec230[D_0c26c9e0].front + D_0c0ec230[D_0c26c9e4].radius;
            D_0c26c9f8 = D_0c0ec230[D_0c26c9e4].front + D_0c0ec230[D_0c26c9e0].radius;
            if (D_0c26c9f4 > D_0c26c9f8) {
                D_0c26c9ec = D_0c26c9f4;
            } else {
                D_0c26c9ec = D_0c26c9f8;
            }
            D_0c26c9f0 = D_0c0ec230[D_0c26c9e0].radius + D_0c0ec230[D_0c26c9e4].radius;
            if (D_0c26c9f0 > D_0c26c9ec) {
                D_0c26c9ec = D_0c26c9f0;
            }
            D_0c26c9fc = D_0c0ec230[D_0c26c9e4].mass / (D_0c0ec230[D_0c26c9e0].mass + D_0c0ec230[D_0c26c9e4].mass);
            func = D_0c26c1f0[D_0c26c9e0][D_0c26c9e4];
            for (p = D_0c26c8d4[D_0c26c9e0]; p; p = p->next) {
                for (q = D_0c26c8d4[D_0c26c9e4]; q; q = q->next) {
                    D_0c26c9e8 = nlLength(&p->obj->pos, &q->obj->pos);
                    if (D_0c26c9ec > D_0c26c9e8) {
                        func(p->obj, q->obj);
                    }
                }
            }
        }
    }
    for (D_0c26c9e0 = 1; D_0c26c9e0 < 21; D_0c26c9e0++) {
        if (D_0c26c984[D_0c26c9e0] >= 2 && (D_0c0ec230[D_0c26c9e0].mask & 0xFFFF0000) == 0) {
            D_0c26ca00 = D_0c26ca04 = &D_0c26ca08[D_0c26c9e0];
            D_0c26c9ec = D_0c26c9f4 = D_0c26c9f8 = D_0c0ec230[D_0c26c9e0].front + D_0c0ec230[D_0c26c9e0].radius;
            D_0c26c9f0 = D_0c0ec230[D_0c26c9e0].radius * 2.0f;
            if (D_0c26c9f0 > D_0c26c9ec) {
                D_0c26c9ec = D_0c26c9f0;
            }
            D_0c26c9fc = 0.5f;
            func = D_0c26c1f0[D_0c26c9e0][D_0c26c9e0];
            D_0c26c9e4 = D_0c26c9e0;
            for (p = D_0c26c8d4[D_0c26c9e0]; next = p->next; p = next) {
                for (q = p->next; q; q = q->next) {
                    D_0c26c9e8 = nlLength(&p->obj->pos, &q->obj->pos);
                    if (D_0c26c9ec > D_0c26c9e8) {
                        func(p->obj, q->obj);
                    }
                }
            }
        }
    }
    for (D_0c26c9e0 = 0; D_0c26c9e0 < 15; D_0c26c9e0++) {
        if (D_0c26c984[D_0c26c9e0]) {
            D_0c26c9ec = D_0c0ec230[D_0c26c9e0].radius;
            for (p = D_0c26c8d4[D_0c26c9e0]; p; p = p->next) {
                if (CheckColliWallBox(p->obj, D_0c26c9e0, D_0c26c9ec)) {
                    p->obj->hit |= 0x80000000;
                }
            }
        }
    }
}

int SetColliObj(OBJ *o, int kind)
{
    NODE *p;

    if ((p = colliNodeAlloc()) == 0) {
        o->node = 0;
        o->dist = 3.4028234663852886e+38f;
        o->hit = o->ahead = 0;
        return 0;
    } else {
        if (D_0c26c92c[kind] == 0) {
            D_0c26c8d4[kind] = D_0c26c92c[kind] = p;
            p->prev = p->next = 0;
        } else {
            p->prev = D_0c26c92c[kind];
            p->next = 0;
            D_0c26c92c[kind]->next = p;
            D_0c26c92c[kind] = p;
        }
        p->obj = o;
        p->kind = kind;
        o->node = p;
        o->hit = o->ahead = 0;
        D_0c26c984[kind]++;
        D_0c26c9dc++;
        return 1;
    }
}

void KillColliObj(OBJ *o)
{
    NODE *p = o->node;
    int kind;

    if (p == 0) {
        return;
    }
    kind = p->kind;
    if (p->prev == 0) {
        D_0c26c8d4[kind] = p->next;
    } else {
        p->prev->next = p->next;
    }
    if (p->next == 0) {
        D_0c26c92c[kind] = p->prev;
    } else {
        p->next->prev = p->prev;
    }
    p->kind = -1;
    o->node = 0;
    o->dist = 3.4028234663852886e+38f;
    o->hit = o->ahead = 0;
    D_0c26c984[kind]--;
    D_0c26c9dc--;
}

void ChangeColliObj(OBJ *o, int kind)
{
    NODE *p = o->node;
    int old;

    if (p) {
        if (p->kind != kind) {
            old = p->kind;
            if (p->prev == 0) {
                D_0c26c8d4[old] = p->next;
            } else {
                p->prev->next = p->next;
            }
            if (p->next == 0) {
                D_0c26c92c[old] = p->prev;
            } else {
                p->next->prev = p->prev;
            }
            if (D_0c26c92c[kind] == 0) {
                D_0c26c8d4[kind] = D_0c26c92c[kind] = p;
                p->prev = p->next = 0;
            } else {
                p->prev = D_0c26c92c[kind];
                p->next = 0;
                D_0c26c92c[kind] = D_0c26c92c[kind]->next = p;
            }
            p->kind = kind;
            o->hit = o->ahead = 0;
            D_0c26c984[old]--;
            D_0c26c984[kind]++;
        }
    }
}

int colliObjPairHit(OBJ *a, BOX *abox, OBJ *b, BOX *bbox, HIT *hit, int second)
{
    VEC p, avg, t, d;
    ROT *arot, *brot;
    VEC *n;
    float minx, miny, minz, maxx, maxy, maxz, s;
    int i, num;

    arot = a->rot;
    brot = b->rot;
    if (second) {
        nlQuickInvertMatrix();
    } else {
        nlTranslateV(&a->pos);
        MultiRot4Vec(arot);
        nlTranslateV(&abox->center);
        nlQuickInvertMatrix();
        nlTranslateV(&b->pos);
        MultiRot4Vec(brot);
        nlTranslateV(&bbox->center);
    }
    maxx = maxy = maxz = -3.4028234663852886e+38f;
    minx = miny = minz = 3.4028234663852886e+38f;
    for (i = 0; i < 8; i++) {
        nlCalcPoint(&bbox->corner[i], &p);
        if (maxx < p.x) {
            maxx = p.x;
        } else if (p.x < minx) {
            minx = p.x;
        }
        if (p.y > maxy) {
            maxy = p.y;
        } else if (p.y < miny) {
            miny = p.y;
        }
        if (maxz < p.z) {
            maxz = p.z;
        } else if (p.z < minz) {
            minz = p.z;
        }
    }
    if (minx > abox->half.x || maxx < -abox->half.x || miny > abox->half.y || maxy < -abox->half.y
        || minz > abox->half.z || maxz < -abox->half.z) {
        return 0;
    }
    avg = D_0c095b68;
    i = num = 0;
    while (i < 8) {
        nlCalcPoint(&bbox->corner[i], &p);
        if (!(p.x > abox->half.x || p.x < -abox->half.x || p.z > abox->half.z || p.z < -abox->half.z)) {
            p.y = p.y < 0.0f ? 0.0f : p.y > abox->half.y ? abox->half.y : p.y;
            nlAddVector(&avg, &p);
            num++;
        }
        i++;
    }
    if (num) {
        nlScaleVector(&avg, &avg, 1.0f / (float)num);
        nlGetTranslate(&t);
        nlSubVector3op(&d, &avg, &t);
        hit->depth = -3.4028234663852886e+38f;
        n = &D_0c095b68;
        if (d.x > 0.0f) {
            s = (-abox->half.x - t.x) / d.x;
            if (s > hit->depth) {
                hit->depth = s;
                n = &D_0c095bb0;
            }
        } else if (d.x < 0.0f) {
            s = (abox->half.x - t.x) / d.x;
            if (s > hit->depth) {
                hit->depth = s;
                n = &D_0c095ba4;
            }
        }
        if (d.z > 0.0f) {
            s = (-abox->half.z - t.z) / d.z;
            if (s > hit->depth) {
                hit->depth = s;
                n = &D_0c095be0;
            }
        } else if (d.z < 0.0f) {
            s = (abox->half.z - t.z) / d.z;
            if (s > hit->depth) {
                hit->depth = s;
                n = &D_0c095bd4;
            }
        }
        hit->depth = nlInnerProduct(n, &d) * (1.0f - hit->depth);
        nlPushUnitMatrix();
        nlTranslateV(&a->pos);
        MultiRot4Vec(arot);
        nlTranslateV(&abox->center);
        nlCalcPoint(&avg, &hit->pos);
        nlCalcVector(n, &hit->n);
        nlCalcVector(&d, &hit->vel);
        nlPopMatrix(1);
        return 2;
    }
    return 1;
}

void colliBoxAhead(OBJ *a, OBJ *b, int kind)
{
    VEC d;
    ROT *rot = a->rot;

    nlSubVector3op(&d, &b->pos, &a->pos);
    nlUnitVector(&d);
    if (nlInnerProduct(&d, &rot->dir) > 0.939f) {
        a->ahead |= 1 << kind;
    }
}

int colliSphereSphere(OBJ *a, OBJ *b)
{
    VEC v;
    float d, s;

    if (D_0c26c9e8 == 0.0f) {
        a->pos.x += D_0c0ec230[D_0c26c9e0].radius;
        b->pos.x -= D_0c0ec230[D_0c26c9e4].radius;
    } else if (D_0c26c9e8 < D_0c26c9f0) {
        nlSubVector3op(&v, &b->pos, &a->pos);
        nlUnitVector(&v);
        d = D_0c26c9f0 - D_0c26c9e8;
        s = D_0c26c9fc * d;
        a->pos.x -= v.x * s;
        a->pos.y -= v.y * s;
        a->pos.z -= v.z * s;
        s -= d;
        b->pos.x -= v.x * s;
        b->pos.y -= v.y * s;
        b->pos.z -= v.z * s;
        d = nlInnerProduct(&v, &a->vel) - nlInnerProduct(&v, &b->vel);
        if (d > 0.0f) {
            d *= D_0c0ec230[D_0c26c9e0].bounce + D_0c0ec230[D_0c26c9e4].bounce;
            nlGetAverageVector(&a->vel, &v, 1.0f, -(D_0c26c9fc * d), &a->vel);
            nlGetAverageVector(&b->vel, &v, 1.0f, (1.0f - D_0c26c9fc) * d, &b->vel);
        }
        a->hit |= 1 << D_0c26c9e4;
        b->hit |= 1 << D_0c26c9e0;
    } else {
        if (D_0c26c9e8 < D_0c26c9f4) {
            a->ahead |= 1 << D_0c26c9e4;
        }
        if (D_0c26c9e8 < D_0c26c9f8) {
            b->ahead |= 1 << D_0c26c9e0;
        }
    }
    return 1;
}

int colliBoxBox(OBJ *a, OBJ *b)
{
    VEC pos, ra, rb, va, vb, n, push, tmp;
    int bhit, ahit;
    ROT *rot;
    NEAR *near;
    float d, s;
    int num;

    if (D_0c26c9e0 == 0) {
        rot = b->rot;
        near = &rot->near;
        if (D_0c26c9e8 < D_0c0ec230[D_0c26c9e0].front) {
            near->on = 1;
            near->dist = nlUnitVectorsd(&a->vel, &pos);
            near->dist -= nlInnerProduct(&pos, &b->vel);
        } else {
            near->on = 0;
        }
    }
    if (D_0c26c9e8 < D_0c26c9f0) {
        nlPushUnitMatrix();
        ahit = colliObjPairHit(a, D_0c26ca00, b, D_0c26ca04, &D_0c26e110, 0);
        if (ahit) {
            bhit = colliObjPairHit(b, D_0c26ca04, a, D_0c26ca00, &D_0c26e138, 1);
        } else {
            bhit = 0;
        }
        nlPopMatrix(1);
        if (ahit && bhit) {
            pos = n = push = D_0c095b68;
            if (ahit == 2) {
                nlAddVector(&n, &D_0c26e110.n);
                nlScaleVector(&tmp, &D_0c26e110.n, D_0c26e110.depth);
                nlAddVector(&push, &tmp);
                nlAddVector(&pos, &D_0c26e110.pos);
            }
            if (bhit == 2) {
                nlSubVector(&n, &D_0c26e138.n);
                nlScaleVector(&tmp, &D_0c26e138.n, D_0c26e138.depth);
                nlSubVector(&push, &tmp);
                nlAddVector(&pos, &D_0c26e138.pos);
            }
            if (ahit == 2 && bhit == 2) {
                nlScaleVector(&push, &push, 0.5f);
                nlScaleVector(&pos, &pos, 0.5f);
                nlUnitVector(&n);
            }
            nlSubVector3op(&ra, &pos, &a->pos);
            nlSubVector3op(&rb, &pos, &b->pos);
            va = a->vel;
            vb = b->vel;
            d = nlInnerProduct(&n, &va) - nlInnerProduct(&n, &vb);
            if (d > 0.0f) {
                d *= D_0c0ec230[D_0c26c9e0].bounce + D_0c0ec230[D_0c26c9e4].bounce;
                nlScaleVector(&va, &n, d);
                if (D_0c26c9e0 == 0) {
                    b->push = D_0c26c9fc * d;
                    nlUnitVectorsd((near = &b->rot->near, &a->vel), &tmp);
                    near->ang = nlInnerProduct(&tmp, &n);
                    num = (int)_builtin_fabsf(b->push * 2.0f);
                    if (near->ang < 0.1f) {
                        num += (int)_builtin_fabsf(near->ang * 20.0f) + 2;
                    }
                    if (num > 0) {
                        rot = a->rot;
                        nlPushUnitMatrix();
                        nlTranslateV(&a->pos);
                        MultiRot4Vec(rot);
                        nlPushMatrix(0);
                        nlQuickInvertMatrix();
                        nlCalcPoint(&pos, &pos);
                        nlPopMatrix(1);
                        pos.y = 5.0f;
                        nlCalcPoint(&pos, &pos);
                        nlPopMatrix(1);
                        SetSpark(&pos, &a->vel, num);
                    }
                }
                nlScaleVector(&vb, &va, D_0c26c9fc);
                s = nlInnerProduct(&n, &ra);
                s *= -s;
                s += nlScalor2(&ra);
                s = _builtin_sqrtf(s);
                s *= D_0c0ec230[D_0c26c9e0].slip / D_0c0ec230[D_0c26c9e0].radius;
                nlScaleVector(&tmp, &vb, 1.0f - s);
                nlSubVector(&a->vel, &tmp);
                nlOuterProduct(&ra, &vb, &tmp);
                nlScaleVector(&tmp, &tmp, s * D_0c0ec230[D_0c26c9e0].turn);
                rot = a->rot;
                nlSubVector(&rot->spin, &tmp);
                nlScaleVector(&vb, &va, 1.0f - D_0c26c9fc);
                s = nlInnerProduct(&n, &rb);
                s *= -s;
                s += nlScalor2(&rb);
                s = _builtin_sqrtf(s);
                s *= D_0c0ec230[D_0c26c9e4].slip / D_0c0ec230[D_0c26c9e4].radius;
                nlScaleVector(&tmp, &vb, 1.0f - s);
                nlAddVector(&b->vel, &tmp);
                nlOuterProduct(&rb, &vb, &tmp);
                nlScaleVector(&tmp, &tmp, s * D_0c0ec230[D_0c26c9e4].turn);
                rot = b->rot;
                nlAddVector(&rot->spin, &tmp);
            }
            nlScaleVector(&tmp, &push, D_0c26c9fc);
            nlAddVector(&a->pos, &tmp);
            nlScaleVector(&tmp, &push, 1.0f - D_0c26c9fc);
            nlSubVector(&b->pos, &tmp);
            a->hit |= 1 << D_0c26c9e4;
            b->hit |= 1 << D_0c26c9e0;
            return 1;
        }
    }
    if (D_0c26c9e8 < D_0c26c9f4) {
        colliBoxAhead(a, b, D_0c26c9e4);
    }
    if (D_0c26c9e8 < D_0c26c9f8) {
        colliBoxAhead(b, a, D_0c26c9e0);
    }
    return 1;
}

int colliBoxSphere(OBJ *a, OBJ *b)
{
    VEC p, push, n;
    ROT *rot;
    VEC *side;
    float r, x, y, z, d;

    if (D_0c26c9e8 < D_0c26c9f0) {
        rot = a->rot;
        r = D_0c0ec230[D_0c26c9e4].radius;
        x = r + D_0c26ca00->half.x;
        y = r + D_0c26ca00->half.y;
        z = r + D_0c26ca00->half.z;
        nlPushUnitMatrix();
        nlTranslateV(&a->pos);
        MultiRot4Vec(rot);
        nlTranslateV(&D_0c26ca00->center);
        nlPushMatrix(0);
        nlQuickInvertMatrix();
        nlCalcPoint(&b->pos, &p);
        nlPopMatrix(1);
        if (!(p.x > -x && p.x < x && p.y > 0.0f && p.y < y && p.z > -z && p.z < z)) {
            nlPopMatrix(1);
            if (D_0c26c9e8 < D_0c26c9f4) {
                colliBoxAhead(a, b, D_0c26c9e4);
            }
            if (D_0c26c9e8 < D_0c26c9f8) {
                b->ahead |= 1 << D_0c26c9e0;
            }
            return 1;
        }
        r += r;
        side = 0;
        if (p.x > 0.0f) {
            x -= p.x;
            if (r > x) {
                side = &D_0c095ba4;
            }
        } else {
            x += p.x;
            if (r > x) {
                side = &D_0c095bb0;
            }
        }
        if (p.z > 0.0f) {
            z -= p.z;
            if (r > z) {
                x = z;
                side = &D_0c095bd4;
            }
        } else {
            z += p.z;
            if (x > z) {
                x = z;
                side = &D_0c095be0;
            }
        }
        if (side == 0) {
            side = &D_0c095bbc;
            x = y - p.y;
        }
        nlCalcVector(side, &n);
        nlPopMatrix(1);
        nlScaleVector(&push, &n, x);
        nlAddVector(&b->pos, &push);
        d = nlInnerProduct(&n, &a->vel) - nlInnerProduct(&n, &b->vel);
        if (d > 0.0f) {
            d = d * (D_0c0ec230[D_0c26c9e0].bounce + D_0c0ec230[D_0c26c9e4].bounce);
            nlGetAverageVector(&a->vel, &n, 1.0f, -(D_0c26c9fc * d), &a->vel);
            nlGetAverageVector(&b->vel, &n, 1.0f, (1.0f - D_0c26c9fc) * d, &b->vel);
        }
        if (D_0c26c9e0 == 0) {
            b->push = D_0c26c9fc * d;
        }
        a->hit |= 1 << D_0c26c9e4;
        b->hit |= 1 << D_0c26c9e0;
        return 1;
    }
    if (D_0c26c9e8 < D_0c26c9f4) {
        colliBoxAhead(a, b, D_0c26c9e4);
    }
    if (D_0c26c9e8 < D_0c26c9f8) {
        b->ahead |= 1 << D_0c26c9e0;
    }
    return 1;
}
