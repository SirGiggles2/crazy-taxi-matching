void FUN_0c07d298(a4, a5)
int a4;
int a5;
{
    unsigned char *p = (unsigned char *)a4 + 0x30;
    int i;

    for (i = 0; i < 4; i++) {
        *p = a5;
        p += 4;
    }
}
