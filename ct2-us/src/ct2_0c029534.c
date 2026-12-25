/* @unit 0C029534-0C02A47C -macsave=1 +res00 */
/* Crazy Taxi 2 US: the course collision: the polygons of the course sit in a grid of cells, and these functions find what a move, a
   point or an area meets. Based on our Crazy Taxi 1 file ct1-us/src/ct1_0c030cc4.c.
   New in this game: the answers of GetCollision are one struct, and a move that keeps meeting walls at once stops after 50 times. */

typedef struct { float x, y, z; } VEC;
typedef struct { float x, z; } VEC2;
typedef struct { VEC n; float d; float r; VEC p[4]; int kind; int nvert; } POLY;
typedef struct { float ymin, ymax; short npoly, nfloor; POLY *list[1]; } CELL;
typedef struct { int x, z; int p08[2]; int w; int p14; int num; float size; } GRID;
typedef struct { VEC pos; VEC n; float t; int kind; } RESULT;     /* t: part of the move, or the height */
typedef struct { RESULT first, last; int kinds; } MOVE;               /* what a move met first and last, and a bit for each kind */
typedef struct { POLY *poly; float speed; float t; } HIT;
typedef struct { VEC pos; VEC vel; float radius, len, reach; } QUERY;

/* names of these functions elsewhere in this repo */
#define InitCollision                FUN_0c029528
#define InitCollisionExtra           FUN_0c029574
#define GetCollision                 FUN_0c0295c0
#define GetCollisionFirst            FUN_0c0297f4
#define FindCollisionHit             FUN_0c029866
#define CheckCollisionPoly           FUN_0c029962
#define GetCollision2D               FUN_0c029b12
#define GetCollision2DHeight         FUN_0c029c96
#define PutGrid                      FUN_0c02a326
#define nlScalor                     FUN_0c073c60
#define nlPushUnitMatrix             FUN_0c073360
#define nlTranslateNV                FUN_0c073a40
#define nlInnerProduct               FUN_0c073b40
#define nlCalcPoint                  FUN_0c072230
#define nlSingleLine                 FUN_0c078800
#define PutCollisionPoly             FUN_0c02cf88

extern int D_0c1ea81c;
extern int D_0c1ea840;
extern CELL **D_0c26f02c;
extern GRID D_0c26f030;
extern GRID D_0c111ee8[], D_0c1121e8[];
extern GRID D_0c1124e8[];
extern CELL **D_0c126808[];
extern int D_0c09e62c[];
extern int D_0c09e664;                  /* number of extra courses */
extern int D_0c126840;
extern float (*D_0c26f050)[7];          /* the first float of a kind: how much it bounces */
extern float D_0c111f48[][7], D_0c112248[][7], D_0c112868[][7];
extern MOVE D_0c26f054, D_0c09e5e8;
extern int D_0c26f098;
#define WORD(d, i) (((float *)&(d))[i])
extern float D_0c26f09c;                /* what GetCollisionFirst met */
extern float D_0c26f0a0;
extern float D_0c26f0a4;
extern VEC D_0c26f0a8;
extern float D_0c26f0b4;
extern int D_0c26f0b8;
extern float D_0c26f0bc;                /* the ground under a point */
extern float D_0c26f0c0;
extern float D_0c26f0c4;
extern VEC D_0c26f0c8;
extern float D_0c26f0d4;
extern int D_0c26f0d8;
extern POLY *D_0c26f0dc[];
extern float D_0c26f21c[];
extern CELL *D_0c26efdc[10];
extern float D_0c26f004[10];
extern VEC D_0c09e668;
extern int D_0c09e674[9][9];
extern VEC2 D_0c09e7b8[25][4];
extern VEC2 D_0c09f6d8[96][4];

void FUN_0c02bbbc(void);
void FUN_0c02bcf8(int no);
float nlScalor(VEC *v);
float nlLength(VEC *a, VEC *b);
float nlFloor(float x);
float nlInnerProduct(VEC *a, VEC *b);
void nlPushUnitMatrix(void);
void nlUnitVectorsd(VEC *in, VEC *out);
void nlRotateV(VEC *v, VEC *up);
void nlTranslateNV(VEC *v);
void nlPopMatrix(int n);
void nlCalcPoint(VEC *in, VEC *out);
void nlSingleLine(VEC *a, VEC *b, unsigned int color);
void PutGridPoly(int x, int z, float ymin, float ymax, float size);
void PutCollisionPoly(POLY *poly);

int FindCollisionHit(VEC *pos, VEC *vel, HIT *hit, float radius);
int CheckCollisionPoly(QUERY *q, POLY *poly, HIT *hit);
int GetCollision2DHeight(VEC *pos, POLY *poly, float *height);
int Check2DAreaEdge(VEC *pos, VEC *a, VEC *b);
int isPosInArea(VEC *pos, VEC2 *area);
int CheckAreaGrid(VEC *pos, int start);
void MakeCollisionCellList(VEC *pos, VEC *vel);

void InitCollision(void)
{
    D_0c26f054 = D_0c09e5e8;
    switch (D_0c1ea81c) {
    default:
    case 0:
        D_0c26f02c = (CELL **)0xcb60000;
        D_0c26f030 = D_0c111ee8[0];
        D_0c26f050 = D_0c111f48;
        break;
    case 1:
    case 2:
        D_0c26f02c = (CELL **)0xcb60000;
        D_0c26f030 = D_0c1121e8[0];
        D_0c26f050 = D_0c112248;
        break;
    }
    FUN_0c02bbbc();
}

void InitCollisionExtra(int no)
{
    if (no < 0) {
        InitCollision();
    } else {
    if (no >= D_0c09e664) no = 0;
    D_0c26f054 = D_0c09e5e8;
    D_0c26f02c = D_0c126808[no];
    D_0c26f030 = D_0c1124e8[D_0c09e62c[no]];
    D_0c26f050 = D_0c112868;
    FUN_0c02bcf8(no);
    }
}

RESULT *GetCollision(VEC *pos, VEC *vel, float rest, float radius)
{
    HIT hit;
    VEC p;
    VEC v;
    float left, t, s;
    int i, kinds;
    POLY *poly;

    v = *vel;
    p = *pos;
    left = 1.0f;
    hit.t = 1.0f;
    kinds = 0;
    D_0c26f098 = 50;
    for (i = 0; ; i++) {
        if (FindCollisionHit(&p, &v, &hit, radius)) {
            t = hit.t;
            if (t == 0.0f && --D_0c26f098 <= 0) break;
            poly = hit.poly;
            p.x += t * v.x;
            p.y += t * v.y;
            p.z += t * v.z;
            s = -(hit.speed * (1.0f + rest * D_0c26f050[poly->kind][0]));
            v.x += s * poly->n.x;
            v.y += s * poly->n.y;
            v.z += s * poly->n.z;
            if (i == 0) {
                D_0c26f054.first.pos = p;
                D_0c26f054.first.n = poly->n;
                D_0c26f054.first.t = t;
                D_0c26f054.first.kind = poly->kind;
            }
            left -= t;
            hit.t = left;
            kinds |= 1 << hit.poly->kind;
        } else {
            if (i != 0) {
                t = hit.t;
                D_0c26f054.last.pos = p;
                D_0c26f054.last.n = hit.poly->n;
                D_0c26f054.last.t = t;
                D_0c26f054.last.kind = hit.poly->kind;
            } else {
                t = 1.0f;
                D_0c26f054.first.kind = D_0c26f054.last.kind = -1;
            }
            p.x += t * v.x;
            p.y += t * v.y;
            p.z += t * v.z;
            break;
        }
    }
    *pos = p;
    *vel = v;
    D_0c26f054.kinds = kinds;
    return (RESULT *)&D_0c26f054;
}

RESULT *GetCollisionFirst(VEC *pos, VEC *vel, float radius)
{
    HIT hit;
    float t;

    hit.t = 1.0f;
    if (FindCollisionHit(pos, vel, &hit, radius)) {
        t = hit.t;
        D_0c26f09c = pos->x + t * vel->x;
        D_0c26f0a0 = pos->y + t * vel->y;
        D_0c26f0a4 = pos->z + t * vel->z;
        D_0c26f0a8 = hit.poly->n;
        D_0c26f0b4 = t;
        D_0c26f0b8 = hit.poly->kind;
    } else {
        D_0c26f0b8 = -1;
    }
    return (RESULT *)&D_0c26f09c;
}

int FindCollisionHit(VEC *pos, VEC *vel, HIT *hit, float radius)
{
    QUERY q;
    VEC dir;
    CELL *cell;
    POLY **list;
    float len, t;
    int i, n, found;

    len = nlScalor(vel);
    if (len == 0.0f) {
        return 0;
    }
    q.pos = *pos;
    q.vel = *vel;
    q.len = len;
    q.reach = radius + len;
    q.radius = radius;
    nlPushUnitMatrix();
    nlUnitVectorsd(vel, &dir);
    nlRotateV(&dir, &D_0c09e668);
    nlTranslateNV(pos);
    MakeCollisionCellList(pos, vel);
    for (t = hit->t, i = 0, found = 0; i < 10; i++) {
        cell = D_0c26efdc[i];
        if (cell == 0) {
            break;
        }
        for (n = cell->npoly, list = cell->list; n != 0; n--, list++) {
            if (nlLength(pos, &(*list)->p[0]) < q.reach + (*list)->r) {
                found |= CheckCollisionPoly(&q, *list, hit);
            }
        }
        if (!(hit->t > D_0c26f004[i] * t)) {
            break;
        }
    }
    nlPopMatrix(1);
    return found;
}

int CheckCollisionPoly(QUERY *q, POLY *poly, HIT *hit)
{
    VEC *p;
    VEC a, b, c;
    register float speed, t;
    float x, y, r;

    p = &poly->n;
    speed = nlInnerProduct(&q->vel, p);
    if (!(0.0f > speed)) {
        return 0;
    }
    t = (-nlInnerProduct(p, &q->pos) - poly->d + q->radius) / speed;
    if (!(hit->t > t) || q->radius / speed > t) {
        return 0;
    }
    p = poly->p;
    nlCalcPoint(p, &a);
    x = a.x;
    y = a.y;
    r = poly->r;
    if (x * x + y * y > r * r) {
        return 0;
    }
    p++;
    nlCalcPoint(p, &b);
    if (poly->nvert != 3) {
        if (a.x * b.y - a.y * b.x > 0.0f) {
            return 0;
        }
    } else {
        a.x = b.x;
        a.y = b.y;
    }
    p++;
    nlCalcPoint(p, &c);
    if (b.x * c.y - b.y * c.x > 0.0f) {
        return 0;
    }
    p++;
    nlCalcPoint(p, &b);
    if (c.x * b.y - c.y * b.x > 0.0f) {
        return 0;
    }
    if (!(b.x * a.y - b.y * a.x > 0.0f)) {
        hit->t = t;
        hit->poly = poly;
        hit->speed = speed;
        q->reach = q->radius + q->len * t;
        return 1;
    }
    return 0;
}

RESULT *GetCollision2D(VEC *pos, float tol)
{

    float h;
    POLY **list;
    POLY *poly;
    CELL *cell;
    int x, z, no, n, i, num, below, best;
    float low, high;

    x = (int)nlFloor(pos->x / D_0c26f030.size);
    z = (int)nlFloor(pos->z / D_0c26f030.size);
    x -= D_0c26f030.x;
    z -= D_0c26f030.z;
    no = D_0c26f030.w * z + x;
    if (no < 0 || no >= D_0c26f030.num || D_0c26f02c[no] == 0) {
        D_0c26f0d8 = -1;
        return (RESULT *)0x0c26f0bc;
    }
    best = -1;

    list = D_0c26f02c[no]->list;
    low = -3.4028234663852886e+38f;
    high = 3.4028234663852886e+38f;

    for (n = D_0c26f02c[no]->nfloor, num = 0; n != 0; n--) {
        poly = *list++;
        if (poly->kind != 13 && GetCollision2DHeight(pos, poly, &h)) {
            if (h > low) {
                if (!(h > pos->y)) {
                    low = h;
                    below = num;
                }
                if (high > h) {
                    high = h;
                    best = num;
                }
                D_0c26f0dc[num] = poly;
                D_0c26f21c[num++] = h;
            }
        }
    }
    if (num == 0) {
        D_0c26f0d8 = -1;
        return (RESULT *)0x0c26f0bc;
    }
    if (high > low) {
        below = best;
    } else {
        best = below;
        high = pos->y;
    }
    for (;;) {
        for (i = num - 1; i >= 0; i--) {
            if (D_0c26f21c[i] > high && !(D_0c26f21c[i] > tol + high)) {
                high = D_0c26f21c[i];
                best = i;
            }
        }
        if (below == best) {
            break;
        }
        below = best;
    }
    /* y is stepped to from x (add #4) and z from the height (add #-16), as in Sega's code */
    *(float *)0x0c26f0bc = pos->x;
    *(float *)0x0c26f0c0 = D_0c26f0d4 = D_0c26f21c[best];
    WORD(D_0c26f0d4, -4) = pos->z;
    D_0c26f0c8 = D_0c26f0dc[best]->n;
    D_0c26f0d8 = D_0c26f0dc[best]->kind;
    return (RESULT *)0x0c26f0bc;
}

int GetCollision2DHeight(VEC *pos, POLY *poly, float *height)
{
    VEC *p;
    float x0, z0;
    register float x1, z1;
    float x2, z2;

    p = poly->p;
    x0 = p->x - pos->x;
    z0 = p->z - pos->z;
    if (x0 * x0 + z0 * z0 > poly->r * poly->r) {
        return 0;
    }
    p++;
    x1 = p->x - pos->x;
    z1 = p->z;
    z1 -= pos->z;
    if (poly->nvert != 3) {
        if (0.0f > x0 * z1 - z0 * x1) {
            return 0;
        }
    } else {
        x0 = x1;
        z0 = z1;
    }
    p++;
    x2 = p->x - pos->x;
    z2 = p->z - pos->z;
    if (0.0f > x1 * z2 - z1 * x2) {
        return 0;
    }
    p++;
    x1 = p->x - pos->x;
    z1 = p->z - pos->z;
    if (0.0f > x2 * z1 - z2 * x1) {
        return 0;
    }
    z0 *= x1;
    x0 *= z1;
    if (0.0f > z0 - x0) {
        return 0;
    }
    *height = (-(poly->n.x * pos->x) - poly->n.z * pos->z - poly->d) / poly->n.y;
    return 1;
}

int Check2DArea(VEC *pos, VEC *area, int num)
{
    VEC *p;
    float x0, z0, x1, z1;
    int i;

    p = &area[num - 1];
    x0 = p->x - pos->x;
    for (z0 = p->z - pos->z, i = 4; i != 0; i--) {
        x1 = area->x - pos->x;
        z1 = area->z - pos->z;
        x0 *= z1;
        z0 *= x1;
        if (0.0f > x0 - z0) {
            return 0;
        }
        x0 = x1;
        z0 = z1;
        area++;
    }
    return 1;
}

int Check2DAreaEdge(VEC *pos, VEC *a, VEC *b)
{
    int i, j, side;
    float x;

    i = a->x < pos->x ? 0 : a->x > pos->x ? 2 : 1;
    i += a->z < pos->z ? 0 : a->z > pos->z ? 6 : 3;
    j = b->x < pos->x ? 0 : pos->x < b->x ? 2 : 1;
    j += b->z < pos->z ? 0 : b->z > pos->z ? 6 : 3;
    side = D_0c09e674[i][j];
    if (side == 3) {
        x = a->x + (b->x - a->x) * (pos->z - a->z) / (b->z - a->z);
        side = pos->x > x ? 0 : x > pos->x ? 1 : 2;
    }
    return side;
}

int Check2DAreaDX(VEC *pos, VEC *area, int num)
{
    VEC *p;
    VEC *last;
    VEC *first;
    int side, sum = 0;

    first = area;
    p = area;
    for (num--; num; --num) {
        last = p;
        p++;
        side = Check2DAreaEdge(pos, p, last);
        if (side == 2) {
            return 1;
        }
        sum += side;
    }
    side = Check2DAreaEdge(pos, first, p);
    if (side == 2) {
        return 1;
    }
    sum += side;
    if (sum & 1) {
        return 1;
    }
    return 0;
}

int isPosInArea(VEC *pos, VEC2 *area)
{
    VEC2 *p;
    float x0, z0, x1, z1;
    int i;

    p = &area[3];
    x0 = p->x - pos->x;
    z0 = p->z - pos->z;
    for (i = 4; i != 0; i = i - 1) {
        x1 = area->x - pos->x;
        z1 = area->z - pos->z;
        z0 = z0 * x1;
        x0 = x0 * z1;
        if (x0 - z0 < 0.0f) {
            return 0;
        }
        x0 = x1;
        z0 = z1;
        area++;
    }
    return 1;
}

int CheckAreaGrid(VEC *pos, int down)
{
    int up, i;

    if (down < 0 || down >= 25) {
        down = 0;
    }
    if ((up = down + 1) >= 25) {
        up = 0;
    }
    for (i = 13; i != 0; i--) {
        if (isPosInArea(pos, D_0c09e7b8[down])) {
            return down;
        }
        if (isPosInArea(pos, D_0c09e7b8[up])) {
            return up;
        }
        down--;
        if (down < 0) {
            down = 24;
        }
        up++;
        if (up >= 25) {
            up = 0;
        }
    }
    return -1;
}

int getAreaFromPos(VEC *pos, int down)
{
    int up, i;

    if (down < 0 || down >= 96) {
        down = 0;
    }
    if ((up = down + 1) >= 96) {
        up = 0;
    }
    for (i = 48; i != 0; i--) {
        if (isPosInArea(pos, D_0c09f6d8[down])) {
            return down;
        }
        if (isPosInArea(pos, D_0c09f6d8[up])) {
            return up;
        }
        down--;
        if (down < 0) {
            down = 95;
        }
        up++;
        if (up >= 96) {
            up = 0;
        }
    }
    return -1;
}

void MakeCollisionCellList(VEC *pos, VEC *vel)
{
    int x, z, dx, dz, no, i;
    float ex, ez, sx, sz, tx, tz, t;

    x = (int)nlFloor(pos->x / D_0c26f030.size);
    z = (int)nlFloor(pos->z / D_0c26f030.size);
    dx = (int)(nlFloor((pos->x + vel->x) / D_0c26f030.size) - x);
    dz = (int)(nlFloor((pos->z + vel->z) / D_0c26f030.size) - z);
    x -= D_0c26f030.x;
    z -= D_0c26f030.z;
    no = D_0c26f030.w * z + x;
    if (no < 0 || no >= D_0c26f030.num) {
        D_0c26efdc[0] = 0;
        return;
    }
    if (dx == 0 && dz == 0) {
        D_0c26efdc[0] = D_0c26f02c[no];
        D_0c26f004[0] = 3.4028234663852886e+38f;
        return;
    }
    ex = (D_0c26f030.x + x) * D_0c26f030.size;
    if (dx > 0) {
        ex += D_0c26f030.size;
        sx = D_0c26f030.size;
    } else {
        sx = -D_0c26f030.size;
    }
    ez = (D_0c26f030.z + z) * D_0c26f030.size;
    if (dz > 0) {
        ez += D_0c26f030.size;
        sz = D_0c26f030.size;
    } else {
        sz = -D_0c26f030.size;
    }
    if (dz == 0) {
        dx = dx > 0 ? 1 : dx < 0 ? -1 : 0;
        tx = (ex - pos->x) / vel->x;
        tz = 3.4028234663852886e+38f;
    } else if (dx == 0) {
        dz = dz > 0 ? 1 : dz < 0 ? -1 : 0;
        tx = 3.4028234663852886e+38f;
        tz = (ez - pos->z) / vel->z;
    } else {
        dx = dx > 0 ? 1 : dx < 0 ? -1 : 0;
        dz = dz > 0 ? 1 : dz < 0 ? -1 : 0;
        tx = (ex - pos->x) / vel->x;
        tz = (ez - pos->z) / vel->z;
    }
    for (i = 0; i < 10; i++) {
        D_0c26efdc[i] = D_0c26f02c[no];
        if (tz > tx) {
            t = tx;
            ex += sx;
            tx = (ex - pos->x) / vel->x;
            x += dx;
        } else {
            t = tz;
            ez += sz;
            tz = (ez - pos->z) / vel->z;
            z += dz;
        }
        if (t > 1.0f) {
            D_0c26f004[i] = 3.4028234663852886e+38f;
            break;
        }
        D_0c26f004[i] = t;
        no = D_0c26f030.w * z + x;
        if (no < 0 || no >= D_0c26f030.num) {
            if (i < 9) {
                (D_0c26efdc + 1)[i] = 0;
            }
            D_0c26f004[i] = 3.4028234663852886e+38f;
            break;
        }
    }
    if (D_0c1ea840 == 0) {
        D_0c26f004[i - 1] = 3.4028234663852886e+38f;
    } else {
        D_0c26f004[9] = 3.4028234663852886e+38f;
    }
}

POLY **PutCollisionObj(VEC *pos, int *num)
{
    int x, z, no, n;
    POLY **list;

    x = (int)nlFloor(pos->x / D_0c26f030.size);
    z = (int)nlFloor(pos->z / D_0c26f030.size);
    x -= D_0c26f030.x;
    z -= D_0c26f030.z;
    no = D_0c26f030.w * z + x;
    if (no < 0 || no >= D_0c26f030.num) {
        return 0;
    }
    if (D_0c26f02c[no] == 0) {
        return 0;
    }
    PutGridPoly(D_0c26f030.x + x, D_0c26f030.z + z, D_0c26f02c[no]->ymin, D_0c26f02c[no]->ymax, D_0c26f030.size);
    list = D_0c26f02c[no]->list;
    n = D_0c26f02c[no]->npoly;
    *num = n;
    for (; n != 0; n--) {
        PutCollisionPoly(*list++);
    }
    return D_0c26f02c[no]->list;
}

void PutGrid(VEC *pos)
{
    VEC b, a;
    float size, depth;
    unsigned int color;
    int i, j;

    D_0c126840 = CheckAreaGrid(pos, D_0c126840);
    a.x = pos->x * 1e-05f;
    a.y = -(pos->z * 1e-05f);
    a.z = -0.5f;
    nlSingleLine(&a, &a, 0xFF00FF00);
    for (i = 0; i < 25; i++) {
        if (i == D_0c126840) {
            depth = -0.5f;
            size = 1e-05f;
            color = 0xFFFF0000;
        } else {
            depth = -1.0f;
            color = 0xFF00FF00;
            size = 2e-05f;
        }
        b.x = D_0c09e7b8[i][3].x * size;
        b.y = -(D_0c09e7b8[i][3].z * size);
        b.z = depth;
        for (j = 0; j < 4; j++) {
            a.x = D_0c09e7b8[i][j].x * size;
            a.y = -(D_0c09e7b8[i][j].z * size);
            a.z = depth;
            nlSingleLine(&b, &a, color);
            b = a;
        }
    }
}
