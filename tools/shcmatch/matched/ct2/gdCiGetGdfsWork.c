int gdCiGetGdfsWork(void)
{
    int t0;

    int a = 0xC170234;
    t0 = ((int (*)(int, int))gdFsOpen)(a, 0);
    *(unsigned int *)0xC172590 = (*(int *)((t0 + 0x0)));
    gdFsClose(t0);
    return (*(int *)0xC172590);
}
