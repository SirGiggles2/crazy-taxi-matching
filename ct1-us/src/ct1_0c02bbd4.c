/* @unit 0C02BBD4-0C02C4F4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02BBD4-0C02C4F4: load a course, and the states of the game (start, drive, game over, result, car select)
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int hold, push; } PAD;

extern int CourseMode;              /* course: 0 arcade, 1 original, 2 crazy box */
extern int D_0c1ebf30;              /* game mode; 2: crazy box */
extern int MiniGame_No;              /* crazy box game */
extern int D_0c1ebf54;              /* 0: a player drives; else the demo or a menu */
extern int D_0c1ebf58, D_0c1ebf60;  /* state of the game, frames in it */
extern int D_0c177208, D_0c17720c, D_0c1ec4a0;
extern char D_0c177768[], *D_0c177764;  /* heap */
extern char D_0c08a548[];
extern int D_0c2a4c98, D_0c2a2b10, D_0c2a2b14, D_0c2a5148;
extern float D_0c1775c4;
extern PAD D_0c1ebfa0[];
extern int D_0c0e4110;              /* score display on */
extern VEC D_0c08a484;
#define PACK ((char *)0x0C870000)

void nlSetBackColor(int a, int b, int c);
void gdc_CourseStartLoadReq(void);
void gdc_CourseLoadWait(void);
void nlsndPackFree(int n);
void gdc_FileLoad(char *to, char *name, int size);
void nlsndPackLoad(char *p, int n);
void ResetLight(void);
void LightEffect(int n);
void nlInitHeapMemory(char *heap, int size);
void nlInitEvent(void);
void extRandomSeed(int n);
void initPlayerADV(int n);
void initPlayer(int n);
void Init_nd_Sprite(void);
void init_GameSystem(int n);
void InitColliObj(int n);
void InitCollision(int n);
void PutCourse_Init(int n);
void nd_peopleInitialize(int n);
void init_CarMain(void);
void Init_DCmini(void);
void initCamera(int n);
void SetStartCamera(void);
void InitKyakuStopArea(void);
void init_KyakuMain(void);
void InitSetObject(void);
void InitLandmark(void);
void InitHelicopter(void);
void Act_Init(void);
void entryCarPut(int n);
void trafficControl(int n);
void GoiTool(int n);
void replayChangeControl(int n);
void SetLight(int a, int b);
void Init_Fog(void);
void cycleAdvCheck(void);
int Pause_ExecRenderTexture1st(void);
void Pause_ExecRenderTexture2nd(void);
void camUpdate(int n);
void Exec_Fog(void);
void ResetSpark(void);
void RinAqua_Execute(void);
void Exec_SeaFog(void);
int IsSeaFog(void);
void ShallWeHaveSomeRelaxation(float y);
void execMiniLight(void);
void execPlayer(int n);
void execPlayerADV(int n);
void exec_GameSystem(int n);
void gdc_ExecStreamSongDisk(void);
void exec_CarMain(void);
void exec_KyakuMain(void);
void ExecSetObject(void);
void ExecKyakuArea(void);
void ExecHelicopter(void);
void Act_Execute(void);
void crowdSpawn(void);
void execDCmini(void);
void nlExecuteEvent(void);
void ExecColliObj(void);
void PutCourse(void);
void hudDraw(void);
void Sound_Init(void);
void gdc_StopStreamVoiceAll(void);
void gdc_StopStreamSongDisk(void);
void gdc_StopStreamSongAll(void);
int GetMenuMode(int n);
void SetMenuClass(int n);
void CheckSecretFlag(void);
void callSaveData(int n);
void Init_GameOver(void);
void Put_GameOver2(void);
void callRecordEntry(void);
void Init_Result(int n);
void Exec_Result(void);
void gdc_FileLoadStop(void);
void gdc_FileLoadInit(void);
void Init_Adv_Global_Parm(void);
void nd_CarSelInit(void);
void gdc_PlayStreamSong(int n);
void nd_CarSelExec(int *player);
void gdc_FadeManStreamSong(void);
void nlLookAtUp(VEC *from, VEC *at, VEC *up);
#define REPLAY_DATA ((char *)0x0C30C000)
void Voice_Clear(void);
void gdc_SpriteSetMBox(void);
void gdc_SpriteSetGame(void);
void Init_Adv_Sprite(void);
void pfSetFont(int n);
void pfColor(int a, int b, int c, int d);
void pfSize(float x, float y);
float pfLength(char *s);
void pfLocate(float x, float y);
void pfPuts(char *s);
void frameFlip(void);
void loadCity(int no, int n);
void CourseTableSet(int no);
void gdc_CarSoundLoad(void);
extern int D_0c0e4108;              /* loaded course */
extern char D_0c08a4f8[], D_0c08a504[], D_0c08a514[], D_0c08a524[], D_0c08a534[];
extern char D_0c1ec07c;
void nlRandomSeed(int n);

void req_load(void)
{
    D_0c177764 = D_0c177768;
    nlInitHeapMemory(D_0c177764, 0x30000);
    nlInitEvent();
    gdc_StopStreamSongAll();
    Voice_Clear();
    if (D_0c1ebf54 != 0) {
        switch (CourseMode) {
        case 2:
            gdc_SpriteSetMBox();
            break;
        default:
            gdc_SpriteSetGame();
        }
    }
    Init_Adv_Sprite();
    if (D_0c0e4108 != CourseMode) {
        D_0c0e4108 = CourseMode;
        if (D_0c1ebf54 != 0) {
            pfSetFont(0);
            pfColor(-1, -1, -1, -1);
            pfSize(1.0f, 1.0f);
            pfLocate(-(pfLength(D_0c08a4f8) * 0.5f) + 320.0f, 240.0f);
            pfPuts(D_0c08a4f8);
            frameFlip();
            frameFlip();
        }
        loadCity(CourseMode, 0);
        CourseTableSet(CourseMode);
    } else if (CourseMode == 2) {
        gdc_CarSoundLoad();
    }
    if (D_0c1ebf54 == 0) {
        if (CourseMode == 0) {
            gdc_FileLoad(REPLAY_DATA, D_0c08a504, 0x1C000);
        } else {
            gdc_FileLoad(REPLAY_DATA, D_0c08a514, 0x1C000);
        }
    } else {
        if (CourseMode == 0) {
            gdc_FileLoad(REPLAY_DATA, D_0c08a524, 0x1C000);
        } else {
            gdc_FileLoad(REPLAY_DATA, D_0c08a534, 0x1C000);
        }
    }
}

void game_init(void)
{
    D_0c1ec07c = 1;
    D_0c177208 = 0;
    D_0c17720c = 0;
    nlRandomSeed(12345);
    D_0c2a2b10 = 0;
}

void gameState0(void)
{
    int mode, no;

    nlSetBackColor(0xff000000, 0xff000000, 0xff000000);
    if (D_0c1ebf30 == 2) gdc_CourseStartLoadReq();
    gdc_CourseLoadWait();
    if (D_0c1ebf30 != 2 && D_0c177208 < 4) {
        nlsndPackFree(5);
        gdc_FileLoad(PACK, D_0c08a548, 0);
        nlsndPackLoad(PACK, 5);
    }
    ResetLight();
    LightEffect(0);
    D_0c177764 = D_0c177768;
    nlInitHeapMemory(D_0c177764, 0x30000);
    nlInitEvent();
    extRandomSeed(12345);
    if (D_0c1ebf54 == 0) initPlayerADV(0);
    else initPlayer(0);
    Init_nd_Sprite();
    init_GameSystem(0);
    InitColliObj(D_0c177208);
    switch (mode = CourseMode) {
    case 0:
    default:
        InitCollision(mode);
        PutCourse_Init(CourseMode);
        nd_peopleInitialize(70);
        break;
    case 1:
        InitCollision(mode);
        PutCourse_Init(CourseMode);
        nd_peopleInitialize(50);
        break;
    case 2:
        no = MiniGame_No;
        if (no == 15) {
            InitCollision(mode);
            PutCourse_Init(CourseMode);
        } else {
            InitCollision(no);
            PutCourse_Init(CourseMode);
        }
        D_0c2a4c98 = 0;
        break;
    }
    init_CarMain();
    if (D_0c1ebf30 == 2) Init_DCmini();
    initCamera(0);
    if (D_0c1ebf30 != 2) SetStartCamera();
    InitKyakuStopArea();
    if ((CourseMode == 2 && MiniGame_No != 2 && MiniGame_No != 3 && MiniGame_No != 1 && MiniGame_No != 0) || CourseMode != 2) init_KyakuMain();
    InitSetObject();
    InitLandmark();
    InitHelicopter();
    Act_Init();
    entryCarPut(0);
    trafficControl(0);
    GoiTool(0);
    replayChangeControl(-2);
    D_0c2a2b10 = 0;
    if (CourseMode == 2 && MiniGame_No == 1) SetLight(0x2200, 0x6100);
    else SetLight(0x2200, 0x2900);
    Init_Fog();
    if (D_0c1ebf30 <= 1) cycleAdvCheck();
    else D_0c2a2b14 = 0;
    D_0c1ebf58++;
    D_0c1ebf60 = 0;
}

void gameStateDrive(void)
{
    if (Pause_ExecRenderTexture1st() == 1) return;
    camUpdate(0);
    Exec_Fog();
    switch (CourseMode) {
    case 0:
        if (D_0c1775c4 < -1237.0f) {
            LightEffect(1);
            ResetSpark();
            RinAqua_Execute();
        } else {
            LightEffect(0);
        }
        break;
    case 1:
        Exec_SeaFog();
        if (IsSeaFog()) ShallWeHaveSomeRelaxation(-30.0f);
        break;
    case 2:
        execMiniLight();
    }
    if (D_0c1ebf54 == 0) execPlayer(0);
    else execPlayerADV(0);
    exec_GameSystem(0);
    gdc_ExecStreamSongDisk();
    exec_CarMain();
    if (CourseMode != 2 || (CourseMode == 2 && MiniGame_No != 1 && MiniGame_No != 2 && MiniGame_No != 3 && MiniGame_No != 0)) exec_KyakuMain();
    ExecSetObject();
    if (CourseMode != 2 || (CourseMode == 2 && MiniGame_No != 0)) ExecKyakuArea();
    if (CourseMode == 0) ExecHelicopter();
    Act_Execute();
    entryCarPut(1);
    trafficControl(1);
    if (CourseMode != 2) crowdSpawn();
    if (D_0c1ebf30 == 2) execDCmini();
    nlExecuteEvent();
    ExecColliObj();
    PutCourse();
    GoiTool(1);
    if (D_0c1ebfa0[0].push & 0x400) D_0c0e4110 = (D_0c0e4110 + 1) % 2;
    if (D_0c0e4110) hudDraw();
    Pause_ExecRenderTexture2nd();
}

void gameState2(void)
{
    nlInitEvent();
    Sound_Init();
    gdc_StopStreamVoiceAll();
    gdc_StopStreamSongDisk();
    if (GetMenuMode(0) == 2) {
        D_0c1ebf54 = 3;
        D_0c1ebf58 = 0;
        SetMenuClass(1);
        CheckSecretFlag();
        callSaveData(1);
        return;
    }
    {
        D_0c1ebf58++;
        D_0c1ebf60 = 0;
        D_0c2a2b10 = 0;
        Init_GameOver();
    }
}

void gameState3(void)
{
    D_0c1ebf60++;
    Put_GameOver2();
    if (D_0c1ebf60 > 120) {
        D_0c1ebf54 = 3;
        D_0c1ebf58 = 0;
        SetMenuClass(0);
        callRecordEntry();
    }
}

void gameState8(void)
{
    D_0c1ebf58++;
    D_0c1ebf60 = 0;
    nlInitEvent();
    Sound_Init();
    gdc_StopStreamSongAll();
    Init_Result(D_0c177208);
    gdc_FileLoadStop();
    gdc_FileLoadInit();
}

void gameState9(void)
{
    D_0c1ebf60++;
    Exec_Result();
    nlExecuteEvent();
    gdc_CourseStartLoadReq();
}

void gameState10(void)
{
    D_0c1ebf58++;
    D_0c1ebf60 = 0;
    nlInitEvent();
    Sound_Init();
    gdc_StopStreamSongAll();
}

void gameState11(void)
{
    D_0c1ebf60++;
    D_0c1ebf58 = 2;
    nlExecuteEvent();
}

void gameState4(void)
{
    Init_Adv_Global_Parm();
    nd_CarSelInit();
    gdc_PlayStreamSong(2);
    D_0c1ebf58++;
    D_0c1ebf60 = 0;
    nlInitEvent();
    D_0c1ebf60 = 0;
    D_0c177208 = 0;
    D_0c17720c = 0;
    D_0c1ec4a0 = 0;
}

void gameState5(void)
{
    VEC up, from, at;

    D_0c1ebf60++;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    at = from = D_0c08a484;
    at.z = 10.0f;
    nlLookAtUp(&from, &at, &up);
    nd_CarSelExec(&D_0c177208);
    if (D_0c2a5148 == 4) {
        D_0c1ebf58 = 0;
        gdc_StopStreamSongAll();
    }
    gdc_FadeManStreamSong();
    gdc_CourseStartLoadReq();
}
