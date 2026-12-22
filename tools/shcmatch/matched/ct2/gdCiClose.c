int gdCiClose(a4)
int a4;
{
    if ((*(int *)((a4 + 0x8))) != 0) {
        gdCiStopTr();
    }
    gdFsClose((*(int *)((a4 + 0x4))));
    return FUN_0c16c2d8(a4);
}
