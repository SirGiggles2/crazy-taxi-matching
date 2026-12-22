void getReplayPoint(int a4, int a5, int a6, int a7, int a8)
{
    struct mv3 { int w[3]; } tmp;

    tmp = (*(struct mv3 **)0x0C29F7E8)[*(int *)0x0C2A3F64];
    *(struct mv3 *)a8 = tmp;
}
