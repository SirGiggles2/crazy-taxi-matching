void End_Time_Count(int m)
{
    if (m == 0) {
        *(unsigned int *)0x0C2A5210 = *(unsigned int *)0x0C2A5210 & 0xFFFFFFFE;
    }
}
