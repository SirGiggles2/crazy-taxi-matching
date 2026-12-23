/* @unit 0C031284-0C031552 -macsave=1 +r01 -round=zero -extra=a=400 */
/* Crazy Taxi 1 US 0C031284-0C031552: height of the ground under a point, and which 2D area holds it. Cut from the draft ct1_0c030cc4.c. */

typedef struct { float x, y, z; } VEC;
typedef struct { float x, z; } VEC2;
typedef struct { VEC n; float d; float r; VEC p[4]; int kind; int nvert; } POLY;
typedef struct { float ymin, ymax; short npoly, nfloor; POLY *list[1]; } CELL;
typedef struct { int x, z; int p08[2]; int w; int p14; int num; float size; } GRID;
typedef struct { VEC pos; VEC n; float t; int kind; } RESULT;     /* t: part of the move, or the height */
typedef struct { POLY *poly; float speed; float t; } HIT;
typedef struct { VEC pos; VEC vel; float radius, len, reach; } QUERY;

extern int CourseMode;
extern int MiniGame_No;
extern int D_0c1ebf54;
extern CELL **D_0c26c0f8;
extern GRID D_0c26c0fc;
extern GRID D_0c08ec40;
extern int D_0c0ec228;
extern int D_0c0ec22c;
/* What was met: eight words with the point, the normal at 3, the part of the move (or the height) at 6 and the kind,
   an int, at 7. Read through a cast: with a real array or struct the compiler keeps the base in a register. */
#define WORD(d, i) (((float *)&(d))[i])
extern VEC D_0c26c11c;                  /* the first thing met */
extern VEC D_0c26c13c;                  /* the last thing met */
extern volatile VEC D_0c26c128;         /* volatile: only so does the compiler load these addresses at each use, like Sega */
extern volatile int D_0c26c138;
extern volatile VEC D_0c26c148;
extern volatile int D_0c26c158;
extern int D_0c26c15c;                  /* a bit for each kind met */
extern float D_0c26c160;                /* what GetCollisionFirst met */
extern float D_0c26c164;
extern float D_0c26c168;
extern VEC D_0c26c16c;
extern float D_0c26c178;
extern int D_0c26c17c;
extern float D_0c26c180;                /* the ground under a point */
extern float D_0c26c184;
extern float D_0c26c188;
extern VEC D_0c26c18c;
extern float D_0c26c198;
extern int D_0c26c19c;
extern POLY *D_0c26c1a0[];
extern float D_0c26c1c8[];
extern VEC D_0c08cfd0;

float nlFloor(float x);

int GetCollision2DHeight(VEC *pos, POLY *poly, float *height);

RESULT *GetCollision2D(VEC *pos, float tol)
{

    float h;
    POLY **list;
    POLY *poly;
    CELL *cell;
    int x, z, no, n, i, num, below, best;
    float low, high;

    x = (int)nlFloor(pos->x / D_0c26c0fc.size);
    z = (int)nlFloor(pos->z / D_0c26c0fc.size);
    x -= D_0c26c0fc.x;
    z -= D_0c26c0fc.z;
    no = D_0c26c0fc.w * z + x;
    if (no < 0 || no >= D_0c26c0fc.num || D_0c26c0f8[no] == 0) {
        D_0c26c19c = -1;
        return (RESULT *)0x0c26c180;
    }
    best = -1;

    list = D_0c26c0f8[no]->list;
    low = -3.4028234663852886e+38f;
    high = 3.4028234663852886e+38f;

    for (n = D_0c26c0f8[no]->nfloor, num = 0; n != 0; n--) {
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
                D_0c26c1a0[num] = poly;
                D_0c26c1c8[num++] = h;
            }
        }
    }
    if (num == 0) {
        D_0c26c19c = -1;
        return (RESULT *)0x0c26c180;
    }
    if (high > low) {
        below = best;
    } else {
        best = below;
        high = pos->y;
    }
    for (;;) {
        for (i = num - 1; i >= 0; i--) {
            if (D_0c26c1c8[i] > high && !(D_0c26c1c8[i] > tol + high)) {
                high = D_0c26c1c8[i];
                best = i;
            }
        }
        if (below == best) {
            break;
        }
        below = best;
    }
    /* y is stepped to from x (add #4) and z from the height (add #-16), as in Sega's code */
    *(float *)0x0c26c180 = pos->x;
    *(float *)0x0c26c184 = D_0c26c198 = D_0c26c1c8[best];
    WORD(D_0c26c198, -4) = pos->z;
    D_0c26c18c = D_0c26c1a0[best]->n;
    D_0c26c19c = D_0c26c1a0[best]->kind;
    return (RESULT *)0x0c26c180;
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
