int SJUNI_Create(int a4, int a5, int a6)
{
    struct sj { unsigned int f0; signed char b4; unsigned char b5; unsigned char p6[2]; unsigned int f8; unsigned int fc; unsigned int f10; unsigned int p14[5]; unsigned int f28; unsigned int f2c; };
    register int t0;
    struct sj *p;

    for (t0 = 0; t0 < 0x40; t0++) {
        if (((struct sj *)0xC304448)[t0].b4 == 0) break;
    }
    if (t0 == 64) {
        return 0x0;
    }
    p = &((struct sj *)0xC304448)[t0];
    p->b4 = 0x1;
    p->b5 = a4;
    p->f0 = 0xC172484;
    p->b5 = a4;
    p->f8 = 0xC16F93C;
    p->fc = a5;
    p->f10 = ((unsigned int)((unsigned int)a6 >> 2) >> 2);
    p->f28 = 0xC1633B2;
    p->f2c = (unsigned int)p;
    SJUNI_Reset((int)p);
    return (int)p;
}
