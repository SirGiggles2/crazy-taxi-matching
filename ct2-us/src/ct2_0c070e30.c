/* @unit 0C070E30-0C071A80 +res00 -align16 -macsave=1 */
/* The nl math library. Angles are 16 bit: 0x10000 is a full turn. */

extern float _builtin_fabsf(float);
extern float _builtin_sqrtf(float);

#define ABS(x) _builtin_fabsf(x)
#define SQRT(x) _builtin_sqrtf(x)
#define NL_PI2 6.28318531f
#define NL_PI_2 1.57079633f
#define NL_LN2 0.693147181f
#define NL_MAX 3.40282347e+38f
#define NL_INT 8388608.0f
#define RAD(a) ((float)(a) * NL_PI2 / 65536.0f)

extern unsigned int D_0c14544c;

int FUN_0c070730(float x);
int FUN_0c070810(float x);
float FUN_0c070870(float x);
int FUN_0c070890(float x);
float FUN_0c070a10(int a);
float nlExp(float x);
float nlFloor(float x);
float nlLdexpf(float x, int n);
float nlLog(float x);
int FUN_0c070e60(void);
float nlSin(int a);
float nlSinf(float x);
float nlSinfReduce(float x, int *n);
float FUN_0c0711c0(float x, int *n);
float nlTan(int a);

/* nlArcCos */
int FUN_0c070730(float x)
{
    if (ABS(x) > 1.0f) {
        if (x > 0.0f)
            return 0;
        return 0x8000;
    }
    return (0x4000 - FUN_0c070810(x)) & 0xffff;
}

/* nlArcCosec */
int FUN_0c070780(float x)
{
    if (x == 0.0f)
        return 0;
    return FUN_0c070810(1.0f / x);
}

/* nlArcCot */
int US_0c070eb0(float x)
{
    if (x == 0.0f)
        return 0;
    return FUN_0c070890(1.0f / x);
}

/* nlArcSec */
int US_0c070ee0(float x)
{
    if (x == 0.0f)
        return 0;
    return FUN_0c070730(1.0f / x);
}

/* nlArcSin */
int FUN_0c070810(float x)
{
    float t;

    if (ABS(x) > 1.0f) {
        if (x > 0.0f)
            return 0x4000;
        else
            return -0x4000;
    }
    t = SQRT(1.0f - x * x);
    if (t != 0.0f)
        return FUN_0c070890(x / t);
    if (x > 0.0f)
        return 0x4000;
    return 0xc000;
}

/* nlAbsSqrt */
float FUN_0c070870(float x)
{
    if (x < 0.0f)
        return -SQRT(-x);
    return SQRT(x);
}

/* nlArcTan */
int FUN_0c070890(float x)
{
    float t, y = 0.0f;
    int i, a;

    if (ABS(x) <= 1.0f)
        t = x;
    else
        t = 1.0f / x;
    for (i = 13; i >= 1; i--)
        y = (float)i * (float)i * t * t / ((float)(i * 2) + y + 1.0f);
    y += 1.0f;
    t /= y;
    a = (int)((t + NL_PI2) * 65536.0f / NL_PI2 + 0.5f) & 0xffff;
    if (x > 1.0f)
        return (unsigned short)(0x4000 - a);
    if (x < -1.0f)
        return (unsigned short)(0xc000 - a);
    return a;
}

int nlArcTan2(float y, float x)
{
    if (y <= x) {
        if (-y <= x) {
            if (x == 0.0f)
                return 0;
            return FUN_0c070890(y / x);
        } else {
            if (y == 0.0f)
                return 0xc000;
            return (0xc000 - FUN_0c070890(x / y)) & 0xffff;
        }
    } else {
        if (-y <= x) {
            if (y == 0.0f)
                return 0x4000;
            return (0x4000 - FUN_0c070890(x / y)) & 0xffff;
        } else {
            if (x == 0.0f)
                return 0x8000;
            return (FUN_0c070890(y / x) + 0x8000) & 0xffff;
        }
    }
}

/* nlCeil */
float FUN_0c0709f0(float x)
{
    return -nlFloor(-x);
}

/* nlCos */
float FUN_0c070a10(int a)
{
    int n = (unsigned short)a;

    if (n > 0x8000)
        n = 0x10000 - n;
    return nlSin(0x4000 - n);
}

float nlCosec(int a)
{
    a = (unsigned short)a;
    if (a == 0)
        return NL_MAX;
    if (a == 0x8000)
        return NL_MAX;
    return 1.0f / nlSin(a);
}

/* nlCosf */
float FUN_0c070a60(float x)
{
    return nlSinf(-ABS(x) + NL_PI_2);
}

/* nlCosh */
float US_0c071180(int a)
{
    float x = RAD((unsigned short)a);
    float e = nlExp(x);

    return (1.0f / e + e) / 2.0f;
}

/* nlCot */
float FUN_0c070ab0(int a)
{
    a = (unsigned short)a;
    if (a == 0)
        return NL_MAX;
    if (a == 0x4000)
        return 0.0f;
    if (a == 0x8000)
        return NL_MAX;
    if (a == 0xc000)
        return 0.0f;
    return 1.0f / nlTan(a);
}

float nlExp(float x)
{
    float x2, y;
    int i, n;

    n = (int)(x / NL_LN2 + (x >= 0.0f ? 0.5f : -0.5f));
    x -= (float)n * NL_LN2;
    x2 = x * x;
    y = x2 / 14.0f;
    for (i = 10; i >= 6; i -= 4)
        y = x2 / ((float)i + y);
    return nlLdexpf((x + y + 2.0f) / (y - x + 2.0f), n);
}

float nlFloor(float x)
{
    float a = ABS(x);
    float f;
    int n;

    if (a >= NL_INT)
        return x;
    n = (int)a;
    f = (float)n;
    if (x < 0.0f) {
        a -= f;
        if (a != 0.0f)
            return (float)(-1 - n);
        return x;
    }
    return f;
}

float nlFraction(float x)
{
    float a = ABS(x);
    int n;

    if (a >= NL_INT)
        return 0.0f;
    else {
        n = (int)a;
        a -= (float)n;
        if (x < 0.0f)
            return -a;
        return a;
    }
}

/* 1 / nlAbsSqrt */
float US_0c071320(float x)
{
    if (x == 0.0f)
        return NL_MAX;
    return 1.0f / FUN_0c070870(x);
}

/* nlInvertSqrt */
float FUN_0c070c40(float x)
{
    if (x == 0.0f)
        return NL_MAX;
    return 1.0f / SQRT(x);
}

float nlLdexpf(float x, int n)
{
    float y;
    int *p;
    int m;

    if (x == 0.0f)
        return 0.0f;
    y = x;
    p = (int *)&y;
    n += (unsigned char)(*p >> 23);
    if (n < 1) {
        m = ((*p & 0x007fffff) | 0x00800000) >> (1 - n);
        *p &= 0x80000000;
        *p |= m;
    } else {
        if (n > 254) {
            *p &= 0x80000000;
            *p |= 0x7f800000;
            return y;
        }
        *p &= 0x807fffff;
        *p |= n << 23;
    }
    return y;
}

float nlLog(float x)
{
    int i = 1;
    float s = 0.0f, y, old;

    if (x < 0.0f)
        return 0.0f;
    if (x == 0.0f)
        return 0.0f;
    while (x >= 2.0f) {
        x /= 2.0f;
        s += NL_LN2;
    }
    while (x < 1.0f) {
        x *= 2.0f;
        s -= NL_LN2;
    }
    x = (x - 1.0f) / (x + 1.0f);
    y = x * 2.0f;
    x = x * x;
    do {
        old = s;
        s += y / (float)i;
        y *= x;
        i += 2;
    } while (s != old);
    return s;
}

/* nlLog10 */
float FUN_0c070d90(float x)
{
    return nlLog(x) / 2.30258509f;
}

/* nlLog2 */
float FUN_0c070da0(float x)
{
    return nlLog(x) / NL_LN2;
}

/* nlPow */
float FUN_0c070db0(float x, float y)
{
    int n = (int)y;
    float r;

    if (x == 0.0f) {
        if (y > 0.0f)
            return 0.0f;
        return 1.0f;
    }
    if (y == (float)n) {
        if (n < 0) {
            n = -n;
            x = 1.0f / x;
        }
        r = 1.0f;
        for (;;) {
            if (n & 1)
                r *= x;
            n /= 2;
            if (n == 0)
                break;
            x *= x;
        }
        return r;
    }
    if (x < 0.0f)
        return 0.0f;
    return nlExp(y * nlLog(x));
}

/* nlRand */
int FUN_0c070e60(void)
{
    D_0c14544c = D_0c14544c * 1103515245 + 12345;
    return (D_0c14544c >> 16) & 0x7fff;
}

/* nlRandom */
float FUN_0c070e80(void)
{
    return (float)FUN_0c070e60() * (1.0f / 32768.0f);
}

/* nlRandomSeed */
void FUN_0c070ea0(int seed)
{
    D_0c14544c = seed;
}

float nlRoundOff(float x)
{
    float a = ABS(x);
    float f;
    int n;

    if (a >= NL_INT)
        return x;
    n = (int)a;
    f = (float)n;
    a -= f;
    if (a != 0.0f) {
        if (x > 0.0f)
            return f;
        return (float)-n;
    }
    return x;
}

float nlRoundUp(float x)
{
    float a = ABS(x);
    int n;

    if (a >= NL_INT)
        return x;
    n = (int)a;
    a -= (float)n;
    if (a != 0.0f) {
        if (x > 0.0f)
            return (float)(n + 1);
        else
            return (float)(-1 - n);
    }
    return x;
}

/* nlSec */
float US_0c071660(int a)
{
    a = (unsigned short)a;
    if (a == 0x4000)
        return NL_MAX;
    if (a == 0xc000)
        return NL_MAX;
    return 1.0f / FUN_0c070a10(a);
}

float nlSin(int a)
{
    float x, x2, y;
    int i, n;

    x = RAD((unsigned short)a) / 2.0f;
    n = (int)(x / NL_PI_2 + 0.5f);
    x -= (float)n * NL_PI_2;
    x2 = x * x;
    y = 0.0f;
    for (i = 11; i >= 3; i -= 2)
        y = x2 / ((float)i - y);
    x /= 1.0f - y;
    x = x * 2.0f / (x * x + 1.0f);
    if (!(n & 1))
        return x;
    return -x;
}

/* nlSinh */
float US_0c071730(int a)
{
    float x = RAD((unsigned short)a);
    float e;

    if (ABS(x) > 0.01f) {
        e = nlExp(x);
        return (e - 1.0f / e) / 2.0f;
    }
    return x * (x * x / 6.0f + 1.0f);
}

float nlSinf(float x)
{
    int n;
    float t;

    t = nlSinfReduce(x / 2.0f, &n);
    t = t * 2.0f / (t * t + 1.0f);
    if (n % 2 == 0)
        return t;
    return -t;
}

float nlSinfReduce(float x, int *n)
{
    float f, x2, y;
    int i, k;

    k = (int)(x / NL_PI_2 + (x >= 0.0f ? 0.5f : -0.5f));
    *n = k;
    f = (float)k;
    x -= f * 1.57080078125f;
    x += f * 4.45445511e-6f;
    x2 = x * x;
    y = 0.0f;
    for (i = 11; i >= 3; i -= 2)
        y = x2 / ((float)i - y);
    return x / (1.0f - y);
}

float nlTanf(float x)
{
    int n;
    float t = FUN_0c0711c0(x, &n);

    if (n % 2 == 0)
        return t;
    if (t != 0.0f)
        return -1.0f / t;
    return NL_MAX;
}

/* nlTanfReduce */
float FUN_0c0711c0(float x, int *n)
{
    float f, x2, y;
    int i, k;

    k = (int)(x / NL_PI_2 + (x >= 0.0f ? 0.5f : -0.5f));
    *n = k;
    f = (float)k;
    x -= f * 1.57080078125f;
    x += f * 4.45445511e-6f;
    x2 = x * x;
    y = 0.0f;
    for (i = 11; i >= 3; i -= 2)
        y = x2 / ((float)i - y);
    return x / (1.0f - y);
}

float nlTan(int a)
{
    float x, x2, y;
    int i, n;

    a = (unsigned short)a;
    if ((a & 0x7fff) == 0x4000)
        return NL_MAX;
    x = RAD((unsigned short)a);
    n = (int)(x / NL_PI_2 + 0.5f);
    x -= (float)n * NL_PI_2;
    x2 = x * x;
    y = 0.0f;
    for (i = 13; i >= 3; i -= 2)
        y = x2 / ((float)i - y);
    x /= 1.0f - y;
    if (!(n & 1))
        return x;
    if (x != 0.0f)
        return -1.0f / x;
    return NL_MAX;
}

/* nlTanh */
float US_0c0719e0(int a)
{
    float x = RAD((unsigned short)a);

    if (x > 0.001f)
        return 2.0f / (nlExp(-(x * 2.0f)) + 1.0f) - 1.0f;
    if (x < 0.001f)
        return -(2.0f / (nlExp(x * 2.0f) + 1.0f)) + 1.0f;
    return x * (1.0f - x * x / 3.0f);
}
