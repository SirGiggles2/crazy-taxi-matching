void AngleR_Set(short x, short y, short z, int unused, Short3 *dst)
{
    Short3 v;

    v.x = x;
    v.y = y;
    v.z = z;
    *dst = v;
}
