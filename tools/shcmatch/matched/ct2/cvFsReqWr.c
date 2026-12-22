int cvFsReqWr(a4, a5, a6, a7)
int a4;
int a5;
int a6;
int a7;
{
    register int t11;

    if (a4 == 0) {
        cvFsError(0xC1706DC, a5, a6, a7);
        return 0x0;
    }
    if (((int *)(*(int *)a4))[9] != 0) {
        t11 = (((int (*)(int, int, int, int))((*(int *)(((*(int *)((a4 + 0x0))) + 0x24)))))((*(int *)((a4 + 0x4))), a5, a6, a7));
    } else {
        cvFsError(0xC1706F8, a5, a6, a7);
    }
    return t11;
}
