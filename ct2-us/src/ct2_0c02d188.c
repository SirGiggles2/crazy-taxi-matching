/* PARTIAL, not in the build: no unit header, so build.sh skips it. US range 0C02D188-0C02D388, PutGridPoly, fcmp 133.
   To resume, make line 1 a unit header for that range with +res00. Only register allocation differs: Sega keeps x0, z0
   and bottom in fr14, fr12 and fr13 and leaves size and top on the stack; this C keeps x0, z0 and size in registers. */
extern int D_0c272ce8[];
void nlTriPutTextureInit(int *p, int v, int tex);
void FUN_0c075740(int *p, int, int, int, float, float, float, float, float, float, float, float,
                  int, int, int, int, int, int);
void nlTriPutSetPoint(int *p, int n, float x, float y, float z,
                      float, float, float, float, float);
void nlTriPutSetClipping(int *p, float x, float y, float z, float r);
void nlObjPutUseViewMatrix(int *p);

void PutGridPoly(int gx, int gz, float top, float bottom, float size)
{
    float x0, z0, x1, z1;

    nlTriPutTextureInit(D_0c272ce8, -1, 0);
    FUN_0c075740(D_0c272ce8, 1, 0, -1, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                 0, 0, 0, 0, 0, 10);
    D_0c272ce8[8] |= 0xC0;

    x0 = (float)gx;
    x0 *= size;
    z0 = (float)gz;
    z0 *= size;
    bottom -= 1.0f;
    top += 1.0f;
    nlTriPutSetPoint(D_0c272ce8, 0, x0, bottom, z0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c272ce8, 1, x0, top, z0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    x1 = x0 + size;
    nlTriPutSetPoint(D_0c272ce8, 2, x1, bottom, z0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c272ce8, 3, x1, top, z0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    z1 = z0 + size;
    nlTriPutSetPoint(D_0c272ce8, 4, x1, bottom, z1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c272ce8, 5, x1, top, z1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c272ce8, 6, x0, bottom, z1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c272ce8, 7, x0, top, z1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c272ce8, 8, x0, bottom, z0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c272ce8, 9, x0, top, z0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    size *= 0.5f;
    nlTriPutSetClipping(D_0c272ce8, x0 + size, (top + bottom) * 0.5f, z0 + size,
                        size * 1.41f + (top - bottom) * 0.5f);
    nlObjPutUseViewMatrix(D_0c272ce8);
}
