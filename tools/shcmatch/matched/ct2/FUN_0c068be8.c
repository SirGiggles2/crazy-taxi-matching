int FUN_0c068be8(a4, a5, a6)
int a4;
int a5;
int a6;
{
    register int t0;

    t0 = set_event(0x20, 0xC0692BE);
    if (t0 != 0) {
        *(unsigned int *)((t0 + 0x14)) = a4;
        *(unsigned int *)((t0 + 0x18)) = a5;
        *(unsigned int *)((t0 + 0x1C)) = a6;
    }
}
