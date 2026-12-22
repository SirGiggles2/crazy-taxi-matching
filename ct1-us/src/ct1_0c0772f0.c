/* @unit 0C0772F0-0C077314 +abs=_nlPushMatrix=0C077260,_nlUnitMatrix=0C077A10 */
/* CT1 US twin of ct2-us/src/ct2_0c073a60.c (33680ed). */
extern int nlPushMatrix(int mode);
extern void nlUnitMatrix(void);

int nlPushUnitMatrix(void)
{
    volatile int previous = nlPushMatrix(0);
    nlUnitMatrix();
    return previous;
}
