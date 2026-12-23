/* @unit 0C02C5FC-0C02CC3C -macsave=1 +res00 */
/* Middle part of the wall collision file; the functions around it are still open in ct2_0c02be74.c. */
typedef struct { float x, y, z; } VEC;
typedef struct { float x, z; } VEC2;
typedef struct { float x, y, z; char p0c[16]; float spin; } ROT;
typedef struct { VEC pos; VEC vel; char p18[16]; ROT *rot; } BODY;
typedef struct { VEC2 n; float x, z; float r; float top, bottom; float len; } WALL;
typedef struct { VEC p[6]; } ROW;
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
extern ROW D_0c271934[20];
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
