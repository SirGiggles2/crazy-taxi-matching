/* Partial, not a build unit yet: 0C048E4A-0C049612, options +r01 -round=zero -macsave=1 -extra=a=400. */
/* Crazy Taxi 1 US 0C048E4A-0C049612: the angles of the current matrix, and the course line network */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { VEC x; float xw; VEC y; float yw; VEC z; float zw; VEC t; float tw; } MATRIX;
typedef struct { float dist; unsigned short next[2]; unsigned short prev; } LINK;
typedef struct { VEC *point; int *num; LINK *link; } LINE;      /* one line of the course */
typedef struct { int i0, start, num; } AREA;                    /* the lines of one area */

extern int D_0c1ebf30;
extern int D_0c1ebf34;          /* MiniGame_No */
extern AREA D_0c0c2bac[];
extern LINE *D_0c2a4350;

extern unsigned short nlArcTan2(float, float);
extern void nlPushMatrix(void *);
extern void nlPopMatrix(int);
extern void nlRotateAX(int);
extern void nlRotateAY(int);
extern void nlGetMatrix(MATRIX *);
extern void nlMultiMatrix(MATRIX *);
extern void nlUnitMatrix(void);
extern float nlLength(VEC *, VEC *);
extern float _builtin_sqrtf(float);

float getNearCoursePoint(int mode, int line, int *index, VEC *pos);

void getYXZrot(SVEC *ang)
{
    MATRIX m;

    nlPushMatrix(0);
    nlGetMatrix(&m);
    ang->y = nlArcTan2(m.z.x, m.z.z);
    ang->x = -nlArcTan2(m.z.y, _builtin_sqrtf(m.z.x * m.z.x + m.z.z * m.z.z));
    nlUnitMatrix();
    nlRotateAX(-ang->x);
    nlRotateAY(-ang->y);
    nlMultiMatrix(&m);
    nlGetMatrix(&m);
    ang->z = nlArcTan2(m.x.y, m.x.x);
    nlPopMatrix(1);
}

void getNearLineIndexAll(VEC *pos)
{
    int i, index, start, end, area;
    float min, d;
    VEC *near;

    area = D_0c1ebf30 + D_0c1ebf34;
    start = D_0c0c2bac[area].start;
    end = start + D_0c0c2bac[area].num;
    min = 3.4028235e38f;
    near = 0;
    for (i = start; i < end; i++) {
        index = 0;
        d = getNearCoursePoint(0, i, &index, pos);
        if (d < min) {
            min = d;
            near = &D_0c2a4350[i].point[index];
        }
    }
    pos->x = near->x;
    pos->y = near->y;
    pos->z = near->z;
}

/* getNearLineIndex */
float getNearLineIndex(int mode, VEC *point, int num, int *index, VEC *pos)
{
    register int i, j, near;
    int k;
    register float min2, d;
    float min;

    near = 0;
    min = 3.4028235e38f;
    switch (mode) {
    case 2:
        k = *index;
        d = min = nlLength(pos, &point[k]);
        do {
            i = k;
            min2 = d;
            k--;
            if (k < 0) k = num - 1;
            d = nlLength(pos, &point[k]);
        } while (d < min2);
        k = *index;
        d = min;
        do {
            near = k;
            min = d;
            k++;
            if (k >= num) k = 0;
            d = nlLength(pos, &point[k]);
        } while (d < min);
        if (min > min2) {
            min = min2;
            near = i;
        }
        break;
    case 1:
        i = *index;
        d = nlLength(pos, &point[i]);
        do {
            near = i;
            min = d;
            i++;
            if (i >= num) i = 0;
            d = nlLength(pos, &point[i]);
        } while (d < min);
        break;
    case 4:
        for (j = 0, i = *index; j < 7; j++, i--) {
            if (i < 0) i += num;
            d = nlLength(pos, &point[i]);
            if (d < min) {
                min = d;
                near = i;
            }
        }
    case 3:
        for (j = 0, i = *index; j < 7; j++, i++) {
            if (i >= num) i -= num;
            d = nlLength(pos, &point[i]);
            if (d < min) {
                min = d;
                near = i;
            }
        }
        break;
    case 0:
    default:
        for (i = 0; i < num; i++) {
            d = nlLength(pos, &point[i]);
            if (d < min) {
                min = d;
                near = i;
            }
        }
        break;
    }
    *index = near;
    return min;
}

float getNearCoursePoint(int mode, int line, int *index, VEC *pos)
{
    int i, j, near, num;
    float min, min2, d;
    VEC *point;

    near = 0;
    point = D_0c2a4350[line].point;
    min = 3.4028235e38f;
    num = *D_0c2a4350[line].num;
    switch (mode) {
    case 2:
        i = *index;
        d = min = nlLength(pos, &point[i]);
        do {
            j = i;
            min2 = d;
            i--;
            if (i < 0) i = num - 1;
            d = nlLength(pos, &point[i]);
        } while (d < min2);
        i = *index;
        d = min;
        do {
            near = i;
            min = d;
            i++;
            if (i >= num) i = 0;
            d = nlLength(pos, &point[i]);
        } while (d < min);
        if (min > min2) {
            min = min2;
            near = j;
        }
        break;
    case 1:
        i = *index;
        d = nlLength(pos, &point[i]);
        do {
            near = i;
            min = d;
            i++;
            if (i >= num) i = 0;
            d = nlLength(pos, &point[i]);
        } while (d < min);
        break;
    case 4:
        for (j = 0, i = *index; j < 7; j++, i--) {
            if (i < 0) i += num;
            d = nlLength(pos, &point[i]);
            if (d < min) {
                min = d;
                near = i;
            }
        }
    case 3:
        for (j = 0, i = *index; j < 7; j++, i++) {
            if (i >= num) i -= num;
            d = nlLength(pos, &point[i]);
            if (d < min) {
                min = d;
                near = i;
            }
        }
        break;
    case 0:
    default:
        for (i = 0; i < num; i++) {
            d = nlLength(pos, &point[i]);
            if (d < min) {
                min = d;
                near = i;
            }
        }
        break;
    }
    *index = near;
    return min;
}

/* getNearLinkedLine */
float getNearLinkedLine(int mode, int side, int *line, int *index, VEC *pos)
{
    int num, first, start, i, l, old;
    float min, d;
    VEC *point;

    point = D_0c2a4350[*line].point;
    num = *D_0c2a4350[*line].num;
    first = num;
    start = *index;
    min = getNearLineIndex(mode, point, num, index, pos);
    l = *line;
    i = *index;
    switch (mode) {
    case 2:
        while (i == 0) {
            old = l;
            l = D_0c2a4350[l].link->prev;
            if (l == old) break;
            point = D_0c2a4350[l].point;
            num = *D_0c2a4350[l].num;
            i = num - 1;
            d = getNearLineIndex(mode, point, num, &i, pos);
            if (d < min) {
                min = d;
                *line = l;
                *index = i;
            }
        }
    case 1:
        while (i == num - 1) {
            old = l;
            l = D_0c2a4350[old].link->next[side];
            if (l == 0) {
                l = D_0c2a4350[old].link->next[++side & 1];
            }
            if (l == old) break;
            point = D_0c2a4350[l].point;
            num = *D_0c2a4350[l].num;
            i = 0;
            d = getNearLineIndex(mode, point, num, &i, pos);
            if (d < min) {
                min = d;
                *line = l;
                *index = i;
            }
        }
        break;
    case 4:
        if (start < 7) {
            old = l;
            l = D_0c2a4350[l].link->prev;
            if (l == old) break;
            point = D_0c2a4350[l].point;
            num = *D_0c2a4350[l].num;
            i = num - 1;
            d = getNearLineIndex(mode, point, num, &i, pos);
            if (d < min) {
                min = d;
                *line = l;
                *index = i;
            }
        }
    case 3:
        if (start > first - 8) {
            old = l;
            l = D_0c2a4350[old].link->next[side];
            if (l == 0) {
                l = D_0c2a4350[old].link->next[++side & 1];
            }
            point = D_0c2a4350[l].point;
            num = *D_0c2a4350[l].num;
            i = 0;
            d = getNearLineIndex(mode, point, num, &i, pos);
            if (d < min) {
                min = d;
                *line = l;
                *index = i;
            }
        }
        break;
    case 0:
    default:
        break;
    }
    return min;
}

/* getCoursePointMove */
void getCoursePointMove(int *line, int *index, int side)
{
    LINE *p = &D_0c2a4350[*line];

    if (*index >= 0) {
        while (*index >= *p->num) {
            *index -= *p->num;
            if ((*line = p->link->next[side]) == 0) {
                *line = p->link->next[++side & 1];
            }
            p = &D_0c2a4350[*line];
        }
    } else {
        while (*index < 0) {
            *line = p->link->prev;
            p = &D_0c2a4350[*line];
            *index += *p->num;
        }
    }
}
