int SetAdvCamera(int a4, int a5)
{
    int t3;

    if ((a5 < 0) || (a5 > 4)) {
        a5 = 3;
    }
    *(int *)0x0C0E3C38 = a5;
    { struct mv3 { int w[3]; }; *(struct mv3 *)(0x0C1776E8) = *(struct mv3 *)(a4); }
    camSetAngles(0, 0, 0, 0);
    t3 = camSetMode(7);
    *(int *)0x0C1776F4 = 1;
    return t3;
}
