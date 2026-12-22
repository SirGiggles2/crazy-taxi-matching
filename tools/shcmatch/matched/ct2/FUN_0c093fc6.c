int FUN_0c093fc6(a4)
int a4;
{
    struct o10_sc { char p[0x10]; signed char v; };
    if (((int *)a4)[0] == 1) {
        return 0x0;
    }
    return (((struct o10_sc *)((int *)a4)[1])->v & 0x40);
}
