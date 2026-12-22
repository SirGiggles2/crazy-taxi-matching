/* @unit 0C000000-0C000000 -extra=a=400 */
/* Straight-line functions with calls and guards (batch gen_cm): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef int (*CAMSCR)(void *);
typedef struct { CAMSCR f[5]; } CAMSCRTBL5;

int camGetOnScript(void);

int camGetOnScript(void)
{
    CAMSCRTBL5 t;
    CAMSCRTBL5 *p = &t;
    CAMSCR fn;
    int r;

    t = *(CAMSCRTBL5 *)0x0C0D40E0;
    fn = *(CAMSCR *)((char *)p + (*(int *)0x0C2AAA14 << 2));
    r = fn(p);
    {
        int *cnt = (int *)0x0C2AAA10;
        *cnt = *cnt + 1;
    }
    return r;
}
