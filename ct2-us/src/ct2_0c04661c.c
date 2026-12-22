/* Partial, not a build unit yet: 0C04661C-0C046E86, options -macsave=1 +res00. */
/* Crazy Taxi 2 US 0C046268-0C04742C (one of three parts) (one of three parts): small helpers, the course line network and the Goi debug tool
   (names from Crazy Taxi 1 where the twin has one) */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { float dist; unsigned short next[2]; unsigned short prev; } LINK;
typedef struct { VEC *point; int *num; LINK *link; } LINE;      /* one line of the course */
typedef struct { int i0, start, num; } AREA;                    /* the lines of one area */
typedef struct { VEC x; float xw; VEC y; float yw; VEC z; float zw; VEC t; float tw; } MATRIX;
typedef struct { int a, b, mode; } GOI;

extern AREA D_0c0f15e0[];
extern LINE *D_0c2abb7c;

extern unsigned short nlArcTan2(float, float);        /* nlArcTan2 */
extern void nlPushMatrix(void *);        /* nlPushMatrix */
extern void nlPopMatrix(int);           /* nlPopMatrix */
extern void nlRotateAY(int);           /* nlRotateAY */
extern void nlRotateAX(int);           /* nlRotateAX */
extern MATRIX *nlGetMatrix(void *);      /* nlGetMatrix */
extern void nlUnitMatrix(void);          /* nlUnitMatrix */
extern void FUN_0c072290(VEC *, VEC *);  /* nlCalcVector */
extern float nlLength(VEC *, VEC *); /* nlLength */
extern float _builtin_sqrtf(float);

float getNearCoursePoint(int mode, int line, int *index, VEC *pos);

/* getYXZrot */
void FUN_0c046814(SVEC *ang)
{
    VEC v;
    MATRIX *m;

    nlPushMatrix(0);
    m = nlGetMatrix(0);
    ang->y = nlArcTan2(m->z.x, m->z.z);
    ang->x = -nlArcTan2(m->z.y, _builtin_sqrtf(m->z.x * m->z.x + m->z.z * m->z.z));
    v = m->x;
    nlUnitMatrix();
    nlRotateAX(-ang->x);
    nlRotateAY(-ang->y);
    FUN_0c072290(&v, &v);
    ang->z = nlArcTan2(v.y, v.x);
    nlPopMatrix(1);
}

/* getNearLineIndexAll */
float FUN_0c0468aa(int area, VEC *pos)
{
    int i, index, start, end;
    float min, d;
    VEC *near;

    start = D_0c0f15e0[area].start;
    end = start + D_0c0f15e0[area].num;
    min = 3.4028235e38f;
    near = 0;
    for (i = start; i < end; i++) {
        index = 0;
        d = getNearCoursePoint(0, i, &index, pos);
        if (d < min) {
            min = d;
            near = &D_0c2abb7c[i].point[index];
        }
    }
    if (near) *pos = *near;
    return min;
}

/* getNearLineIndexAll2 */
float FUN_0c04693c(int area, VEC *pos, int *outIndex, int *outLine)
{
    int i, index, start, end;
    float min, d;
    VEC *near;

    start = D_0c0f15e0[area].start;
    end = D_0c0f15e0[area].num + start;
    min = 3.4028235e38f;
    near = 0;
    for (i = start; i < end; i++) {
        index = 0;
        d = getNearCoursePoint(0, i, &index, pos);
        if (d < min) {
            min = d;
            near = &D_0c2abb7c[i].point[index];
            *outIndex = index;
            *outLine = i;
        }
    }
    if (near) {
        pos->x = near->x;
        pos->y = near->y;
        pos->z = near->z;
    }
    return min;
}

/* getNearLineIndex */
float FUN_0c0469e2(int mode, VEC *point, int num, int *index, VEC *pos)
{
    register int i, j, near;
    register float min, min2, d;

    near = 0;
    min = 3.4028235e38f;
    switch (mode) {
    case 2:
        j = *index;
        d = min = nlLength(pos, &point[j]);
        do {
            i = j;
            min2 = d;
            j--;
            if (j < 0) j = num - 1;
            d = nlLength(pos, &point[j]);
        } while (d < min2);
        j = *index;
        d = min;
        do {
            near = j;
            min = d;
            j++;
            if (j >= num) j = 0;
            d = nlLength(pos, &point[j]);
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
    point = D_0c2abb7c[line].point;
    min = 3.4028235e38f;
    num = *D_0c2abb7c[line].num;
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
float FUN_0c046d8c(int mode, int side, int *line, int *index, VEC *pos)
{
    int num, first, start, i, l, old;
    float min, d;
    VEC *point;

    point = D_0c2abb7c[*line].point;
    num = *D_0c2abb7c[*line].num;
    first = num;
    start = *index;
    min = FUN_0c0469e2(mode, point, num, index, pos);
    l = *line;
    i = *index;
    switch (mode) {
    case 2:
        while (i == 0) {
            old = l;
            l = D_0c2abb7c[l].link->prev;
            if (l == old) break;
            point = D_0c2abb7c[l].point;
            num = *D_0c2abb7c[l].num;
            i = num - 1;
            d = FUN_0c0469e2(mode, point, num, &i, pos);
            if (d < min) {
                min = d;
                *line = l;
                *index = i;
            }
        }
    case 1:
        while (i == num - 1) {
            old = l;
            l = D_0c2abb7c[old].link->next[side];
            if (l == 0) {
                l = D_0c2abb7c[old].link->next[++side & 1];
            }
            if (l == old) break;
            point = D_0c2abb7c[l].point;
            num = *D_0c2abb7c[l].num;
            i = 0;
            d = FUN_0c0469e2(mode, point, num, &i, pos);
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
            l = D_0c2abb7c[l].link->prev;
            if (l == old) break;
            point = D_0c2abb7c[l].point;
            num = *D_0c2abb7c[l].num;
            i = num - 1;
            d = FUN_0c0469e2(mode, point, num, &i, pos);
            if (d < min) {
                min = d;
                *line = l;
                *index = i;
            }
        }
    case 3:
        if (start > first - 8) {
            old = l;
            l = D_0c2abb7c[old].link->next[side];
            if (l == 0) {
                l = D_0c2abb7c[old].link->next[++side & 1];
            }
            point = D_0c2abb7c[l].point;
            num = *D_0c2abb7c[l].num;
            i = 0;
            d = FUN_0c0469e2(mode, point, num, &i, pos);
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
void FUN_0c046fde(int *line, int *index, int side)
{
    LINE *p = &D_0c2abb7c[*line];

    if (*index >= 0) {
        while (*index >= *p->num) {
            *index -= *p->num;
            if ((*line = p->link->next[side]) == 0) {
                *line = p->link->next[++side & 1];
            }
            p = &D_0c2abb7c[*line];
        }
    } else {
        while (*index < 0) {
            *line = p->link->prev;
            p = &D_0c2abb7c[*line];
            *index += *p->num;
        }
    }
}
