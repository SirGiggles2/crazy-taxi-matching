/* @unit 0C16F558-0C16F588 */
/* CT1 US twin of ct2-us/src/ct2_0c168e34.c (9880f3c). */

extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);

void mwRnaLockCs(int *saved_mask)
{
    *saved_mask = _builtin_get_imask();
    _builtin_set_imask(0xF);
}

void mwRnaUnlockCs(int *saved_mask)
{
    _builtin_set_imask(*saved_mask);
}
