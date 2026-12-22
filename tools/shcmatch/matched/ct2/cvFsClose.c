int cvFsClose(a4, a5, a6, a7)
int a4;
int a5;
int a6;
int a7;
{
    register int t7;

    if (a4 == 0) {
        return cvFsError(0xC17060C, a5, a6, a7);
    }
    if (((int *)(*(int *)a4))[5] != 0) {
        t7 = ((int (*)(int, int, int, int))((*(int *)(((*(int *)((a4 + 0x0))) + 0x14)))))((*(int *)((a4 + 0x4))), a5, a6, a7);
        return FUN_0c16c856(a4);
    }
    return cvFsError(0xC170628, a5, a6, a7);
}
