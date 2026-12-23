/* @unit 0C057E24-0C0580B8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C057E24-0C0580B8: the SEGA logo */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { VEC pos; SVEC ang; } LETTER;       /* one model of the SEGA logo */
typedef struct {
    int no;                     /* 00 */
    float x, y, z;              /* 04 */
    float sx, sy;               /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int ang;                    /* 28 */
    float f2c;                  /* 2C */
    int i30, flag;              /* 30 */
    char pad[0x18];             /* 38 */
} SPR;
typedef struct { int i0; float f4, f8, fc, f10, f14, f18, f1c, f20; char pad[176 - 36]; } LIGHT;

extern SPR D_0c2a680c;
extern LETTER D_0c2a6854[10];
extern int D_0c2a691c;
extern VEC D_0c2a6920;
extern float D_0c1ec080[];
extern void *D_0c12fa60[10];
extern float D_0c12fac0;
extern int D_0c464170[];
void nd_SprPut(SPR *spr, int no, float x, float y);
void nlSetBackColor(int a, int b, int c);
void D_0c073b30(int color);
void nlSetFogVertexColor(int color);
void thunk_kmSetFogTable(float *tab);
void kmSetFogDensity(int density);
void nlCalcPoint(VEC *in, VEC *out);
void nlPushMatrix(float *m);
void nlPopMatrix(int n);
void nlPushUnitMatrix(void);
void nlTranslate(float x, float y, float z);
void nlTranslateV(VEC *v);
void nlRotateAX(int ang);
void nlRotateAZ(int ang);
void nlObjPut(void *obj);
void nlObjPutSetFadeColor(float r, float g, float b);
void nlObjPutCheapEnvMap(void *obj);
void SEGA_LOGO_SetColor(void);
void SEGA_LOGO_SetFog(int color);

void Put_SEGA_LOGO2(void)
{
    VEC pos[10];
    int i;

    nlPushMatrix(0);
    nlTranslate(0.0f, 0.0f, -50.0f);
    if (D_0c2a691c < 120) {
        for (i = 0; i < 10; i++) {
            nlPushUnitMatrix();
            nlRotateAZ(i * 0x1999);
            nlCalcPoint(&D_0c2a6920, &pos[i]);
            nlPopMatrix(1);
            if (D_0c2a6920.y > 0.0f) {
                if (i < 3 || i > 7) {
                    D_0c2a6854[i].ang.x -= 0x222;
                } else {
                    D_0c2a6854[i].ang.x += 0x222;
                }
            }
            nlPushMatrix(0);
            nlTranslateV(&pos[i]);
            nlRotateAX(D_0c2a6854[i].ang.x);
            nlObjPutCheapEnvMap(D_0c12fa60[i]);
            nlObjPut(D_0c12fa60[i]);
            nlPopMatrix(1);
        }
        if (D_0c2a6920.y > 0.0f) {
            D_0c2a6920.y -= 0.3f;
        }
        D_0c2a691c++;
        nlSetBackColor(0xff000000, 0xff000000, 0xff000000);
    } else {
        nlObjPut(D_0c464170);
        D_0c2a680c.flag = 0x200a;
        nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
        nd_SprPut(&D_0c2a680c, 222, 320.0f, 176.0f);
        nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
        nlSetBackColor(-1, -1, -1);
    }
    nlPopMatrix(1);
}

void SEGA_LOGO_SetColor(void)
{
    LIGHT l;

    l.f4 = 0.0f;
    l.f8 = 1.0f;
    l.fc = 1.0f;
    l.f10 = 1.0f;
    l.f14 = 0.0f;
    l.f18 = 1.0f;
    l.f1c = 1.0f;
    l.f20 = 1.0f;
}

void SEGA_LOGO_SetFog(int color)
{
    int i;
    float d = 1.1f, step = 0.005f;

    D_0c073b30(color);
    nlSetFogVertexColor(0xffffff);
    D_0c12fac0 = 0.0f;
    for (i = 0; i <= 128; i++) {
        D_0c1ec080[i] = D_0c12fac0 / d;
        d += step;
        if (i > 32) step += 0.0015f;
    }
    thunk_kmSetFogTable(D_0c1ec080);
    kmSetFogDensity(0x808f);
}
