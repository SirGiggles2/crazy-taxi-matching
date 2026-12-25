/* @unit 0C046268-0C04742C -macsave=1 +res00 +tail=FUN_0c047624 +asmfunc=FUN_0c046658,FUN_0c046772 */
/* Crazy Taxi 2 US 0C046268-0C04742C: small helpers, the course line network and the Goi debug tool
   (names from Crazy Taxi 1 where the twin has one). FUN_0c046658 (the vector drawer) and FUN_0c046772 stay Sega's bytes: C not exact yet.
   Sega's source file goes on behind this unit. */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { float dist; unsigned short next[2]; unsigned short prev; } LINK;
typedef struct { VEC *point; int *num; LINK *link; } LINE;      /* one line of the course */
typedef struct { int i0, start, num; } AREA;                    /* the lines of one area */
typedef struct { int no; VEC pos; } ENTRY;
typedef struct { int a, b, mode; } GOI;
typedef struct { int on, push; char pad[44]; } PAD;
typedef struct { VEC x; float xw; VEC y; float yw; VEC z; float zw; VEC t; float tw; } MATRIX;

extern void _builtin_sleep(void);
extern unsigned int D_0c12d6cc;         /* random seed */
extern int D_0c12d6d0;
extern float D_0c12d6d4;
extern int D_0c2aa724;
extern GOI D_0c2aa71c;
extern int D_0c2aa714;
extern int D_0c2aa718;
extern int D_0c12aec8;
extern int D_0c12aecc;
extern int D_0c12aed4;
extern float D_0c2abb54;
extern int D_0c1ea840;
extern int D_0c1eae0c;
extern int D_0c2aa3f4;
extern int D_0c2aa3f0;
extern int D_0c2abb60;
extern float D_0c175e9c;
extern char D_0c4012f8[];
extern int FUN_0c0702f0(void);
extern void FUN_0c030eb4(void);
extern void SetMotionBlurStrength(float);
extern void FUN_0c047624(int);
extern void FUN_0c0476dc(int);
extern unsigned short nlArcTan2(float, float);        /* nlArcTan2 */
extern void TOANG(float, float, float, unsigned short *, unsigned short *);       /* TOANG */
extern void nlPushMatrix(void *);        /* nlPushMatrix */
extern void nlPopMatrix(int);           /* nlPopMatrix */
extern void FUN_0c073a60(VEC *);         /* nlTranslateV */
extern void nlRotateAY(int);           /* nlRotateAY */
extern void nlRotateAX(int);           /* nlRotateAX */
extern void nlScale(float, float, float);   /* nlScale */
extern void nlObjPut(void *);        /* nlObjPut */
extern int FUN_0c07ffac(int);            /* abs */
extern AREA D_0c0f15e0[];
extern LINE *D_0c2abb7c;
extern MATRIX *nlGetMatrix(void *);      /* nlGetMatrix */
extern void nlUnitMatrix(void);          /* nlUnitMatrix */
extern void FUN_0c072290(VEC *, VEC *);  /* nlCalcVector */
extern float nlLength(VEC *, VEC *); /* nlLength */
extern float _builtin_sqrtf(float);
extern int D_0c2ab3a8;
extern ENTRY D_0c2aa728[200];
extern int D_0c2ab3ac;
extern int D_0c2ab3b0;
extern float D_0c2ab3b4;
extern PAD D_0c1ea858[];
extern char D_0c0f1410[];
extern VEC D_0c2abb6c;
extern float D_0c2abb78;
extern VEC D_0c0c1720;
extern VEC D_0c2abb38;
extern VEC D_0c175e38;
extern unsigned short D_0c175e50;
extern unsigned short D_0c175e52;
extern float FUN_0c072148(int);
extern float FUN_0c072140(int);
extern void nlObjPutSetLightDirectionV(VEC *);         /* nlObjPutSetLightDirectionV */
extern void FUN_0c076130(float);
extern void nlLocate(int, int);      /* nlLocate */
extern void nlPrintf(char *, ...);   /* nlPrintf */
extern void nlSubVector(VEC *, VEC *);  /* nlSubVector */
extern void nlAddVector(VEC *, VEC *);  /* nlAddVector */
extern float FUN_0c073c60(VEC *);        /* length of a vector */
extern void FUN_0c073360(void);          /* nlPushUnitMatrix */

void FUN_0c0471c4(int no, VEC *pos);
void FUN_0c047216(int mode);
void FUN_0c04739a(int mode);
float getNearCoursePoint(int mode, int line, int *index, VEC *pos);

/* extRandomSeed */
void FUN_0c046460(int seed)
{
    D_0c12d6cc = seed;
}

/* extRandomInt */
int FUN_0c046466(void)
{
    D_0c12d6cc = D_0c12d6cc * 0x41C64E6D + 12345;
    D_0c12d6d0 = D_0c12d6d0 + 1;
    if (D_0c12d6d0 > 100) D_0c12d6d0 = 0;
    return (D_0c12d6cc >> 16) & 0x7FFF;
}

/* extRandom */
float FUN_0c046498(void)
{
    return (float)FUN_0c046466() * 3.0517578125e-05f;
}

/* extRandomLast */
int FUN_0c0464ae(void)
{
    return (D_0c12d6cc >> 16) & 0x7FFF;
}

float usedCpuPowerCheck(void)
{
    float now, used;

    now = (float)FUN_0c0702f0();
    used = now - D_0c12d6d4;
    D_0c12d6d4 = now;
    return used / 150.0f;
}

/* getGoiToolFlag */
int FUN_0c0464de(int flag)
{
    if (flag & D_0c2aa724) return 1;
    return 0;
}

/* GoiTool */
void FUN_0c0464f0(int mode)
{
    if (mode == 0) {
        D_0c2aa71c.a = 0;
        D_0c2aa71c.b = 0;
        D_0c2aa71c.mode = 2;
        D_0c2aa714 = 0;
        D_0c2aa718 = 0;
        D_0c12aec8 = -1;
        D_0c12aecc = 0;
        D_0c12aed4 = 0;
        FUN_0c0471c4(-1, 0);
        FUN_0c047216(0);
        FUN_0c04739a(0);
        FUN_0c030eb4();
        D_0c2abb54 = 0.5f;
        SetMotionBlurStrength(D_0c2abb54);
        if (D_0c1ea840 == 0 || (D_0c1ea840 == 1 && D_0c1eae0c == 0)) FUN_0c047624(0);
        else FUN_0c047624(4);
        FUN_0c0476dc(1);
        FUN_0c0476dc(5);
        if (D_0c1ea840 == 0 || D_0c2aa3f4 == 1 || D_0c2aa3f0 == 1) FUN_0c0476dc(3);
        else FUN_0c0476dc(2);
        D_0c2abb60 = 0;
        return;
    }
    FUN_0c0476dc(5);
}

float screenOutCheck(VEC *pos)
{
    float r = 0.0f;

    if (pos->z < 0.0f) {
        if (nlArcTan2(_builtin_fabsf(pos->x), -pos->z) < ((int)(D_0c175e9c * 65536.0f / 360.0f + 0.5f) & 0xFFFF)) r = pos->z;
    }
    return r;
}

/* DispVector */
void FUN_0c046658(VEC *dir, VEC *pos, float scale, int type)
{
    SVEC ang;
    register void (*put)(void *);
    register void *obj;

    TOANG(dir->x, dir->y, -dir->z, &ang.x, &ang.y);
    nlPushMatrix(0);
    FUN_0c073a60(pos);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlScale(scale, scale, scale);
put = nlObjPut;
    switch (type) {
    case 3:
    case 4:
    case 5:
    case 0:
 obj = D_0c4012f8;
 break;
    case 2:
 obj = D_0c4012f8;
 break;
    case 1:
    default:
 nlRotateAX(0x8000);
 break;
    }
put(obj);
    nlPopMatrix(1);
}

/* stepToTarget */
int US_0c0464f6(float *cur, float target, float step)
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

/* getAngleStep */
int FUN_0c046724(int from, int to, float rate)
{
    int d = to - from;

    if (FUN_0c07ffac(d) < 0x8000) return (int)((float)d * rate);
    else if (to > from) return (int)((float)(d - 0x10000) * rate);
    return (int)((float)(d + 0x10000) * rate);
}

/* getAngleStepMax */
int FUN_0c046772(short from, short to, float rate, float max)
{
    int d;

    d = FUN_0c046724((unsigned short)from, (unsigned short)to, rate);
    if ((float)d < -max) d = (int)-max;
    else if ((float)d > max) d = (int)max;
    return d;
}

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
    int k;
    register float min, min2, d;
    float first, e;

    near = 0;
    min = 3.4028235e38f;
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
    point = D_0c2abb7c[line].point;
    num = *D_0c2abb7c[line].num;
    min = 3.4028235e38f;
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
            if ((l = D_0c2abb7c[old].link->next[side]) == 0) {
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

/* getShortRootPoint */
int FUN_0c04707e(int from, int to, int num)
{
    int d = to - from;

    if (FUN_0c07ffac(d) <= (num - 1) >> 1) return d;
    else if (to > from) return to - from - num;
    return to - from + num;
}

int getRootDistance(VEC *point, int num, VEC *pos, int from, VEC *pos2, int to, float *dist)
{
    int d;
    VEC v;

    d = FUN_0c04707e(from, to, num);
    if (FUN_0c07ffac(d) <= 1) {
        *dist = nlLength(pos, pos2);
    } else {
        if (d < 0) v = point[(to + 1) % num];
        else v = point[(to - 1) % num];
        v.x += pos->x - point[from].x;
        v.y += pos->y - point[from].y;
        v.z += pos->z - point[from].z;
        *dist = (float)(FUN_0c07ffac(d) - 1) * 300.0f + nlLength(&v, pos2);
    }
    return d;
}

/* goiToolPointEntry */
void FUN_0c0471c4(int no, VEC *pos)
{
    if (no < 0) {
        D_0c2ab3a8 = 0;
        return;
    }
    if (D_0c2ab3a8 >= 200) return;
    D_0c2aa728[D_0c2ab3a8].no = no;
    D_0c2aa728[D_0c2ab3a8].pos = *pos;
    D_0c2ab3a8++;
}

/* goiToolLight */
void FUN_0c047216(int mode)
{
    VEC dir, pos;

    if (mode == 0) {
        D_0c2ab3ac = 0x2200;
        D_0c2ab3b0 = 0x2900;
        D_0c2ab3b4 = 0.65f;
    } else {
        if (D_0c1ea858[0].on & 4) {
            D_0c2ab3b4 += (float)(((D_0c1ea858[0].on & 0x10) && D_0c2ab3b4 < 1.0f) - ((D_0c1ea858[0].on & 0x20) && D_0c2ab3b4 > 0.0f)) * 0.01f;
        } else {
            D_0c2ab3ac += (((D_0c1ea858[0].on & 0x10) != 0) - ((D_0c1ea858[0].on & 0x20) != 0)) * 128;
            D_0c2ab3b0 += (((D_0c1ea858[0].on & 0x80) != 0) - ((D_0c1ea858[0].on & 0x40) != 0)) * 128;
            D_0c2ab3ac &= 0xFFFF;
            D_0c2ab3b0 &= 0xFFFF;
        }
        dir.x = FUN_0c072148(D_0c2ab3ac) * FUN_0c072140(D_0c2ab3b0);
        dir.y = FUN_0c072140(D_0c2ab3ac);
        dir.z = FUN_0c072148(D_0c2ab3ac) * FUN_0c072148(D_0c2ab3b0);
        nlObjPutSetLightDirectionV(&dir);
        FUN_0c076130(D_0c2ab3b4);
        pos.x = 0.0f;
        pos.y = 20.0f;
        pos.z = -50.0f;
        FUN_0c046658(&dir, &pos, 1.0f, 1);
        nlLocate(30, 40);
        nlPrintf(D_0c0f1410, D_0c2ab3ac, D_0c2ab3b0, D_0c2ab3b4);
    }
}

#define RAD2ANG(r) ((int)((r) * 65536.0f / 6.2831855f + 0.5f) & 0xFFFF)

/* goiToolCamera */
void FUN_0c04739a(int mode)
{
    VEC w, v;
    int key;

    if (mode == 0) {
        D_0c2abb6c = D_0c0c1720;
        D_0c2abb78 = 0.0f;
    } else {
        D_0c2abb6c.y -= (float)((((key = D_0c1ea858[0].on) & 0x80) && D_0c2abb6c.y > -0.08f) - ((key & 0x40) && D_0c2abb6c.y < 0.08f)) * 0.004f;
        D_0c2abb6c.y *= 0.8f;
        D_0c2abb6c.x += (float)((((key = D_0c1ea858[0].on) & 0x20) && D_0c2abb6c.x < 0.06f) - ((key & 0x10) && D_0c2abb6c.x > -0.06f)) * 0.004f;
        D_0c2abb6c.x *= 0.8f;
        D_0c2abb78 += (float)((((key = D_0c1ea858[0].on) & 4) && D_0c2abb78 < 8.0f) - ((key & 2) && D_0c2abb78 > -8.0f)) * 0.4f;
        D_0c2abb78 *= 0.8f;
        v = D_0c2abb38;
        nlSubVector(&v, &D_0c175e38);
        FUN_0c073360();
        nlRotateAY(D_0c175e52 + RAD2ANG(D_0c2abb6c.y));
        nlRotateAX(D_0c175e50 + RAD2ANG(D_0c2abb6c.x));
        w.x = w.y = 0.0f;
        w.z = -D_0c2abb78;
        FUN_0c072290(&w, &w);
        nlAddVector(&D_0c175e38, &w);
        w.x = w.y = 0.0f;
        w.z = -FUN_0c073c60(&v);
        FUN_0c072290(&w, &w);
        nlAddVector(&w, &D_0c175e38);
        D_0c2abb38 = w;
        nlPopMatrix(1);
    }
}

/* Stand-ins for the next functions of Sega's file; the first is long so the constants come before it */
#define Z8 _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep();
#define Z64 Z8 Z8 Z8 Z8 Z8 Z8 Z8 Z8
#define Z512 Z64 Z64 Z64 Z64 Z64 Z64 Z64 Z64
void FUN_0c047624(int a)
{
    Z512 Z512
}

void FUN_0c0476dc(int a)
{
    Z64 Z64 Z64 Z64 Z64
}
