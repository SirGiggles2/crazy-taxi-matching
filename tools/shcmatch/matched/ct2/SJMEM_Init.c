int SJMEM_Init(void)
{
    if ((*(int *)0xC172448) == 0) {
        memset(0xC3033C8, 0x0, 0x480);
    }
    *(unsigned int *)0xC172448 = ((*(int *)0xC172448) + 0x1);
}
