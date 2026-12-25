/* @unit 0C04BB30-0C04BF48 -macsave=1 +res00 +asmfunc=FUN_0c04bf14 */
/* Crazy Taxi 2 US 0C04BB30-0C04BF48: which area of the city a point is in, and which kind of road is under the car.
 * CheckAreaGrid, isPosInArea and the road checks have twins in Crazy Taxi 1 (ct1_0c030cc4.c, ct1_0c04e298.c, ct1_0c05ef68.c).
 * The first draft of ct1_0c05ef68.c came from consolesplayingconsoles/crazy-taxi-decomp (European release).
 * FUN_0c04bf14 stays Sega's bytes: the C below puts two moves in another order. */

typedef struct { float x, y, z; } VEC;
typedef float AREA;                         /* eight of them: x and z of four corners */
typedef struct { VEC pos; VEC n; float t; int kind; } RESULT;     /* t: the height */
typedef struct { char c[124]; VEC pos; } CAR;

extern AREA *D_0c2ac010;                    /* all areas */
extern short **D_0c2ac014;                  /* for each cell of the grid: the areas in it, -1 ends */
extern short **D_0c2ac018;                  /* for each area: its neighbours, -1 ends */
extern int D_0c2ac028, D_0c2ac02c;          /* the cell looked at last */
extern int D_0c2ac030, D_0c2ac034;          /* size of the grid */
extern float D_0c2ac038, D_0c2ac03c;        /* corner of the grid */
extern float D_0c2ac040, D_0c2ac044;        /* size of a cell */
extern AREA *D_0c2ac048, *D_0c2ac04c;       /* two more lists of areas, and how many */
extern int D_0c2ac050, D_0c2ac054;
extern int D_0c2abfc0, D_0c2abfc4, D_0c2abfc8;
extern int D_0c2abfd0[15];
extern int D_0c2ac060, D_0c2abfbc;
extern int D_0c2ac00c;
extern int D_0c12f238;
extern VEC D_0c175e38;
extern float D_0c175e3c;
extern CAR D_0c1739b4[];
extern AREA D_0c10a498[16][8], D_0c10a698[8];

RESULT *FUN_0c029b12(VEC *pos, float height);
int FUN_0c04c138(VEC *pos, float *area);

/* The area a point is in, or -1 */
int FUN_0c04bd7c(VEC *pos)
{
    short *list;

    if (D_0c2ac010) {
        D_0c2ac028 = (pos->x - D_0c2ac038) / D_0c2ac040;
        if (D_0c2ac028 < 0) {
            D_0c2ac028 = 0;
        } else if (D_0c2ac028 >= D_0c2ac030) {
            D_0c2ac028 = D_0c2ac030 - 1;
        }
        D_0c2ac02c = (pos->z - D_0c2ac03c) / D_0c2ac044;
        if (D_0c2ac02c < 0) {
            D_0c2ac02c = 0;
        } else if (D_0c2ac02c >= D_0c2ac034) {
            D_0c2ac02c = D_0c2ac034 - 1;
        }
        for (list = *(D_0c2ac014 + D_0c2ac028 * D_0c2ac034 + D_0c2ac02c); *list != -1; list++) {
            if (FUN_0c04c138(pos, D_0c2ac010 + *list * 8)) {
                return *list;
            }
        }
    }
    return -1;
}

/* The same in the first extra list, from the last area out to both sides */
int FUN_0c04be36(VEC *pos)
{
    int down, up, i;

    down = D_0c2abfc8;
    if (down < 0 || down >= D_0c2ac050) {
        down = 0;
    }
    if ((up = down + 1) >= D_0c2ac050) {
        up = 0;
    }
    for (i = (D_0c2ac050 + 1) >> 1; i != 0; i--) {
        if (FUN_0c04c138(pos, D_0c2ac048 + down * 8)) {
            return down;
        }
        if (FUN_0c04c138(pos, D_0c2ac048 + up * 8)) {
            return up;
        }
        down--;
        if (down < 0) {
            down = D_0c2ac050 - 1;
        }
        up++;
        if (up >= D_0c2ac050) {
            up = 0;
        }
    }
    return -1;
}

int FUN_0c04bed2(VEC *pos)
{
    int i;

    for (i = 0; i < D_0c2ac054; i++) {
        if (FUN_0c04c138(pos, D_0c2ac04c + i * 8)) {
            return i;
        }
    }
    return -1;
}

/* The neighbours of the area the car is in */
void FUN_0c04bf14(void)
{
    int *p, *q;
    short *list;
    int i;


    p = D_0c2abfd0;
    i = D_0c2abfc4;
    if (i < 0) {
        *p = -1;
    } else {
        list = D_0c2ac018[i];
        q = p;
        do {
            *q++ = -1;
        } while (q <= p + 14);
        i = 0;
        while (*list != -1) {
            D_0c2abfd0[i] = *list++;
            i++;
            if (i >= 14) {
                break;
            }
        }
    }
}

void FUN_0c04bf5e(int area, int *out)
{
    int i;
    short *list;

    if (area < 0) {
        *out = -1;
    } else {
        list = D_0c2ac018[area];
        i = 0;
        while (*list != -1) {
            out[i] = *list;
            list++;
            i++;
            if (i >= 14) {
                break;
            }
        }
        out[i] = -1;
    }
}

void FUN_0c04bfe0(void)
{
    int area;
    RESULT *c;

    area = D_0c2ac060;
    c = FUN_0c029b12(&D_0c175e38, 5.0f);
    if (c->kind != -1) {
        if (c->kind >= 17 && c->kind < 22) {
            if (D_0c2ac060 != 18) {
                area = D_0c2abfc0;
                D_0c2ac060 = area;
            }
        } else if (D_0c2ac060 >= 1) {
            if (c->t < D_0c175e3c) {
                area = 0;
                D_0c2ac060 = area;
            }
        }
    }
    D_0c2abfbc = area;
}

/* 2: in the subway, 1: on another special road */
int FUN_0c04c03a(void)
{
    int kind;
    RESULT *c;

    c = FUN_0c029b12(&D_0c1739b4[0].pos, 20.0f);
    if (c->kind != -1 && _builtin_fabsf(c->pos.y - D_0c1739b4[0].pos.y) <= 80.0f) {
        kind = D_0c12f238 = c->kind;
    } else {
        kind = D_0c12f238;
    }
    if (kind == 18)
        return 2;
    else if (kind >= 17 && kind < 22)
        return 1;
    else
        return 0;
}

void FUN_0c04c0c4(void)
{
    AREA *area;
    int i;

    D_0c2ac00c = 0;
    if (D_0c2abfc0 == 2 && D_0c2abfc8 != -1) {
        D_0c2ac00c = 1;
        area = D_0c10a498[0];
        for (i = 0; i < 16; i++, area += 8) {
            if (FUN_0c04c138(&D_0c1739b4[0].pos, area)) {
                D_0c2ac00c = 0;
                break;
            }
        }
    }
}

int FUN_0c04c11c(void)
{
    if (FUN_0c04c138(&D_0c1739b4[0].pos, D_0c10a698)) {
        return 1;
    }
    return 0;
}

/* Is the point on the inner side of all four edges? */
int FUN_0c04c138(VEC *pos, float *area)
{
    float x0, z0, x1, z1;
    int i;

    x0 = area[6] - pos->x;
    z0 = area[7] - pos->z;
    for (i = 4; i != 0; i--) {
        x1 = *area++ - pos->x;
        z1 = *area++ - pos->z;
        if (x0 * z1 - z0 * x1 < 0.0f) {
            return 0;
        }
        x0 = x1;
        z0 = z1;
    }
    return 1;
}
