/* @unit 0C038260-0C038388 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C038260-0C038388: bowling pins and beach things: which are down, and what a hit does
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int i0[3]; VEC pos; int i18[10]; float up; int i44[5]; VEC old; int i64[2]; int no; } OBJ;

extern int D_0c27352c[], D_0c273648, D_0c27364c, D_0c2a6e14;
float nlLength(VEC *a, VEC *b);
void Sound_Request(int no, int n);

void ResetPinFlag(void)
{
    int n = 70;
    int *p = &D_0c27352c[71];

    while (n > 0) {
        n--;
        *--p = 0;
    }
    D_0c273648 = 70;
}

int ReturnBreakPinNum(void)
{
    return D_0c273648;
}

int ReturnBreakPin(int i)
{
    return D_0c27352c[i];
}

void setObjHitPin(OBJ *obj)
{
    float len;

    if (D_0c27352c[obj->no] == 0) {
        len = nlLength(&obj->pos, &obj->old);
        if (len > 2.0f || obj->up < 0.7f) {
            if (D_0c2a6e14 == 0) {
                D_0c27352c[obj->no] = 1;
                D_0c273648--;
            }
            if (len > 5.0f) Sound_Request(0xfa9, 0);
            else Sound_Request(0x30fa9, 0);
        } else {
            obj->old = obj->pos;
        }
    }
}

void ResetBreakBeachFlag(void)
{
    D_0c27364c = 0;
}

int ReturnBreakBeachFlag(void)
{
    return D_0c27364c;
}

void setObjHitBeach(OBJ *obj)
{
    float len = nlLength(&obj->pos, &obj->old);

    if (len > 2.0f || obj->up < 0.7f) D_0c27364c = 1;
    else obj->old = obj->pos;
}
