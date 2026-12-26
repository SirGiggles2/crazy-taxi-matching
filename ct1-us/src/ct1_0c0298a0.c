/* Partial, not a build unit yet: 0C0296FC-0C02A808, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Crazy Taxi 1 US 0C0296FC-0C02A808: the main loop, the system start, the controllers;
 * start up the drawing library: screen, matrices, textures, sprites, palettes
 * 13 of 15 functions have equal code. InitNaolib is here again because InitSys calls it with bsr: when all is exact, this file replaces ct1_0c0296fc.c. Open: ConvertSwitch (constants 16 and 32 in each other's register, 0.9f loaded two instructions late)
 * and InitSys (the pointer to D_0c1ebf3c is in r14, Sega's is in r12 and still alive at the end). They hold back the whole file through bsr.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int D_0c1bf7b8[], D_0c1bfbf8[], D_0c1e312c[], D_0c1eba64[];
typedef struct { int c00, print, c08, vga; } SYSINFO;
extern SYSINFO D_0c1ebf3c;
extern char D_0c08a218[], D_0c08a234[];
void nlSysMetricsInit(void);
void nlInitMatrix(void *buf, int n);
void nlSysUseLatency2V(void);
void nlSysSetDirectListTypeLatency2V(int type);
void nlSysSetTextureSize(int size);
void nlSysSetVertexBufferBaseAddress(int adr);
void nlCreateVertexBuffer(int a, int b, int c, int d);
void nlInitPrint(void);
void nlPrnIndentOn(void);
void setBorderColor(int color);
void nlSetFontSize(int w, int h);
void nlLocate(int x, int y);
void nlPrintf(char *s, ...);
void frameFlip(void);
void nlMatrixMode(int mode);
void nlUnitMatrix(void);
void nlPerspective(int ang, float aspect, float near_z, float far_z);
void nlInitCommonTexture(void *buf, int a, int b);
void nlInitSprite(void *buf, int a, int b);
void nlInitPalette(void *buf, int n);
void paletteSetMode(int mode);
void nlPaletteDirectMode(int on);
void nlObjPutInit(void);
void nlObjPutSetFadeColor(float r, float g, float b);
void InitRenderTexture1st(void);

void InitNaolib(void)
{
    nlSysMetricsInit();
    nlInitMatrix(D_0c1bf7b8, 16);
    nlSysUseLatency2V();
    nlSysSetDirectListTypeLatency2V(0);
    nlSysSetTextureSize(0x14a800);
    nlSysSetVertexBufferBaseAddress(0xcea0000);
    nlCreateVertexBuffer(0, 0x6000, 0x4c000, 0x6000);
    nlInitPrint();
    nlPrnIndentOn();
    setBorderColor(0);
    D_0c1ebf3c.print = 1;
    nlSetFontSize(16, 16);
    nlLocate(10, 12);
    if (D_0c1ebf3c.vga == 1) nlPrintf(D_0c08a218);
    else nlPrintf(D_0c08a234);
    frameFlip();
    frameFlip();
    nlSetFontSize(8, 8);
    nlMatrixMode(3);
    nlUnitMatrix();
    nlPerspective(0x1d28, 4.0f / 3.0f, 0.3f, 300.0f);
    nlMatrixMode(1);
    nlInitCommonTexture(D_0c1bfbf8, 2000, 3000);
    nlInitSprite(D_0c1e312c, 1000, 1500);
    nlInitPalette(D_0c1eba64, 64);
    paletteSetMode(2);
    nlPaletteDirectMode(1);
    nlObjPutInit();
    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
    InitRenderTexture1st();
}

typedef struct { int id, support, on, off, press, release; unsigned short r, l; short x1, y1, x2, y2; char *name; } PERIPHERAL;
typedef struct {
    int on, push, off, old;             /* buttons now, just pressed, just let go, before */
    short x, r, l, y;                   /* 10: 16 bit values */
    unsigned char sx, sr, sl;           /* 18: steering, gas, brake */
    char b0, b1, b2, b3;                /* 1B: gear and other buttons, one byte each */
    char trg0, trg1, trg2, trg3;
    char rel0, rel1, rel2, rel3;
    char oldb0, oldb1, oldb2, oldb3;
    char type;                          /* 2B: 0 pad, 1 racing wheel, 2 fishing rod or stick */
    unsigned char port;                      /* 2C */
    unsigned char x2, y2, oldx2, oldy2; /* 2D */
} PAD;                                  /* 52 bytes */
typedef struct { char c00[24]; unsigned char gas, brake, wheel; } PADSET;

extern PERIPHERAL *D_0c1ebeac[];
extern PAD D_0c1ebf6c[3];
extern PAD D_0c0e3c40;
extern PADSET D_0c176744;
extern float D_0c1ec008, D_0c1ec00c, D_0c1ec010;
extern float D_0c1ec014, D_0c1ec018, D_0c1ec01c;                    /* steering, gas, brake */
extern float D_0c1ec020, D_0c1ec024, D_0c1ec028, D_0c1ec02c, D_0c1ec030, D_0c1ec034;
extern float D_0c1ec038, D_0c1ec03c, D_0c1ec040, D_0c1ec044, D_0c1ec048, D_0c1ec04c;
extern char D_0c2881f6;
extern int D_0c1ebf28, D_0c1ebf30, D_0c1ebf50, D_0c1ebf54, D_0c1ebf5c, D_0c1ebf64;
extern unsigned int CourseMode, D_0c1ebf58, D_0c1ec058, D_0c1ec488;
extern int D_0c1ec050, D_0c1ec05c, D_0c1ec48c;
extern int D_0c29eec0, D_0c29eec8;
typedef struct { char c; } ONE;
extern ONE D_0c08a24e, D_0c08a24f;
extern int D_0c0896bc;
extern int D_0c1a7778[], D_0c1b3798[], D_0c140570[];
extern float D_0c1a7770;
extern char *D_0c177764, D_0c177768[];
extern char D_0c08a250[], D_0c08a25c[], D_0c08a268[], D_0c08a274[], D_0c08a280[], D_0c08a28c[], D_0c08a298[], D_0c08a2a4[];
extern char D_0c08a2b4[], D_0c08a2e0[], D_0c08a30c[], D_0c08a338[], D_0c08a364[], D_0c08a390[], D_0c08a3bc[], D_0c08a3e8[], D_0c08a414[];
extern void (*D_0c08a43c[])(void);

float nlCeil(float x);
float nlFloor(float x);
void nlSetCommonTextureOffset(int no);
void LoadGroupTexture(int no);
PERIPHERAL *pdGetPeripheral(int port);
int gdFsGetDrvStat(void);
int gdFsReqDrvStat(void);
void pdExecPeripheralServer(void);
int Voice_Execute(void);
void ADXT_ExecServer(void);
int buStat(int drive);
int pdVibSetStopTime(int port, char *unit, char *time, int num);
void ADXT_Finish(void);
void thunk_syCfgExit(void);
void vmuExit(void);
void syRtcFinish(void);
void pdExitPeripheral(void);
void discardVertexBuffer(void);
void syMallocFinish(void);
void syHwFinish(void);
void syBtExit(void);
void _builtin_set_imask(int);
void nlSetIntrStack(int a);
void syHwInit(void);
int syCblCheckCable(void);
void nlInitLibraryDC(int mode, int flags, int vsync);
void syHwInit2(void);
void nlInitInterruptDC(void);
void nlSetIntrFunction(int no, int (*f)(void));
void syRtcInit(void);
void fsInit(void);
void gdFsEntryErrFuncAll(void (*f)(void *, int), int a);
void pdInitPeripheral(int a, void *b, void *c);
void ADXT_Init(void);
void ADXF_Init(void);
void thunk_ADXT_EntryErrFunc(void (*f)(void), int a);
void nlInitHeapMemory(char *p, int size);
void nlInitEvent(void);
void Init_EEPROM(void);
void InitBookkeep(void);
void CfgInit(void);
void BupInit(void);
void gdc_FileLoad(char *to, char *name, int n);
int nlsndInit(int *prog, int mode);
int nlsndPackLoad(void *data, int bank);
void nlsndSeqRequest(int no);
int nlsndStreamInit(short mono, short stereo, short mode);
void gdc_StreamInit(void);
void Sound_Init(void);
void Voice_Init(void);
void PatchPolygon(void);
void sysCfgRead(void);
void gdc_SpriteSetInit(void);
void CourseTableSet(int no);
void game_init(void);
void SetLight(int a, int b);
void SetLightAmbience(float a);
void Init_Fog(void);
void InitMV(void);
void Init_Adv_Sprite(void);
void InitRenderTexture2nd(int a);
void InitProportionalText(int half);
void InitMenu(void);
void Init_LCD(void);
void nd_Init_Puru2(void);
void nlSetBackColor(int r, int g, int b);
void LoadBigOne(int *tex);
int CheckSoftReset(void);
void CheckDrive(void);
void PutVMSMessage(void);
void Exec_LCD(void);
void nd_Exec_Puru2(int port);
void gdc_FileLoadExec(void);
void Sound_Execute(void);
void gdc_Err(void);
int getSystemMetrics(void);
void paletteUpload(void);

void car_texload(void)
{
    nlSetCommonTextureOffset(1500);
    LoadGroupTexture(6);
}

void padInitAnalog(void)
{
    D_0c1ec020 = 0.0f;
    D_0c1ec024 = 255.0f;
    D_0c1ec028 = D_0c1ec024 - D_0c1ec020;
    if (D_0c1ec028 == 0.0f) D_0c1ec028 = 0.1f;
    D_0c1ec02c = 0.0f;
    D_0c1ec030 = 255.0f;
    D_0c1ec034 = D_0c1ec030 - D_0c1ec02c;
    if (D_0c1ec034 == 0.0f) D_0c1ec034 = 0.1f;
    D_0c1ec038 = 0.0f;
    D_0c1ec03c = 128.0f;
    D_0c1ec040 = 255.0f;
    D_0c1ec044 = D_0c1ec040 - D_0c1ec038;
    if (D_0c1ec044 == 0.0f) D_0c1ec044 = 0.1f;
    D_0c1ec04c = D_0c176744.wheel - D_0c176744.gas;
    if (D_0c1ec04c == 0.0f) D_0c1ec04c = 0.05f;
    D_0c1ec048 = D_0c176744.gas - D_0c176744.brake;
    if (D_0c1ec048 == 0.0f) D_0c1ec048 = 0.05f;
}

void padToAnalog(void)
{
    if (D_0c1ebf6c[0].sx >= D_0c1ec03c) {
        D_0c1ec014 = D_0c1ec008 = (D_0c1ebf6c[0].sx - D_0c1ec03c) / D_0c1ec04c;
    } else {
        D_0c1ec014 = D_0c1ec008 = -((D_0c1ec03c - D_0c1ebf6c[0].sx) / D_0c1ec048);
    }
    if (D_0c1ec014 < -1.0f) D_0c1ec014 = -1.0f;
    if (D_0c1ec014 > 1.0f) D_0c1ec014 = 1.0f;
    D_0c1ec018 = D_0c1ec00c = (D_0c1ebf6c[0].sr - D_0c1ec020) / D_0c1ec028;
    if (D_0c1ec018 < 0.0f) D_0c1ec018 = 0.0f;
    if (D_0c1ec018 > 1.0f) D_0c1ec018 = 1.0f;
    D_0c1ec01c = D_0c1ec010 = (D_0c1ebf6c[0].sl - D_0c1ec02c) / D_0c1ec034;
    if (D_0c1ec01c < 0.0f) D_0c1ec01c = 0.0f;
    if (D_0c1ec01c > 1.0f) D_0c1ec01c = 1.0f;
}

void padReadSlot(int no)
{
    switch (no) {
    case 0:
    default:
        D_0c1ebeac[0] = pdGetPeripheral(0);
        break;
    case 1:
        D_0c1ebeac[1] = pdGetPeripheral(18);
        break;
    case 2:
        D_0c1ebeac[2] = pdGetPeripheral(12);
        break;
    }
}

#define SMOOTH(d, to, rate) \
    t = to; \
    if ((float)(t - d) > 0.0f) d += (int)nlCeil((t - d) * rate); \
    else d += (int)nlFloor((t - d) * rate)
#define EDGE(i) \
    p->trg##i = ~p->oldb##i & p->b##i; \
    p->rel##i = ~p->b##i & p->oldb##i

void ConvertSwitch(int no)
{
    PERIPHERAL *per;
    PAD *p;
    int type, t;
    unsigned char v;

    p = &D_0c1ebf6c[no];
    per = D_0c1ebeac[no];
    if (per->name[0] == 'R') {
        type = 1;
        p->port = 2;
    } else if (per->name[10] == 'F') {
        type = 2;
        p->port = 5;
    } else {
        type = 0;
        p->port = 2;
    }
    p->type = type;
    p->x = (per->x1 + 128) << 8;
    p->r = per->r << 8;
    p->l = per->l << 8;
    p->y = (per->y1 + 128) << 8;
    p->old = p->on;
    p->on = per->on;
    p->push = per->press;
    p->off = per->release;
    if (type == 1) {
        p->sx = per->x1 + 128;
        p->sr = per->r;
        p->sl = per->l;
        p->oldb0 = p->b0;
        p->oldb1 = p->b1;
        p->oldb2 = p->b2;
        p->oldb3 = p->b3;
        if (D_0c2881f6 == 0) {
            if (per->on & 16) p->b0 = 1; else p->b0 = 0;
            if (per->on & 32) p->b1 = 1; else p->b1 = 0;
            if (per->on & 2) p->b2 = 1; else p->b2 = 0;
            if (per->on & 4) p->b3 = 1; else p->b3 = 0;
        } else {
            if (per->on & 4) p->b0 = 1; else p->b0 = 0;
            if (per->on & 2) p->b1 = 1; else p->b1 = 0;
            if (per->on & 32) p->b2 = 1; else p->b2 = 0;
            if (per->on & 16) p->b3 = 1; else p->b3 = 0;
        }
        EDGE(0);
        EDGE(1);
        EDGE(2);
        EDGE(3);
    } else if (type == 2) {
        v = per->x1 + 128;
        SMOOTH(p->sx, v, 0.35f);
        if (per->r > 63) p->sr = 255; else p->sr = per->r * 4;
        if (per->on & 2) p->sl = 255; else p->sl = 0;
        p->oldx2 = p->x2;
        p->oldy2 = p->y2;
        p->x2 = per->x2 + 128;
        p->y2 = per->y2 + 128;
        p->oldb0 = p->b0;
        if ((per->on & 4) || D_0c1ebf6c[0].y2 - D_0c1ebf6c[0].oldy2 > 48) p->b0 = 1; else p->b0 = 0;
        EDGE(0);
        p->oldb1 = p->b1;
        if (per->on & 0x400) p->b1 = 1; else p->b1 = 0;
        EDGE(1);
        p->oldb2 = p->b2;
        if (per->on & 0x200) p->b2 = 1; else p->b2 = 0;
        EDGE(2);
    } else {
        if (per->on & 0x40) v = 0;
        else if (per->on & 0x80) v = 255;
        else v = per->x1 + 128;
        SMOOTH(p->sx, v, 0.35f);
        p->oldb0 = p->b0;
        p->oldb1 = p->b1;
        if (D_0c2881f6 == 0) {
            if (per->on & 2) p->b0 = 1; else p->b0 = 0;
            if (per->on & 4) p->b1 = 1; else p->b1 = 0;
            p->sr = per->r;
            p->sl = per->l;
        } else {
            if (per->on & 0x10000) p->b0 = 1; else p->b0 = 0;
            if (per->on & 0x20000) p->b1 = 1; else p->b1 = 0;
            if (per->on & 4) v = 255; else v = 0;
            SMOOTH(p->sr, v, 0.9f);
            if (per->on & 2) v = 255; else v = 0;
            SMOOTH(p->sl, v, 0.9f);
        }
        EDGE(0);
        EDGE(1);
        p->oldb2 = p->b2;
        if (per->on & 0x400) p->b2 = 1; else p->b2 = 0;
        EDGE(2);
        p->oldb3 = p->b3;
        if (per->on & 0x200) p->b3 = 1; else p->b3 = 0;
        EDGE(3);
    }
}

void ConvertSwitch2(void)
{
    PAD *p = &D_0c1ebf6c[2];

    p->port = 2;
    p->type = 0;
    p->old = p->on;
    p->on = D_0c1ebeac[2]->on;
    p->push = D_0c1ebeac[2]->press;
    p->off = D_0c1ebeac[2]->release;
}

void getSwitch(void)
{
    padReadSlot(0);
    ConvertSwitch(0);
    padReadSlot(2);
    ConvertSwitch2();
    padToAnalog();
}

int TaxiBlankInterrupt(void)
{
    int s;

    s = gdFsGetDrvStat();
    if (s == 6 || s == 0) gdFsReqDrvStat();
    pdExecPeripheralServer();
    Voice_Execute();
    ADXT_ExecServer();
    D_0c1ec05c++;
    return 0;
}

void usr_gd_err_func(void *obj, int err)
{
    if (buStat(D_0c29eec0) != -1 && (err == -23 || err == -33)) {
        ONE unit, time;

        unit = D_0c08a24e;
        time = D_0c08a24f;
        pdVibSetStopTime(2, &unit.c, &time.c, 1);
        ADXT_Finish();
        thunk_syCfgExit();
        vmuExit();
        syRtcFinish();
        pdExitPeripheral();
        discardVertexBuffer();
        syMallocFinish();
        syHwFinish();
        _builtin_set_imask(15);
        syBtExit();
    }
}

void usr_adx_err_func(void)
{
    D_0c1ebf28++;
}

void InitSys(void)
{
    SYSINFO *sys = &D_0c1ebf3c;

    _builtin_set_imask(14);
    nlSetIntrStack(D_0c0896bc);
    syHwInit();
    switch (syCblCheckCable()) {
    case 0:
        sys->vga = 1;
        break;
    case 3:
        sys->vga = 0;
        break;
    case 2:
        sys->vga = 0;
        break;
    default:
        for (;;) { }
    }
    if (sys->vga == 1) nlInitLibraryDC(0, 128, 1);
    else nlInitLibraryDC(9, 128, 1);
    _builtin_set_imask(14);
    syHwInit2();
    nlInitInterruptDC();
    nlSetIntrFunction(1, TaxiBlankInterrupt);
    _builtin_set_imask(0);
    syRtcInit();
    fsInit();
    gdFsEntryErrFuncAll(usr_gd_err_func, 0);
    pdInitPeripheral(0, D_0c1a7778, D_0c1b3798);
    ADXT_Init();
    ADXF_Init();
    thunk_ADXT_EntryErrFunc(usr_adx_err_func, 0);
    D_0c1ebf28 = 0;
    InitNaolib();
    D_0c177764 = D_0c177768;
    nlInitHeapMemory(D_0c177764, 0x30000);
    nlInitEvent();
    Init_EEPROM();
    InitBookkeep();
    padInitAnalog();
    CfgInit();
    BupInit();
    D_0c1ebf58 = D_0c1ebf54 = 0;
    D_0c1ebf5c = 1;
    D_0c1ec488 = D_0c1ec050 = 0;
    gdc_FileLoad((char *)0xcb40000, D_0c08a250, 0);
    nlsndInit((int *)0xcb40000, 0);
    gdc_FileLoad((char *)0xcb40000, D_0c08a25c, 0);
    nlsndPackLoad((void *)0xcb40000, 0);
    gdc_FileLoad((char *)0xcb40000, D_0c08a268, 0);
    nlsndPackLoad((void *)0xcb40000, 1);
    gdc_FileLoad((char *)0xcb40000, D_0c08a274, 0);
    nlsndPackLoad((void *)0xcb40000, 3);
    nlsndSeqRequest(168);
    nlsndStreamInit(4, 1, 0);
    gdc_StreamInit();
    Sound_Init();
    Voice_Init();
    nlSetFontSize(16, 16);
    nlLocate(10, 12);
    nlPrintf(D_0c08a280);
    frameFlip();
    frameFlip();
    nlSetFontSize(8, 8);
    CourseMode = D_0c1ebf30 = 0;
    gdc_FileLoad((char *)0xc390000, D_0c08a28c, 0);
    gdc_FileLoad((char *)0xcb40000, D_0c08a298, 0);
    car_texload();
    PatchPolygon();
    sysCfgRead();
    gdc_SpriteSetInit();
    D_0c1ec48c = -1;
    CourseTableSet(CourseMode);
    game_init();
    D_0c1ec058 = D_0c1ebf50 = 1;
    D_0c1a7770 = 0.0f;
    SetLight(0x2200, 0x2900);
    SetLightAmbience(0.4f);
    Init_Fog();
    InitMV();
    Init_Adv_Sprite();
    InitRenderTexture2nd(0);
    InitProportionalText(0);
    InitMenu();
    nlSetFontSize(16, 16);
    nlLocate(10, 12);
    nlPrintf(D_0c08a2a4);
    frameFlip();
    frameFlip();
    nlSetFontSize(8, 8);
    Init_LCD();
    nd_Init_Puru2();
}

void NextGame(void)
{
    D_0c1ebf54 = 0;
    D_0c1ebf58 = 0;
}

void Warning(void)
{
    nlSetBackColor(0xff000000, 0xff000000, 0xff000000);
    nlSetFontSize(16, 16);
    nlLocate(1, 4);
    nlPrintf(D_0c08a2b4);
    nlPrintf(D_0c08a2e0);
    nlPrintf(D_0c08a30c);
    nlPrintf(D_0c08a338);
    nlPrintf(D_0c08a364);
    nlPrintf(D_0c08a390);
    nlPrintf(D_0c08a3bc);
    nlPrintf(D_0c08a3e8);
    nlPrintf(D_0c08a414);
    nlSetFontSize(8, 8);
    if (D_0c1ec050 > 60) {
        D_0c1ebf54 = 0;
        D_0c1ebf58 = 0;
    }
}

void MainLoop(void)
{
    void (*f)(void);

    D_0c1ebf64 = 0;
    InitSys();
    if (D_0c29eec8 == 0) D_0c1ebf64 = 0;
    else D_0c1ebf64 = 1;
    LoadBigOne(D_0c140570);
    D_0c1ebf6c[0] = D_0c0e3c40;
    D_0c1ebf6c[1] = D_0c0e3c40;
    D_0c1ebf6c[2] = D_0c0e3c40;
    while (1) {
        getSwitch();
        nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
        CheckSoftReset();
        CheckDrive();
        f = D_0c08a43c[D_0c1ebf54 & 7];
        if (f == 0) {
            D_0c1ebf54++;
            D_0c1ebf58 = 0;
        } else {
            f();
        }
        PutVMSMessage();
        Exec_LCD();
        nd_Exec_Puru2(D_0c1ebf6c[0].port);
        gdc_FileLoadExec();
        Sound_Execute();
        D_0c1ec050++;
        if (D_0c1ebf28 > 1) gdc_Err();
        getSystemMetrics();
        frameFlip();
        paletteUpload();
    }
}
