/* Partial, not a build unit yet: 0C046E86-0C04742C, options -macsave=1 +res00. Same Sega file as ct2_0c046268.c (goiToolLight calls DispVector with bsr) */
/* Crazy Taxi 2 US 0C046268-0C04742C (one of three parts) (one of three parts): small helpers, the course line network and the Goi debug tool
   (names from Crazy Taxi 1 where the twin has one) */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { float dist; unsigned short next[2]; unsigned short prev; } LINK;
typedef struct { VEC *point; int *num; LINK *link; } LINE;      /* one line of the course */
typedef struct { int i0, start, num; } AREA;                    /* the lines of one area */
typedef struct { int no; VEC pos; } ENTRY;
typedef struct { int a, b, mode; } GOI;

extern int D_0c2ab3a8;
extern ENTRY D_0c2aa728[200];
extern int D_0c2ab3ac;
extern int D_0c2ab3b0;
extern float D_0c2ab3b4;
extern int D_0c1ea858;
extern char D_0c0f1410[];
extern VEC D_0c2abb6c;
extern float D_0c2abb78;
extern VEC D_0c0c1720;
extern VEC D_0c2abb38;
extern VEC D_0c175e38;
extern unsigned short D_0c175e50;
extern unsigned short D_0c175e52;

extern void nlPopMatrix(int);           /* nlPopMatrix */
extern void nlRotateAY(int);           /* nlRotateAY */
extern void nlRotateAX(int);           /* nlRotateAX */
extern int FUN_0c07ffac(int);            /* abs */
extern void FUN_0c072290(VEC *, VEC *);  /* nlCalcVector */
extern float nlLength(VEC *, VEC *); /* nlLength */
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
    } else {
        if (D_0c2ab3a8 >= 200) return;
        D_0c2aa728[D_0c2ab3a8].no = no;
        D_0c2aa728[D_0c2ab3a8].pos = *pos;
        D_0c2ab3a8++;
    }
}

/* goiToolLight */
void FUN_0c047216(int mode)
{
    VEC dir, pos;
    int key;
    int *pad;

    if (mode == 0) {
        D_0c2ab3ac = 0x2200;
        D_0c2ab3b0 = 0x2900;
        D_0c2ab3b4 = 0.65f;
    } else {
        pad = &D_0c1ea858;
        if (*pad & 4) {
            int *p = pad;

            D_0c2ab3b4 += (float)((((key = *p) & 0x10) && D_0c2ab3b4 < 1.0f) - ((key & 0x20) && D_0c2ab3b4 > 0.0f)) * 0.01f;
        } else {
            D_0c2ab3ac += ((((key = *pad) & 0x10) != 0) - ((key & 0x20) != 0)) * 128;
            D_0c2ab3b0 += ((((key = *pad) & 0x80) != 0) - ((key & 0x40) != 0)) * 128;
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
    int *pad;


    if (mode == 0) {
        D_0c2abb6c = D_0c0c1720;
        D_0c2abb78 = 0.0f;
    } else {
        pad = &D_0c1ea858;
        D_0c2abb6c.y -= (float)((((key = *pad) & 0x80) && D_0c2abb6c.y > -0.08f) - ((key & 0x40) && D_0c2abb6c.y < 0.08f)) * 0.004f;
        D_0c2abb6c.y *= 0.8f;
        D_0c2abb6c.x += (float)((((key = *pad) & 0x20) && D_0c2abb6c.x < 0.06f) - ((key & 0x10) && D_0c2abb6c.x > -0.06f)) * 0.004f;
        D_0c2abb6c.x *= 0.8f;
        D_0c2abb78 += (float)((((key = *pad) & 4) && D_0c2abb78 < 8.0f) - ((key & 2) && D_0c2abb78 > -8.0f)) * 0.4f;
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
