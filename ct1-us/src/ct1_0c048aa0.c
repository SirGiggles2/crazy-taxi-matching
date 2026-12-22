/* @unit 0C048AA0-0C048B80 +r01 -round=zero -macsave=1 -extra=a=400 */
/* Crazy Taxi 1 US 0C048AA0-0C048B80: the game's own random numbers, the CPU load check and the Goi debug tool's flag word */

extern unsigned int D_0c0f3020;         /* the seed */
extern float D_0c0f3024;
extern int D_0c2a2b28;
extern int D_0c2a2b24;

extern int nlSysMetricsCpuPowerGet(void);

void extRandomSeed(unsigned int seed)
{
    D_0c0f3020 = seed;
}

int extRand(void)
{
    D_0c0f3020 = D_0c0f3020 * 0x41C64E6D + 12345;
    return (D_0c0f3020 >> 16) & 0x7FFF;
}

float extRandom(void)
{
    return (float)extRand() * 3.0517578125e-05f;
}

float usedCpuPowerCheck(void)
{
    float now, used;

    now = (float)nlSysMetricsCpuPowerGet();
    used = now - D_0c0f3024;
    D_0c0f3024 = now;
    return used / 150.0f;
}

int getGoiToolFlag(int flag)
{
    if (flag & D_0c2a2b28) return 1;
    return 0;
}

/* the word holds up to five numbers of 5 bits, each with a "more follow" bit */
int getGoiToolSelect(int *index)
{
    int word = D_0c2a2b24;
    int i, n = 0, no, more;

    if (index) n = *index;
    for (i = 0; i < 5; i++) {
        more = word & 32;
        no = word & 31;
        if (!more) break;
        if (i == n - 1) break;
        word >>= 6;
    }
    if (index) *index = i + 1;
    return no;
}
