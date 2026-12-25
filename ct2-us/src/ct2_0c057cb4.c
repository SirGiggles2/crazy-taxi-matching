/* @unit 0C057CB4-0C0580E0 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C057CB4-0C0580E0: result screen: light, fog, background, and the ranking entry.
 * From ct1_0c059fc4.c (Crazy Taxi 1), whose first draft came from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC pos; float bright; unsigned short ax, ay; } RSLIGHT;
typedef struct { int tex; float x, y, z, w, h, f18[4]; int i28, i2c, i30, attr; } SPR;
typedef struct { int score; char city, rank, name[6]; int time; } RANK;
typedef struct { int score, time; } LOWRANK;
typedef struct { RANK top[20]; LOWRANK low[80]; } TABLE;

extern int D_0c2b13cc, D_0c2b136c, D_0c2b1420, D_0c2b1458, D_0c2b13c0, D_0c2b13fc;
extern float D_0c2b13c4, D_0c2b13d0, D_0c1302dc;
extern short D_0c2b13c8;
extern RSLIGHT D_0c2b13e0;
extern VEC D_0c10c140;
extern float D_0c1ea980[];
extern SPR D_0c2b1370;
extern int D_0c2b1454, *D_0c2b0050, D_0c1ea820, D_0c173500, D_0c173d84;
extern TABLE D_0c28d630[], D_0c28e0fc, D_0c28e82c;
extern char D_0c175df0, D_0c2b1368;
float FUN_0c072140(int a);
void FUN_0c073360(void);
void nlRotateAX(int a);
void nlRotateAY(int a);
void FUN_0c072230(VEC *out, VEC *in);
void nlPopMatrix(int n);
void nlObjPutSetLightDirectionV(VEC *v);
void FUN_0c076130(float f);
void FUN_0c076230(float r, float g, float b);
void FUN_0c06f880(int c);
void FUN_0c06f860(int c);
void thunk_kmSetFogTable(float *t);
void FUN_0c071a60(int a);
void FUN_0c04e92c(int a);
void FUN_0c07ada0(SPR *s);
int rtcGetSeconds(void);
void CarSel_SetLight(void);
void FUN_0c0576fc(void);

void Result_Wobble(void)
{
    float v;

    if (D_0c2b13cc == 1) {
        D_0c2b13c8 += 0x4000;
        D_0c2b13c4 *= 0.9f;
        if (D_0c2b1458 == 0 && D_0c2b136c == D_0c2b1420 + 121) {
            D_0c2b13c4 = 0.5f;
            D_0c2b13c8 = 0;
            D_0c2b13cc = 0;
        }
        v = D_0c2b13c4;
        if (v < 0.1f) D_0c2b13d0 = 0.0f;
        else D_0c2b13d0 = -(v * FUN_0c072140((unsigned short)D_0c2b13c8));
    }
}

void FUN_0c057624(void)
{
    D_0c2b13e0.ax = 0xEB00;
    D_0c2b13e0.ay = 0xF200;
    D_0c2b13e0.bright = 0.8f;
    D_0c2b13fc = 8;
    CarSel_SetLight();
}

void FUN_0c05763e(void)
{
    D_0c1302dc = 0.0f;
    FUN_0c0576fc();
}

void CarSel_SetLight(void)
{
    VEC v;

    v = D_0c10c140;
    FUN_0c073360();
    nlRotateAY(D_0c2b13e0.ay);
    nlRotateAX(D_0c2b13e0.ax);
    FUN_0c072230(&v, &D_0c2b13e0.pos);
    nlPopMatrix(1);
    nlObjPutSetLightDirectionV(&D_0c2b13e0.pos);
    FUN_0c076130(D_0c2b13e0.bright);
}

void FUN_0c0576fc(void)
{
    int i;
    float a, b;

    a = 1.1f;
    b = 0.005f;
    FUN_0c06f860(0xFFFFFF);
    FUN_0c06f880(0xFFFFFF);
    for (i = 0; i <= 128; i++) {
        D_0c1ea980[i] = D_0c1302dc / a;
        a += b;
        if (i > 32) b += 0.0015f;
    }
    thunk_kmSetFogTable(D_0c1ea980);
    FUN_0c071a60(0x808F);
}

void FUN_0c057756(int a)
{
    FUN_0c04e92c(a);
    FUN_0c076230(1.0f, 1.0f, 1.0f);
    D_0c2b1370.tex = 95;
    D_0c2b1370.attr = 0x2005;
    D_0c2b1370.w = D_0c2b13d0 + 40.0f;
    D_0c2b1370.h = D_0c2b13d0 + 30.0f;
    D_0c2b1370.x = 0.0f;
    D_0c2b1370.y = D_0c2b13c0 + 139;
    D_0c2b1370.z = 0.28f;
    D_0c2b1370.i28 = 0;
    FUN_0c07ada0(&D_0c2b1370);
    FUN_0c076230(0.0f, 0.0f, 0.0f);
    D_0c2b1370.z = 0.2f;
}

/* puts the new score into its table: the best 20 with name, 80 more without */
void FUN_0c0577d4(void)
{
    int i, j, now;
    TABLE *t;

    now = rtcGetSeconds();
    if (D_0c173d84 == 0) {
        t = &D_0c28d630[D_0c1ea820];
    } else if (D_0c1ea820 == 0) {
        t = &D_0c28e0fc;
    } else {
        t = &D_0c28e82c;
    }
    for (i = 99; i >= D_0c2b1454 - 1; i--) {
        if (i == 99 && D_0c2b1454 == 100) {
            (t->low + (i - 20))->score = *D_0c2b0050;
            (t->low + (i - 20))->time = now;
        } else if (i < 20) {
            if (i == 19) {
                (t->low + (0))->score = (t->top + i)->score;
                (t->low + (0))->time = (t->top + i)->time;
            } else {
                (t->top + i + 1)->score = (t->top + i)->score;
                (t->top + i + 1)->city = (t->top + i)->city;
                (t->top + i + 1)->rank = (t->top + i)->rank;
                (t->top + i + 1)->time = (t->top + i)->time;
                for (j = 0; j < 3; j++) (t->top + i + 1)->name[j] = (t->top + i)->name[j];
            }
            if (i == D_0c2b1454 - 1) {
                (t->top + i)->score = *D_0c2b0050;
                (t->top + i)->city = D_0c175df0;
                (t->top + i)->rank = D_0c2b1368;
                (t->top + i)->time = now;
                for (j = 0; j < 3; j++) (t->top + i)->name[j] = '*';
            }
        } else {
            if (i != 99) {
                (t->low + (i - 20) + (1))->score = (t->low + (i - 20))->score;
                (t->low + (i - 20) + (1))->time = (t->low + (i - 20))->time;
            }
            if (i == D_0c2b1454 - 1) {
                (t->low + (i - 20))->score = *D_0c2b0050;
                (t->low + (i - 20))->time = now;
            }
        }
    }
    D_0c173500++;
}
