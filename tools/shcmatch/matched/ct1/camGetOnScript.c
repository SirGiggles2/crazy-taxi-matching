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
