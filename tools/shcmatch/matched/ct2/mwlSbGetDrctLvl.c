int mwlSbGetDrctLvl(a4)
int a4;
{
    return ((struct { char p[100]; int v; } *)a4)->v;
}
