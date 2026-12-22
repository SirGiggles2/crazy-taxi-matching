int FUN_0c01c134(int a4, int a5, int a6, int a7)
{
    unsigned int *pa = (unsigned int *)0xC1EA844;
    unsigned int *pb = (unsigned int *)0xC1EA84C;
    unsigned int *pc = (unsigned int *)0xC1EA940;
    *pa = *pa + 1;
    *pb = 0;
    *pc = 0x11;
    nlInitEvent();
    FUN_0c01e6f0();
    FUN_0c058e82();
    mpvvlc_InitMbai();
    FUN_0c03386a(0x0);
    FUN_0c03393c(0.05f);
    FUN_0c033942(0.1f);
    *(unsigned int *)0xC1EAD94 = 0x0;
    FUN_0c05305e(0x0, 0x0);
    if ((int)(*(int *)0xC11C324) > 0) {
        *(unsigned int *)0xC11C324 = 0x384;
        FUN_0c058f64(0xC11C30C, 0x0, 0x78, 0x0);
    }
    FUN_0c02024c();
    return gdc_FileLoadInit();
}
