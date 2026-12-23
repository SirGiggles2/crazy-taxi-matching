/* @unit 0C03A938-0C03AE80 -macsave=1 -extra=a=400 -round=zero +r01 +abs=_nlSprPut=0C07D018,_D_0c29f7a4=0C29F7A4,_D_0c29f6ec=0C29F6EC */
/* Crazy Taxi 1 US 0C03A938-0C03AE80: menus: fade the screen, open a menu window, run it, read the control pad
 * First draft of the last three from consolesplayingconsoles/crazy-taxi-decomp (European release). */
typedef struct { char pad[44]; float opacity; } Screen;
extern Screen D_0c29f6ec;
extern float D_0c29f7a4;
void nlObjPutSetFadeColor(float, float, float);
void nlSprPut(Screen *);
void ResetFadeColor(void);
#define FADE_STEP 0.05f

void ExecScreen(void)
{
    if (_builtin_fabsf(D_0c29f7a4 - D_0c29f6ec.opacity) < FADE_STEP) {
        D_0c29f6ec.opacity = D_0c29f7a4;
    } else {
        D_0c29f6ec.opacity += FADE_STEP *
            ((D_0c29f7a4 - D_0c29f6ec.opacity) > 0.0f ? 1 : (D_0c29f7a4 - D_0c29f6ec.opacity) < 0.0f ? -1 : 0);
    }
    if (D_0c29f6ec.opacity != 0.0f) {
        nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
        nlSprPut(&D_0c29f6ec);
        ResetFadeColor();
    }
}

void NextWindow(int window)
{
    *(int *)0x0C29EF20 = window;
}

/* An entry of a menu. Entry 0 is the menu itself: its handler and the number of entries. */
typedef struct MENU { struct MENU *next; void (*exec)(int, int); } MENU;
typedef struct { int page, cur[4], flag; MENU *menu; } WINDOW;                  /* 28 bytes */
typedef struct { int trg, rep, wait; } PAD;
typedef struct { short x, y; } STICK;
typedef struct { int on, trg, i8, ic; unsigned short x[4]; } PER;
extern WINDOW D_0c29eefc;
extern MENU *D_0c29ef18;             /* the menu this window starts from */
extern int D_0c29ef1c;
extern int D_0c29eeb8;
extern float D_0c29f794;
extern PAD D_0c29eed4;               /* buttons: new, repeated, wait before the repeat */
extern STICK D_0c29f7a8;             /* the stick at the last call */
extern PER D_0c1ebf6c[];
extern MENU D_0c09d358[], D_0c09d340[], D_0c09d1f0[], D_0c09d2e8[], D_0c09d2c0[], D_0c09d2b0[], D_0c09d258[],
    D_0c09d270[], D_0c09d1f8[], D_0c09d208[], D_0c09d218[], D_0c09d228[], D_0c09d238[], D_0c09d248[], D_0c09d320[], D_0c09d330[];

void SetWindow(int no)
{
    WINDOW *w = &D_0c29eefc;
    int i;

    switch (no) {
    case 0:
    default: D_0c29ef18 = 0; break;
    case 1: D_0c29ef18 = D_0c09d358; D_0c29eeb8 = 1; break;
    case 2: D_0c29ef18 = D_0c09d340; D_0c29eeb8 = 1; break;
    case 3: D_0c29ef18 = D_0c09d1f0; break;
    case 10: D_0c29ef18 = D_0c09d2e8; break;
    case 11: D_0c29ef18 = D_0c09d2c0; break;
    case 13: D_0c29ef18 = D_0c09d2b0; break;
    case 14: D_0c29ef18 = D_0c09d258; break;
    case 12: D_0c29ef18 = D_0c09d270; break;
    case 4: D_0c29ef18 = D_0c09d1f8; break;
    case 5: D_0c29ef18 = D_0c09d208; break;
    case 6: D_0c29ef18 = D_0c09d218; break;
    case 7: D_0c29ef18 = D_0c09d228; break;
    case 8: D_0c29ef18 = D_0c09d238; break;
    case 9: D_0c29ef18 = D_0c09d248; break;
    case 15: D_0c29ef18 = D_0c09d320; break;
    case 16: D_0c29ef18 = D_0c09d330; break;
    }
    if (no == 0) {
        w->flag = 0;
        D_0c29eeb8 = 0;
        D_0c29ef1c = 0;
    } else {
        w->flag &= ~15;
        w->flag |= 2;
        D_0c29ef1c = 1;
    }
    w->page = 0;
    for (i = 0; i < 4; i++) w->cur[i] = 0;
    NextWindow(0);
}

void ExecWindow(void)
{
    WINDOW *w = &D_0c29eefc;
    int i;
    void (*g)(void);
    void (*f)(int, int);

    if (D_0c29ef18) {
        D_0c29f794 = 0.2f;
        w->menu = D_0c29ef18;
        for (i = 0; i < w->page; i++) w->menu = w->menu[w->cur[i] + 1].next;
        for (i = 0; i < (int)w->menu->exec; i++) {
            f = w->menu[i + 1].exec;
            if (f) {
                if (i != w->cur[w->page]) f(0, i);
                else f(1, i);
            }
        }
        g = (void (*)(void))w->menu->next;
        if (g) g();
    }
}

/* The game's own button bits from the pad's. */
#define BUTTONS(b) ((((b) & 8) != 0) | ((((b) & 16) != 0) << 3) | ((((b) & 32) != 0) << 4) | ((((b) & 64) != 0) << 5) \
    | ((((b) & 128) != 0) << 6) | ((((b) & 0x400) != 0) << 7) | ((((b) & 0x200) != 0) << 8) | ((((b) & 0x20000) != 0) << 9) \
    | ((((b) & 0x10000) != 0) << 10) | ((((b) & 2) != 0) << 2) | ((((b) & 4) != 0) << 1))

void menuReadPad(int on)
{
    short now[2];
    int rep, port;

    if (on == 0) {
        D_0c29eed4.trg = 0;
        D_0c29eed4.rep = 0;
        D_0c29eed4.wait = 0;
        D_0c29f7a8.x = D_0c29f7a8.y = 0;
        return;
    }
    port = 0;
    switch (port) {
    case 0:
        D_0c29eed4.trg = BUTTONS(D_0c1ebf6c[port].trg);
        rep = D_0c29eed4.rep;
        D_0c29eed4.rep = BUTTONS(D_0c1ebf6c[port].on);
        now[0] = (D_0c1ebf6c[port].x[0] >> 8) - 128;
        now[1] = (D_0c1ebf6c[port].x[3] >> 8) - 128;
        if (D_0c29f7a8.x > -100 && D_0c29f7a8.x < 100) {
            if (now[0] < -100) D_0c29eed4.trg |= 32;
            else if (now[0] > 100) D_0c29eed4.trg |= 64;
        }
        if (D_0c29f7a8.y > -100 && D_0c29f7a8.y < 100) {
            if (now[1] < -100) D_0c29eed4.trg |= 8;
            else if (now[1] > 100) D_0c29eed4.trg |= 16;
        }
        D_0c29f7a8.x = now[0];
        D_0c29f7a8.y = now[1];
        if (now[0] < -100) D_0c29eed4.rep |= 32;
        else if (now[0] > 100) D_0c29eed4.rep |= 64;
        if (now[1] < -100) D_0c29eed4.rep |= 8;
        else if (now[1] > 100) D_0c29eed4.rep |= 16;
    }
    if (D_0c29eed4.trg == 0 && D_0c29eed4.rep != 0 && D_0c29eed4.rep == rep) {
        if (D_0c29eed4.wait == 0) D_0c29eed4.wait = 6;
        else D_0c29eed4.wait--;
    } else {
        D_0c29eed4.wait = 20;
    }
}
