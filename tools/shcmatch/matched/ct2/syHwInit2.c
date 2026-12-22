int syHwInit2(void)
{
    syChainInit();
    ((int (*)(int))syG2SysInit)(0);
    return syExtChkInit();
}
