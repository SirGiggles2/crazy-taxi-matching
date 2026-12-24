/* @unit 0C03FA58-0C03FD18 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C03FA58-0C03FD18: menu mode set-up, drawing the menu tree, pause and try again */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct MENUNODE {               /* row 0: drawing function and number of items; then one row for each item */
    struct MENUNODE *next;
    void (*func)(int on, int no);
} MENUNODE;
typedef struct { int depth, pos[4], state; MENUNODE *node; } CURSOR;

extern CURSOR D_0c29eee0[2];
extern int D_0c1ebf54;
extern int D_0c1ebf58;
extern int D_0c1ec054;
extern char D_0c177768[];                /* heap */
extern char *D_0c177764;
extern int D_0c29eeb8;                /* pause: now, one frame ago */
extern void *D_0c29ef18;                /* open window */
extern int D_0c29ef1c;
extern int D_0c29ef30;                /* mode and step to go back to */
extern int D_0c29ef34;                /* mode and step to go back to */
extern SPR D_0c29f75c;
extern float D_0c29f794;
extern int D_0c29f798;
extern int D_0c29f79c;
extern int D_0c0ee320;
extern int D_0c0ee324;
extern int D_0c0ee328[];
extern int D_0c09d358[];
extern MENUNODE D_0c09d560[];

void nlInitHeapMemory(char *p, int size);
void nlInitEvent(void);
void nlSetBackColor(int r, int g, int b);
void Voice_Clear(void);
void Voice_Request(int *voice, int ch, int vol, int pan);
void Sound_Init(void);
void gdc_StopStreamVoiceAll(void);
void gdc_StopStreamSongAll(void);
void gdc_PlayStreamSong(int no);
void gdc_VolStreamSong(int vol);
void gdc_SpriteSetMenu(void);
void adxStartAfs2(int ch, int no);
void Init_Adv_Sprite(void);
void Init_Window_Sprite(int no);
void LightEffect(int on);
void SetWindow(int no);
void menuReadPad(int port);
void menuSpriteAttrInit(SPR *s);

void AnnounceSecretFlag(int on);

void menuModeInit(void)
{
    int n;

    D_0c177764 = D_0c177768;
    nlInitHeapMemory(D_0c177764, 0x30000);
    nlInitEvent();
    Voice_Clear();
    gdc_StopStreamVoiceAll();
    gdc_StopStreamSongAll();
    Sound_Init();
    gdc_SpriteSetMenu();
    Init_Adv_Sprite();
    Init_Window_Sprite(4);
    D_0c1ec054 = 17;
    nlSetBackColor(0xffffc500, 0xffffc500, 0xffffc500);
    LightEffect(0);
    D_0c29eee0[0].state = 2;
    D_0c29f798 = D_0c29f79c = 640;
    D_0c0ee320 = 0;
    D_0c0ee324 = 0;
    if (D_0c29ef18 == D_0c09d358) SetWindow(0);
    menuReadPad(0);
    menuSpriteAttrInit(&D_0c29f75c);
    if (D_0c29eeb8 == 0 && (D_0c29ef30 != 0 || D_0c29ef34 != 0)) {
        gdc_PlayStreamSong(0);
        gdc_VolStreamSong(127);
    }
    if (D_0c29ef30 == 0) {
        n = D_0c29ef34;
        if (n == 7 || n == 9) adxStartAfs2(0, 672);
    }
    if (D_0c29ef1c == 0) AnnounceSecretFlag(1);
    D_0c1ebf58++;
}

void menuDrawTree(void)
{
    CURSOR *p = &D_0c29eee0[0];
    int i;
    void (*func)(int, int);
    void (*all)(void);

    D_0c29f794 = 1.0f;
    p->node = D_0c09d560;
    for (i = 0; i < p->depth; i++)
        p->node = p->node[p->pos[i] + 1].next;
    for (i = 0; i < (int)p->node->func; i++) {
        func = p->node[i + 1].func;
        if (func != 0) {
            if (i != p->pos[p->depth]) func(0, i);
            else func(1, i);
        }
    }
    all = (void (*)(void))p->node->next;
    if (all != 0) all();
}

void callPause(void)
{
    D_0c29ef30 = D_0c1ebf54;
    D_0c29ef34 = D_0c1ebf58;
    Voice_Clear();
    gdc_StopStreamVoiceAll();
    Sound_Init();
    SetWindow(1);
}

void callTryAgain(void)
{
    D_0c29ef30 = D_0c1ebf54;
    D_0c29ef34 = D_0c1ebf58;
    Voice_Clear();
    gdc_StopStreamVoiceAll();
    gdc_StopStreamSongAll();
    Sound_Init();
    SetWindow(2);
    D_0c0ee328[0] = 629;
    Voice_Request(D_0c0ee328, 0, 127, 0);
}
