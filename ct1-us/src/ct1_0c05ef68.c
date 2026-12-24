/* @unit 0C05EF68-0C05F5E8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05EF68-0C05F5E8: the fog: its table, the change from one fog to another, fog under the sea
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float density, r, g, b; } FOG;
typedef struct { float density, r, g, b, rate; } FOGTYPE;
typedef struct { float x, y, z; } VEC;
typedef struct { int i0[6]; float y; int area; } COLLI;
typedef struct { int kind, i4[32]; } DOLL;
typedef struct { char c0[416]; DOLL doll[4]; } CAR;

extern float D_0c2a71fc[128];
extern FOG D_0c2a7408, D_0c2a7420;
extern FOGTYPE D_0c130fc8[4];
extern float D_0c2a741c;
extern int D_0c2a71f8, D_0c2a73fc, D_0c2a7400, D_0c2a7404, D_0c2a7434, D_0c2a7438, D_0c2a743c, D_0c2a4c98;
extern CAR D_0c176e4c;
extern VEC D_0c1775c0;
extern float D_0c1775c4;
void nlFogTableSet(float *table);
void nlFogTableColor(int color);
void nlFogDensityF(float density);
void njSetRenderWidth(int width);
float nlLdexpf(float x, int n);
void ResetSpark(void);
COLLI *GetCollision2D(VEC *pos, float r);
void ExecFogChange(void);
void Exec_FogDensity(void);
void Exec_FogColor(void);
int IsSeaFog(void);
void Check_FogArea(void);

#define abs(x) _builtin_fabsf(x)

void Init_Fog(void)
{
    int i;

    for (i = 0; i < 128; i++) D_0c2a71fc[i] = 1.0f - (float)i / 127.0f;
    nlFogTableSet(D_0c2a71fc);
    nlFogTableColor(0xffffff);
    njSetRenderWidth(0x807f);
    D_0c2a7408.r = D_0c130fc8[0].r;
    D_0c2a7408.g = D_0c130fc8[0].g;
    D_0c2a7408.b = D_0c130fc8[0].b;
    D_0c2a7408.density = D_0c130fc8[0].density;
    D_0c2a73fc = 0;
    D_0c2a7400 = D_0c2a73fc;
    D_0c2a7404 = 2;
    D_0c2a7434 = 0;
    D_0c2a7438 = 0;
    D_0c2a743c = 0;
}

void Start_Fog(int no)
{

    if (no == D_0c2a7400) return;
    D_0c2a741c = 1.0f;
    switch (no) {
    case 0:
        if (D_0c2a7400 == 1) D_0c2a741c = 24.0f;
        else if (D_0c2a7400 == 2) D_0c2a741c = 45.0f;
        else if (D_0c2a7400 == 3) D_0c2a741c = 1.0f;
        D_0c2a7434 = 1;
        D_0c2a7438 = 0;
        break;
    case 1:
        if (D_0c2a7400 != 0) return;
        D_0c2a741c = 8.0f;
        D_0c2a7434 = 0;
        D_0c2a7408.r = 0.0f;
        D_0c2a7408.g = 0.0f;
        D_0c2a7408.b = 0.0f;
        D_0c2a7408.density = 1000.0f;
        break;
    case 2:
        if (D_0c2a7400 != 0) return;
        D_0c2a741c = 15.0f;
        D_0c2a7434 = 0;
        D_0c2a7408.r = 0.0f;
        D_0c2a7408.g = 0.0f;
        D_0c2a7408.b = 0.0f;
        D_0c2a7408.density = 1000.0f;
        break;
    case 3:
        if (D_0c2a7400 != 0) return;
        D_0c2a741c = 1.0f;
        D_0c2a7434 = 0;
        break;
    }
    D_0c2a7420.density = (D_0c130fc8[no].density - D_0c2a7408.density) / D_0c2a741c;
    D_0c2a7420.r = (D_0c130fc8[no].r - D_0c2a7408.r) / D_0c2a741c;
    D_0c2a7420.g = (D_0c130fc8[no].g - D_0c2a7408.g) / D_0c2a741c;
    D_0c2a7420.b = (D_0c130fc8[no].b - D_0c2a7408.b) / D_0c2a741c;
    D_0c2a73fc = no;
    D_0c2a7404 = 0;
}

void Exec_Fog(void)
{
    Check_FogArea();
    ExecFogChange();
}

void ExecFogChange(void)
{
    unsigned int color;

    if (D_0c2a7404 < 2) {
        if (!(abs(D_0c130fc8[D_0c2a73fc].density - D_0c2a7408.density) < 100.0f)) {
            Exec_FogDensity();
            if (abs(D_0c130fc8[D_0c2a73fc].density - D_0c2a7408.density) < 100.0f) {
                D_0c2a7408.density = D_0c130fc8[D_0c2a73fc].density;
                nlFogDensityF(D_0c2a7408.density);
                D_0c2a7404++;
            }
        }
        if (!(abs(D_0c130fc8[D_0c2a73fc].r - D_0c2a7408.r) < 2.0f && abs(D_0c130fc8[D_0c2a73fc].g - D_0c2a7408.g) < 2.0f
              && abs(D_0c130fc8[D_0c2a73fc].b - D_0c2a7408.b) < 2.0f)) {
            Exec_FogColor();
            if (abs(D_0c130fc8[D_0c2a73fc].r - D_0c2a7408.r) < 2.0f && abs(D_0c130fc8[D_0c2a73fc].g - D_0c2a7408.g) < 2.0f
                && abs(D_0c130fc8[D_0c2a73fc].b - D_0c2a7408.b) < 2.0f) {
                color = 0;
                D_0c2a7408.r = D_0c130fc8[D_0c2a73fc].r;
                D_0c2a7408.g = D_0c130fc8[D_0c2a73fc].g;
                D_0c2a7408.b = D_0c130fc8[D_0c2a73fc].b;
                color |= (int)D_0c2a7408.r << 16 | (int)D_0c2a7408.g << 8 | (int)D_0c2a7408.b;
                nlFogTableColor(color);
                D_0c2a7404++;
            }
        }
    }
    if (D_0c2a7400 != D_0c2a73fc) D_0c2a7400 = D_0c2a73fc;
}

void Exec_FogDensity(void)
{
    register float d;
    float c, r;

    if (D_0c2a73fc == 3 || D_0c2a7400 == 3) {
        D_0c2a7408.density = D_0c130fc8[D_0c2a73fc].density;
    } else if (D_0c2a7434) {
        D_0c2a7408.density += nlLdexpf(1.0f, D_0c2a7438++);
        if (D_0c130fc8[D_0c2a73fc].density < D_0c2a7408.density) D_0c2a7408.density = D_0c130fc8[D_0c2a73fc].density;
    } else {
        c = D_0c2a7408.density;
        d = D_0c130fc8[D_0c2a73fc].density;
        d -= c;
        c += d * D_0c130fc8[D_0c2a73fc].rate;
        D_0c2a7408.density = c;
    }
    nlFogDensityF(D_0c2a7408.density);
}

void Exec_FogColor(void)
{
    int color = 0;
    int k, no;
    register float d;
    float c, r;

    if (D_0c2a73fc == 3 || D_0c2a7400 == 3) {
        D_0c2a7408.r = D_0c130fc8[D_0c2a73fc].r;
        D_0c2a7408.g = D_0c130fc8[D_0c2a73fc].g;
        D_0c2a7408.b = D_0c130fc8[D_0c2a73fc].b;
    } else if (D_0c2a7434) {
        D_0c2a7408.r += D_0c2a7420.r;
        D_0c2a7408.g += D_0c2a7420.g;
        D_0c2a7408.b += D_0c2a7420.b;
    } else {
        d = D_0c130fc8[D_0c2a73fc].r;
        c = D_0c2a7408.r;
        d -= c;
        c += d * D_0c130fc8[D_0c2a73fc].rate;
        D_0c2a7408.r = c;
        c = D_0c2a7408.g;
        d = D_0c130fc8[D_0c2a73fc].g;
        d -= c;
        c += d * D_0c130fc8[D_0c2a73fc].rate;
        D_0c2a7408.g = c;
        c = D_0c2a7408.b;
        d = D_0c130fc8[D_0c2a73fc].b;
        d -= c;
        c += d * D_0c130fc8[D_0c2a73fc].rate;
        D_0c2a7408.b = c;
    }
    color |= (int)D_0c2a7408.r << 16 | (int)D_0c2a7408.g << 8 | (int)D_0c2a7408.b;
    k = color;
    nlFogTableColor(k);
}

void Exec_SeaFog(void)
{
    CAR *c = &D_0c176e4c;
    DOLL *d = c->doll;
    int i;

    if (!(D_0c1775c4 > -30.0f) && D_0c2a71f8 == 0) {
        ResetSpark();
        if (!IsSeaFog()) {
            for (i = 0; i < 4; i++) {
                if (d->kind == 14) {
                    Start_Fog(3);
                    break;
                }
                d++;
            }
        }
    } else if (IsSeaFog()) {
        Start_Fog(0);
    }
}

int IsSeaFog(void)
{
    return D_0c2a73fc == 3 ? 1 : 0;
}

void Check_FogArea(void)
{
    int area = D_0c2a743c;
    COLLI *c = GetCollision2D(&D_0c1775c0, 5.0f);

    if (c->area != -1) {
        if (c->area >= 17) {
            if (D_0c2a743c != 21) {
                area = D_0c2a4c98;
                D_0c2a743c = area;
            }
        } else if (D_0c2a743c >= 1) {
            if (c->y < D_0c1775c4) {
                area = 0;
                D_0c2a743c = area;
            }
        }
    }
    D_0c2a71f8 = area;
}
