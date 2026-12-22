int syCblCheckCableType(void)
{
    register short s4;

    s4 = *(short *)0xFF800030;
    return ((unsigned short)s4 & 0x300);
}
