/* @unit 0C02B48C-0C02B84C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02B48C-0C02B84C: the two replays of the title loop, and the start of the title screen
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int D_0c1ebf2c;              /* course */
extern int D_0c1ebf58, D_0c1ebf60;
extern int D_0c1ec054, D_0c1ec05c;
void gdc_PlayStreamSong(int no);

extern int D_0c1ec494;
extern int D_0c1775e0;
extern int D_0c2a2b14, D_0c0e4100;
extern char D_0c0e40d0[];
int replayChangeControl(int mode);
void Initialize_Replay(void);
void exec_loop_Replay(void);
void setReplayType(int type);
void gdc_StopStreamSongAll(void);
void gdc_FadeStopStreamSong(int vol, int time);
void gdc_FadeManStreamSong(void);
void MotionBlurOn(void);
void Start_Ranking(void);
void Voice_Request(char *name, int ch, int vol, int pan);
void Chk_DispCredit(int n);

void AdvStateReplayInit(void)
{
    void (*f)(void);

    replayChangeControl(-1);
    f = Initialize_Replay;
    f();
    if (D_0c1ebf2c == 0) {
        setReplayType(1);
        gdc_PlayStreamSong(7);
    } else {
        setReplayType(2);
        gdc_PlayStreamSong(4);
    }
    D_0c1775e0 = 6;
    MotionBlurOn();
    D_0c1ec494 = 0;
    D_0c1ec05c = 0;
    D_0c1ebf60 = 0;
    D_0c1ebf58++;
    D_0c1ec054 = 17;
}

void AdvStateReplay(void)
{
    void (*f)(void);

    D_0c1ebf60++;
    if (replayChangeControl(D_0c1ebf2c == 0 ? 1 : 2) == 0) {
        f = exec_loop_Replay;
        f();
    }
    if (D_0c1ec494 == 0 && D_0c1ec05c >= 3000) {
        Start_Ranking();
        D_0c1ec494++;
    } else if (D_0c1ec494 == 1 && D_0c1ec05c >= 4190) {
        Voice_Request(D_0c0e40d0, 0, 127, 0);
        if (D_0c1ebf2c == 0) {
            gdc_FadeStopStreamSong(0, 1100);
        } else {
            gdc_FadeStopStreamSong(0, 900);
        }
        D_0c1ec494++;
    } else if (D_0c1ec494 == 2) {
        gdc_FadeManStreamSong();
    }
    if (D_0c1ec05c >= 4760) {
        D_0c1ebf58 = 8;
        if (D_0c2a2b14 > 0) D_0c2a2b14--;
        gdc_StopStreamSongAll();
    } else {
        Chk_DispCredit(0);
    }
}

void AdvStateReplay2Init(void)
{
    void (*f)(void);

    replayChangeControl(-1);
    f = Initialize_Replay;
    f();
    setReplayType(2);
    D_0c1775e0 = 6;
    MotionBlurOn();
    D_0c1ec494 = 0;
    D_0c1ec05c = 0;
    D_0c1ebf60 = 0;
    D_0c1ebf58++;
    D_0c1ec054 = 17;
}

void AdvStateReplay2(void)
{
    void (*f)(void);

    D_0c1ebf60++;
    if (replayChangeControl(2) == 0) {
        f = exec_loop_Replay;
        f();
    }
    if (D_0c1ec494 == 0 && D_0c1ec05c >= 2220) {
        Start_Ranking();
        D_0c1ec494++;
    } else if (D_0c1ec494 == 1 && D_0c1ec05c >= 3390) {
        Voice_Request(D_0c0e40d0, 0, 127, 0);
        gdc_FadeStopStreamSong(0, 1620);
        D_0c1ec494++;
    } else if (D_0c1ec494 == 2) {
        gdc_FadeManStreamSong();
    }
    if (D_0c1ec05c >= 3960) {
        D_0c1ebf58 = 8;
        if (D_0c2a2b14 > 0) D_0c2a2b14--;
        gdc_StopStreamSongAll();
    } else {
        Chk_DispCredit(0);
    }
}

void TitleWaitSet(int on)
{
    if (on == 0) {
        D_0c0e4100 = 0;
    } else {
        D_0c0e4100 = 900;
    }
    D_0c2a2b14 = 0;
}

typedef struct { char c[6]; } NAME;
extern NAME D_0c1ec498, D_0c08a49c;
extern char D_0c12fac8[];
void nlInitEvent(void);
void Voice_Clear(void);
void Init_Adv_Sprite(void);
void Start_Adv_Title_LOGO(int a, int b);
void gdc_FileLoadStop(void);
void gdc_FileLoadInit(void);

void init_Title2(void)
{
    D_0c1ebf60 = 0;
    D_0c1ec054 = 17;
    D_0c1ec498 = D_0c08a49c;
    D_0c1ebf58++;
    nlInitEvent();
    gdc_StopStreamSongAll();
    Voice_Clear();
    Init_Adv_Sprite();
    Start_Adv_Title_LOGO(1, 0);
    if (D_0c0e4100 > 0) {
        D_0c0e4100 = 900;
        Voice_Request(D_0c12fac8, 0, 127, 0);
    }
    gdc_FileLoadStop();
    gdc_FileLoadInit();
    if (D_0c1ebf2c == 0) setReplayType(1);
    else setReplayType(2);
}
