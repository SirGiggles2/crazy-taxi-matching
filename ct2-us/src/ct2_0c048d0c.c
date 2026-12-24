/* @unit 0C048D0C-0C048FE0 +res00 -round=zero -macsave=1 +r01 +abs=_D_0c1ea858=0C1EA858,_D_0c2abb90=0C2ABB90,_D_0c2abf90=0C2ABF90,_D_0c2abfa8=0C2ABFA8 */
/* Crazy Taxi 2 US 0C048D0C-0C048FE0: angles, homing, a word search and the menu keys
 * Based on ct1-us/src/ct1_0c04c328.c and ct1-us/src/ct1_0c04c5ec.c; changed: no Set_AD and no curve function, the first loop of table.
 * Replaces the partial draft of 0C048D0C-0C048E74 by SuperDuperSoft, who had 6 of its 7 functions.
 * First draft of the CT1 file from consolesplayingconsoles/crazy-taxi-decomp (European release). */

/* names the other files of this repo use for these */
#define nlUnitVector FUN_0c073e10
#define nlAbsSqrt FUN_0c070870
#define nlInnerProduct FUN_0c073b40
#define AngleR_Set FUN_0c048f04
#define Current_to_Target_angleX FUN_0c048f5e
#define HomingPosX FUN_0c048fd6
#define table FUN_0c048ff8
#define search FUN_0c04906c
#define Reflection FUN_0c0490e6

typedef struct { float x, y, z; } VEC;
typedef struct { short x, y, z; } SVEC;
extern VEC D_0c2abf90, D_0c2abfa8;
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlUnitVector(VEC *v);
void nlScaleUnitVector(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
float nlAbsSqrt(float f);
int nlArcTan2(float x, float z);

SVEC AngleR_Set(short x, short y, short z)
{
    SVEC v;

    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

int Current_to_Target_angleY(VEC a, VEC b)
{
    float x, z;

    x = a.x - b.x;
    z = a.z - b.z;
    if (a.x == 0.0f && a.z == 0.0f) {
        x = 0.0f;
        z = 0.0f;
    }
    return nlArcTan2(x, z);
}

int Current_to_Target_angleX(VEC a, VEC b)
{
    VEC v;

    nlSubVector3op(&v, &a, &b);
    nlUnitVector(&v);
    return -nlArcTan2(v.y, nlAbsSqrt(v.x * v.x + v.z * v.z));
}

void HomingPos1(float rate, VEC *p, VEC target)
{
    nlSubVector3op(&D_0c2abf90, &target, p);
    nlScaleUnitVector(&D_0c2abfa8, &D_0c2abf90, rate);
    nlAddVector(p, &D_0c2abfa8);
}

void HomingPosX(float *x, float rate, float to)
{
    float v = *x;

    to -= v;
    v += to * rate;
    *x = v;
}

void HomingPosXY(float *x, float *y, float rate, float tox, float toy)
{
    float v;

    v = *x;
    tox -= v;
    v += rate * tox;
    *x = v;
    v = *y;
    tox = toy - v;
    v += rate * tox;
    *y = v;
}
typedef struct { char c0[27], up, down, left, right; } PAD;
extern PAD D_0c1ea858[];
extern int D_0c2abb90[256];         /* how far to skip for each letter */
int strlen(const char *s);
int strncmp(const char *a, const char *b, int n);
float nlInnerProduct(VEC *a, VEC *b);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);

void table(char *word)
{
    int *p;
    int *skip = D_0c2abb90;      /* not used again, but the game stores it on the stack */
    int i;
    int n = strlen(word);

    p = D_0c2abb90;
    do {
        *p++ = n;
    } while (p <= &D_0c2abb90[255]);
    for (i = 0; i < n - 1; i++) D_0c2abb90[word[i]] = n - 1 - i;
}

int search(char *text, char *word)
{
    int n = strlen(text);
    int m = strlen(word);
    char *p = text + m - 1;

    while (p < text + n) {
        if (*p == word[m - 1]) {
            if (strncmp(p - m + 1, word, m) == 0) return 1;
        }
        p += D_0c2abb90[*p];
    }
    return 0;
}

VEC Reflection(VEC normal, VEC v)
{
    VEC back, out;
    float d;

    d = nlInnerProduct(&normal, &v) * 2.0f;
    nlScaleUnitVector(&back, &normal, -d);
    nlAddVector3op(&out, &back, &v);
    return out;
}

void General_Key_Control(int *count, int *held, int *item, int items, int wait)
{
    if (D_0c1ea858->down) {
        if (*held == 0) *item = (*item + 1) % items;
        if (++*count > wait) *held = 0;
        else *held = 1;
    } else if (D_0c1ea858->up) {
        if (*held == 0) {
            if (*item == 0) *item = items - 1;
            else *item = (*item - 1) % items;
        }
        if (++*count > wait) *held = 0;
        else *held = 1;
    } else if (!D_0c1ea858->up && !D_0c1ea858->down && !D_0c1ea858->left && !D_0c1ea858->right) {
        *count = 0;
        *held = 0;
    }
}
