/* @unit 0C01CD6C-0C01D4EC -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C01CD6C-0C01D4EC: the states of the game (start, drive, game over,
 * result, car select). Twin of ct1_0c02bbd4.c (Crazy Taxi 1), whose first draft came from
 * consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;

extern int D_0c1ea81c;                  /* course; 2: the mini games */
extern int D_0c1ea820;                  /* game mode; 2: the mini games */
extern int D_0c1ea840;                  /* 0: the replay; else a player */
extern int D_0c1ea844, D_0c1ea84c;      /* state of the game, frames in it */
extern int D_0c173d80;                  /* driver */
extern int D_0c173d84, D_0c1eada0;
extern char D_0c175ff4[], *D_0c175ff0;  /* heap */
extern int D_0c2aa3f4, D_0c2aa3f8;
extern char D_0c1ea97c;
extern int D_0c26ea24, D_0c2aff58;
extern char D_0c2a2760[];
extern VEC D_0c097b20;

void nlInitHeapMemory(char *heap, int size);
void nlInitEvent(void);
void nlExecuteEvent(void);
void nlLocate(int x, int y);
void nlLookAtUp(VEC *from, VEC *at, VEC *up);
void gdc_FileLoadInit(void);
void gdc_StopStreamVoiceAll(void);
void gdc_PlayStreamSong(int n);
void gdc_FadeManStreamSong(void);
void FUN_0c01e6f0(void);
void FUN_0c01c568(void);
void FUN_0c070ea0(int n);
void FUN_0c022d30(void);
void FUN_0c02a5ca(int n);
void FUN_0c022cc4(void);
void FUN_0c01f95a(void);
void FUN_0c02022a(void);
void FUN_0c020d78(int course);
void FUN_0c026c02(void);
void FUN_0c046460(int n);
void FUN_0c05bef8(int n);
void initPlayerADV(int n);
void FUN_0c01e43c(int n);
void FUN_0c04fbf0(void);
void FUN_0c01e15a(int n);
void FUN_0c04fc7a(void);
void FUN_0c029528(void);
void FUN_0c0491d8(int course);
void FUN_0c014364(void);
void FUN_0c016ab8(int n);
void FUN_0c019446(void);
void FUN_0c02d3ba(void);
void FUN_0c016398(void);
void FUN_0c02ff06(void);
void FUN_0c028924(void);
void FUN_0c02f096(void);
void FUN_0c060104(void);
void FUN_0c06017e(void);
void FUN_0c06cc10(void);
void FUN_0c06b370(void);
void FUN_0c058be4(int n);
void FUN_0c0423e6(int n);
void FUN_0c03ff4a(int n);
void FUN_0c0464f0(int n);
void FUN_0c048262(int n);
void FUN_0c0590a8(void);
void FUN_0c026d10(void);
void FUN_0c04d58c(void);
void FUN_0c030b34(void);
void thunk_kmSetCheapShadowMode(int n);
void FUN_0c047a4a(int n);
void FUN_0c059d88(void);
void FUN_0c059d92(void);
void FUN_0c01f5fc(void);
void FUN_0c06f550(int a, int b, int c);
int FUN_0c03f03c(void);
void FUN_0c026ce6(void);
void FUN_0c016cca(int n);
void execPlayer(int n);
void execPlayerADV(int n);
void exec_GameSystem(int n);
void FUN_0c01eb14(void);
void FUN_0c0148f4(void);
void FUN_0c0164fc(void);
void FUN_0c02fe92(void);
void FUN_0c02d37c(void);
int FUN_0c0702f0(void);
void FUN_0c060384(void);
void FUN_0c06b3a6(void);
void FUN_0c04d5fa(void);
void FUN_0c022cee(void);
void FUN_0c0494a4(void);
void FUN_0c059298(void);
void FUN_0c026e8a(void);
void FUN_0c02a798(void);
void FUN_0c059d8c(void);
void FUN_0c050104(void);
void Pause_ExecRenderTexture2nd(void);
void FUN_0c058e82(void);
void FUN_0c05995e(void);
void FUN_0c026c3a(float r, float g, float b);
void FUN_0c026bf4(float x);
void FUN_0c026b80(int a, int b);
void FUN_0c06ccdc(void);
void FUN_0c01eaea(void);
int FUN_0c03f154(int n);
void FUN_0c03ef3e(void);
void FUN_0c03e2a0(int n);
void FUN_0c052942(void);
void FUN_0c0529ec(void);
void FUN_0c03f15e(int n);
void FUN_0c03ed46(char *p);
void FUN_0c03e154(void);
void FUN_0c055318(int n);
void FUN_0c02024c(void);
void Exec_Result(void);
void Init_Adv_Global_Parm(void);
void FUN_0c04e6bc(void);
void FUN_0c04e88e(int *driver);
void FUN_0c04e92c(void);
void FUN_0c06cbc2(void);

void game_init(void)
{
    D_0c1ea97c = 1;
    D_0c173d80 = 0;
    D_0c173d84 = 0;
    FUN_0c070ea0(12345);
    D_0c2aa3f4 = 0;
}

void FUN_0c01cd78(void)
{
    FUN_0c022d30();
    FUN_0c02a5ca(D_0c173d80);
    if (D_0c1ea820 == 2) {
        FUN_0c022cc4();
        FUN_0c01f95a();
    }
    FUN_0c02022a();
    FUN_0c020d78(D_0c1ea81c);
    FUN_0c026c02();
    D_0c175ff0 = D_0c175ff4;
    nlInitHeapMemory(D_0c175ff0, 0x30000);
    nlInitEvent();
    FUN_0c046460(12345);
    FUN_0c05bef8(54321);
    FUN_0c070ea0(12345);
    if (D_0c1ea840 == 0) initPlayerADV(0);
    else FUN_0c01e43c(0);
    FUN_0c04fbf0();
    FUN_0c01e15a(0);
    FUN_0c04fc7a();
    if (D_0c1ea820 != 2) {
        FUN_0c029528();
        FUN_0c0491d8(D_0c1ea81c);
    }
    FUN_0c02022a();
    FUN_0c014364();
    FUN_0c016ab8(0);
    if (D_0c1ea820 != 2) FUN_0c019446();
    FUN_0c02d3ba();
    if (D_0c26ea24 != 0) FUN_0c016398();
    FUN_0c02ff06();
    FUN_0c028924();
    FUN_0c02f096();
    if (D_0c1ea820 == 2) {
        FUN_0c060104();
        FUN_0c06017e();
    } else {
        FUN_0c06cc10();
        FUN_0c060104();
    }
    FUN_0c06b370();
    FUN_0c058be4(0);
    FUN_0c02022a();
    FUN_0c0423e6(0);
    FUN_0c03ff4a(0);
    FUN_0c0464f0(0);
    FUN_0c048262(-2);
    D_0c2aa3f4 = 0;
    FUN_0c0590a8();
    FUN_0c026d10();
    FUN_0c04d58c();
    FUN_0c030b34();
    switch (D_0c1ea81c) {
    case 0:
        if (D_0c173d84 == 1) thunk_kmSetCheapShadowMode(160);
        else thunk_kmSetCheapShadowMode(100);
        break;
    case 1:
        thunk_kmSetCheapShadowMode(160);
        break;
    case 2:
        thunk_kmSetCheapShadowMode(140);
        break;
    }
    if (D_0c1ea820 <= 1) FUN_0c047a4a(1);
    else D_0c2aa3f8 = 0;
    FUN_0c059d88();
    FUN_0c059d92();
    FUN_0c01f5fc();
    FUN_0c06f550(0xff3d3d46, 0xff3d3d46, 0xff3d3d46);
    D_0c1ea844++;
    D_0c1ea84c = 0;
}

void FUN_0c01d044(void)
{
    int m;

    if (FUN_0c03f03c() == 1) return;
    FUN_0c026c02();
    FUN_0c026ce6();
    FUN_0c016cca(0);
    if (D_0c1ea840 == 0) execPlayer(0);
    else execPlayerADV(0);
    exec_GameSystem(0);
    FUN_0c01eb14();
    FUN_0c0148f4();
    /* The two loops that never run are probably removed debug prints. They are a workaround: they give Sega's registers. */
    for (; 0; ) {
        if (m) {
            nlLocate(5, 30);
            FUN_0c0702f0();
        }
    }
    m = D_0c26ea24;
    if (m) FUN_0c0164fc();
    FUN_0c02fe92();
    FUN_0c02d37c();
    FUN_0c0702f0();
    nlLocate(5, 30);
    FUN_0c060384();
    FUN_0c06b3a6();
    FUN_0c0423e6(1);
    FUN_0c03ff4a(1);
    if (D_0c1ea81c != 2) FUN_0c04d5fa();
    if (D_0c1ea820 == 2) FUN_0c022cee();
    FUN_0c0494a4();
    FUN_0c059298();
    FUN_0c026e8a();
    for (; 0; ) {
        nlLocate(5, 30);
        FUN_0c0702f0();
    }
    nlExecuteEvent();
    FUN_0c02a798();
    FUN_0c059d8c();
    FUN_0c0464f0(1);
    FUN_0c050104();
    Pause_ExecRenderTexture2nd();
}

void FUN_0c01d190(void)
{
    FUN_0c058be4(1);
    FUN_0c058e82();
    gdc_StopStreamVoiceAll();
    FUN_0c01e6f0();
    FUN_0c05995e();
    FUN_0c026c3a(1.0f, 1.0f, 1.0f);
    FUN_0c026bf4(0.4f);
    FUN_0c026b80(0x2200, 0x2900);
    FUN_0c06ccdc();
}

void FUN_0c01d1d8(void)
{
    nlInitEvent();
    FUN_0c01d190();
    FUN_0c01eaea();
    if (FUN_0c03f154(0) == 2) {
        D_0c1ea840 = 3;
        D_0c1ea844 = 0;
        FUN_0c03ef3e();
        FUN_0c03e2a0(1);
        return;
    }
    {
        D_0c1ea844++;
        D_0c1ea84c = 0;
        D_0c2aa3f4 = 0;
        FUN_0c052942();
    }
}

void FUN_0c01d22c(void)
{
    D_0c1ea84c++;
    FUN_0c0529ec();
    if (D_0c1ea84c > 120) {
        D_0c1ea840 = 3;
        D_0c1ea844 = 0;
        FUN_0c03f15e(0);
        FUN_0c03ed46(D_0c2a2760);
        FUN_0c03e2a0(1);
    }
}

void FUN_0c01d2d4(void)
{
    D_0c1ea844++;
    D_0c1ea84c = 0;
    nlInitEvent();
    FUN_0c01d190();
    if (FUN_0c03f154(0) == 3) {
        if (FUN_0c03f154(1) == 0) {
            FUN_0c03e154();
        } else {
            D_0c1ea840 = 3;
            D_0c1ea844 = 0;
        }
        return;
    }
    {
        FUN_0c055318(D_0c173d80);
        FUN_0c02024c();
        gdc_FileLoadInit();
    }
}

void FUN_0c01d336(void)
{
    D_0c1ea84c++;
    Exec_Result();
    nlExecuteEvent();
    FUN_0c01f95a();
}

void FUN_0c01d350(void)
{
    D_0c1ea844++;
    D_0c1ea84c = 0;
    nlInitEvent();
    FUN_0c01d190();
}

void FUN_0c01d368(void)
{
    D_0c1ea84c++;
    D_0c1ea844 = 2;
    nlExecuteEvent();
}

void FUN_0c01d37a(void)
{
    Init_Adv_Global_Parm();
    FUN_0c04e6bc();
    gdc_PlayStreamSong(1);
    D_0c1ea844++;
    D_0c1ea84c = 0;
    nlInitEvent();
    D_0c1ea84c = 0;
    D_0c173d80 = 0;
    D_0c1eada0 = 0;
}

void FUN_0c01d3b4(void)
{
    VEC up, from, at;

    D_0c1ea84c++;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    at = from = D_0c097b20;
    at.z = 10.0f;
    nlLookAtUp(&from, &at, &up);
    FUN_0c04e88e(&D_0c173d80);
    if (D_0c2aff58 == 6) {
        FUN_0c04e92c();
        FUN_0c06cbc2();
        D_0c1ea844 = 0;
        FUN_0c01e6f0();
        FUN_0c01c568();
        FUN_0c01f95a();
    }
    gdc_FadeManStreamSong();
}
