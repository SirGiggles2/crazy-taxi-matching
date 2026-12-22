int SJUNI_Init(void)
{
    if ((*(int *)0xC1724B4) == 0) {
        memset(0xC304448, 0x0, 0xC00);
    }
    *(unsigned int *)0xC1724B4 = ((*(int *)0xC1724B4) + 0x1);
}
