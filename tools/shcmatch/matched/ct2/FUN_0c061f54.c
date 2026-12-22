int FUN_0c061f54(a4, a5)
int a4;
int a5;
{
    register int t0;

    t0 = set_event(0x20, 0xC0625FC);
    if (t0 != 0) {
        *(unsigned int *)((t0 + 0x14)) = a4;
        *(unsigned int *)((t0 + 0x18)) = a5;
        *(unsigned int *)((t0 + 0x1C)) = 0x0;
    }
}
