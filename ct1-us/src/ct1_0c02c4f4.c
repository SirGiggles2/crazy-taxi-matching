/* @unit 0C02C4F4-0C02C810 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02C4F4-0C02C810: get the game ready for a replay
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int i0[21], i54; } CAR;       /* only the start of it */
extern CAR D_0c176e4c[];
extern char *D_0c177764, D_0c177768[];                  /* heap */
extern int MiniGame_No, CourseMode, D_0c1ebf54, D_0c1ebf60, D_0c177208, D_0c2a2b10;
void ResetLight(void);
void LightEffect(int n);
void nlInitHeapMemory(char *p, int size);
void nlInitEvent(void);
void extRandomSeed(int seed);
void initPlayer(int a);
void initPlayerADV(int a);
void Init_Standard(void);
void init_GameSystem(int n);
void InitColliObj(int n);
void InitCollision(int course);
void PutCourse_Init(int course);
void nd_peopleInitialize(int n);
void init_CarMain(void);
void initCamera(int a);
void InitAdvCamera(void);
void init_KyakuMain(void);
void InitSetObject(void);
void InitHelicopter(void);
void Act_Init(void);
void Drv_StartAction(int a, int b, int c);
void Init_Fog(void);
void entryCarPut(int a);
void trafficControl(int a);
void GoiTool(int a);

void Initialize_Replay(void)
{
    int mode, no;

    ResetLight();
    LightEffect(0);
    D_0c177764 = D_0c177768;
    nlInitHeapMemory(D_0c177764, 0x30000);
    nlInitEvent();
    extRandomSeed(12345);          /* a replay needs the same luck again */
    if (D_0c1ebf54 == 0) initPlayerADV(0);
    else initPlayer(0);
    Init_Standard();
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
        break;
    }
    init_CarMain();
    initCamera(0);
    init_KyakuMain();
    InitSetObject();
    InitHelicopter();
    Act_Init();
    entryCarPut(0);
    trafficControl(0);
    if (D_0c2a2b10 == 1) Drv_StartAction(6, 0, 0);
    if (D_0c1ebf54 == 1 && D_0c2a2b10 == 0) (*D_0c176e4c).i54 = 1;
    if (D_0c1ebf54 == 0 || D_0c2a2b10 == 1) GoiTool(0);
    Init_Fog();
    D_0c1ebf60 = 0;
}

void Initialize_Replay_Part(void)
{
    int no;
    register int mode;

    ResetLight();
    LightEffect(0);
    D_0c177764 = D_0c177768;
    nlInitHeapMemory(D_0c177764, 0x30000);
    nlInitEvent();
    extRandomSeed(12345);
    Init_Standard();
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
        if (15 == no) {
            InitCollision(mode);
            PutCourse_Init(CourseMode);
        } else {
            InitCollision(no);
            PutCourse_Init(CourseMode);
        }
        break;
    }
    init_CarMain();
    InitAdvCamera();
    init_KyakuMain();
    InitSetObject();
    InitHelicopter();
    Act_Init();
    entryCarPut(0);
    trafficControl(0);
    Drv_StartAction(0, 0, 0);
    (*D_0c176e4c).i54 = 1;
    Init_Fog();
}
