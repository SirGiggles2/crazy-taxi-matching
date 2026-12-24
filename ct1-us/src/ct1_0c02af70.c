/* Partial, not a build unit yet: 0C02AF70-0C02B20C, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Crazy Taxi 1 US 0C02AF70-0C02B20C: length of the way from one place to another over the nine main roads
 * Shares its constant pool with TOANG and TOANG2 behind it, which are locked: cannot be a unit alone. */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC *pts; int *num; void *kind; } LANE;
typedef struct { char no[3][5], end[3][5]; } ROUTE;     /* up to three ways over five road pieces; the end of each one we come in by */

extern LANE *D_0c2a4350;
extern ROUTE *D_0c0e40b0[];             /* [from][to - from - 1] */
extern int D_0c08a460[];                /* points of each road */
float _builtin_fabsf(float x);
float getNearLineIndex(int mode, VEC *pts, int num, int *seg, VEC *pos);

float navi_GetRouteTbl(VEC *start, VEC *goal, int area)
{
    int seg, to, from, b, a, best, n, k, i;
    LANE *l, *q;
    ROUTE *p;
    float d, min, d1, d2;

    l = &D_0c2a4350[319];
    min = 999999.9f;
    for (i = 0; i <= 8; i++, l++) {
        d = getNearLineIndex(0, l->pts, *l->num, &seg, start);
        if (min > d) {
            from = seg;
            a = i;
            d1 = d;
            min = d;
        }
    }
    l = D_0c2a4350;
    if (area == -1) {
        min = 999999.9f;
        q = &l[319];
        for (i = 0; i <= 8; i++, q++) {
            d = getNearLineIndex(0, q->pts, *q->num, &seg, goal);
            if (min > d) {
                to = seg;
                b = i;
                d2 = min = d;
            }
        }
    } else {
        d2 = getNearLineIndex(0, l[area + 319].pts, *l[area + 319].num, &to, goal);
        b = area;
    }
    if (a == b) {
        best = _builtin_fabsf((float)(from - to));
    } else if (b > a) {
        p = &D_0c0e40b0[a][b - a - 1];
        best = 9999;
        for (i = 0; i < 3; i++) {
            if (p->no[i][0] != -1) {
                k = 1;
                if (p->end[i][0] == 1) n = D_0c08a460[a] - from;
                else n = from;
                while (p->no[i][k] != b) n += D_0c08a460[p->no[i][k++]];
                if (p->end[i][k] == 1) n += to;
                else n += D_0c08a460[b] - to;
                if (n < best) best = n;
            }
        }
    } else {
        p = &D_0c0e40b0[b][a - b - 1];
        best = 9999;
        for (i = 0; i < 3; i++) {
            if (p->no[i][0] != -1) {
                k = 1;
                if (p->end[i][0] == 1) n = D_0c08a460[b] - to;
                else n = to;
                while (p->no[i][k] != a) n += D_0c08a460[p->no[i][k++]];
                if (p->end[i][k] == 1) n += from;
                else n += D_0c08a460[a] - from;
                if (n < best) best = n;
            }
        }
    }
    d1 += best * 500.0f;
    return d1 + d2;
}

void FUN_0c02b1ec(void)
{
}

/* bit 15 of a register of the sound chip on, then off */
void FUN_0c02b1f0(void)
{
    volatile int *reg = (volatile int *)0x70002800;
    int v;

    v = *reg;
    v &= 0x7ff8;
    v |= 0x8000;
    *reg = v;
}

void FUN_0c02b200(void)
{
    volatile int *reg = (volatile int *)0x70002800;
    int v;

    v = *reg;
    v &= 0x7ff8;
    *reg = v;
}
