/* @unit 0C05FDD8-0C05FFD0 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05FDD8-0C05FFD0: starts and runs the people of the ride (driver, passengers, voices) and the sea creatures
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int i0[51]; } BUFFER;
typedef struct { float f0; int i4, i8, ic, i10, i14, i18; } CHAT;

extern int D_0c1ebf54, D_0c1ebf30, D_0c1ec510, D_0c1ec4b4, D_0c2aaa28, D_0c0e37e0;
extern int D_0c2aaa2c[9];
extern signed char D_0c2aa677[];
extern char D_0c8e2204[], D_0c9726f4[];
extern BUFFER D_0c2aa8f8, D_0c2aaa50[9], D_0c2ab17c[7];
extern CHAT D_0c2ab710[7];
int nlRand(void);
void rinRandomSeed(int seed);
void Drv_Init(void);
void Drv_Execute(void);
void Drv_StartAction(int no, int a, int b);
void FcvStoreBuffer(void *motion, BUFFER *buf, float frame);
void Sound_Init(void);
void Chat_Init(void);
void Chat_PickSomeoneUp(int no);
void Chat_Execute(void);
void LetsPlayTennis(void);
void HesLate(void);
void thunk_BigOneResetState(void);
void KeepYourBreath(void);
void AreYouBreathing(void);
void ShallWeHaveSomeRelaxation(float y);
void BigOneSwims(void);
void RinAqua_Init(void);

void Act_Init(void)
{
    int i;

    if (D_0c1ebf54 == 1) rinRandomSeed(nlRand() + 1);
    else rinRandomSeed(12345);
    Drv_Init();
    FcvStoreBuffer(D_0c8e2204, &D_0c2aa8f8, 0.0f);
    if (D_0c1ebf54 == 1) {
        if (D_0c1ebf30 != 2) Drv_StartAction(6, 0, D_0c1ec510);
        else Drv_StartAction(0, 0, 0);
    }
    D_0c2aaa28 = 0;
    for (i = 0; i < 9; i++) {
        D_0c2aaa2c[i] = 0;
        FcvStoreBuffer(D_0c9726f4, &D_0c2aaa50[i], 0.0f);
    }
    for (i = 0; i < 7; i++) {
        FcvStoreBuffer(D_0c9726f4, &D_0c2ab17c[i], 0.0f);
        D_0c2ab710[i].f0 = 0.0f;
        D_0c2ab710[i].i4 = 0;
        D_0c2ab710[i].i10 = 0;
        D_0c2ab710[i].ic = 0;
        D_0c2ab710[i].i8 = 0;
        D_0c2ab710[i].i18 = 0;
        D_0c2ab710[i].i14 = 0;
    }
    Sound_Init();
    Chat_Init();
    D_0c0e37e0 = 0;
    RinAqua_Init();
}

void Act_Execute(void)
{
    if (D_0c1ebf30 != 2 && (D_0c1ec4b4 == 600 || D_0c1ec4b4 == 300) && !(D_0c2aa677[0] & 2)) {
        Drv_StartAction(5, 1, 0);
        Chat_PickSomeoneUp(0);
    }
    Drv_Execute();
    Chat_Execute();
    LetsPlayTennis();
    HesLate();
}

void RinAqua_Init(void)
{
    thunk_BigOneResetState();
    KeepYourBreath();
}

void RinAqua_Execute(void)
{
    AreYouBreathing();
    ShallWeHaveSomeRelaxation(-1240.0f);
    BigOneSwims();
}
