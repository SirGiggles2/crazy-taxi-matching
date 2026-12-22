/* @unit 0C034EC8-0C035024 -macsave=1 -extra=a=400 */
typedef struct { float x, y, z; } VEC;
typedef struct { int num; int color; VEC pt[13]; int flag; } AREA;
typedef struct { char p0[0x18]; float y; int hit; } COL;
typedef struct { int a; int b; } GRIDAREA;

extern int D_0c0ec7d0[];
extern int CourseMode;
extern int D_0c1ebf30;
extern int MiniGame_No;
extern GRIDAREA **D_0c0ec764[];

void nlFastSinCos(int ang, float *s, float *c);
COL *GetCollision2D(VEC *pos, float r);
int Check2DAreaDX(VEC *pos, int b, int a);

int CheckKyakuArea(VEC *pos, int no)
{
    return Check2DAreaDX(pos, D_0c0ec764[D_0c1ebf30][MiniGame_No][no].b, D_0c0ec764[CourseMode][MiniGame_No][no].a);
}

void MakeKyakuTakeArea(AREA *area, VEC *pos, int type, float r)
{
    VEC *p, *top;
    COL *col;
    float y;
    int i, *q;

    p = top = area->pt;
    q = (int *)area;
    *q++ = 12;
    *q = D_0c0ec7d0[type];
    q += 40;
    *q = 0;
    if (CourseMode == 0) {
        y = pos->y;
    } else {
        y = pos->y + 40.0f;
    }
    i = 0;
    goto test;
    do {
        nlFastSinCos(i * 0x1555, &p->z, &p->x);
        p->x = pos->x + r * p->x;
        p->z = pos->z + r * p->z;
        p->y = y;
        col = GetCollision2D(p, 5.0f);
        if (col->hit == -1) {
            p->y = pos->y + 3.0f;
        } else {
            if (pos->y + -50.0f > col->y) {
                p->y = pos->y + 3.0f;
            } else {
                p->y = col->y + 3.0f;
            }
        }
        i++;
        p++;
test: ;
    } while (i < 12);
    *p = *top;
}
