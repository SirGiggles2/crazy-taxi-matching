int FUN_0c019d08(a4, a5, a6)
int a4;
int a5;
int a6;
{
    register int t0;

    t0 = nlMalloc(a5);
    if (t0 != 0) {
        if ((*(int *)((a4 + 0x0))) != 0) {
            ((struct { int p; int n; } *)(*(int *)((a4 + 0x0))))->n = t0;
        }
        *(unsigned int *)((t0 + 0x0)) = (*(int *)((a4 + 0x0)));
        *(unsigned int *)((t0 + 0x4)) = 0x0;
        *(unsigned int *)((a4 + 0x0)) = t0;
        *(unsigned int *)((t0 + 0x8)) = a4;
        *(unsigned int *)((t0 + 0xC)) = a6;
        *(unsigned int *)0xC1A5FF4 = ((*(int *)0xC1A5FF4) + 0x1);
    }
    return t0;
}
