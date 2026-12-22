/* @unit 0C073A60-0C073A84 +abs=_nlPushMatrix=0C0739D0,_nlUnitMatrix=0C074180 +res00 */
extern int nlPushMatrix(int mode);
extern void nlUnitMatrix(void);

int FUN_0c073360(void)
{
    volatile int previous = nlPushMatrix(0);
    nlUnitMatrix();
    return previous;
}
