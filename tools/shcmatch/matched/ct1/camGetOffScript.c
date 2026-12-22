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
