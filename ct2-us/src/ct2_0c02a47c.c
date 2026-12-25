/* @unit 0C02A47C-0C02B3C4 -macsave=1 +res00 +asmfunc=FUN_0c02a798 */
/* Crazy Taxi 2 US 0C02A47C-0C02B3C4: collision between objects.
 * From ct1_0c031ee4.c (Crazy Taxi 1).
 * FUN_0c02a798 stays Sega's bytes: the compiler keeps 0xFFFF0000 in a register for both loops, Sega's loads it at each use. */
/* Collision between objects: every kind of object has a list; the lists are tested against each other as boxes or spheres. */
typedef struct { float x, y, z; } VEC;
typedef struct { int on; float dist; float ang; } NEAR;
typedef struct { VEC dir; char p0c[12]; VEC spin; NEAR near; } ROT;
typedef struct COLLINODE NODE;
typedef struct { VEC pos; VEC vel; float dist; float push; int hit; int ahead; ROT *rot; NODE *node; } OBJ;
struct COLLINODE { OBJ *obj; int kind; NODE *prev; NODE *next; };
typedef struct { VEC corner[8]; VEC center; VEC half; } BOX;
typedef struct { float front, radius, side, mass, bounce, turn, slip; int mask; } TYPE;
typedef struct { VEC pos; VEC vel; VEC n; float depth; } HIT;
typedef void (*FUNC)(OBJ *a, OBJ *b);

extern VEC D_0c0a0300[8];
extern VEC D_0c0a3438;
extern TYPE D_0c126844[26];
extern float D_0c126b84[20][4];
extern float D_0c126cc4[8][4];
extern FUNC D_0c126e44[2][2];
extern int D_0c126e54;
extern FUNC D_0c26f35c[26][26];
extern NODE *D_0c26fdec[27];
extern NODE *D_0c26fe58[27];
extern int D_0c26fec4[27];
extern int D_0c26ff30;
extern int D_0c26ff34;                  /* kind of the first object */
extern int D_0c26ff38;                  /* kind of the second */
extern float D_0c26ff3c;                /* distance */
extern float D_0c26ff40;                /* largest distance that counts */
extern float D_0c26ff44;                /* distance for a hit */
extern float D_0c26ff48;
extern float D_0c26ff4c;
extern float D_0c26ff50;                /* share of the push the first object takes */
extern BOX *D_0c26ff54;
extern BOX *D_0c26ff58;
extern BOX D_0c26ff5c[20];
extern NODE D_0c2708bc[256];
extern VEC D_0c0a33cc;                  /* 0, 0, 0 */
extern VEC D_0c0a3408, D_0c0a3414, D_0c0a3420, D_0c0a3444;
extern HIT D_0c0a02d8;
extern HIT D_0c2718bc;
extern HIT D_0c2718e4;

float _builtin_fabsf(float x);
float _builtin_sqrtf(float x);
void nlFree(void *p);
void FUN_0c073360(void);
void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlQuickInvertMatrix(void);
void FUN_0c073a60(VEC *v);
void FUN_0c072600(VEC *v);
void FUN_0c072230(VEC *in, VEC *out);
void FUN_0c072290(VEC *in, VEC *out);
void nlAddVector(VEC *a, VEC *b);
void nlSubVector(VEC *a, VEC *b);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void FUN_0c073c40(VEC *out, VEC *in, float s);
void nlGetAverageVector(VEC *a, VEC *b, float wa, float wb, VEC *out);
void nlOuterProduct(VEC *a, VEC *b, VEC *out);
float FUN_0c073b40(VEC *a, VEC *b);
float FUN_0c073c60(VEC *v);
float nlLength(VEC *a, VEC *b);
void FUN_0c073e10(VEC *v);
float nlUnitVectorsd(VEC *in, VEC *out);
void MultiRot4Vec(ROT *rot);
void SetSpark(VEC *pos, VEC *vel, int n);
int FUN_0c02c068(OBJ *body, int type, float radius);

void FUN_0c02a470(int kind, float *shape)
{
    int i;
    VEC v;
    float len;

    D_0c26ff5c[kind].half.x = shape[0];
    D_0c26ff5c[kind].half.y = shape[1];
    D_0c26ff5c[kind].half.z = (shape[2] - shape[3]) * 0.5f;
    D_0c26ff5c[kind].center.x = 0.0f;
    if (kind == 0) {
        D_0c26ff5c[kind].center.y = -3.0f;
    } else {
        D_0c26ff5c[kind].center.y = 0.0f;
    }
    D_0c26ff5c[kind].center.z = (shape[2] + shape[3]) * 0.5f;
    v.x = D_0c26ff5c[kind].half.x + -2.0f;
    v.y = D_0c26ff5c[kind].half.y;
    v.z = D_0c26ff5c[kind].half.z + -2.0f;
    for (i = 0; i < 8; i++) {
        D_0c26ff5c[kind].corner[i].x = v.x * D_0c0a0300[i].x;
        D_0c26ff5c[kind].corner[i].y = v.y * D_0c0a0300[i].y;
        D_0c26ff5c[kind].corner[i].z = v.z * D_0c0a0300[i].z;
    }
    D_0c126844[kind].radius = 0.0f;
    for (i = 0; i < 8; i++) {
        nlAddVector3op(&v, &D_0c26ff5c[kind].corner[i], &D_0c26ff5c[kind].center);
        len = FUN_0c073c60(&v);
        if (len > D_0c126844[kind].radius) {
            D_0c126844[kind].radius = len;
        }
    }
    if (kind >= 12 && kind <= 16) D_0c126844[kind].side = shape[1];
    else D_0c126844[kind].side = D_0c126844[kind].radius;
    D_0c126844[kind].turn /= D_0c126844[kind].mass;
}

void FUN_0c02a5ca(int car)
{
    int i, j;

    D_0c2718bc = D_0c0a02d8;
    D_0c2718e4 = D_0c0a02d8;
    if (D_0c126e54) {
        for (i = 0; i < 20; i++) {
            FUN_0c02a470(i, D_0c126b84[i]);
        }
        for (i = 0; i < 26; i++) {
            for (j = 0; j < 26; j++) {
                D_0c26f35c[i][j] = D_0c126e44[i < 20 ? 1 : 0][j < 20 ? 1 : 0];
            }
        }
        D_0c126e54 = 0;
    }
    D_0c126844[0].turn = 1.0f;
    FUN_0c02a470(0, D_0c126cc4[car]);
    for (i = 0; i < 27; i++) {
        D_0c26fdec[i] = D_0c26fe58[i] = 0;
        D_0c26fec4[i] = 0;
    }
    D_0c26ff30 = 0;
    for (i = 0; i < 256; i++) {
        D_0c2708bc[i].kind = -1;
    }
}

void FUN_0c02a6f4(void)
{
    int i;
    NODE *p, *next;

    for (i = 0; i < 27; i++) {
        for (p = D_0c26fdec[i]; p; p = next) {
            p->obj->node = 0;
            next = p->next;
            nlFree(p);
        }
    }
    for (i = 0; i < 27; i++) {
        D_0c26fdec[i] = D_0c26fe58[i] = 0;
        D_0c26fec4[i] = 0;
    }
    D_0c26ff30 = 0;
}

NODE *colliNodeAlloc(void)
{
    int i;
    NODE *p;

    p = D_0c2708bc;
    for (i = 256; i != 0; i--, p++) {
        if (p->kind == -1) {
            return p;
        }
    }
    return 0;
}

void FUN_0c02a798(void)
{
    NODE *p;
    NODE *q;
    NODE *next;
    register OBJ *a;
    OBJ *b;
    int mask;
    FUNC func;
    TYPE *type;

    for (D_0c26ff34 = 0; D_0c26ff34 < 27; D_0c26ff34++) {
        if (D_0c26fec4[D_0c26ff34]) {
            for (p = D_0c26fdec[D_0c26ff34]; p; p = p->next) {
                p->obj->hit = p->obj->ahead = 0;
            }
        }
    }
    if (D_0c26fec4[0]) {
        D_0c26ff34 = 0;
        D_0c26ff54 = &D_0c26ff5c[0];
        a = D_0c26fdec[0]->obj;
        type = D_0c126844;
        for (D_0c26ff38 = 1; D_0c26ff38 < 26; D_0c26ff38++) {
            if (D_0c26fec4[D_0c26ff38] == 0) {
                continue;
            }
            mask = D_0c126844[D_0c26ff34].mask & D_0c126844[D_0c26ff38].mask;
            if (mask & 0xFFFF0000) {
                continue;
            }
            if ((mask & 0xFFFF) == 0) {
                continue;
            }
            D_0c26ff58 = &D_0c26ff5c[D_0c26ff38];
            D_0c26ff48 = type->front + D_0c126844[D_0c26ff38].radius;
            D_0c26ff4c = D_0c126844[D_0c26ff38].front + type->radius;
            if (D_0c26ff48 > D_0c26ff4c) {
                D_0c26ff40 = D_0c26ff48;
            } else {
                D_0c26ff40 = D_0c26ff4c;
            }
            D_0c26ff44 = D_0c126844[D_0c26ff34].radius + D_0c126844[D_0c26ff38].radius;
            if (D_0c26ff44 > D_0c26ff40) {
                D_0c26ff40 = D_0c26ff44;
            }
            D_0c26ff50 = D_0c126844[D_0c26ff38].mass / (D_0c126844[D_0c26ff34].mass + D_0c126844[D_0c26ff38].mass);
            func = D_0c26f35c[D_0c26ff34][D_0c26ff38];
            for (p = D_0c26fdec[D_0c26ff38]; p; p = p->next) {
                D_0c26ff3c = nlLength(&a->pos, &p->obj->pos);
                if (D_0c26ff40 > D_0c26ff3c) {
                    func(a, p->obj);
                }
                p->obj->dist = D_0c26ff3c;
            }
        }
        for (p = D_0c26fdec[26]; p; p = p->next) {
            b = p->obj;
            b->dist = nlLength(&a->pos, &b->pos);
        }
    }
    for (D_0c26ff34 = 1; D_0c26ff34 < 26; D_0c26ff34++) {
        if (D_0c26fec4[D_0c26ff34] == 0) {
            continue;
        }
        D_0c26ff54 = &D_0c26ff5c[D_0c26ff34];
        for (D_0c26ff38 = D_0c26ff34 + 1; D_0c26ff38 < 26; D_0c26ff38++) {
            if (D_0c26fec4[D_0c26ff38] == 0) {
                continue;
            }
            mask = D_0c126844[D_0c26ff34].mask & D_0c126844[D_0c26ff38].mask;
            if (mask & 0xFFFF0000) {
                continue;
            }
            if ((mask & 0xFFFF) == 0) {
                continue;
            }
            D_0c26ff58 = &D_0c26ff5c[D_0c26ff38];
            D_0c26ff48 = D_0c126844[D_0c26ff34].front + D_0c126844[D_0c26ff38].radius;
            D_0c26ff4c = D_0c126844[D_0c26ff38].front + D_0c126844[D_0c26ff34].radius;
            if (D_0c26ff48 > D_0c26ff4c) {
                D_0c26ff40 = D_0c26ff48;
            } else {
                D_0c26ff40 = D_0c26ff4c;
            }
            D_0c26ff44 = D_0c126844[D_0c26ff34].radius + D_0c126844[D_0c26ff38].radius;
            if (D_0c26ff44 > D_0c26ff40) {
                D_0c26ff40 = D_0c26ff44;
            }
            D_0c26ff50 = D_0c126844[D_0c26ff38].mass / (D_0c126844[D_0c26ff34].mass + D_0c126844[D_0c26ff38].mass);
            func = D_0c26f35c[D_0c26ff34][D_0c26ff38];
            for (p = D_0c26fdec[D_0c26ff34]; p; p = p->next) {
                for (q = D_0c26fdec[D_0c26ff38]; q; q = q->next) {
                    D_0c26ff3c = nlLength(&p->obj->pos, &q->obj->pos);
                    if (D_0c26ff40 > D_0c26ff3c) {
                        func(p->obj, q->obj);
                    }
                }
            }
        }
    }
    for (D_0c26ff34 = 1; D_0c26ff34 < 26; D_0c26ff34++) {
        if (D_0c26fec4[D_0c26ff34] >= 2 && (D_0c126844[D_0c26ff34].mask & 0xFFFF0000) == 0) {
            D_0c26ff54 = D_0c26ff58 = &D_0c26ff5c[D_0c26ff34];
            D_0c26ff40 = D_0c26ff48 = D_0c26ff4c = D_0c126844[D_0c26ff34].front + D_0c126844[D_0c26ff34].radius;
            D_0c26ff44 = D_0c126844[D_0c26ff34].radius * 2.0f;
            if (D_0c26ff44 > D_0c26ff40) {
                D_0c26ff40 = D_0c26ff44;
            }
            D_0c26ff50 = 0.5f;
            func = D_0c26f35c[D_0c26ff34][D_0c26ff34];
            D_0c26ff38 = D_0c26ff34;
            for (p = D_0c26fdec[D_0c26ff34]; next = p->next; p = next) {
                for (q = p->next; q; q = q->next) {
                    D_0c26ff3c = nlLength(&p->obj->pos, &q->obj->pos);
                    if (D_0c26ff40 > D_0c26ff3c) {
                        func(p->obj, q->obj);
                    }
                }
            }
        }
    }
    for (D_0c26ff34 = 0; D_0c26ff34 < 20; D_0c26ff34++) {
        if (D_0c26fec4[D_0c26ff34]) {
            D_0c26ff40 = D_0c126844[D_0c26ff34].radius;
            for (p = D_0c26fdec[D_0c26ff34]; p; p = p->next) {
                if (FUN_0c02c068(p->obj, D_0c26ff34, D_0c26ff40)) {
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
        if (D_0c26fe58[kind] == 0) {
            D_0c26fdec[kind] = D_0c26fe58[kind] = p;
            p->prev = p->next = 0;
        } else {
            p->prev = D_0c26fe58[kind];
            p->next = 0;
            D_0c26fe58[kind]->next = p;
            D_0c26fe58[kind] = p;
        }
        p->obj = o;
        p->kind = kind;
        o->node = p;
        o->hit = o->ahead = 0;
        D_0c26fec4[kind]++;
        D_0c26ff30++;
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
        D_0c26fdec[kind] = p->next;
    } else {
        p->prev->next = p->next;
    }
    if (p->next == 0) {
        D_0c26fe58[kind] = p->prev;
    } else {
        p->next->prev = p->prev;
    }
    p->kind = -1;
    o->node = 0;
    o->dist = 3.4028234663852886e+38f;
    o->hit = o->ahead = 0;
    D_0c26fec4[kind]--;
    D_0c26ff30--;
}

void ChangeColliObj(OBJ *o, int kind)
{
    NODE *p = o->node;
    int old;

    if (p) {
        if (p->kind != kind) {
            old = p->kind;
            if (p->prev == 0) {
                D_0c26fdec[old] = p->next;
            } else {
                p->prev->next = p->next;
            }
            if (p->next == 0) {
                D_0c26fe58[old] = p->prev;
            } else {
                p->next->prev = p->prev;
            }
            if (D_0c26fe58[kind] == 0) {
                D_0c26fdec[kind] = D_0c26fe58[kind] = p;
                p->prev = p->next = 0;
            } else {
                p->prev = D_0c26fe58[kind];
                p->next = 0;
                D_0c26fe58[kind] = D_0c26fe58[kind]->next = p;
            }
            p->kind = kind;
            o->hit = o->ahead = 0;
            D_0c26fec4[old]--;
            D_0c26fec4[kind]++;
        }
    }
}

int FUN_0c02ae3c(OBJ *a, BOX *abox, OBJ *b, BOX *bbox, HIT *hit, int second)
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
        FUN_0c073a60(&a->pos);
        MultiRot4Vec(arot);
        FUN_0c073a60(&abox->center);
        nlQuickInvertMatrix();
        FUN_0c073a60(&b->pos);
        MultiRot4Vec(brot);
        FUN_0c073a60(&bbox->center);
    }
    maxx = maxy = maxz = -3.4028234663852886e+38f;
    minx = miny = minz = 3.4028234663852886e+38f;
    for (i = 0; i < 8; i++) {
        FUN_0c072230(&bbox->corner[i], &p);
        if (maxx < p.x) {
            maxx = p.x;
        } else if (p.x < minx) {
            minx = p.x;
        }
        if (p.y > maxy) {
            maxy = p.y;
        } else if (miny > p.y) {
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
    avg = D_0c0a33cc;
    for (i = num = 0; i < 8; i = i + 1) {
        FUN_0c072230(&bbox->corner[i], &p);
        if (!(p.x > abox->half.x || p.x < -abox->half.x || p.z > abox->half.z || p.z < -abox->half.z)) {
            p.y = p.y < 0.0f ? 0.0f : p.y > abox->half.y ? abox->half.y : p.y;
            nlAddVector(&avg, &p);
            num++;
        }
    }
    if (num) {
        FUN_0c073c40(&avg, &avg, 1.0f / (float)num);
        FUN_0c072600(&t);
        nlSubVector3op(&d, &avg, &t);
        n = &D_0c0a33cc;
        hit->depth = -3.4028234663852886e+38f;
        if (d.x > 0.0f) {
            s = (-abox->half.x - t.x) / d.x;
            if (s > hit->depth) {
                hit->depth = s;
                n = &D_0c0a3414;
            }
        } else if (d.x < 0.0f) {
            s = (abox->half.x - t.x) / d.x;
            if (s > hit->depth) {
                hit->depth = s;
                n = &D_0c0a3408;
            }
        }
        if (d.z > 0.0f) {
            s = (-abox->half.z - t.z) / d.z;
            if (s > hit->depth) {
                hit->depth = s;
                n = &D_0c0a3444;
            }
        } else if (d.z < 0.0f) {
            s = (abox->half.z - t.z) / d.z;
            if (s > hit->depth) {
                hit->depth = s;
                n = &D_0c0a3438;
            }
        }
        hit->depth = FUN_0c073b40(n, &d) * (1.0f - hit->depth);
        FUN_0c073360();
        FUN_0c073a60(&a->pos);
        MultiRot4Vec(arot);
        FUN_0c073a60(&abox->center);
        FUN_0c072230(&avg, &hit->pos);
        FUN_0c072290(n, &hit->n);
        FUN_0c072290(&d, &hit->vel);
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
    FUN_0c073e10(&d);
    if (FUN_0c073b40(&d, &rot->dir) > 0.939f) {
        a->ahead |= 1 << kind;
    }
}

int FUN_0c02b1ca(OBJ *a, OBJ *b)
{
    VEC v;
    float d, s;

    if (D_0c26ff3c == 0.0f) {
        a->pos.x += D_0c126844[D_0c26ff34].radius;
        b->pos.x -= D_0c126844[D_0c26ff38].radius;
    } else if (D_0c26ff3c < D_0c26ff44) {
        nlSubVector3op(&v, &b->pos, &a->pos);
        FUN_0c073e10(&v);
        d = D_0c26ff44 - D_0c26ff3c;
        s = D_0c26ff50 * d;
        a->pos.x -= v.x * s;
        a->pos.y -= v.y * s;
        a->pos.z -= v.z * s;
        s -= d;
        b->pos.x -= v.x * s;
        b->pos.y -= v.y * s;
        b->pos.z -= v.z * s;
        d = FUN_0c073b40(&v, &a->vel) - FUN_0c073b40(&v, &b->vel);
        if (d > 0.0f) {
            d *= D_0c126844[D_0c26ff34].bounce + D_0c126844[D_0c26ff38].bounce;
            nlGetAverageVector(&a->vel, &v, 1.0f, -(D_0c26ff50 * d), &a->vel);
            nlGetAverageVector(&b->vel, &v, 1.0f, (1.0f - D_0c26ff50) * d, &b->vel);
        }
        a->hit |= 1 << D_0c26ff38;
        b->hit |= 1 << D_0c26ff34;
    } else {
        if (D_0c26ff3c < D_0c26ff48) {
            a->ahead |= 1 << D_0c26ff38;
        }
        if (D_0c26ff3c < D_0c26ff4c) {
            b->ahead |= 1 << D_0c26ff34;
        }
    }
    return 1;
}
