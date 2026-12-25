/* @unit 0C02BBC8-0C02CF94 -macsave=1 +res00 +asmfunc=CheckColliWallSegment:0C02C5FC,FUN_0c02c068,FUN_0c02cc30:0C02CDC4 */
/* The original instructions stay in place for the functions named in +asmfunc. FUN_0c02c068 (CheckColliWallBox) differs in where a zero
   is loaded and in registers, FUN_0c02cc30 (PutColliPole) has two registers swapped. CheckColliWallSegment is exact, but the pool behind
   it also holds constants of FUN_0c02c068. */
/* Crazy Taxi 2 US: walls and poles of the course: setting up, and the tests of a car against them. Based on our Crazy Taxi 1 file
   ct1-us/src/ct1_0c033578.c. */
typedef struct { float x, y, z; } VEC;
typedef struct { float x, z; } VEC2;
typedef struct { float x, y, z; char p0c[16]; float spin; } ROT;
typedef struct { VEC pos; VEC vel; char p18[16]; ROT *rot; } BODY;
typedef struct { VEC2 n; float x, z; float r; float top, bottom; float len; } WALL;
typedef struct { short nwall; short npole; WALL *list[1]; } CELL;
typedef struct { int x, z; int p08[2]; int w; int p14; int num; float size; } GRID;
typedef struct { VEC *pos; VEC2 n; float t; float dist; float r; float reach; } HIT;
typedef struct { VEC a, b; float r; } EDGE;
typedef struct { float p00, inertia, reach, p0c, bounce, turn, slip, p1c; } BOXTYPE;
typedef struct { char p00[32]; int flag; char p24[956]; } TRI;

extern BOXTYPE D_0c126844[];
extern int D_0c126eec;
extern int D_0c126ef0;
extern VEC2 D_0c126ef4;
extern VEC2 D_0c126efc;
extern int D_0c126f04;
extern VEC D_0c126f20;
extern BODY D_0c126f2c;
extern float D_0c126f38;                /* D_0c126f2c.vel */
extern float D_0c126f3c;
extern float D_0c126f40;
extern CELL **D_0c271910;
extern GRID D_0c271914;
extern VEC D_0c271934[20][6];
extern EDGE D_0c271ed4[20];
extern WALL *D_0c272104[16];
extern TRI D_0c272148;
extern TRI D_0c272528;
extern VEC D_0c0a33cc;

float nlFloor(float x);
float _builtin_sqrtf(float x);
void FUN_0c073360(void);                /* nlPushUnitMatrix */
void FUN_0c073a60(VEC *v);              /* nlTranslateV */
void FUN_0c072230(VEC *in, VEC *out);   /* nlCalcPoint */
void nlPopMatrix(int n);
void nlPushMatrix(int n);
void nlQuickInvertMatrix(void);
void MultiRot4Vec(ROT *rot);
void PutCollisionEffect(VEC *pos, VEC *vel, int type);
void nlTriPutTextureInit(TRI *t, int tex, int n);
void FUN_0c075740(TRI *t, int a, int b, int c, float x, float y, float z, float w, float r, float g, float u, float v,
                  int d, int e, int f, int h, int i, int j);        /* nlTriPutSetAttrib */
void FUN_0c075a00(float r, TRI *t, float g, float b);               /* nlTriPutSetAttribFaceColor */
void nlTriPutSetPoint(TRI *t, int n, float x, float y, float z, float nx, float ny, float nz, float u, float v);
void nlTriPutSetClipping(TRI *t, float x, float y, float z, float r);
void nlObjPutUseViewMatrix(TRI *t);
void FUN_0c078890(float w);                         /* nlLineSetThickness */
void FUN_0c078810(VEC *a, VEC *b, int color);       /* nlSingleLineUseViewMatrix */
void nlAddVector(VEC *a, VEC *b);
void FUN_0c073c40(VEC *out, VEC *in, float k);      /* nlScaleVector */
float FUN_0c072148(int ang);                        /* nlFastCos */
float FUN_0c072140(int ang);                        /* nlFastSin */
void FUN_0c072150(int ang, float *s, float *c);     /* nlFastSinCos */

int CheckColliWallSegment(HIT *q, WALL *w);
int CheckColliWallEdge(HIT *q, WALL *w);
int CheckColliWallPole(HIT *q, WALL *w);
int CheckColliPoleEdge(HIT *q, WALL *w, VEC *edge, float r);
void ReflectColliWallBox(BODY *body, VEC2 *arm, VEC2 *n, int type);

typedef struct { VEC p[8]; VEC center; VEC half; } BOX;

extern int D_0c1ea81c;
extern GRID D_0c111f08[], D_0c112208[], D_0c1124e8[];
extern int D_0c126eac, D_0c126ee8;
extern CELL **D_0c126eb0[];
extern int D_0c0a0360[];
extern BOX D_0c26ff5c[20];
void nlGetAverageVector(VEC *a, VEC *b, float ka, float kb, VEC *out);

void FUN_0c02bbbc(void)
{
    int i, j;

    switch (D_0c1ea81c) {
    default:
    case 0:
        D_0c271910 = (CELL **)0xcba2b98;
        D_0c271914 = D_0c111f08[0];
        break;
    case 1:
        D_0c271910 = (CELL **)0xcb83cb0;
        D_0c271914 = D_0c112208[0];
        break;
    case 2:
        D_0c271910 = (CELL **)0xcb83cb0;
        D_0c271914 = D_0c112208[0];
        break;
    case -1:
        D_0c271910 = (CELL **)0xcb83cb0;
        D_0c271914 = D_0c112208[0];
        break;
    }
    if (D_0c126eac) {
        for (i = 0; i < 20; i++) {
            for (j = 0; j < 4; j++) {
                nlGetAverageVector(D_0c26ff5c[i].p + j, D_0c26ff5c[i].p + j + 4, 0.5f, 0.5f, D_0c271934[i] + j);
                nlAddVector(D_0c271934[i] + j, &D_0c26ff5c[i].center);
            }
            for (j = 0; j < 2; j++) {
                nlGetAverageVector(D_0c271934[i] + j * 2, D_0c271934[i] + j * 2 + 1, 0.5f, 0.5f, (VEC *)&D_0c271ed4[i] + j);
            }
            D_0c271ed4[i].r = D_0c26ff5c[i].half.x;
            D_0c271ed4[i].a.z -= D_0c271ed4[i].r;
            D_0c271ed4[i].b.z += D_0c271ed4[i].r;
        }
    }
}

void FUN_0c02bcf8(int no)
{
    int i, j;

    D_0c271910 = D_0c126eb0[no];
    D_0c271914 = D_0c1124e8[D_0c0a0360[no]];
    if (D_0c126ee8) {
        for (i = 0; i < 20; i++) {
            for (j = 0; j < 4; j++) {
                nlGetAverageVector(D_0c26ff5c[i].p + j, D_0c26ff5c[i].p + j + 4, 0.5f, 0.5f, D_0c271934[i] + j);
                nlAddVector(D_0c271934[i] + j, &D_0c26ff5c[i].center);
            }
            for (j = 0; j < 2; j++) {
                nlGetAverageVector(D_0c271934[i] + j * 2, D_0c271934[i] + j * 2 + 1, 0.5f, 0.5f, (VEC *)&D_0c271ed4[i] + j);
            }
            D_0c271ed4[i].r = D_0c26ff5c[i].half.x;
            D_0c271ed4[i].a.z -= D_0c271ed4[i].r;
            D_0c271ed4[i].b.z += D_0c271ed4[i].r;
        }
    }
}

void FUN_0c02be68(VEC *pos, float radius)
{
    HIT q;
    VEC2 in, out, end;
    float tin = -3.4028234663852886e+38f;
    float tout = 3.4028234663852886e+38f;
    float tend = 3.4028234663852886e+38f;
    WALL **list;
    int x, z, no, n;

    x = (int)nlFloor(pos->x / D_0c271914.size);
    z = (int)nlFloor(pos->z / D_0c271914.size);
    x -= D_0c271914.x;
    z -= D_0c271914.z;
    no = D_0c271914.w * z + x;
    if (no < 0 || no >= D_0c271914.num || D_0c271910[no] == 0) {
        return;
    }
    list = D_0c271910[no]->list;
    q.pos = pos;
    q.r = radius;
    q.reach = radius;
    for (n = D_0c271910[no]->nwall; n != 0; n--) {
        switch (CheckColliWallSegment(&q, *list++)) {
        case 1:
            if (q.t > radius) {
                if (tout > q.t) {
                    tout = q.t;
                    out = q.n;
                }
            } else {
                if (q.t > tin) {
                    tin = q.t;
                    in = q.n;
                }
            }
            break;
        case 2:
            if (tend > q.t) {
                tend = q.t;
                end = q.n;
            }
            break;
        }
    }
    if (tin > 0.0f) {
        pos->x += in.x * tin;
        pos->z += in.z * tin;
    } else if (radius * 2.0f > tout) {
        pos->x += out.x * tout;
        pos->z += out.z * tout;
    } else if (radius > tend) {
        pos->x += end.x * tend;
        pos->z += end.z * tend;
    }
    for (n = D_0c271910[no]->npole; n != 0; n--) {
        if (CheckColliWallPole(&q, *list++)) {
            pos->x += q.n.x * q.t;
            pos->z += q.n.z * q.t;
            break;
        }
    }
}

int FUN_0c02c068(BODY *body, int type, float radius)
{
    HIT q;
    int hit;
    WALL **list;
    int x, z, no, n, num, front;

    x = (int)nlFloor(body->pos.x / D_0c271914.size);
    z = (int)nlFloor(body->pos.z / D_0c271914.size);
    x -= D_0c271914.x;
    z -= D_0c271914.z;
    no = D_0c271914.w * z + x;
    if (no < 0 || no >= D_0c271914.num || D_0c271910[no] == 0) {
        return 0;
    }
    hit = 0; front = 0;
    q.pos = &body->pos;
    q.r = radius;
    q.reach = D_0c126844[type].reach;
    list = D_0c271910[no]->list; n = D_0c271910[no]->nwall; num = 0;

    for (; n != 0; list++, n = n - 1) {
        if (CheckColliWallSegment(&q, *list)) {
            if (q.dist < 0.0f && (*(int *)&(*list)->top & 1)) {
                continue;
            }
            if (front) {
                if (!(q.dist < 0.0f)) goto add;
                continue;
            }
            if (!(q.dist < 0.0f)) { num = 0; front = 1; }
add:
            D_0c272104[num++] = *list;
            if (num > 15) break;
        }
    }

    for (n = D_0c271910[no]->npole; n != 0; list++, n = n - 1) {
        if (CheckColliWallPole(&q, *list)) {
            VEC edge[2];
            VEC2 arm;
            VEC p;
            ROT *rot = body->rot;

            FUN_0c073360();
            FUN_0c073a60(&body->pos);
            MultiRot4Vec(rot);
            FUN_0c072230(&D_0c271ed4[type].a, &edge[0]);
            FUN_0c072230(&D_0c271ed4[type].b, &edge[1]);
            nlPopMatrix(1);
            if (CheckColliPoleEdge(&q, *list, edge, D_0c271ed4[type].r)) {
                body->pos.x += q.n.x * q.t;
                body->pos.z += q.n.z * q.t;
                arm.x = (*list)->x - body->pos.x + q.n.x * (*list)->r;
                arm.z = (*list)->z - body->pos.z + q.n.z * (*list)->r;
                ReflectColliWallBox(body, &arm, &q.n, type);
                if (type == 0) {
                    p.x = arm.x + body->pos.x;
                    p.y = body->pos.y;
                    p.z = arm.z + body->pos.z;
                    FUN_0c073360();
                    FUN_0c073a60(&body->pos);
                    MultiRot4Vec(rot);
                    nlPushMatrix(0);
                    nlQuickInvertMatrix();
                    FUN_0c072230(&p, &p);
                    nlPopMatrix(1);
                    p.y = 5.0f;
                    FUN_0c072230(&p, &p);
                    nlPopMatrix(1);
                    PutCollisionEffect(&p, &body->vel, *(int *)&(*list)->bottom & 1);
                }
                hit = 1;
                break;
            }
        }
    }
    if (num != 0) {
        VEC *row;
        VEC pt[4];
        VEC2 nrm;
        VEC2 arm;
        VEC p;
        ROT *rot = body->rot;

        float dist = 3.4028234663852886e+38f;
        int i, j, corner;
        WALL *wall;

        FUN_0c073360();
        FUN_0c073a60(&body->pos);
        MultiRot4Vec(rot);

        row = D_0c271934[type];
        for (i = 0; i < 4; i++) {
            FUN_0c072230(&row[i], &pt[i]);
        }
        nlPopMatrix(1);
        for (i = 0; i < 4; i++) {
            q.pos = &pt[i];
            for (j = 0; j < num; j = j + 1) {
                if (CheckColliWallEdge(&q, D_0c272104[j])) {
                    if (q.dist < dist && q.dist < 0.0f) {
                        dist = q.dist;
                        nrm = q.n;
                        corner = i; wall = D_0c272104[j];
                    }
                }
            }
        }
        if (dist < 0.0f) {
            body->pos.x -= nrm.x * dist;
            body->pos.z -= nrm.z * dist;
            arm.x = pt[corner].x - body->pos.x;
            arm.z = pt[corner].z - body->pos.z;
            ReflectColliWallBox(body, &arm, &nrm, type);
            if (type == 0) {
                p.x = arm.x + body->pos.x;
                p.y = body->pos.y;
                p.z = arm.z + body->pos.z;
                FUN_0c073360();
                FUN_0c073a60(&body->pos);
                MultiRot4Vec(rot);
                nlPushMatrix(0);
                nlQuickInvertMatrix();
                FUN_0c072230(&p, &p);
                nlPopMatrix(1);
                p.y = 5.0f;
                FUN_0c072230(&p, &p);
                nlPopMatrix(1);
                PutCollisionEffect(&p, &body->vel, *(int *)&wall->bottom & 1);
            }
            return 1;
        }
    }
    return hit;
}

int CheckColliWallSegment(HIT *q, WALL *w)
{
    VEC *pos;
    float y;
    register float nz;
    float z, nx, x;
    register float dist;
    float along, dx, dz, d;

    pos = q->pos;
    y = pos->y;
    if (y > w->top) {
        return 0;
    }
    if (w->bottom - q->reach > y) {
        return 0;
    }
    x = pos->x;
    nx = w->n.x;
    nz = w->n.z;
    z = pos->z;
    dist = nx * x + z * nz + w->r;
    along = (w->x - x) * nz - (w->z - z) * nx;
    if (q->r > dist && dist > -q->r) {
        q->dist = dist;
        if (along < 0.0f) {
            if (along > -q->r) {
                dx = pos->x;
                dx -= w->x;
                dz = pos->z - w->z;
                d = _builtin_sqrtf(dx * dx + dz * dz);
                if (q->r > d) {
                    q->t = q->r - d;
                    q->n.x = 1.0f / d * dx;
                    q->n.z = 1.0f / d * dz;
                    return 2;
                }
            }
        } else {
            if (along < w->len) {
                q->n = w->n;
                q->t = q->r - dist;
                return 1;
            }
        }
    }
    return 0;
}

int CheckColliWallEdge(HIT *q, WALL *w)
{
    VEC *pos = q->pos;
    float y = pos->y;
    float along;

    if (y > w->top || y < w->bottom - q->r) {
        return 0;
    }
    along = (w->x - pos->x) * w->n.z - (w->z - pos->z) * w->n.x;
    if (along > 0.0f && along < w->len) {
        q->n = w->n;
        q->dist = w->n.x * pos->x + w->n.z * pos->z + w->r;
        return 1;
    }
    return 0;
}

int CheckColliWallPole(HIT *q, WALL *w)
{
    VEC *pos = q->pos;
    float y = pos->y;
    float dx, dz, d;

    if (y > w->top) {
        return 0;
    }
    if (w->bottom - q->r > y) {
        return 0;
    }
    dx = pos->x;
    dx -= w->x;
    dz = pos->z - w->z;
    d = _builtin_sqrtf(dx * dx + dz * dz);
    if (q->r + w->r > d) {
        q->n.x = 1.0f / d * dx;
        q->n.z = 1.0f / d * dz;
        q->t = q->r + w->r - d;
        return 2;
    }
    return 0;
}

int CheckColliPoleEdge(HIT *q, WALL *w, VEC *edge, float r)
{
    float dx, dz, len, inv, along;
    float s;
    register float ez;
    float ex, d;
    float nx, nz;
    float dist;

    s = w->r;                           /* never used; puts w first in the registers */
    dx = edge[1].x - edge[0].x;
    dz = edge[1].z - edge[0].z;
    len = _builtin_sqrtf(dx * dx + dz * dz);
    inv = 1.0f / len;
    along = ((w->x - edge[0].x) * dx + (w->z - edge[0].z) * dz) * inv;
    if (along <= 0.0f) {
        ex = edge[0].x - w->x;
        ez = edge[0].z - w->z;
        d = _builtin_sqrtf(ex * ex + ez * ez);
        s = 1.0f / d;
        q->t = w->r + r - d;
        if (q->t > 0.0f) {
            q->n.x = s * ex;
            q->n.z = s * ez;
            return 2;
        } else {
            return 0;
        }
    } else if (len <= along) {
        ex = edge[1].x - w->x;
        ez = edge[1].z - w->z;
        d = _builtin_sqrtf(ex * ex + ez * ez);
        s = 1.0f / d;
        q->t = w->r + r - d;
        if (q->t > 0.0f) {
            q->n.x = s * ex;
            q->n.z = s * ez;
            return 2;
        } else {
            return 0;
        }
    } else {
        nx = dz;
        nz = dx;
        nz *= inv;
        nx *= inv;
        dist = w->z * nz - w->x * nx + edge[0].x * nx - edge[0].z * nz;
        if (dist < 0.0f) {
            if (!(dist > -w->r - r)) {
                return 0;
            }
            q->t = w->r + r + dist;
            q->n.x = -nx;
            q->n.z = nz;
            return 1;
        } else {
            if (!(w->r + r > dist)) {
                return 0;
            }
            q->t = w->r + r - dist;
            q->n.x = nx;
            q->n.z = -nz;
            return 1;
        }
    }
    return 0;
}

void ReflectColliWallBox(BODY *body, VEC2 *arm, VEC2 *n, int type)
{
    VEC2 v, side, along, dir;
    ROT *rot = body->rot;
    float s;

    v.x = body->vel.x;
    v.z = body->vel.z;
    s = v.x * n->x + v.z * n->z;
    if (s < 0.0f) {
        s *= -(D_0c126844[type].bounce * 0.2f) - 1.0f;
        v.x = n->x * s;
        v.z = n->z * s;
        along.x = rot->x;
        along.z = rot->z;
        s = _builtin_sqrtf(along.x * along.x + along.z * along.z);
        if (s > 0.0f) {
            s = 1.0f / s;
            along.x *= s;
            along.z *= s;
            dir = along;
            s = v.x * along.x + v.z * along.z;
            along.x *= s;
            along.z *= s;
            side.x = v.x - along.x;
            side.z = v.z - along.z;
        } else {
            along = v;
            side.x = side.z = 0.0f;
            dir = *n;
        }
        s = arm->x * dir.x + arm->z * dir.z;
        s *= -s; s += arm->x * arm->x + arm->z * arm->z;
        s = _builtin_sqrtf(s); s *= D_0c126844[type].slip / D_0c126844[type].inertia;
        rot->spin += (arm->z * side.x - arm->x * side.z) * s * D_0c126844[type].turn;
        body->vel.x += along.x + side.x * (1.0f - s);
        body->vel.z += along.z + side.z * (1.0f - s);
    }
}

void PutColliWall(WALL *w)
{
    TRI *tri;
    VEC a, b;
    float len;

    if (tri = &D_0c272148, D_0c126eec) {
        nlTriPutTextureInit(tri, -1, 0);
        FUN_0c075740(tri, 1, 0, 0, 0.5f, 0.5f, 0.0f, 5.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 4);
        tri->flag |= 0xC0;
        D_0c126eec = 0;
    }
    if (*(int *)&w->bottom & 1) {
        FUN_0c075a00(1.0f, tri, 0.7f, 0.0f);
    } else {
        FUN_0c075a00(1.0f, tri, 0.0f, 0.7f);
    }
    a.x = w->x;
    a.y = w->bottom;
    a.z = w->z;
    b = a;
    b.y = w->top;
    FUN_0c078890(3.0f);
    FUN_0c078810(&a, &b, 0xFFFF0000);
    if (!(w->len > 0.0f)) {
        return;
    }
    b.y = a.y;
    b.x = (w + 1)->x;
    b.z = (w + 1)->z;
    FUN_0c078810(&a, &b, 0xFFFF0000);
    b.x = a.x - w->n.z * w->len;
    b.z = a.z + w->n.x * w->len;
    nlTriPutSetPoint(tri, 0, a.x, w->bottom, a.z, w->n.x, 0.0f, w->n.z, 0.0f, 0.0f);
    nlTriPutSetPoint(tri, 1, a.x, w->top, a.z, w->n.x, 0.0f, w->n.z, 0.0f, 0.0f);
    nlTriPutSetPoint(tri, 2, b.x, w->bottom, b.z, w->n.x, 0.0f, w->n.z, 0.0f, 0.0f);
    nlTriPutSetPoint(tri, 3, b.x, w->top, b.z, w->n.x, 0.0f, w->n.z, 0.0f, 0.0f);
    len = (w->len + w->top - w->bottom) * 0.5f;
    nlTriPutSetClipping(tri, (a.x + b.x) * 0.5f, (w->top + w->bottom) * 0.5f, (a.z + b.z) * 0.5f, len);
    nlObjPutUseViewMatrix(tri);
    nlAddVector(&a, &b);
    FUN_0c073c40(&a, &a, 0.5f);
    a.y = b.y = (w->top + w->bottom) * 0.5f;
    b.x = a.x + w->n.x * len * 0.2f;
    b.z = a.z + w->n.z * len * 0.2f;
    FUN_0c078810(&a, &b, *(int *)&w->top & 1 ? 0xFF007F00 : 0xFF00FF00);
}

void FUN_0c02cc30(WALL *w)
{
    TRI *tri;
    int i;
    float s, c;
    float px, z, x, pz, size;

    if (tri = &D_0c272528, D_0c126ef0) {
        nlTriPutTextureInit(tri, -1, 0);
        FUN_0c075740(tri, 2, 1, 0, 0.5f, 0.5f, 1.0f, 0.0f, 0.7f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 34);
        tri->flag |= 0xC0;
        D_0c126ef0 = 0;
    }
    if (*(int *)&w->bottom & 1) {
        FUN_0c075a00(1.0f, tri, 0.7f, 0.0f);
    } else {
        FUN_0c075a00(1.0f, tri, 0.0f, 0.7f);
    }

    x = w->x;
    z = w->z;
    for (i = 0; i <= 16; i++) {
        FUN_0c072150(i * 0x1000, &s, &c);
        px = x + c * w->r;
        pz = z + s * w->r;
        nlTriPutSetPoint(tri, i * 2, px, w->top, pz, c, 0.0f, s, 0.0f, 0.0f);
        nlTriPutSetPoint(tri, i * 2 + 1, px, w->bottom, pz, c, 0.0f, s, 0.0f, 0.0f);
    }
    size = w->r + (w->top - w->bottom) * 0.5f;
    nlTriPutSetClipping(tri, x, (w->top + w->bottom) * 0.5f, z, size);
    nlObjPutUseViewMatrix(tri);
}

void ViewColliWall(float px, float pz)
{
    int x, z, no, n;
    WALL **list;

    x = (int)nlFloor(px / D_0c271914.size);
    z = (int)nlFloor(pz / D_0c271914.size);
    x -= D_0c271914.x;
    z -= D_0c271914.z;
    no = D_0c271914.w * z + x;
    if (no < 0 || no >= D_0c271914.num || D_0c271910[no] == 0) {
        return;
    }
    list = D_0c271910[no]->list;
    for (n = D_0c271910[no]->nwall; n != 0; n--) {
        PutColliWall(*list++);
    }
    for (n = D_0c271910[no]->npole; n != 0; n--) {
        FUN_0c02cc30(*list++);
    }
}

void ColliWallTest(void)
{
    VEC2 n;
    VEC v;

    n.x = FUN_0c072148(D_0c126f04);
    n.z = FUN_0c072140(D_0c126f04);
    D_0c126f38 = D_0c126ef4.x;
    D_0c126f3c = 0.0f;
    D_0c126f40 = D_0c126ef4.z;
    D_0c126f20 = D_0c0a33cc;
    FUN_0c078890(3.0f);
    FUN_0c073c40(&v, (VEC *)&D_0c126f38, 100.0f);
    FUN_0c078810(&D_0c0a33cc, &v, 0xFFFF7F7F);
    v.x = n.x * 10.0f;
    v.y = 0.0f;
    v.z = n.z * 10.0f;
    FUN_0c078810(&D_0c0a33cc, &v, 0xFF7FFFFF);
    ReflectColliWallBox(&D_0c126f2c, &D_0c126efc, &n, 0);
    FUN_0c073c40(&v, (VEC *)&D_0c126f38, 100.0f);
    FUN_0c078810(&D_0c0a33cc, &v, 0xFFFF7FFF);
    FUN_0c073c40(&v, &D_0c126f20, 100000.0f);
    FUN_0c078810(&D_0c0a33cc, &v, 0xFF7FFF7F);
}
