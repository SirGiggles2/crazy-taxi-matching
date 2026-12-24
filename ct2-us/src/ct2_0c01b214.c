/* @unit 0C01B214-0C01B234 -macsave=1 +res00 */
/* CT2 US pool at 0C01B228 gives the destination, word count and tail call. */
extern int D_0c310000[];
void FUN_0c01b026(void);

void FUN_0c01b1e8(void)
{
    int *p = D_0c310000;
    int count;
    int fill = -1;

    for (count = 0; count < 0x280000; count++) {
        *p = fill;
        p++;
    }
    FUN_0c01b026();
}
