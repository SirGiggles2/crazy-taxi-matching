/* @unit 0C07A0A0-0C07A1C0 +abs=__bfslu=0C080684 -align16 */
struct bf1e { char p[0x50]; unsigned int :30; unsigned int f:2; };
struct bf19 { char p[0x50]; unsigned int :25; unsigned int f:1; };
struct K { unsigned int w0; unsigned int w4; unsigned int w8; int pad[8]; int i44; };

void US_0c076130(int a4, int a5)
{
    struct K *p = (struct K *)(a4 + 24);

    p->w8 |= 0x80000;
    if (a5) {
        p->w0 |= 0x02000000;
        p->w8 &= 0x1fffffff;
        p->w8 |= 0x80000000;
        p->w8 |= 0x14000000;
        p->w8 |= 0xC0;
        p->w8 &= 0xfff7ffff;
    }
}

void US_0c076160(int a4, float f4)
{
    struct K *p = (struct K *)(a4 + 24);

    *(float *)&p->i44 = f4;
    p->w8 &= 0xffefffff;
    if (f4 < 1.0f) {
        p->w0 |= 0x02000000;
        p->w8 &= 0x1fffffff;
        p->w8 |= 0x80000000;
        p->w8 |= 0x14000000;
        p->w8 |= 0xC0;
        p->w8 |= 0x00100000;
    }
}

void US_0c0761a0(int a4, float f4)
{
    int *p = (int *)(a4 + 24);

    ((float *)p)[10] = f4;
}

void US_0c0761b0(int a4, int a5)
{
    int *p = (int *)(a4 + 24);

    ((struct bf1e *)p)->f = a5;
}

void nlTriPutSetAttribGouraud(int a4, int a5)
{
    int *p = (int *)(a4 + 24);

    ((struct bf19 *)p)->f = a5;
}

void US_0c0761f0(int a4, int a5)
{
    int *p = (int *)(a4 + 24);

    p[9] = a5;
}

void nlTriPutSetClipping(char *p, float x0, float y0, float x1, float y1)
{
    float *q = (float *)(p + 24);

    q[4] = x0;
    q[5] = y0;
    q[6] = x1;
    q[7] = y1;
    ((float *)p)[2] = x0;
    ((float *)p)[3] = y0;
    ((float *)p)[4] = x1;
    ((float *)p)[5] = y1;
}
