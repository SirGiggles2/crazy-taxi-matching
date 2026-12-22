int syRtcFinish(void)
{
    *(volatile int *)0xC2CF548 = 0;
    return syChainDeleteHandler(*(int *)0xC2CF550);
}
