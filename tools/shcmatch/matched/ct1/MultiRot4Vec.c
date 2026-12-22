void MultiRot4Vec(struct mv3 *v, float f4, float f5, float f6)
{
    int p;

    nlOuterProduct((int)v + 12, (int)v, (int)&MultiMat, f4, f5, f6);
    p = (int)&MultiMat.r[1];
    *(struct mv3 *)p = v[1];
    p += 16;
    *(struct mv3 *)p = v[0];
    p -= 32;
    nlMultiMatrix8(p);
}
