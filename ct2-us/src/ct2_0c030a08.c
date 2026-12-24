/* @unit 0C030A08-0C030AFC +res00 -macsave=1 -round=zero +r01 +abs=_D_0c27719c=0C27719C,_D_0c2772b8=0C2772B8,_D_0c2772bc=0C2772BC */
/* Crazy Taxi 2 US 0C030A08-0C030AFC: bowling pins and beach things: which are down, and what a hit does
 * Based on ct1-us/src/ct1_0c038260.c; changed: the loop in ResetPinFlag; setObjHitPin has no sound calls and one check less.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

/* names the other files of this repo use for these */
#define ReturnBreakPinNum FUN_0c030a16
#define setObjHitPin FUN_0c030a26
#define ReturnBreakBeachFlag FUN_0c030a8e

typedef struct { float x, y, z; } VEC;
typedef struct { int i0[3]; VEC pos; int i18[10]; float up; int i44[5]; VEC old; int i64[2]; int no; } OBJ;

extern int D_0c27719c[], D_0c2772b8, D_0c2772bc;
float nlLength(VEC *a, VEC *b);

void ResetPinFlag(void)
{
    int *p = &D_0c27719c[71];

    do *--p = 0; while (p > D_0c27719c + 1);
    D_0c2772b8 = 70;
}

int ReturnBreakPinNum(void)
{
    return D_0c2772b8;
}

int ReturnBreakPin(int i)
{
    return D_0c27719c[i];
}

void setObjHitPin(OBJ *obj)
{
    float len;

    if (D_0c27719c[obj->no] == 0) {
        len = nlLength(&obj->pos, &obj->old);
        if (len > 2.0f || obj->up < 0.7f) {
            D_0c27719c[obj->no] = 1;
            D_0c2772b8--;
        } else {
            obj->old = obj->pos;
        }
    }
}

void ResetBreakBeachFlag(void)
{
    D_0c2772bc = 0;
}

int ReturnBreakBeachFlag(void)
{
    return D_0c2772bc;
}

void setObjHitBeach(OBJ *obj)
{
    float len = nlLength(&obj->pos, &obj->old);

    if (len > 2.0f || obj->up < 0.7f) D_0c2772bc = 1;
    else obj->old = obj->pos;
}
