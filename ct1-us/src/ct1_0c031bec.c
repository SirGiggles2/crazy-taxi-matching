/* @unit 0C031BEC-0C031EE4 -macsave=1 +r01 -round=zero -extra=a=400 */
/* First part of the object collision file; the rest is still open in ct1_0c031ee4.c. */
/* Collision between objects: every kind of object has a list; the lists are tested against each other as boxes or spheres. */
typedef struct { float x, y, z; } VEC;
typedef struct { int on; float dist; float ang; } NEAR;
typedef struct { VEC dir; char p0c[12]; VEC spin; NEAR near; } ROT;
typedef struct COLLINODE NODE;
typedef struct { VEC pos; VEC vel; float dist; float push; int hit; int ahead; ROT *rot; NODE *node; } OBJ;
struct COLLINODE { OBJ *obj; int kind; NODE *prev; NODE *next; };
typedef struct { VEC corner[8]; VEC center; VEC half; } BOX;
typedef struct { float front, radius, mass, bounce, turn, slip; int mask; } TYPE;
typedef void (*FUNC)(OBJ *a, OBJ *b);

extern VEC D_0c08f818[8];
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
extern BOX D_0c26ca08[15];
extern NODE D_0c26d110[256];

void nlFree(void *p);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
float nlScalor(VEC *v);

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
