/* @unit 0C033374-0C034694 -macsave=1 +r01 -round=zero -extra=a=400 +asmfunc=CheckColliWallSegment:0C033CEC,CheckColliWallBox */
/* Walls and poles of the course: setting up, and the tests of a car against them. */
/* The original instructions stay in place for the functions named in +asmfunc. CheckColliWallBox differs in 10 halfwords.
   CheckColliWallSegment is exact, but the pool behind it also holds constants of CheckColliWallBox. */
typedef struct { float x, y, z; } VEC;
typedef struct { float x, z; } VEC2;
typedef struct { float x, y, z; char p0c[16]; float spin; } ROT;
typedef struct { VEC pos; VEC vel; char p18[16]; ROT *rot; } BODY;
typedef struct { VEC2 n; float x, z; float r; float top, bottom; float len; } WALL;
typedef struct { short nwall; short npole; WALL *list[1]; } CELL;
typedef struct { int x, z; int p08[2]; int w; int p14; int num; float size; } GRID;
typedef struct { VEC *pos; VEC2 n; float t; float dist; float r; } HIT;
typedef struct { VEC p[2]; float r; } EDGE;
typedef struct { float p00, inertia, reach, bounce, turn, slip, p18; } BOXTYPE;
typedef struct { char p00[32]; int flag; char p24[956]; } TRI;

extern BOXTYPE D_0c0ec230[];
extern int D_0c0ec68c;
extern int D_0c0ec690;
extern VEC2 D_0c0ec694;
extern VEC2 D_0c0ec69c;
extern int D_0c0ec6a4;
extern VEC D_0c0ec6c0;
extern BODY D_0c0ec6cc;
extern float D_0c0ec6d8;                /* D_0c0ec6cc.vel */
extern float D_0c0ec6dc;
extern float D_0c0ec6e0;
extern CELL **D_0c26e160;
extern GRID D_0c26e164;
extern int D_0c1ebf2c;
extern GRID D_0c08ec40[], D_0c08ef48[], D_0c08f1f0[];
extern CELL **D_0c0ec600[];
extern int D_0c0ec63c[];
extern int D_0c0ec688;
extern VEC D_0c26ca08[][10];            /* boxes: 8 corners, the middle, half the size */
extern VEC D_0c26e184[15][6];
extern EDGE D_0c26e5bc[15];
extern WALL *D_0c26e760[16];
extern TRI D_0c26e7a0;
extern TRI D_0c26eb80;
extern VEC D_0c095b68;

float nlFloor(float x);
float _builtin_sqrtf(float x);
void nlPushUnitMatrix(void);
void nlTranslateV(VEC *v);
void nlCalcPoint(VEC *in, VEC *out);
void nlPopMatrix(int n);
void nlPushMatrix(int n);
void nlQuickInvertMatrix(void);
void MultiRot4Vec(ROT *rot);
void PutCollisionEffect(VEC *pos, VEC *vel, int type);
void nlTriPutTextureInit(TRI *t, int tex, int n);
void nlTriPutSetAttrib(TRI *t, int a, int b, int c, float x, float y, float z, float w, float r, float g, float u, float v,
                  int d, int e, int f, int h, int i, int j);
void nlTriPutSetAttribFaceColor(float r, TRI *t, float g, float b);
void nlTriPutSetPoint(TRI *t, int n, float x, float y, float z, float nx, float ny, float nz, float u, float v);
void nlTriPutSetClipping(TRI *t, float x, float y, float z, float r);
void nlObjPutUseViewMatrix(TRI *t);
void nlLineSetThickness(float w);
void nlSingleLineUseViewMatrix(VEC *a, VEC *b, int color);
void nlAddVector(VEC *a, VEC *b);
void nlScaleVector(VEC *out, VEC *in, float k);
float nlFastCos(int ang);
float nlFastSin(int ang);
void nlFastSinCos(int ang, float *s, float *c);

void nlGetAverageVector(VEC *a, VEC *b, float ka, float kb, VEC *out);
int CheckColliWallSegment(HIT *q, WALL *w);
int CheckColliWallEdge(HIT *q, WALL *w);
int CheckColliWallPole(HIT *q, WALL *w);
int CheckColliPoleEdge(HIT *q, WALL *w, VEC *edge, float r);
void ReflectColliWallBox(BODY *body, VEC2 *arm, VEC2 *n, int type);

void InitColliWall(int no)
{
    int i, j;

    switch (D_0c1ebf2c) {
    default:
    case 0:
        D_0c26e160 = (CELL **)0xcdf6150;
        D_0c26e164 = D_0c08ec40[1];
        break;
    case 1:
        D_0c26e160 = (CELL **)0xce36b90;
        D_0c26e164 = D_0c08ef48[0];
        break;
    case 2:
        D_0c26e160 = D_0c0ec600[no];
        D_0c26e164 = D_0c08f1f0[D_0c0ec63c[no]];
        break;
    case -1:
        D_0c26e160 = (CELL **)0xce4e9c4;
        D_0c26e164 = D_0c08ec40[28];
        break;
    }
    if (D_0c0ec688) {
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 4; j++) {
                nlGetAverageVector(D_0c26ca08[i] + j, D_0c26ca08[i] + j + 4, 0.5f, 0.5f, D_0c26e184[i] + j);
                nlAddVector(D_0c26e184[i] + j, D_0c26ca08[i] + 8);
            }
            for (j = 0; j < 2; j++) {
                nlGetAverageVector(&D_0c26e184[i][j * 2], &D_0c26e184[i][j * 2 + 1], 0.5f, 0.5f, &D_0c26e5bc[i].p[j]);
            }
            D_0c26e5bc[i].r = D_0c26ca08[i][9].x;
            D_0c26e5bc[i].p[0].z -= D_0c26e5bc[i].r;
            D_0c26e5bc[i].p[1].z += D_0c26e5bc[i].r;
        }
        D_0c0ec688 = 0;
    }
}

void CheckColliWall(VEC *pos, float radius)
{
    HIT q;
    VEC2 in, out, end;
    float tin = -3.4028234663852886e+38f;
    float tout = 3.4028234663852886e+38f;
    float tend = 3.4028234663852886e+38f;
    WALL **list;
    int x, z, no, n;

    x = (int)nlFloor(pos->x / D_0c26e164.size);
    z = (int)nlFloor(pos->z / D_0c26e164.size);
    x -= D_0c26e164.x;
    z -= D_0c26e164.z;
    no = D_0c26e164.w * z + x;
    if (no < 0 || no >= D_0c26e164.num || D_0c26e160[no] == 0) {
        return;
    }
    list = D_0c26e160[no]->list;
    q.pos = pos;
    q.r = radius;
    for (n = D_0c26e160[no]->nwall; n != 0; n--) {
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
    for (n = D_0c26e160[no]->npole; n != 0; n--) {
        if (CheckColliWallPole(&q, *list++)) {
            pos->x += q.n.x * q.t;
            pos->z += q.n.z * q.t;
            break;
        }
    }
}

int CheckColliWallBox(BODY *body, int type, float radius)
{
    HIT q;
    int hit;
    EDGE *edge0;
    CELL *cell;
    WALL **list;
    int x, z, no, n, num = 0, front;

    x = (int)nlFloor(body->pos.x / D_0c26e164.size);
    z = (int)nlFloor(body->pos.z / D_0c26e164.size);
    x -= D_0c26e164.x;
    z -= D_0c26e164.z;
    no = D_0c26e164.w * z + x;
    if (no < 0 || no >= D_0c26e164.num || D_0c26e160[no] == 0) {
        return 0;
    }
    hit = 0; front = 0;
    q.pos = &body->pos;
    q.r = radius;
n = D_0c26e160[no]->nwall; list = D_0c26e160[no]->list; 
    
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
            D_0c26e760[num++] = *list;
            if (num > 15) break;
        }
    }
    
    for (n = D_0c26e160[no]->npole; n != 0; list++, n = n - 1) {
        if (CheckColliWallPole(&q, *list)) {
            VEC edge[2];
            VEC2 arm;
            VEC p;
            ROT *rot = body->rot;

            nlPushUnitMatrix();
            nlTranslateV(&body->pos);
            MultiRot4Vec(rot);
            nlCalcPoint(&D_0c26e5bc[type].p[0], &edge[0]);
            nlCalcPoint(&D_0c26e5bc[type].p[1], &edge[1]);
            nlPopMatrix(1);
            if (CheckColliPoleEdge(&q, *list, edge, D_0c26e5bc[type].r)) {
                body->pos.x += q.n.x * q.t;
                body->pos.z += q.n.z * q.t;
                arm.x = (*list)->x - body->pos.x + q.n.x * (*list)->r;
                arm.z = (*list)->z - body->pos.z + q.n.z * (*list)->r;
                ReflectColliWallBox(body, &arm, &q.n, type);
                if (type == 0) {
                    p.x = arm.x + body->pos.x;
                    p.y = body->pos.y;
                    p.z = arm.z + body->pos.z;
                    nlPushUnitMatrix();
                    nlTranslateV(&body->pos);
                    MultiRot4Vec(rot);
                    nlPushMatrix(0);
                    nlQuickInvertMatrix();
                    nlCalcPoint(&p, &p);
                    nlPopMatrix(1);
                    p.y = 5.0f;
                    nlCalcPoint(&p, &p);
                    nlPopMatrix(1);
                    PutCollisionEffect(&p, &body->vel, *(int *)&(*list)->bottom & 1);
                }
                hit = 1;
                break;
            }
        }
    }
    if (num != 0) {
        VEC pt[4];
        VEC2 nrm;
        VEC2 arm;
        VEC p;
        ROT *rot = body->rot;
        float dist = 3.4028234663852886e+38f;
        WALL *wall;
        int i, j, corner;

        nlPushUnitMatrix();
        nlTranslateV(&body->pos);
        MultiRot4Vec(rot);
        
        for (i = 0; i < 4; i++) {
            nlCalcPoint(&D_0c26e184[type][i], &pt[i]);
        }
        nlPopMatrix(1);
        for (i = 0; i < 4; i++) {
            q.pos = &pt[i];
            for (j = 0; j < num; j++) {
                if (CheckColliWallEdge(&q, D_0c26e760[j])) {
                    if (dist > q.dist && q.dist < 0.0f) {
                        dist = q.dist;
                        nrm = q.n;
                        corner = i; wall = D_0c26e760[j];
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
                nlPushUnitMatrix();
                nlTranslateV(&body->pos);
                MultiRot4Vec(rot);
                nlPushMatrix(0);
                nlQuickInvertMatrix();
                nlCalcPoint(&p, &p);
                nlPopMatrix(1);
                p.y = 5.0f;
                nlCalcPoint(&p, &p);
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
    if (w->bottom - q->r > y) {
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
    VEC2 v;
    VEC p, r;
    VEC2 side, along, dir;
    ROT *rot = body->rot;
    float s;

    v.x = body->vel.x;
    v.z = body->vel.z;
    s = v.x * n->x + v.z * n->z;
    if (s < 0.0f) {
        s *= -(D_0c0ec230[type].bounce * 0.2f) - 1.0f;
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
        s = _builtin_sqrtf(s); s *= D_0c0ec230[type].slip / D_0c0ec230[type].inertia;
        rot->spin += (arm->z * side.x - arm->x * side.z) * s * D_0c0ec230[type].turn;
        body->vel.x += along.x + side.x * (1.0f - s);
        body->vel.z += along.z + side.z * (1.0f - s);
    }
}

void PutColliWall(WALL *w)
{
    TRI *tri;
    VEC a, b;
    float len;

    if (tri = &D_0c26e7a0, D_0c0ec68c) {
        nlTriPutTextureInit(tri, -1, 0);
        nlTriPutSetAttrib(tri, 1, 0, 0, 0.5f, 0.5f, 0.0f, 5.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 4);
        tri->flag |= 0xC0;
        D_0c0ec68c = 0;
    }
    if (*(int *)&w->bottom & 1) {
        nlTriPutSetAttribFaceColor(1.0f, tri, 0.7f, 0.0f);
    } else {
        nlTriPutSetAttribFaceColor(1.0f, tri, 0.0f, 0.7f);
    }
    a.x = w->x;
    a.y = w->bottom;
    a.z = w->z;
    b = a;
    b.y = w->top;
    nlLineSetThickness(3.0f);
    nlSingleLineUseViewMatrix(&a, &b, 0xFFFF0000);
    if (!(w->len > 0.0f)) {
        return;
    }
    b.y = a.y;
    b.x = (w + 1)->x;
    b.z = (w + 1)->z;
    nlSingleLineUseViewMatrix(&a, &b, 0xFFFF0000);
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
    nlScaleVector(&a, &a, 0.5f);
    a.y = b.y = (w->top + w->bottom) * 0.5f;
    b.x = a.x + w->n.x * len * 0.2f;
    b.z = a.z + w->n.z * len * 0.2f;
    nlSingleLineUseViewMatrix(&a, &b, *(int *)&w->top & 1 ? 0xFF007F00 : 0xFF00FF00);
}

void PutColliPole(WALL *w)
{
    TRI *tri;
    int bottom;
    float s, c;
    float px, z, x, pz, size;
    int i;

    bottom = *(int *)&w->bottom;        /* never used, but Sega has it: it puts w before tri */
    if (tri = &D_0c26eb80, D_0c0ec690) {
        nlTriPutTextureInit(tri, -1, 0);
        nlTriPutSetAttrib(tri, 2, 1, 0, 0.5f, 0.5f, 1.0f, 0.0f, 0.7f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 34);
        tri->flag |= 0xC0;
        D_0c0ec690 = 0;
    }
    if (*(int *)&w->bottom & 1) {
        nlTriPutSetAttribFaceColor(1.0f, tri, 0.7f, 0.0f);
    } else {
        nlTriPutSetAttribFaceColor(1.0f, tri, 0.0f, 0.7f);
    }
    x = w->x;
    z = w->z;
    for (i = 0; i <= 16; i++) {
        nlFastSinCos(i * 0x1000, &s, &c);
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

    x = (int)nlFloor(px / D_0c26e164.size);
    z = (int)nlFloor(pz / D_0c26e164.size);
    x -= D_0c26e164.x;
    z -= D_0c26e164.z;
    no = D_0c26e164.w * z + x;
    if (no < 0 || no >= D_0c26e164.num || D_0c26e160[no] == 0) {
        return;
    }
    list = D_0c26e160[no]->list;
    for (n = D_0c26e160[no]->nwall; n != 0; n--) {
        PutColliWall(*list++);
    }
    for (n = D_0c26e160[no]->npole; n != 0; n--) {
        PutColliPole(*list++);
    }
}

void ColliWallTest(void)
{
    VEC2 n;
    VEC v;

    n.x = nlFastCos(D_0c0ec6a4);
    n.z = nlFastSin(D_0c0ec6a4);
    D_0c0ec6d8 = D_0c0ec694.x;
    D_0c0ec6dc = 0.0f;
    D_0c0ec6e0 = D_0c0ec694.z;
    D_0c0ec6c0 = D_0c095b68;
    nlLineSetThickness(3.0f);
    nlScaleVector(&v, (VEC *)&D_0c0ec6d8, 100.0f);
    nlSingleLineUseViewMatrix(&D_0c095b68, &v, 0xFFFF7F7F);
    v.x = n.x * 10.0f;
    v.y = 0.0f;
    v.z = n.z * 10.0f;
    nlSingleLineUseViewMatrix(&D_0c095b68, &v, 0xFF7FFFFF);
    ReflectColliWallBox(&D_0c0ec6cc, &D_0c0ec69c, &n, 0);
    nlScaleVector(&v, (VEC *)&D_0c0ec6d8, 100.0f);
    nlSingleLineUseViewMatrix(&D_0c095b68, &v, 0xFFFF7FFF);
    nlScaleVector(&v, &D_0c0ec6c0, 100000.0f);
    nlSingleLineUseViewMatrix(&D_0c095b68, &v, 0xFF7FFF7F);
}
