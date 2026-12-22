/* CT1 US twin of ct2-us/src/ct2_0c073a60.c (33680ed). */
extern int nlPushMatrix(int mode);
extern void nlUnitMatrix(void);

int nlPushUnitMatrix(void)
{
    volatile int previous = nlPushMatrix(0);
    nlUnitMatrix();
    return previous;
}
