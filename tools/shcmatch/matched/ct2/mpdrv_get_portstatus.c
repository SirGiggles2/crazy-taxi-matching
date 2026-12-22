int mpdrv_get_portstatus(a4)
int a4;
{
    int *q;
    q = *(int **)0xC3063DC;
    return (int)(q + 1) + ((a4 << 2) << 1);
}
