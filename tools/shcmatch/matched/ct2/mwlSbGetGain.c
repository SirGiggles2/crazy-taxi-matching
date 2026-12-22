int mwlSbGetGain(a4)
struct { char p[0x5C]; int g; } *a4;
{
    return a4->g;
}
