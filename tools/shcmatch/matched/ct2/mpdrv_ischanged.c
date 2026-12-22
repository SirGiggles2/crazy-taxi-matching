int mpdrv_ischanged(a4)
int a4;
{
    char *p;
    p = mpdrv_get_device(a4);
    return (unsigned char)(*(signed char *)(p + 0xC));
}
