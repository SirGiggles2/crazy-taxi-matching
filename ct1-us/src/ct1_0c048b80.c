/* Partial, not a build unit yet: 0C048B80-0C04A1DC, options +r01 -round=zero -macsave=1 -extra=a=400. */
/* Crazy Taxi 1 US 0C048B80-0C04A1DC: parts of the Goi debug tool. Missing: GoiTool, goiToolCourseMap, goiToolCoursePoint;
   0C048E4A-0C049612 is in ct1_0c048e4a.c */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { int no; VEC pos; } ENTRY;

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
extern int D_0c2a37ac;
extern ENTRY D_0c2a2b2c[200];
extern int D_0c2a37b0;
extern int D_0c2a37b4;
extern float D_0c2a37b8;
extern int D_0c1ebf6c;
extern char D_0c0c20ac[];
extern char D_0c0c20c8[];
extern VEC D_0c2a3f80;
extern float D_0c2a3f8c;
extern VEC D_0c0a35e8;
extern VEC D_0c2a3f3c;
extern VEC D_0c1775c0;
extern unsigned short D_0c1775d8;
extern unsigned short D_0c1775da;
extern void nlCalcVector(VEC *, VEC *);
extern float nlLength(VEC *, VEC *);
extern float nlFastCos(int);
extern float nlFastSin(int);
extern void nlObjPutSetLightDirectionV(VEC *);
extern void nlObjPutSetGlobalAmbience(float);
extern void nlLocate(int, int);
extern void nlPrintf(char *, ...);
extern void nlSubVector(VEC *, VEC *);
extern void nlAddVector(VEC *, VEC *);
extern float nlScalor(VEC *);
extern void nlPushUnitMatrix(void);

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

    TOANG(dir->x, dir->y, -dir->z, &ang.x, &ang.y);
    nlPushMatrix(0);
    nlTranslateV(pos);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlScale(scale, scale, scale);
    switch (type) {
    case 3:
        obj = D_0c46bab8;
        break;
    case 4:
        obj = D_0c46bab8;
        break;
    case 5:
        obj = D_0c46bab8;
        break;
    case 0:
        obj = D_0c46bab8;
        break;
    case 2:
        obj = D_0c46bab8;
        break;
    case 1:
    default:
        nlRotateAX(0x8000);
        obj = D_0c46bab8;
        break;
    }
    nlObjPut(obj);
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

int getShortRootPoint(int from, int to, int num)
{
    int d = to - from;

    if (abs(d) <= (num - 1) >> 1) return d;
    else if (to > from) return to - from - num;
    return to - from + num;
}

int getRootDistance(VEC *point, int num, VEC *pos, int from, VEC *pos2, int to, float *dist)
{
    int d;
    VEC v;

    d = getShortRootPoint(from, to, num);
    if (abs(d) <= 1) {
        *dist = nlLength(pos, pos2);
    } else {
        if (d < 0) v = point[(to + 1) % num];
        else v = point[(to - 1) % num];
        v.x += pos->x - point[from].x;
        v.y += pos->y - point[from].y;
        v.z += pos->z - point[from].z;
        *dist = (float)(abs(d) - 1) * 300.0f + nlLength(&v, pos2);
    }
    return d;
}

void goiToolPointEntry(int no, VEC *pos)
{
    if (no < 0) {
        D_0c2a37ac = 0;
    } else {
        if (D_0c2a37ac >= 200) return;
        D_0c2a2b2c[D_0c2a37ac].no = no;
        D_0c2a2b2c[D_0c2a37ac].pos = *pos;
        D_0c2a37ac++;
    }
}

void goiToolLight(int mode)
{
    VEC dir, pos;
    int key;
    int *pad;

    if (mode == 0) {
        D_0c2a37b0 = 0x2200;
        D_0c2a37b4 = 0x2900;
        D_0c2a37b8 = 0.65f;
    } else {
        pad = &D_0c1ebf6c;
        if (*pad & 4) {
            int *p = pad;

            D_0c2a37b8 += (float)((((key = *p) & 0x10) && D_0c2a37b8 < 1.0f) - ((key & 0x20) && D_0c2a37b8 > 0.0f)) * 0.01f;
        } else {
            D_0c2a37b0 += ((((key = *pad) & 0x10) != 0) - ((key & 0x20) != 0)) * 128;
            D_0c2a37b4 += ((((key = *pad) & 0x80) != 0) - ((key & 0x40) != 0)) * 128;
            D_0c2a37b0 &= 0xFFFF;
            D_0c2a37b4 &= 0xFFFF;
        }
        dir.x = nlFastCos(D_0c2a37b0) * nlFastSin(D_0c2a37b4);
        dir.y = nlFastSin(D_0c2a37b0);
        dir.z = nlFastCos(D_0c2a37b0) * nlFastCos(D_0c2a37b4);
        nlObjPutSetLightDirectionV(&dir);
        nlObjPutSetGlobalAmbience(D_0c2a37b8);
        pos.x = 0.0f;
        pos.y = 20.0f;
        pos.z = -50.0f;
        DispVector(&dir, &pos, 1.0f, 1);
        nlLocate(30, 40);
        nlPrintf(D_0c0c20ac, D_0c2a37b0, D_0c2a37b4, D_0c2a37b8);
    }
}

#define RAD2ANG(r) ((int)((r) * 65536.0f / 6.2831855f + 0.5f) & 0xFFFF)

void goiToolCamera(int mode)
{
    VEC w, v;
    int key;


    if (mode == 0) {
        D_0c2a3f80 = D_0c0a35e8;
        D_0c2a3f8c = 0.0f;
    } else {
        D_0c2a3f80.y -= (float)((((key = D_0c1ebf6c) & 0x80) && D_0c2a3f80.y > -0.08f) - ((key & 0x40) && D_0c2a3f80.y < 0.08f)) * 0.004f;
        D_0c2a3f80.y *= 0.8f;
        D_0c2a3f80.x += (float)((((key = D_0c1ebf6c) & 0x20) && D_0c2a3f80.x < 0.06f) - ((key & 0x10) && D_0c2a3f80.x > -0.06f)) * 0.004f;
        D_0c2a3f80.x *= 0.8f;
        D_0c2a3f8c += (float)((((key = D_0c1ebf6c) & 4) && D_0c2a3f8c < 8.0f) - ((key & 2) && D_0c2a3f8c > -8.0f)) * 0.4f;
        D_0c2a3f8c *= 0.8f;
        v = D_0c2a3f3c;
        nlSubVector(&v, &D_0c1775c0);
        nlPushUnitMatrix();
        nlRotateAY(D_0c1775da + RAD2ANG(D_0c2a3f80.y));
        nlRotateAX(D_0c1775d8 + RAD2ANG(D_0c2a3f80.x));
        w.x = w.y = 0.0f;
        w.z = -D_0c2a3f8c;
        nlCalcVector(&w, &w);
        nlAddVector(&D_0c1775c0, &w);
        w.x = w.y = 0.0f;
        w.z = -nlScalor(&v);
        nlCalcVector(&w, &w);
        nlAddVector(&w, &D_0c1775c0);
        D_0c2a3f3c = w;
        nlPopMatrix(1);
        nlLocate(1, 50);
        nlPrintf(D_0c0c20c8, D_0c1775c0.x, D_0c1775c0.y, D_0c1775c0.z);
    }
}
