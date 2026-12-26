/* @unit 0C048B80-0C049612 +r01 -round=zero -macsave=1 -extra=a=400 +asmfunc=DispVector +tail=getShortRootPoint */
/* Crazy Taxi 1 US 0C048B80-0C049612: the Goi debug tool, first half of Sega's file, with the course line network and its nearest-point search.
   DispVector keeps its original instructions (+asmfunc): one branch differs.
   The second half is linked, ct1_0c049612.c. */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { int no; VEC pos; } ENTRY;
typedef struct { int on, push; char pad[44]; } PAD;

extern float D_0c177624;
extern char D_0c46bab8[];
extern unsigned short nlArcTan2(float, float);
extern void TOANG(float, float, float, unsigned short *, unsigned short *);
extern void nlPushMatrix(void *);
extern void nlPopMatrix(int);
extern void nlTranslateV(VEC *);
extern void nlRotateAY(int);
extern void nlRotateAX(int);
extern void nlScale(float, float, float);
extern void nlObjPut(void *);
extern int abs(int);
extern float nlLength(VEC *, VEC *);

typedef struct { VEC x; float xw; VEC y; float yw; VEC z; float zw; VEC t; float tw; } MATRIX;
typedef struct { float dist; unsigned short next[2]; unsigned short prev; } LINK;
typedef struct { VEC *point; int *num; LINK *link; } LINE;      /* one line of the course */
typedef struct { int i0, start, num; } AREA;                    /* the lines of one area */

extern int D_0c1ebf30;
extern int D_0c1ebf34;          /* MiniGame_No */
extern AREA D_0c0c2bac[];
extern LINE *D_0c2a4350;

extern void nlGetMatrix(MATRIX *);
extern void nlMultiMatrix(MATRIX *);
extern void nlUnitMatrix(void);
extern float _builtin_sqrtf(float);

float getNearCoursePoint(int mode, int line, int *index, VEC *pos);
extern struct { int i0, flag, mode; } D_0c2a2b20;
extern int D_0c2a2b18;          /* frames a key has been held */
extern int D_0c2a2b1c;
extern int D_0c0f18e0, D_0c0f18e4, D_0c0f18ec;
extern float D_0c2a3f58;
extern int D_0c1ebf54;
extern int D_0c2a2b10;
extern int D_0c2a3f64;
extern void MotionBlurOff(void);
extern void SetMotionBlurStrength(float);
extern void setReplayType(int);
extern void replay(int);
extern void goiToolCamData(int);

void goiToolPointEntry(int no, VEC *pos);
void goiToolCourseMap(int mode);
void goiToolCoursePoint(int mode);
void goiToolLight(int mode);

void GoiTool(int mode)
{
    if (mode == 0) {
        D_0c2a2b20.i0 = 0;
        D_0c2a2b20.flag = 0;
        D_0c2a2b20.mode = 2;
        D_0c2a2b18 = 0;
        D_0c2a2b1c = 0;
        D_0c0f18e0 = -1;
        D_0c0f18e4 = 0;
        D_0c0f18ec = 0;
        goiToolPointEntry(-1, 0);
        goiToolCourseMap(0);
        goiToolCoursePoint(0);
        goiToolLight(0);
        goiToolCamData(0);
        MotionBlurOff();
        D_0c2a3f58 = 0.5f;
        SetMotionBlurStrength(D_0c2a3f58);
        setReplayType(0);
        replay(1);
        replay(5);
        if (D_0c1ebf54 == 0 || D_0c2a2b10 == 1) replay(3);
        else replay(2);
        D_0c2a3f64 = 0;
    }
}

float screenOutCheck(VEC *pos)
{
    float r = 0.0f;

    if (pos->z < 0.0f) {
        if (nlArcTan2(_builtin_fabsf(pos->x), -pos->z) < ((int)(D_0c177624 * 65536.0f / 360.0f + 0.5f) & 0xFFFF)) r = pos->z;
    }
    return r;
}

void DispVector(VEC *dir, VEC *pos, float scale, int type)
{
    SVEC ang;
    void *obj;
    void (*put)(void *);

    put = nlObjPut;
    TOANG(dir->x, dir->y, -dir->z, &ang.x, &ang.y);
    nlPushMatrix(0);
    nlTranslateV(pos);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlScale(scale, scale, scale);
    obj = D_0c46bab8;
    put = nlObjPut;
    switch (type) {
    case 2:
    case 5:
        put(obj);
        break;
    case 1:
    default:
        nlRotateAX(0x8000);
        put(obj);
        break;
    case 0:
    case 3:
    case 4:
        put(obj);
        break;
    }
    nlPopMatrix(1);
}

int convergeFloat(float *cur, float target, float step)
{
    float half = step * 0.5f;

    if (*cur > target + half) *cur -= step;
    else if (*cur < target - half) *cur += step;
    else {
        *cur = target;
        return 1;
    }
    return 0;
}

int convergeRot(unsigned short from, unsigned short to, float rate)
{
    if (abs(to - from) < 0x8000) return (int)((float)(to - from) * rate);
    else if (to > from) return (int)((float)(to - from - 0x10000) * rate);
    return (int)((float)(to - from + 0x10000) * rate);
}

int convergeRotLimit(unsigned short from, unsigned short to, float rate, float max)
{
    int d;

    d = convergeRot(from, to, rate);
    if ((float)d < -max) d = (int)-max;
    else if ((float)d > max) d = (int)max;
    return d;
}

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
    min = 1000000.0f;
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
    register float min, min2, d;
    float first, e;

    near = 0;
    min = 1000000.0f;
    switch (mode) {
    case 2:
        k = *index;
        e = first = nlLength(pos, &point[k]);
        do {
            i = k;
            min2 = e;
            k--;
            if (k < 0) k = num - 1;
            e = nlLength(pos, &point[k]);
        } while (e < min2);
        k = *index;
        e = first;
        do {
            near = k;
            min = e;
            k++;
            if (k >= num) k = 0;
            e = nlLength(pos, &point[k]);
        } while (e < min);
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
            e = nlLength(pos, &point[i]);
            if (e < min) {
                min = e;
                near = i;
            }
        }
    case 3:
        for (j = 0, i = *index; j < 7; j++, i++) {
            if (i >= num) i -= num;
            e = nlLength(pos, &point[i]);
            if (e < min) {
                min = e;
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
    min = 1000000.0f;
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
            if ((l = D_0c2a4350[old].link->next[side]) == 0) {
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

/* Not in this unit (+tail): the rest of Sega's file as far as GoiTool calls it, empty functions of about the right length.
   The compiler reloads replay's address at each call only when replay is in the same file, and calls by bsr what is near enough. */
#define W1 _builtin_sleep();
#define W4 W1 W1 W1 W1
#define W16 W4 W4 W4 W4
#define W64 W16 W16 W16 W16
#define W256 W64 W64 W64 W64
int getShortRootPoint(int from, int to, int num)
{
    W16 W16 W1 return 0;
}
float getRootDistance(void)
{
    W64 W16 W16 W16 W4 W4 W4 W1 W1 W1 return 0;
}
void goiToolPointEntry(int no, VEC *pos)
{
    W16 W16 W4 W4
}
void goiToolCourseMap(int mode)
{
    W256 W64 W64 W64 W4
}
void goiToolCoursePoint(int mode)
{
    W256 W4 W1 W1
}
void goiToolLight(int mode)
{
    W64 W64 W64 W16 W16 W1
}
void goiToolCamera(int mode)
{
    W256 W16 W16 W1 W1 W1
}
void goiToolCamData(int mode)
{
    W256 W256 W256 W256 W256 W256 W4 W4 W4
}
void setReplayType(int n)
{
    W16 W4 W4 W4 W1 W1 W1
}
void replay(int n)
{
    W256 W64 W16 W4 W4 W4 W1 W1 W1
}
