/* @unit 0C059FC4-0C05A4CC -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C059FC4-0C05A4CC: result screen: light, fog, background, and the ranking entry
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC pos; float bright; unsigned short ax, ay; } RSLIGHT;
typedef struct { int tex; float x, y, z, w, h, f18[4]; int i28, i2c, i30, attr; } SPR;
typedef struct { int score; char city, rank, name[6]; int time; } RANK;
typedef struct { int score, time; } LOWRANK;
typedef struct { RANK top[20]; LOWRANK low[80]; } TABLE;
typedef struct { char c[0x1E30]; TABLE table[1]; } SAVE;

extern int D_0c2a6c64, D_0c2a6c1c, D_0c2a6cb8, D_0c2a6cf0, D_0c2a6c58, D_0c2a6c94;
extern float D_0c2a6c5c, D_0c2a6c68, D_0c12fb1c;
extern short D_0c2a6c60;
extern RSLIGHT D_0c2a6c78;
extern VEC D_0c0cfc20;
extern float D_0c1ec080[];
extern SPR D_0c2a6c20;
extern int D_0c2a6cec, *D_0c2a5230, D_0c1ebf30, D_0c176740;
extern SAVE D_0c2881f0;
extern char D_0c177250, D_0c2a6c18;
float nlFastSin(int a);
void nlPushUnitMatrix(void);
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlCalcPoint(VEC *out, VEC *in);
void nlPopMatrix(int n);
void nlObjPutSetLightDirectionV(VEC *v);
void nlObjPutSetGlobalAmbience(float f);
void nlObjPutSetFadeColor(float r, float g, float b);
void nlSetFogVertexColor(int c);
void D_0c073b30(int c);
void thunk_kmSetFogTable(float *t);
void njSetRenderWidth(int a);
void CarSel_SetBackColor(int a);
void D_0c07d018(SPR *s);
int rtcGetSeconds(void);
void Result_Light(void);
void Result_SetFog(void);

void Result_Wobble(void)
{
    float v;

    if (D_0c2a6c64 == 1) {
        D_0c2a6c60 += 0x4000;
        D_0c2a6c5c *= 0.9f;
        if (D_0c2a6cf0 == 0 && D_0c2a6c1c == D_0c2a6cb8 + 121) {
            D_0c2a6c5c = 0.5f;
            D_0c2a6c60 = 0;
            D_0c2a6c64 = 0;
        }
        v = D_0c2a6c5c;
        if (v < 0.1f) D_0c2a6c68 = 0.0f;
        else D_0c2a6c68 = -(v * nlFastSin((unsigned short)D_0c2a6c60));
    }
}

void Init_RS_Light(void)
{
    D_0c2a6c78.ax = 0xEB00;
    D_0c2a6c78.ay = 0xF200;
    D_0c2a6c78.bright = 0.8f;
    D_0c2a6c94 = 8;
    Result_Light();
}

void Init_RS_Fog(void)
{
    D_0c12fb1c = 0.0f;
    Result_SetFog();
}

void Result_Light(void)
{
    VEC v;

    v = D_0c0cfc20;
    nlPushUnitMatrix();
    nlRotateAY(D_0c2a6c78.ay);
    nlRotateAX(D_0c2a6c78.ax);
    nlCalcPoint(&v, &D_0c2a6c78.pos);
    nlPopMatrix(1);
    nlObjPutSetLightDirectionV(&D_0c2a6c78.pos);
    nlObjPutSetGlobalAmbience(D_0c2a6c78.bright);
}

void Result_SetFog(void)
{
    int i;
    float a, b;

    a = 1.1f;
    b = 0.005f;
    D_0c073b30(0xFFFFFF);
    nlSetFogVertexColor(0xFFFFFF);
    for (i = 0; i <= 128; i++) {
        D_0c1ec080[i] = D_0c12fb1c / a;
        a += b;
        if (i > 32) b += 0.0015f;
    }
    thunk_kmSetFogTable(D_0c1ec080);
    njSetRenderWidth(0x808F);
}

void Result_SetBackColor(int a)
{
    CarSel_SetBackColor(a);
    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
    D_0c2a6c20.tex = 98;
    D_0c2a6c20.attr = 0x2005;
    D_0c2a6c20.w = D_0c2a6c68 + 40.0f;
    D_0c2a6c20.h = D_0c2a6c68 + 30.0f;
    D_0c2a6c20.x = 0.0f;
    D_0c2a6c20.y = D_0c2a6c58 + 112;
    D_0c2a6c20.z = 0.28f;
    D_0c2a6c20.i28 = 0;
    D_0c07d018(&D_0c2a6c20);
    nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
    D_0c2a6c20.z = 0.2f;
}

void Result_Insert_Rank(void)
{
    int i, j, now;

    now = rtcGetSeconds();
    for (i = 99; i >= D_0c2a6cec - 1; i--) {
        if (i == 99 && D_0c2a6cec == 100) {
            D_0c2881f0.table[D_0c1ebf30].low[i - 20].score = *D_0c2a5230;
            D_0c2881f0.table[D_0c1ebf30].low[i - 20].time = now;
        } else if (i < 20) {
            if (i == 19) {
                D_0c2881f0.table[D_0c1ebf30].low[0].score = D_0c2881f0.table[D_0c1ebf30].top[i].score;
                D_0c2881f0.table[D_0c1ebf30].low[0].time = D_0c2881f0.table[D_0c1ebf30].top[i].time;
            } else {
                D_0c2881f0.table[D_0c1ebf30].top[i + 1].score = D_0c2881f0.table[D_0c1ebf30].top[i].score;
                D_0c2881f0.table[D_0c1ebf30].top[i + 1].city = D_0c2881f0.table[D_0c1ebf30].top[i].city;
                D_0c2881f0.table[D_0c1ebf30].top[i + 1].rank = D_0c2881f0.table[D_0c1ebf30].top[i].rank;
                D_0c2881f0.table[D_0c1ebf30].top[i + 1].time = D_0c2881f0.table[D_0c1ebf30].top[i].time;
                for (j = 0; j < 3; j++) D_0c2881f0.table[D_0c1ebf30].top[i + 1].name[j] = D_0c2881f0.table[D_0c1ebf30].top[i].name[j];
            }
            if (i == D_0c2a6cec - 1) {
                D_0c2881f0.table[D_0c1ebf30].top[i].score = *D_0c2a5230;
                D_0c2881f0.table[D_0c1ebf30].top[i].city = D_0c177250;
                D_0c2881f0.table[D_0c1ebf30].top[i].rank = D_0c2a6c18;
                D_0c2881f0.table[D_0c1ebf30].top[i].time = now;
                for (j = 0; j < 3; j++) D_0c2881f0.table[D_0c1ebf30].top[i].name[j] = '*';
            }
        } else {
            if (i != 99) {
                D_0c2881f0.table[D_0c1ebf30].low[i - 20 + 1].score = D_0c2881f0.table[D_0c1ebf30].low[i - 20].score;
                D_0c2881f0.table[D_0c1ebf30].low[i - 20 + 1].time = D_0c2881f0.table[D_0c1ebf30].low[i - 20].time;
            }
            if (i == D_0c2a6cec - 1) {
                D_0c2881f0.table[D_0c1ebf30].low[i - 20].score = *D_0c2a5230;
                D_0c2881f0.table[D_0c1ebf30].low[i - 20].time = now;
            }
        }
    }
    D_0c176740++;
}
