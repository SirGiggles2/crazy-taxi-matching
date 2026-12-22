int mwlSbFreeWork(a4)
int a4;
{
    if (a4 != 0) {
        memset((*(int *)((a4 + 0x4))), 0x0, 0x100);
        memset(a4, 0x0, 0x8);
        *(unsigned int *)((a4 + 0x0)) = 0x0;
    }
}
