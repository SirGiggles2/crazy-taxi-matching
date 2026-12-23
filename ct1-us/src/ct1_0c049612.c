/* @unit 0C049612-0C04A1DC +r01 -round=zero -macsave=1 -extra=a=400 +align-long-pools */
/* Crazy Taxi 1 US 0C049612-0C04A1DC: the Goi debug tool, second half of Sega's file: distance along a route, course map, light and camera.
   The first half is in ct1_0c048b80.c. +align-long-pools: this part starts 2 bytes past a longword. */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { int no; VEC pos; } ENTRY;
typedef struct { int on, push; char pad[44]; } PAD;

extern char D_0c46bab8[];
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
extern PAD D_0c1ebf6c[];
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

typedef struct { float dist; unsigned short next[2]; unsigned short prev; } LINK;
typedef struct { VEC *point; int *num; LINK *link; } LINE;      /* one line of the course */

extern LINE *D_0c2a4350;

extern int D_0c2a2b18;          /* frames a key has been held */
extern int D_0c2a4354;          /* number of lines */
extern int D_0c2a3f70, D_0c2a3f74;      /* line and point of the course map */
extern int D_0c2a3f78, D_0c2a3f7c;      /* line and point of the single point */
extern int D_0c1ec050;          /* frame counter */
extern char D_0c5b4960[];
extern char D_0c0bfc00[];     /* names of the lines */
extern char D_0c0c208c[];
extern char D_0c0c209c[];
extern void nlTranslate(float, float, float);
extern void nlTranslateNV(VEC *);
extern void nlObjPutSetFadeColor(float, float, float);
extern void ResetFadeColor(void);
extern void nlObjPutUseViewMatrix(void *);

void goiToolPointEntry(int no, VEC *pos);
void goiToolCourseMap(int mode);
void goiToolCoursePoint(int mode);
void goiToolLight(int mode);

void DispVector(VEC *dir, VEC *pos, float scale, int type);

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
        return;
    }
    if (D_0c2a37ac >= 200) return;
    D_0c2a2b2c[D_0c2a37ac].no = no;
    D_0c2a2b2c[D_0c2a37ac].pos = *pos;
    D_0c2a37ac++;
}

void goiToolCourseMap(int mode)
{
    int i, j, num;
    VEC *point;
    float size, big, small;

    if (mode == 0) {
        D_0c2a3f70 = D_0c2a3f74 = 0;
        return;
    }
    if (D_0c2a2b18 < 30) {
        D_0c2a3f70 += ((D_0c1ebf6c[1].push & 16) && D_0c2a3f70 < D_0c2a4354 - 1) - ((D_0c1ebf6c[1].push & 32) && D_0c2a3f70 > 0);
    } else {
        D_0c2a3f70 += ((D_0c1ebf6c[1].on & 16) && D_0c2a3f70 < D_0c2a4354 - 1) - ((D_0c1ebf6c[1].on & 32) && D_0c2a3f70 > 0);
    }
    point = D_0c2a4350[D_0c2a3f70].point;
    num = *D_0c2a4350[D_0c2a3f70].num;
    if (D_0c2a2b18 < 30) {
        D_0c2a3f74 += ((D_0c1ebf6c[1].push & 128) && D_0c2a3f74 < num - 1) - ((D_0c1ebf6c[1].push & 64) && D_0c2a3f74 > 0);
    } else {
        D_0c2a3f74 += ((D_0c1ebf6c[1].on & 128) && D_0c2a3f74 < num - 1) - ((D_0c1ebf6c[1].on & 64) && D_0c2a3f74 > 0);
    }
    D_0c2a3f74 %= num;
    nlPushUnitMatrix();
    nlTranslate(0.0f, 0.0f, -10.0f);
    nlRotateAX(0x4000);
    if (D_0c1ebf6c[0].on & 8) {
        size = 0.0015f;
        nlScale(size, size, size);
        nlTranslateNV(&point[D_0c2a3f74]);
    } else {
        size = 0.0004f;
        nlScale(size, size, size);
    }
    small = 5.0f;
    big = 2.0f;
    for (i = 0; i < D_0c2a4354; i++) {
        if (D_0c2a3f70 >= 1 || i == D_0c2a3f70) {
            point = D_0c2a4350[i].point;
            num = *D_0c2a4350[i].num;
            if (i == D_0c2a3f70) nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
            for (j = 0; j < num; j += 5) {
                nlPushMatrix(0);
                nlTranslateV(&point[j]);
                nlScale(small, small, small);
                nlObjPut(D_0c5b4960);
                if (!(D_0c1ebf6c[0].on & 8)) if (j == D_0c2a3f74) if (!(D_0c1ec050 & 0x18)) {
                    nlTranslate(0.0f, 0.1f, 0.0f);
                    nlScale(big, big, big);
                    nlObjPut(D_0c5b4960);
                }
                nlPopMatrix(1);
                if (num > 3000) j += 2;
                if (num > 2000) j += 2;
                if (num > 1000) j += 2;
                if (num > 500) j += 2;
            }
            ResetFadeColor();
        }
    }
    nlPopMatrix(1);
    nlLocate(30, 40);
    nlPrintf(D_0c0c208c, D_0c2a3f70, D_0c0bfc00 + D_0c2a3f70 * 32);
    nlPrintf(D_0c0c209c, D_0c2a3f74, *D_0c2a4350[D_0c2a3f70].num);
}

void goiToolCoursePoint(int mode)
{
    int num;
    VEC *point;

    if (mode == 0) {
        D_0c2a3f78 = D_0c2a3f7c = 0;
        return;
    }
    if (D_0c2a2b18 < 30) {
        D_0c2a3f78 += ((D_0c1ebf6c[1].push & 16) && D_0c2a3f78 < D_0c2a4354 - 1) - ((D_0c1ebf6c[1].push & 32) && D_0c2a3f78 > 0);
    } else {
        D_0c2a3f78 += ((D_0c1ebf6c[1].on & 16) && D_0c2a3f78 < D_0c2a4354 - 1) - ((D_0c1ebf6c[1].on & 32) && D_0c2a3f78 > 0);
    }
    point = D_0c2a4350[D_0c2a3f78].point;
    num = *D_0c2a4350[D_0c2a3f78].num;
    if (D_0c2a2b18 < 30) {
        D_0c2a3f7c += ((D_0c1ebf6c[1].push & 128) && D_0c2a3f7c < num - 1) - ((D_0c1ebf6c[1].push & 64) && D_0c2a3f7c > 0);
    } else {
        D_0c2a3f7c += ((D_0c1ebf6c[1].on & 128) && D_0c2a3f7c < num - 1) - ((D_0c1ebf6c[1].on & 64) && D_0c2a3f7c > 0);
    }
    D_0c2a3f7c %= num;
    nlPushMatrix(0);
    nlTranslateV(&point[D_0c2a3f7c]);
    nlRotateAY(D_0c1ec050 << 10);
    nlScale(40.0f, 40.0f, 40.0f);
    nlRotateAX(0xC000);
    nlTranslate(0.0f, 0.0f, 0.1f);
    nlObjPutUseViewMatrix(D_0c46bab8);
    nlPopMatrix(1);
    nlLocate(30, 40);
    nlPrintf(D_0c0c208c, D_0c2a3f78, D_0c0bfc00 + D_0c2a3f78 * 32);
    nlPrintf(D_0c0c209c, D_0c2a3f7c, *D_0c2a4350[D_0c2a3f78].num);
}

void goiToolLight(int mode)
{
    VEC dir, pos;
    PAD *pad;
    int key;

    if (mode == 0) {
        D_0c2a37b0 = 0x2200;
        D_0c2a37b4 = 0x2900;
        D_0c2a37b8 = 0.65f;
    } else {
        
        if (D_0c1ebf6c[0].on & 4) {
            D_0c2a37b8 += (float)(((D_0c1ebf6c[0].on & 0x10) && D_0c2a37b8 < 1.0f) - ((D_0c1ebf6c[0].on & 0x20) && D_0c2a37b8 > 0.0f)) * 0.01f;
        } else {
            D_0c2a37b0 += (((D_0c1ebf6c[0].on & 0x10) != 0) - ((D_0c1ebf6c[0].on & 0x20) != 0)) * 128;
            D_0c2a37b4 += (((D_0c1ebf6c[0].on & 0x80) != 0) - ((D_0c1ebf6c[0].on & 0x40) != 0)) * 128;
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

#define RAD2ANG(r) ((int)((r) * 65536.0f / 6.28318531f + 0.5f) & 0xFFFF)

void goiToolCamera(int mode)
{
    VEC w, v;
    int key;


    if (mode == 0) {
        D_0c2a3f80 = D_0c0a35e8;
        D_0c2a3f8c = 0.0f;
    } else {
        D_0c2a3f80.y -= (float)((((key = D_0c1ebf6c[0].on) & 0x80) && D_0c2a3f80.y > -0.08f) - ((key & 0x40) && D_0c2a3f80.y < 0.08f)) * 0.004f;
        D_0c2a3f80.y *= 0.8f;
        D_0c2a3f80.x += (float)((((key = D_0c1ebf6c[0].on) & 0x20) && D_0c2a3f80.x < 0.06f) - ((key & 0x10) && D_0c2a3f80.x > -0.06f)) * 0.004f;
        D_0c2a3f80.x *= 0.8f;
        D_0c2a3f8c += (float)((((key = D_0c1ebf6c[0].on) & 4) && D_0c2a3f8c < 8.0f) - ((key & 2) && D_0c2a3f8c > -8.0f)) * 0.4f;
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
