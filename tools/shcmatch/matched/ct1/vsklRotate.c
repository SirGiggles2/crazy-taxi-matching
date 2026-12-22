void vsklRotate(Vec3 *a, Vec3 *c)
{
    g_vsklA = *a;
    g_vsklC = *c;
    nlOuterProduct((float *)a, (float *)c, g_vsklAxC);
    nlMultiMatrix8(&g_vsklA);
}
