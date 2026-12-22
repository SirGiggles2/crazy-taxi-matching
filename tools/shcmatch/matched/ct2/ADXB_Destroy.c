int ADXB_Destroy(a4)
int a4;
{
    if (a4 != 0) {
        ADXPD_Destroy((*(int *)((a4 + 0x8))));
        memset(a4, 0x0, 0xAC);
        *(unsigned short *)((a4 + 0x0)) = 0x0;
    }
}
