/* partial, not in the build: HomingPos1 differs. To register, make line 1 an at-unit header with 0c048d0c-0c048e74 +res00 */
/* Crazy Taxi 2 US 0C048D0C-0C048E74: aim angles, homing positions, and the search skip table */

typedef struct { float x, y, z; } VEC;
typedef struct { short x, y, z; } SVEC;

extern VEC D_0c2abf90;
extern VEC D_0c2abfa8;
extern int D_0c2abb90[256];

int nlArcTan2(float, float);
float FUN_0c070870(float);
void nlSubVector3op(VEC *, VEC *, VEC *);
void FUN_0c073e10(VEC *);
void nlScaleUnitVector(VEC *, VEC *, float);
void nlAddVector(VEC *, VEC *);
int strlen(const char *);

SVEC FUN_0c048f04(short x, short y, short z)
{
    SVEC v;

    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

int Current_to_Target_angleY(VEC cur, VEC target)
{
    float x, z;

    x = cur.x - target.x;
    z = cur.z - target.z;
    if (cur.x == 0.0f && cur.z == 0.0f) {
        x = 0.0f;
        z = 0.0f;
    }
    return nlArcTan2(x, z);
}

int FUN_0c048f5e(VEC cur, VEC target)
{
    VEC d;

    nlSubVector3op(&d, &cur, &target);
    FUN_0c073e10(&d);
    return -nlArcTan2(d.y, FUN_0c070870(d.x * d.x + d.z * d.z));
}

void HomingPos1(VEC *pos, VEC target, float rate)
{
    nlSubVector3op(&D_0c2abf90, &target, pos);
    nlScaleUnitVector(&D_0c2abfa8, &D_0c2abf90, rate);
    nlAddVector(pos, &D_0c2abfa8);
}

void FUN_0c048fd6(float *x, float rate, float target)
{
    float v;

    v = *x;
    target -= v;
    v += target * rate;
    *x = v;
}

void HomingPosXY(float *x, float *y, float rate, float tx, float ty)
{
    float v;

    v = *x;
    tx -= v;
    v += tx * rate;
    *x = v;
    v = *y;
    tx = ty;                    /* Sega reuses tx for the y distance */
    tx -= v;
    v += tx * rate;
    *y = v;
}

void FUN_0c048ff8(char *key)
{
    int len;
    int i;

    len = strlen(key);
    for (i = 0; i <= 255; i++) {
        D_0c2abb90[i] = len;
    }
    for (i = 0; i < len - 1; i++) {
        D_0c2abb90[key[i]] = len - 1 - i;
    }
}
