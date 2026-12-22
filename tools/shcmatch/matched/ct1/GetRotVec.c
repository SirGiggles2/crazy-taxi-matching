void GetRotVec(Triple *p)
{
    int m;

    m = nlGetMatrix(0);
    p[0] = *(Triple *)(m + 32);
    p[1] = *(Triple *)(m + 16);
}
