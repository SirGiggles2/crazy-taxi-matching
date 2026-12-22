/* @unit 0C000000-0C000000 -extra=a=400 */
/* Straight-line functions with calls and guards (batch gen_vb): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef int (*CAMSCR)(void *);
typedef struct { CAMSCR f[6]; } CAMSCRTBL6;

int camGetOffScript(void);

int camGetOffScript(void)
{
    CAMSCRTBL6 t;
    CAMSCRTBL6 *p = &t;
    CAMSCR fn;
    int r;

    t = *(CAMSCRTBL6 *)0x0C0D40F4;
    fn = *(CAMSCR *)((char *)p + (*(int *)0x0C2AAA14 << 2));
    r = fn(p);
    {
        int *cnt = (int *)0x0C2AAA10;
        *cnt = *cnt + 1;
    }
    return r;
}
