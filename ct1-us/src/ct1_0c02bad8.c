/* @unit 0C02BAD8-0C02BBD4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02BAD8-0C02BBD4: second title screen, and the runner for the advertise states
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int D_0c1ebf58;              /* advertise state */
extern int D_0c1ebf60;              /* frames in this state */
extern int D_0c1ec054, D_0c0e4100;
extern char D_0c12fac8[];
extern void (*D_0c08a4b4[])(void);
void nlInitEvent(void);
void gdc_StopStreamSongAll(void);
void Voice_Clear(void);
void Init_Adv_Sprite(void);
void Start_Adv_Title_LOGO(int a, int b);
void End_Adv_Title_LOGO(void);
void Voice_Request(char *name, int a, int vol, int b);
void gdc_FileLoadStop(void);
void gdc_FileLoadInit(void);
void Chk_DispCredit(int mode);
void Advtise(void);

void AdvStateTitle2Init(void)
{
    D_0c1ebf58++;
    D_0c1ebf60 = 0;
    D_0c1ec054 = 17;
    nlInitEvent();
    gdc_StopStreamSongAll();
    Voice_Clear();
    Init_Adv_Sprite();
    Start_Adv_Title_LOGO(0, 0);
    if (D_0c0e4100 > 0) {
        D_0c0e4100 = 900;
        Voice_Request(D_0c12fac8, 0, 127, 0);
    }
    gdc_FileLoadStop();
    gdc_FileLoadInit();
}

void AdvStateTitle2(void)
{
    D_0c1ebf60++;
    if (D_0c0e4100 > 0) {
        D_0c0e4100--;
        if (D_0c1ebf60 > 5) D_0c1ebf60 = 5;
    }
    if (D_0c1ebf60 >= 240) {
        D_0c1ebf58 = 0;
        End_Adv_Title_LOGO();
    } else {
        Chk_DispCredit(0);
    }
}

void AdvExecState(void)
{
    void (*func)(void);

    func = D_0c08a4b4[D_0c1ebf58];
    if (func == 0) {
        D_0c1ebf58 = 0;
    } else {
        func();
    }
    Advtise();
}
