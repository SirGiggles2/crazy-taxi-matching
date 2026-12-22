/* Partial, not a build unit yet: 0C046268-0C04661C, options -macsave=1 +res00. GoiTool calls two functions further on in the same Sega file */
/* Crazy Taxi 2 US 0C046268-0C04742C (one of three parts) (one of three parts): small helpers, the course line network and the Goi debug tool
   (names from Crazy Taxi 1 where the twin has one) */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { float dist; unsigned short next[2]; unsigned short prev; } LINK;
typedef struct { VEC *point; int *num; LINK *link; } LINE;      /* one line of the course */
typedef struct { int i0, start, num; } AREA;                    /* the lines of one area */
typedef struct { int no; VEC pos; } ENTRY;
typedef struct { int a, b, mode; } GOI;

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

void FUN_0c0471c4(int no, VEC *pos);
void FUN_0c047216(int mode);
void FUN_0c04739a(int mode);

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
    } else {
        FUN_0c0476dc(5);
    }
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
    void *obj;

    TOANG(dir->x, dir->y, -dir->z, &ang.x, &ang.y);
    nlPushMatrix(0);
    FUN_0c073a60(pos);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlScale(scale, scale, scale);
    switch (type) {
    case 3:
        obj = D_0c4012f8;
        break;
    case 4:
        obj = D_0c4012f8;
        break;
    case 5:
        obj = D_0c4012f8;
        break;
    case 0:
        obj = D_0c4012f8;
        break;
    case 2:
        obj = D_0c4012f8;
        break;
    case 1:
    default:
        nlRotateAX(0x8000);
        obj = D_0c4012f8;
        break;
    }
    nlObjPut(obj);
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
