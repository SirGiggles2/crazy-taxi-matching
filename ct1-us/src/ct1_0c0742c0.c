/* @unit 0C0742C0-0C0743E8 +r32 -align16 -macsave=1 -round=zero */
/* The nl library, timer 0, used to measure frames. */

extern void _builtin_set_imask(int);

extern float D_0c2ac258;            /* microseconds for each tick */
extern float D_0c14859c[5];
extern int D_0c2ac274[];
extern unsigned int D_0c2ac31c, D_0c2ac320;
int kmfGetInternalSystemMetrics(int *m);

#define TOCR (*(char *)0xffd80000)
#define TSTR (*(char *)0xffd80004)
#define TCOR0 (*(int *)0xffd80008)
#define TCNT0 (*(int *)0xffd8000c)
#define TCR0 (*(short *)0xffd80010)

void nlSysMetricsInit(void)
{
    char v;

    _builtin_set_imask(14);
    v = TSTR;
    TSTR = v & ~1;
    TOCR = 1;
    TCR0 = 2;
    TCOR0 = -1;
    TCNT0 = -1;
    TSTR = v | 1;
    D_0c2ac258 = 1.28f;
    _builtin_set_imask(0);
}

void nlSysMetricsInitSetClock(int n)
{
    char v;

    _builtin_set_imask(14);
    if (n < 0 || n > 4) n = 2;
    v = TSTR;
    TSTR = v & ~1;
    TOCR = 1;
    TCR0 = n;
    TCOR0 = -1;
    TCNT0 = -1;
    TSTR = v | 1;
    D_0c2ac258 = D_0c14859c[n];
    _builtin_set_imask(0);
}

int getSystemMetrics(void)
{
    return kmfGetInternalSystemMetrics(D_0c2ac274);
}

int FUN_0c074370(void)
{
    return (float)D_0c2ac31c * D_0c2ac258;
}

int FUN_0c074390(void)
{
    return (float)D_0c2ac320 * D_0c2ac258;
}
