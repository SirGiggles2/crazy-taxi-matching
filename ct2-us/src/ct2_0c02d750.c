/* @unit 0C02D750-0C02D8B4 -macsave=1 +res00 */
typedef struct { float x, y, z; } VEC;
typedef struct { int num; int color; VEC pt[13]; int flag; } AREA;
typedef struct { char p0[0x18]; float y; int hit; } COL;
typedef struct { char p0[0x68]; int grid; } CAR;

extern int D_0c126fac[];
extern int D_0c1ea81c;
extern CAR D_0c1739b4[];
extern VEC D_0c2758e4;
extern int D_0c2758f0;
extern int D_0c2758f4;
extern float D_0c2758f8;
extern float D_0c2758fc;
extern int D_0c275900;

void FUN_0c072150(int ang, float *s, float *c);
COL *FUN_0c029b12(VEC *pos, float r);
int CheckAreaGrid(VEC *pos, int grid);

void MakeKyakuTakeArea(AREA *area, VEC *pos, int type, float r)
{
    VEC *p, *top;
    COL *col;
    float y;
    int i, *q;

    p = top = area->pt;
    q = (int *)area;
    *q++ = 12;
    *q = D_0c126fac[type];
    q += 40;
    *q = 0;
    if (D_0c1ea81c == 0) {
        y = pos->y;
    } else {
        y = pos->y + 40.0f;
    }
    i = 0;
    goto test;
    do {
        FUN_0c072150(i * 0x1555, &p->z, &p->x);
        p->x = pos->x + r * p->x;
        p->z = pos->z + r * p->z;
        p->y = y;
        col = FUN_0c029b12(p, 5.0f);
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

void FUN_0c02d826(VEC *pos)
{
    D_0c2758e4 = *pos;
    D_0c2758f0 = 0;
    D_0c2758f8 = 0.0f;
    D_0c2758fc = 100.0f;
    D_0c275900 = 0;
    D_0c2758f4 = CheckAreaGrid(pos, D_0c1739b4[0].grid);
}
