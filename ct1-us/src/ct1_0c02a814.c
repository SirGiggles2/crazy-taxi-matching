/* Partial, not a build unit yet: 0C02A814-0C02AF70, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Crazy Taxi 1 US 0C02A814-0C02AF70: the arrow of the Original course: which way to the goal over the nine main roads */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC *pts; int *num; void *kind; } LANE;
typedef struct { char no[3][5], end[3][5]; } ROUTE;     /* up to three ways over five road pieces; the end of each one we come in by */

extern LANE *D_0c2a4350;
extern ROUTE *D_0c0e40b0[];             /* [from][to - from - 1] */
extern int D_0c08a460[];                /* points of each road */
extern VEC D_0c1ebef8;                  /* goal: place, road, point on it, distance */
extern int D_0c1ebf04, D_0c1ebf08, D_0c1ebf0c;
extern VEC D_0c1ebf10;                  /* car: place, road, point on it, distance */
extern int D_0c1ebf1c, D_0c1ebf20;
extern float D_0c1ebf24;
float _builtin_fabsf(float x);
float getNearLineIndex(int mode, VEC *pts, int num, int *seg, VEC *pos);

void navi_GetRouteDataC(VEC *pos, int area)
{
    int i, seg;
    LANE *l;
    float d, best;

    D_0c1ebf10 = *pos;
    l = &D_0c2a4350[319];
    best = 999999.9f;
    for (i = 0; i <= 8; i++, l++) {
        if ((area == 44 || area == 55) && i == 7) {
            i++;
        } else {
            d = getNearLineIndex(0, l->pts, *l->num, &seg, pos);
            if (best > d) {
                best = d;
                D_0c1ebf24 = best;
                D_0c1ebf1c = i;
                D_0c1ebf20 = seg;
            }
        }
    }
}

void navi_GetRouteDataB(VEC *pos, int area)
{
    int i, seg;
    LANE *l, *p;
    float d, best;

    D_0c1ebef8 = *pos;
    l = D_0c2a4350;
    if (area == -1) {
        best = 999999.9f;
        p = &l[319];
        for (i = 0; i <= 8; i++, p++) {
            d = getNearLineIndex(0, p->pts, *p->num, &seg, pos);
            if (best > d) {
                best = d;
                D_0c1ebf0c = d;
                D_0c1ebf04 = i;
                D_0c1ebf08 = seg;
            }
        }
    } else {
        D_0c1ebf0c = getNearLineIndex(0, l[area + 319].pts, *l[area + 319].num, &D_0c1ebf08, pos);
        D_0c1ebf04 = area;
    }
}

void navi_GetRouteYa(VEC *out)
{
    int a, b, from, to, i, k, n, best, sel, ksel;
    ROUTE *p;
    LANE *l;

    a = D_0c1ebf1c;
    from = D_0c1ebf20;
    b = D_0c1ebf04;
    to = D_0c1ebf08;
    l = D_0c2a4350;
    if (a == b) {
        n = _builtin_fabsf((float)(from - to));
        if (n <= 8) *out = D_0c1ebef8;
        else if (D_0c1ebf08 > D_0c1ebf20) *out = D_0c2a4350[D_0c1ebf1c + 319].pts[D_0c1ebf20 + 3];
        else *out = D_0c2a4350[D_0c1ebf1c + 319].pts[D_0c1ebf20 - 3];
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
                if (n < best) {
                    sel = i;
                    best = n;
                }
            }
        }
        if (best <= 8) {
            *out = D_0c1ebef8;
        } else if (p->end[sel][0] == 1) {
            if (from + 3 < D_0c08a460[p->no[sel][0]]) {
                *out = D_0c2a4350[D_0c1ebf1c + 319].pts[D_0c1ebf20 + 3];
            } else if (p->end[sel][1] == 1) {
                *out = l[p->no[sel][1] + 319].pts[from - D_0c08a460[p->no[sel][0]] + 3];
            } else {
                *out = l[p->no[sel][1] + 319].pts[D_0c08a460[p->no[sel][1]] - (from - D_0c08a460[p->no[sel][0]] + 4)];
            }
        } else {
            if (from - 3 >= 0) {
                *out = D_0c2a4350[D_0c1ebf1c + 319].pts[D_0c1ebf20 - 3];
            } else if (p->end[sel][1] == 1) {
                *out = l[p->no[sel][1] + 319].pts[2 - from];
            } else {
                *out = l[p->no[sel][1] + 319].pts[D_0c08a460[p->no[sel][1]] + (from - 3)];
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
                if (n < best) {
                    ksel = k;
                    best = n;
                    sel = i;
                }
            }
        }
        if (best <= 8) {
            *out = D_0c1ebef8;
        } else if (p->end[sel][ksel] == -1) {
            if (from + 3 < D_0c08a460[p->no[sel][ksel]]) {
                *out = D_0c2a4350[D_0c1ebf1c + 319].pts[D_0c1ebf20 + 3];
            } else if (p->end[sel][ksel - 1] == -1) {
                *out = l[p->no[sel][ksel - 1] + 319].pts[from - D_0c08a460[p->no[sel][ksel]] + 3];
            } else {
                *out = l[p->no[sel][ksel - 1] + 319].pts[D_0c08a460[p->no[sel][ksel - 1]] - (from - D_0c08a460[p->no[sel][ksel]] + 4)];
            }
        } else {
            if (from - 3 >= 0) {
                *out = D_0c2a4350[D_0c1ebf1c + 319].pts[D_0c1ebf20 - 3];
            } else if (p->end[sel][ksel - 1] == -1) {
                *out = l[p->no[sel][ksel - 1] + 319].pts[2 - from];
            } else {
                *out = l[p->no[sel][ksel - 1] + 319].pts[from + D_0c08a460[p->no[sel][ksel - 1]] - 3];
            }
        }
    }
}
