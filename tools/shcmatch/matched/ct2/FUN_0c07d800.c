int FUN_0c07d800(a4)
int a4;
{
    if (((*(int *)((a4 + 0x0))) & 1) == 0) {
        return 0xFFFFFFFF;
    }
    if (((*(int *)((a4 + 0x0))) & 0x100) == 0) {
        return 0xFFFFFFFE;
    }
    if (FUN_0c07d864(a4) != 0x101) {
        return 0xFFFFFFFD;
    }
    syG2DmaStop((*(int *)0xC2C2390));
    FUN_0c07d974();
    return 0x0;
}
