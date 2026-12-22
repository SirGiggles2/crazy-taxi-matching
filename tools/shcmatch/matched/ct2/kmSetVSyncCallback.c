int kmSetVSyncCallback(a4, a5)
int a4;
int a5;
{
    ((int (*)())FUN_0c168000)(1);
    kmiRegisterCallback((*(int *)0xC172178), 0x1, a4, a5);
    return 0x0;
}
