/* @unit 0C03A490-0C03E148 -macsave=1 -extra=a=400 -round=zero +r01 +brafpool=SetWindow +tail=menuFileRest +asmfunc=menuPutSprites,PutStringFixPfont,menuCursor,menuPutHelpBar,PutVM_Message,putLevelCTFontAssist,putMenuValue,putRecordUnit,putRecordFrame,PutRecords,PutWindow,menuItemName,menuItemDifficulty,menuItemVolume,menuItemAudio,menuItemVibration,menuItemController,menuItemRecords,windowRetry,windowGoMenu,windowSaveData,windowCardMissing */
/* Crazy Taxi 1 US 0C03A490-0C03E148: menus and windows: sprites, text, help bar, options, player records, saving and loading
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release).
 * Sega's file goes on to about 0C0401F0. The compiler sees the rest of it only as empty stand-ins behind menuFileRest (+tail).
 * The functions in +asmfunc keep their original instructions. Those with C here still differ in a few registers. */

typedef struct { unsigned short no; unsigned char look, num; short x, y; } SPRITE;               /* 8 bytes; no 0 ends a list */
typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { float w, h, u0, v0, u1, v1; int color; } LOOK;
typedef struct { short w, h, i4, i6, i8, ia, ic, ie; } TEXINFO;
typedef struct { int first; TEXINFO *tex; } TEXSET;
/* An entry of a menu. Entry 0 is the menu itself: its handler and the number of entries. */
typedef struct MENU { struct MENU *next; void (*exec)(int, int); } MENU;
typedef struct { int page, cur[4], flag; MENU *menu; } WINDOW;                  /* 28 bytes */
typedef struct { int trg, rep, wait; } PAD;
typedef struct { short x, y; } STICK;
typedef struct { int on, trg, i8, ic; unsigned short x[4]; } PER;
typedef struct { float x, y, size; char text[32]; } LABEL;
typedef struct { int no; short x, y; int len; } MSG;
typedef struct { int name, boxes; char c08[1920]; } PLAYER;
typedef struct { unsigned char c00, c01, c02, c03, c04, c05, c06, c07, c08[6]; unsigned char num; char c0f; PLAYER player[4]; } SAVE;

extern WINDOW D_0c29eee0[2];
extern PAD D_0c29eed4;
extern int D_0c29eed8, D_0c29eedc;   /* rep and wait of the same struct */
extern WINDOW D_0c29eefc;            /* D_0c29eee0[1] */
extern MENU *D_0c29ef18;             /* the menu this window starts from */
extern STICK D_0c29f7a8;             /* the stick at the last call */
extern PER D_0c1ebf6c[];
extern SPR D_0c29f6ec;               /* the dark screen behind the menus */
extern float D_0c29f7a4;
extern MENU D_0c09d358[], D_0c09d340[], D_0c09d1f0[], D_0c09d2e8[], D_0c09d2c0[], D_0c09d2b0[], D_0c09d258[],
    D_0c09d270[], D_0c09d1f8[], D_0c09d208[], D_0c09d218[], D_0c09d228[], D_0c09d238[], D_0c09d248[], D_0c09d320[], D_0c09d330[];
extern int D_0c0ee328[];
extern char D_0c29ef50[], D_0c29ef54[], D_0c0a0eec[];
extern LABEL D_0c09d624[], D_0c09d5a0[];
extern SPRITE D_0c0a0bf8[];
extern int D_0c29ef1c, D_0c29ef20, D_0c29ef24, D_0c29ef28, D_0c29ef2c, D_0c29ef30, D_0c29ef34, D_0c29ef38, D_0c29ef44, D_0c29ef48, D_0c29ef4c;
extern char D_0c29ef40[32][1];
extern int D_0c0ee320, D_0c0ee324, D_0c0ee590;
extern int D_0c29f798, D_0c29f79c, D_0c29f7ac, D_0c29f6e8;
extern float D_0c29f794;
extern SPR D_0c29f75c;
extern int D_0c1ebf54, D_0c1ebf58, D_0c1ebf30, D_0c1ebf34, D_0c1ebf2c, D_0c1ec050, D_0c177208;
extern SPRITE D_0c09fa90[], D_0c09fb00[], D_0c09fd00[], D_0c09fc70[], D_0c09fc80[], *D_0c0ee410[], *D_0c0ee430[][2][2];
extern MSG D_0c0a0650[40][2];
extern int D_0c29eec8, D_0c29eec0, D_0c29eecc, D_0c29eeb8;
extern SAVE D_0c2881f0;
extern PLAYER D_0c288200[4];
extern unsigned char D_0c2881f1, D_0c2881f2, D_0c2881f3, D_0c2881fe;
extern LABEL D_0c09d910[8], D_0c09d860[], D_0c09ddb4[], D_0c09e85c[], D_0c09e90c[], D_0c09ea6c[], D_0c09d72c[][2];
extern char D_0c0a0e9c[], D_0c0a0eac[], D_0c0a0eb4[], D_0c0a0ec4[], D_0c0a0ecc[], D_0c0a0edc[];
extern char D_0c09ee08[][32];

extern LOOK D_0c09f908[12];
extern TEXSET D_0c0ee3a8[13];
extern SPRITE D_0c09fba8[], D_0c0a09f8[], D_0c0a0a18[], D_0c0a0a38[], D_0c0a0a58[], D_0c0a0a78[], D_0c0a0a98[], D_0c0a0ab8[], D_0c0a0ad8[],
    D_0c0a0af8[], D_0c0a0b18[], D_0c0a0b38[], D_0c0a0b58[];

void nlSpritePut(SPR *a);
void nlObjPutSetFadeColor(float r, float g, float b);
void ResetFadeColor(void);
void pfSetFilterMode(int m);
void pfSetZ(float z);
void pfSetFont(int n);
void pfSize(float w, float h);
void pfColor(int a, int b, int c, int d);
float pfLength(char *s);
void pfLocate(float x, float y);
void pfPuts(char *s);
void nlsndSeqRequest(int no);
void menuGoBack(void);
void menuPutSprites(SPRITE *s, SPR *a, int x, int y);
void putString(int color, float x, float y, float size, char *text);
void PutStringFixPfont(int color, float x, float y, float size, float w, void *text);
int GetNowLanguage();
int Put_Window_SpriteXtoY(int x, int y, int w, int h, float z, float sx, float sy, float scale, int n);
void putMenuValue(int color, LABEL *l, int num, int cur);
void PutRecords(int color, float x, float y, int course, int kind, int cur, int num, int n);
void callNameEntry(void);
int CheckBoxFlag(int n);
void SetWindow(int n);
void SetScreen(int n);
void NextWindow(int n);
int buIsExistFile(int drive, char *name);
void callSaveData(int n);
void callWarnning(int n);
void Start_LoadSave(int n, int m);
void End_LoadSave(int m);
int LoadBackupData(int drive);
int SaveBackupData(int drive);
void SetTotalRecords(void);
void windowClose(void);
void windowReturn(void);
void putLevelCTFontAssist(int color, LABEL *l, int num, int cur, int off);
int windowOpenStep(int n);
int windowEnterStep(int n);
int D_0c0401f0(void);
void menuCursor(int a, int num, int off);
void Voice_Request(int *voice, int ch, int vol, int pan);
void memmove(void *to, void *from, int size);
void callNameDelete(void);

#define FADE_STEP 0.05f

/* The game's own button bits from the pad's. */
#define BUTTONS(b) ((((b) & 8) != 0) | ((((b) & 16) != 0) << 3) | ((((b) & 32) != 0) << 4) | ((((b) & 64) != 0) << 5) \
    | ((((b) & 128) != 0) << 6) | ((((b) & 0x400) != 0) << 7) | ((((b) & 0x200) != 0) << 8) | ((((b) & 0x20000) != 0) << 9) \
    | ((((b) & 0x10000) != 0) << 10) | ((((b) & 2) != 0) << 2) | ((((b) & 4) != 0) << 1))

/* Stand-ins. A function that is written as W4 W1 ... is not decompiled: the build puts the original's instructions there (+asmfunc).
 * W1 is one instruction, so that the compiler sees each function at its real distance and picks bsr or jsr as Sega's did. */
#define W1 _builtin_sleep();
#define W4 W1 W1 W1 W1
#define W16 W4 W4 W4 W4
#define W64 W16 W16 W16 W16
#define W256 W64 W64 W64 W64
#define W1024 W256 W256 W256 W256

void menuSpriteAttrInit(SPR *a)
{
    a->x = 0.0f;
    a->y = 0.0f;
    a->z = 1.0f;
    a->w = 1.0f;
    a->h = 1.0f;
    a->u0 = 0.0f;
    a->v0 = 0.0f;
    a->u1 = 1.0f;
    a->v1 = 1.0f;
    a->turn = 0;
    a->attr = 0x300a;
    a->alpha = 1.0f;
    a->fade = -1;
}

void menuPutSprites(SPRITE *s, SPR *a, int x, int y)
{
    LOOK *t;
    TEXSET *q;
    TEXINFO *e;
    int n, i;

    a->z = D_0c29f794;
    for (; s->no; s++) {
        a->tex = s->no;
        t = &D_0c09f908[s->look];
        a->w = t->w;
        a->h = t->h;
        a->u0 = t->u0;
        a->v0 = t->v0;
        a->u1 = t->u1;
        a->v1 = t->v1;
        n = s->num;
        a->x = s->x + x;
        a->y = s->y + y;
        switch (t->color) {
        case 0: break;
        case 1: nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f); break;
        case 2: nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f); break;
        case 3: nlObjPutSetFadeColor(0.5f, 0.5f, 0.5f); break;
        case 4: nlObjPutSetFadeColor(1.0f, 0.77f, 0.0f); break;
        case 5: nlObjPutSetFadeColor(0.1f, 0.4f, 1.0f);
        }
        while (n--) {
            nlSpritePut(a);
            for (i = 12; i >= 0; i--) {
                if (a->tex >= D_0c0ee3a8[i].first) {
                    q = D_0c0ee3a8 + i;
                    e = q->tex;
                    e += a->tex - q->first;
                    a->x += e->w;
                    break;
                }
            }
        }
        ResetFadeColor();
    }
}

void putString(int color, float x, float y, float size, char *text)
{
    float w, h, px;

    if (!*text) return;
    pfSetFilterMode(1);
    pfSetZ(D_0c29f794);
    pfSetFont(color & 3);
    w = h = size;
    if (color & 0x20000) h *= 1.5f;
    pfSize(w, h);
    if (color & 16) pfColor(0xff000000, 0xff000000, 0xff000000, 0xff000000);
    else if (color & 32) pfColor(0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);
    else if (color & 64) pfColor(0xffffc500, 0xffffc500, 0xffffc500, 0xffffc500);
    else if (color & 128) pfColor(0xff707070, 0xff707070, 0xff707070, 0xff707070);
    px = x;
    if (color & 4) {
        w = pfLength(text);
        px -= w * 0.5f;
    } else if (color & 8) {
        w = pfLength(text);
        px -= w;
    }
    pfLocate(px, y);
    pfPuts(text);
    pfSetFilterMode(0);
}

void PutStringFixPfont(int color, float x, float y, float size, float w, void *text)
{
    W64 W16 W16 W16 W4 W4 W1 W1 
}

void SetScreen(int mode)
{
    switch (mode) {
    case 0:
        D_0c29f6ec.tex = 98;
        D_0c29f6ec.x = 0.0f;
        D_0c29f6ec.y = 0.0f;
        D_0c29f6ec.z = 0.4f;
        D_0c29f6ec.w = 40.0f;
        D_0c29f6ec.h = 30.0f;
        D_0c29f6ec.u0 = 0.0f;
        D_0c29f6ec.v0 = 0.0f;
        D_0c29f6ec.u1 = 1.0f;
        D_0c29f6ec.v1 = 1.0f;
        D_0c29f6ec.turn = 0;
        D_0c29f6ec.attr = 0x3005;
        D_0c29f6ec.fade = 2;
        D_0c29f6ec.alpha = 0.0f;
        D_0c29f7a4 = 0.0f;
        pfSetZ(0.1f);
        break;
    case 1:
        D_0c29f6ec.alpha = 0.0f;
    case 4:
        D_0c29f7a4 = 0.0f;
        break;
    case 2:
        D_0c29f6ec.alpha = 1.0f;
    case 5:
        D_0c29f7a4 = 1.0f;
        break;
    case 3:
        D_0c29f6ec.alpha = 0.75f;
    case 6:
        D_0c29f7a4 = 0.75f;
        break;
    }
}

void ExecScreen(void)
{
    if (_builtin_fabsf(D_0c29f7a4 - D_0c29f6ec.alpha) < FADE_STEP) {
        D_0c29f6ec.alpha = D_0c29f7a4;
    } else {
        D_0c29f6ec.alpha += FADE_STEP *
            ((D_0c29f7a4 - D_0c29f6ec.alpha) > 0.0f ? 1 : (D_0c29f7a4 - D_0c29f6ec.alpha) < 0.0f ? -1 : 0);
    }
    if (D_0c29f6ec.alpha != 0.0f) {
        nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
        nlSpritePut(&D_0c29f6ec);
        ResetFadeColor();
    }
}

void NextWindow(int window)
{
    *(int *)0x0C29EF20 = window;
}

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

void menuCursor(int a, int num, int off)
{
    W64 W64 W16 W4 W1 W1 
}

int menuCursorBox(int win, int num, int mask)
{
    WINDOW *w = &D_0c29eee0[win];
    int *cur = &w->cur[w->page];
    int old = *cur;
    int in, n, func;

    if (D_0c29ef1c == 1 && win == 0) return 0;
    if (!(w->flag & 4)) goto test;
    else if (D_0c29eed4.trg & 2) {
        func = (int)w->menu[*cur + 1].next;
        if (func) {
            w->flag |= 8;
            nlsndSeqRequest(0x605a9);
        }
        goto test;
    }
    if (D_0c29eed4.trg & 4) {
        w->flag |= 9;
        nlsndSeqRequest(0xb04a9);
        goto test;
    }
move:
    in = *cur;
    if (in >= 2 && in < 18) in = 1;
    else in = 0;
    if (in == 1) {
        n = *cur - 2;
        if (D_0c29eed4.trg & 32 || (D_0c29eedc == 0 && D_0c29eed8 & 32)) n -= 4;
        if (D_0c29eed4.trg & 64 || (D_0c29eedc == 0 && D_0c29eed8 & 64)) n += 4;
        if (n < 0) n += 16;
        else if (n >= 16) n -= 16;
        *cur = n + 2;
        D_0c29ef38 = n / 4;
    }
    if (D_0c29eed4.trg & 8 || (D_0c29eed4.wait == 0 && D_0c29eed4.rep & 8)) {
        if (*cur == 18) *cur -= (3 - D_0c29ef38) * 4 + 1;
        else if (in == 1 && n % 4 == 0) *cur = 1;
        else if (--*cur < 0) *cur = num - 1;
    }
    if (D_0c29eed4.trg & 16 || (D_0c29eed4.wait == 0 && D_0c29eed4.rep & 16)) {
        if (*cur == 1) *cur += D_0c29ef38 * 4 + 1;
        else if (in == 1 && n % 4 == 3) *cur = 18;
        else if (++*cur >= num) *cur = 0;
    }
test:
    if ((1 << *cur) & mask) goto move;
    if (D_0c29ef38 == 3 && (mask & 0x3c000) == 0x3c000) D_0c29ef38 = 0;
    if (*cur != old) {
        nlsndSeqRequest(0x404a9);
        return 1;
    }
    return 0;
}

int menuChangeValue(int win, int *val, int num)
{
    WINDOW *w = &D_0c29eee0[win];
    int n = 0;

    if (D_0c29ef1c == 1 && win == 0) return 0;
    if (w->flag & 4) {
        if (*val < 0 || *val >= num) *val = 0;
        if ((D_0c29eed4.trg & 32) || (D_0c29eed4.wait == 0 && (D_0c29eed4.rep & 32))) {
            if (*val > 0) {
                (*val)--;
                n++;
            }
        }
        if ((D_0c29eed4.trg & 64) || (D_0c29eed4.wait == 0 && (D_0c29eed4.rep & 64))) {
            if (*val < num - 1) {
                (*val)++;
                n++;
            }
        }
    }
    if (n) nlsndSeqRequest(0x504a9);
    if (n) return 1;
    return 0;
}

int windowOpenStep(int n)
{
    WINDOW *w = &D_0c29eee0[1];

    if (!(w->flag & 2)) return 0;
    if (--D_0c0ee324 < 0) D_0c0ee324 = n;
    if (D_0c0ee324 == 0) {
        w->flag &= ~11;
        w->flag |= 4;
    }
    return 1;
}

int windowEnterStep(int n)
{
    WINDOW *w = &D_0c29eee0[1];

    if (!(w->flag & 8)) return 0;
    w->flag &= ~4;
    if (--D_0c0ee324 < 0) D_0c0ee324 = n;
    if (D_0c0ee324 == 0) {
        w->cur[++w->page] = 0;
        if ((w->flag & 1) || D_0c29ef20) windowClose();
        w->flag &= ~9;
        w->flag |= 2;
    }
    return 1;
}

int menuOpenStep(void)
{
    WINDOW *w = &D_0c29eee0[0];

    if (D_0c29ef1c == 1) return 0;
    if (!(w->flag & 2)) return 0;
    if (--D_0c0ee320 < 0) D_0c0ee320 = 20;
    else if (D_0c0ee320 == 0) {
        w->flag &= ~11;
        w->flag |= 4;
    }
    if ((D_0c29f798 -= 64) < 0) D_0c29f798 = 0;
    if (D_0c0ee320 < 15) {
        if ((D_0c29f79c -= 64) < 0) D_0c29f79c = 0;
    }
    return 1;
}

int menuEnterStep(void)
{
    WINDOW *w = &D_0c29eee0[0];

    if (D_0c29ef1c == 1 || !(w->flag & 8)) return 0;
    w->flag &= ~4;
    if (--D_0c0ee320 < 0) D_0c0ee320 = 20;
    else if (D_0c0ee320 == 0) {
        w->cur[++w->page] = 0;
        if (w->flag & 1) menuGoBack();
        w->flag &= ~9;
        w->flag |= 2;
    }
    if ((D_0c29f798 += 64) > 640) D_0c29f798 = 640;
    if (D_0c0ee320 < 15) {
        if ((D_0c29f79c += 64) > 640) D_0c29f79c = 640;
    }
    return 1;
}

void menuPutBackground(void)
{
    float z = D_0c29f794;

    if (D_0c1ebf54 == 1) return;
    {
        D_0c29f794 = 100.0f;
        D_0c29f75c.alpha = 0.5f;
        menuPutSprites(D_0c09fa90, &D_0c29f75c, 368, 208);
        D_0c29f75c.alpha = 1.0f;
        D_0c29f794 = z;
    }
}

void menuPutFrame(void)
{
    float z = D_0c29f794;

    D_0c29f794 = 99.9f;
    menuPutSprites(D_0c09fb00, &D_0c29f75c, D_0c29f798, 0);
    D_0c29f794 = z;
}

void menuPutHelpBar(int no, float x, float y)
{
    menuPutSprites(D_0c0ee430[no][D_0c29ef44][GetNowLanguage()], &D_0c29f75c, (int)x, (int)y);
}

void PutVM_Message(int color, float x, float y, int no, void *p)
{
    SPRITE s;
    float z = D_0c29f794;

    D_0c29f794 = 0.1f;
    if (D_0c0a0650[no][GetNowLanguage()].no) {
        s.no = D_0c0a0650[no][GetNowLanguage()].no;
        s.look = 0;
        if (color & 16) s.look = 8;
        else if (color & 32) s.look = 7;
        else if (color & 64) s.look = 10;
        s.num = 1;
        s.x = D_0c0a0650[no][GetNowLanguage()].x;
        s.y = 0;
        D_0c29f75c.attr = 0x3009;
        menuPutSprites(&s, &D_0c29f75c, (int)x, (int)y);
        D_0c29f75c.attr = 0x300a;
        if (D_0c0a0650[no][GetNowLanguage()].len) {
            { float d; if (D_0c29eec8 == 0) d = 6.0f; else d = 8.0f; y -= d; }
            color &= 0x73;
            PutStringFixPfont(color, x + D_0c0a0650[no][GetNowLanguage()].len, y, 14.0f, 1.0f, p);
        }
        D_0c29f794 = z;
    }
}

void putLevelCTFontAssist(int color, LABEL *l, int num, int cur, int off)
{
    int i, k, box, c;
    float size, x, dx, w;
    SPRITE *a, *b, *p;

    pfSetFilterMode(1);
    pfSetZ(D_0c29f794);
    pfSetFont(color & 3);
    for (i = 0; i < num; i++) {
        box = color;
        box &= 0x1000;
        if (box) {
            c = CheckBoxFlag(D_0c29eecc) << 2;
            if ((1 << i) & c) continue;
        }
        if (l[i].text == 0) continue;
        size = l[i].size;
        if (color & 16) {
            pfColor(0xff000000, 0xff000000, 0xff000000, 0xff000000);
        } else if (color & 32) {
            if (i == cur) {
                pfColor(0xffffc500, 0xffffc500, 0xffffc500, 0xffffc500);
            } else {
                if ((1 << i) & off) pfColor(0xff707070, 0xff707070, 0xff707070, 0xff707070);
                else pfColor(0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);
            }
        }
        pfSize(size, size);
        x = l[i].x;
        if (color & 4) {
            w = pfLength(l[i].text);
            x -= w * 0.5f;
        } else if (color & 8) {
            w = pfLength(l[i].text);
            x -= w;
        }
        dx = 0.0f;
        if (!(color & 0x2000)) { k = D_0c29f79c; if (!(i & 1)) k = -k; dx = k; }
        pfLocate(x + dx, l[i].y);
        pfPuts(l[i].text);
        if (box) if (i >= 2 && i <= 17) {
            D_0c29f794 -= 0.01f;
            D_0c29f75c.turn = 0x800;
            if (D_0c2881f0.player[D_0c29eecc].boxes & (1 << (i - 2))) menuPutSprites(D_0c09fba8, &D_0c29f75c, (int)(l[i].x + dx), (int)(l[i].y + 8.0f));
            D_0c29f75c.turn = 0;
            D_0c29f794 += 0.01f;
        }
        if (!(color & 0x1f00)) continue;
        D_0c29f794 += 0.01f;
        if (box) {
            if (i == 0) {
                a = D_0c0a0a78;
                b = D_0c0a0a98;
            } else if (i == 1 || i == 18) {
                a = D_0c0a0ab8;
                b = D_0c0a0ad8;
            } else {
                a = D_0c0a0b38;
                b = D_0c0a0b58;
            }
        } else if (color & 0x400) {
            a = D_0c0a0af8;
            b = D_0c0a0b18;
        } else if ((color & 0x200) || i == num - 1) {
            a = D_0c0a0ab8;
            b = D_0c0a0ad8;
        } else if (color & 0x100) {
            a = D_0c0a0a38;
            b = D_0c0a0a58;
        } else if (color & 0x800) {
            a = D_0c0a09f8;
            b = D_0c0a0a18;
        }
        if (i != cur) {
            D_0c29f75c.alpha = 0.8f;
            if ((1 << i) & off) for (k = 0; k < 3; k++) b[k].look = 9;
            menuPutSprites(b, &D_0c29f75c, (int)(l[i].x + dx), (int)(l[i].y + 7.0f));
            if ((1 << i) & off) for (k = 0; k < 3; k++) b[k].look = 0;
            D_0c29f75c.alpha = 1.0f;
        } else {
            menuPutSprites(a, &D_0c29f75c, (int)(l[i].x + dx), (int)(l[i].y + 7.0f));
        }
        D_0c29f794 -= 0.01f;
    }
    pfSetFilterMode(0);
}

void putMenuValue(int color, LABEL *l, int num, int cur)
{
    W256 W16 W4 W4 W4 
}

void putRecordUnit(void)
{
    W256 W64 W64 W16 W4 
}

void putDriverName(int color, int no, int on, float x, float y)
{
    int n;

    if (no < 0) {
        putString(color, x, y, 1.0f, D_0c0a0e9c);
        return;
    }
    n = no - 4;
    if (n < 0) {
        putString(color, x, y, 1.0f, D_0c09d910[no].text);
        return;
    }
    if (on) ;
    else if (color & 32) {
        color &= ~32;
        color |= 64;
    }
    putString(color, x, y, 1.0f, D_0c09d910[n].text);
}

void putRecordFrame(void)
{
    W64 W64 W16 W4 W4 W4 
}

void PutRecords(int color, float x, float y, int course, int kind, int cur, int num, int n)
{
    W256 W256 W64 W16 W16 W16 W4 W1 W1 
}

int PutWindow(int n, float x, float y)
{
    int r = -1;

    D_0c29f794 += 0.02f;
    D_0c29f75c.alpha = 0.8f;
    if (n <= 2) r = Put_Window_SpriteXtoY((int)(x + 160.0f), (int)(y + 72.0f), 6, 3, D_0c29f794, 19.0f, 8.0f, D_0c29f75c.alpha, n);
    else if (n == 3) r = Put_Window_SpriteXtoY((int)(x + 312.0f), (int)(y + 72.0f), 6, 3, D_0c29f794, 38.0f, 8.0f, D_0c29f75c.alpha, n);
    D_0c29f75c.alpha = 1.0f;
    D_0c29f794 -= 0.02f;
    return r;
}

void menuItemName(int on)
{
    SAVE *s = &D_0c2881f0;
    int *p = &D_0c29eecc;
    int n = s->num;
    int num = n;
    int x;

    if (on) {
        if (n < 4) n++;
        if (menuChangeValue(0, p, n) == 1) D_0c29ef38 = 0;
        if ((D_0c29eee0[0].flag & 4) && (D_0c29eed4.trg & 2) && D_0c29ef1c == 0 && *p >= s->num) {
            callNameEntry();
            return;
        }
    } else if (*p >= num) {
        *p = 0;
    }
    if (on && D_0c29ef1c == 0) x = 0x8017;
    else x = 23;
    putMenuValue(x, D_0c09d860, n, *p);
    x = D_0c29f79c + 232;
    if (*p >= s->num) {
        if (!on || D_0c2881fe || (D_0c1ec050 & 16) || D_0c29ef1c == 1) menuPutSprites(D_0c09fd00, &D_0c29f75c, x, 136);
    } else {
        PutStringFixPfont(23, x, 128.0f, 18.0f, 1.0f, &s->player[*p]);
    }
}

void menuItemCabbie(int on)
{
    int n = 8;
    int *p;
    int k;

    if (!(D_0c2881f0.c00 & 1)) n = 4;
    p = &D_0c29ef48;
    if (*p >= n) *p = 0;
    if (on) menuChangeValue(0, p, n);
    D_0c177208 = D_0c29ef48;
    if (on) k = 0x8017;
    else k = 23;
    putMenuValue(k, D_0c09d910, n, *p);
    k = *p - 4;
    if (k >= 0) menuPutSprites(D_0c0ee410[k], &D_0c29f75c, (int)(D_0c09d910[0].x + D_0c29f79c), (int)(D_0c09d910[0].y + 8.0f));
}

void menuItemTimeSetting(int on)
{
    unsigned char *p = &D_0c2881f1;
    int v = *p;

    if (on) {
        if (menuChangeValue(0, &v, 8) == 1) *p = v;
    }
    if (on) putMenuValue(0x8017, D_0c09ddb4, 8, v);
    else putMenuValue(23, D_0c09ddb4, 8, v);
}

void menuItemDifficulty(int on, int which)
{
    float x, y;
    unsigned char *p;
    int num;
    int v, i;
    int n = 8;

    if (which == 1) {
        x = D_0c29f79c + 478;
        num = n;
        y = 154.0f;
        p = &D_0c2881f2;
    } else if (which == 2) {
        x = 478 - D_0c29f79c;
        num = n;
        y = 188.0f;
        p = &D_0c2881f3;
    }
    v = *p;
    if (on) {
        i = menuChangeValue(0, &v, num);
        if (i == 1) *p = v;
    }
    putString(40, x + -82.0f, y + -7.0f, 1.0f, D_0c0a0eac);
    putString(32, x + 82.0f, y + -7.0f, 1.0f, D_0c0a0eb4);
    for (i = 0; i < num; i++) {
        if (i <= v) menuPutSprites(D_0c09fc70, &D_0c29f75c, (int)(x + ((i - 3) * 20 - 10)), (int)y);
        else menuPutSprites(D_0c09fc80, &D_0c29f75c, (int)(x + ((i - 3) * 20 - 10)), (int)y);
    }
}

void menuItemVolume(int on, int which)
{
    W64 W64 W64 W16 W1 W1 W1 
}

void menuItemAudio(int on)
{
    W16 W16 W4 W1 
}

void menuItemVibration(int on)
{
    W64 W64 W1 
}

void menuItemController(int on)
{
    W64 W64 W16 W16 W16 W4 W4 W1 W1 W1 
}

void menuItemRecords(int on, int which)
{
    int player, bits, i, num, cur, a, b;
    WINDOW *w;
    int *p;

    if (!on) return;
    player = D_0c29eee0[0].cur[1] - 1;
    p = &D_0c29ef4c;
    if (which != 2) {
        menuChangeValue(0, &D_0c29ef4c, 4);
        putMenuValue(0x8013, D_0c09e85c, 4, *p);
        PutRecords(36, D_0c29f79c + 120, 128.0f, player, which * 4 + *p, 0, 9, 2);
    } else {
        if (player < 0) {
            bits = 0xffff;
            for (i = 0; i < 4; i++) bits &= CheckBoxFlag(i);
        } else {
            bits = CheckBoxFlag(player);
        }
        num = 8;
        a = bits & 0x3000;
        if (a == 0x3000) num = 7;
        b = bits & 0xc000;
        if (b == 0xc000) num--;
        menuChangeValue(0, &D_0c29ef4c, num);
        cur = *p;
        if (a == 0x3000 && b != 0xc000 && cur == num - 1) cur++;
        b = cur * 2;
        if (!((1 << b) & bits)) {
            putMenuValue(0x8013, D_0c09e90c, num, cur);
            PutRecords(36, D_0c29f79c + 120, 128.0f, player, which * 4 + b, 0, 4, 2);
        }
        if (!((1 << (b + 1)) & bits)) {
            putMenuValue(0x8013, D_0c09ea6c, num, cur);
            PutRecords(36, D_0c29f79c + 120, 268.0f, player, which * 4 + b + 1, 0, 4, 2);
        }
    }
}

void menuItemBoxRecord(int on, int no)
{
    if (!on) return;
    if (PutWindow(2, D_0c29f79c + 312, 264.0f) != 1) return;
    if (!(D_0c29eed8 & 0x600)) {
        putString(35, D_0c29f79c + 328, 272.0f, 1.0f, D_0c0a0ec4);
        PutRecords(36, D_0c29f79c + 328, 300.0f, D_0c29eecc, no + 6, 0, 4, 1);
    } else {
        putString(35, D_0c29f79c + 328, 272.0f, 1.0f, D_0c0a0ecc);
        PutRecords(36, D_0c29f79c + 328, 300.0f, -1, no + 6, 0, 4, 1);
    }
}

void windowReturn(void)
{
    if (D_0c29ef20) {
        SetWindow(D_0c29ef20);
        D_0c29ef20 = 0;
    } else {
        SetScreen(4);
        SetWindow(0);
        D_0c29eeb8 = 0;
        D_0c1ebf54 = D_0c29ef30;
        D_0c1ebf58 = D_0c29ef34;
        if (D_0c1ebf54 == 0) {
            D_0c1ebf30 = 0;
            D_0c1ebf34 = 0;
            D_0c1ebf2c = 0;
        }
    }
}

void windowClose(void)
{
    WINDOW *w = &D_0c29eee0[1];

    if (D_0c29ef20) {
        SetWindow(D_0c29ef20);
        D_0c29ef20 = 0;
    } else if (w->page <= 1) {
        windowReturn();
    } else {
        w->page -= 2;
    }
}

void windowRetry(void)
{
    W16 W4 W1 W1 
}

void windowGoMenu(void)
{
    W16 W16 W16 W4 W4 W1 
}

void windowLoadData(void)
{
    WINDOW *w = &D_0c29eee0[1];
    int r;

    if (D_0c29ef28) return;
    if (D_0c29ef24 == 1) {
        D_0c29ef24 = 2;
        w->flag = 2;
    }
    if (windowOpenStep(0) == 1) {
        r = buIsExistFile(D_0c29eec0, D_0c0a0edc);
        if (r) {
            if (r != -251) {
                callWarnning(r);
            } else {
            SetWindow(0);
            D_0c1ebf54 = D_0c29ef30;
            D_0c1ebf58 = D_0c29ef34;
            callSaveData(0);
            D_0c29ef2c = 0;
            }
            return;
        }
        D_0c29f6e8 = 3;
        return;
    }
    if (D_0c2881fe) D_0c29eecc = 0;
    if (D_0c29ef30 == 0 && D_0c29ef34 == 0) PutVM_Message(32, 98.0f, 240.0f, 11, D_0c09ee08[D_0c29eec0]);
    else PutVM_Message(32, 134.0f, 240.0f, 16, 0);
    PutVM_Message(32, 220.0f, 368.0f, 7, D_0c09ee08[D_0c29eec0]);
    Start_LoadSave((D_0c29eec0 >> 1) * 6 + 1, 0);
    if (D_0c29f6e8 > 0) {
        D_0c29f6e8--;
        return;
    }
    r = LoadBackupData(D_0c29eec0);
    End_LoadSave(0);
    if (r) {
        callWarnning(r);
        return;
    }
    windowEnterStep(20);
    SetTotalRecords();
    windowClose();
    SetScreen(4);
    SetWindow(0);
    if (D_0c29ef24 == 2) D_0c29ef24 = 3;
}

void windowSaveData(void)
{
    WINDOW *w = &D_0c29eee0[1];
    int r;
    int one;

    if (D_0c29ef28) return;
    if (D_0c29ef24 == 1) {
        D_0c29ef24 = 2;
        w->flag = 2;
        if (D_0c29ef2c) return;
        SetWindow(4);
        return;
    }
    one = 1;
    if (windowOpenStep(0) == 1) {
        do {
            r = buIsExistFile(D_0c29eec0, D_0c0a0edc);
        } while (r == -1);
        D_0c29f7ac = r;
        if (r && r != -251) {
            callWarnning(r);
            return;
        }
        D_0c0ee590 = one;
        D_0c29f6e8 = 3;
        return;
    }
    if (w->flag & 4) {
        if (D_0c29f7ac == 0 && D_0c29ef24 == 2) {
            if (D_0c29eed4.trg & 24) D_0c0ee590 = (D_0c0ee590 + one) & one;
            else if (D_0c29eed4.trg & 4) D_0c0ee590 = 0;
            PutVM_Message(32, 190.0f, 176.0f, 35, 0);
            PutVM_Message(32, 190.0f, 208.0f, 36, 0);
            putLevelCTFontAssist(0x2024, D_0c09d72c[0], 2, (D_0c0ee590 + 1) & 1, 0);
            PutVM_Message(32, 220.0f, 368.0f, 7, D_0c09ee08[D_0c29eec0]);
            if (!(D_0c29eed4.trg & 6)) return;
        } else {
            if (D_0c29f7ac == -251 && !(D_0c29eed4.trg & 2)) {
                PutVM_Message(32, 118.0f, 240.0f, 5, D_0c09ee08[D_0c29eec0]);
                PutVM_Message(32, 220.0f, 368.0f, 7, D_0c09ee08[D_0c29eec0]);
                return;
            }
            D_0c0ee590 = one;
        }
        w->flag &= ~4;
        w->flag |= 8;
    }
    if (D_0c0ee590 == 0) {
        SetWindow(9);
        return;
    }
    if (D_0c29f7ac == -251) PutVM_Message(32, 191.0f, 240.0f, 8, D_0c09ee08[D_0c29eec0]);
    else PutVM_Message(32, 135.0f, 240.0f, 6, 0);
    PutVM_Message(32, 220.0f, 368.0f, 7, D_0c09ee08[D_0c29eec0]);
    Start_LoadSave((D_0c29eec0 >> 1) * 6 + 1, 1);
    if (D_0c29f6e8 > 0) {
        D_0c29f6e8--;
        return;
    }
    r = SaveBackupData(D_0c29eec0);
    End_LoadSave(1);
    if (r) {
        callWarnning(r);
        return;
    }
    windowEnterStep(20);
    windowClose();
    SetScreen(4);
    SetWindow(0);
    if (D_0c0ee590 == 1 && D_0c29ef24 == 2) D_0c29ef24 = 3;
}

void windowCardError(void)
{
    WINDOW *w;

    windowOpenStep(20);
    w = &D_0c29eee0[1];
    if (w->flag & 4) {
        if (D_0c29ef24 == 1) {
            D_0c29ef24 = 2;
            D_0c29eee0[1].flag |= 9;
            if (D_0c29ef2c == 0) NextWindow(4);
            else NextWindow(5);
        } else if (D_0c29eed4.trg & 1) {
            w->flag |= 9;
            D_0c29ef24 = 0;
            NextWindow(9);
        }
    }
    if (D_0c29ef2c == 0) PutVM_Message(32, 160.0f, 208.0f, 18, 0);
    else PutVM_Message(32, 160.0f, 208.0f, 13, 0);
    PutVM_Message(32, 160.0f, 272.0f, 3, 0);
    PutVM_Message(32, 160.0f, 304.0f, 4, 0);
    PutVM_Message(32, 220.0f, 368.0f, 7, D_0c09ee08[D_0c29eec0]);
    windowEnterStep(20);
}

void windowCardMissing(void)
{
    WINDOW *w;

    windowOpenStep(20);
    PutVM_Message(32, 160.0f, 144.0f, 0, 0);
    PutVM_Message(32, 160.0f, 176.0f, 1, 0);
    PutVM_Message(32, 160.0f, 208.0f, 2, D_0c29ef40);
    PutVM_Message(32, 160.0f, 272.0f, 3, 0);
    PutVM_Message(32, 160.0f, 304.0f, 4, 0);
    w = &D_0c29eee0[1];
    if (w->flag & 4) {
        if (D_0c29ef24 == 1) {
            D_0c29ef24 = 2;
            D_0c29eee0[1].flag |= 9;
            if (D_0c29ef2c == 0) NextWindow(4);
            else NextWindow(5);
        } else if (D_0c29eed4.trg & 1) {
            w->flag |= 9;
            D_0c29ef24 = 0;
            NextWindow(9);
        }
    }
    windowEnterStep(20);
}

void windowCardDriveError(void)
{
    WINDOW *w;

    windowOpenStep(20);
    PutVM_Message(32, 160.0f, 112.0f, 9, D_0c09ee08[D_0c29eec0]);
    PutVM_Message(32, 160.0f, 144.0f, 10, D_0c09ee08[D_0c29eec0]);
    PutVM_Message(32, 160.0f, 176.0f, 1, 0);
    PutVM_Message(32, 160.0f, 208.0f, 2, D_0c29ef40);
    PutVM_Message(32, 160.0f, 272.0f, 3, 0);
    PutVM_Message(32, 160.0f, 304.0f, 4, 0);
    PutVM_Message(32, 220.0f, 368.0f, 7, D_0c09ee08[D_0c29eec0]);
    w = &D_0c29eee0[1];
    if (w->flag & 4) {
        if (D_0c29ef24 == 1) {
            D_0c29ef24 = 2;
            D_0c29eee0[1].flag |= 9;
            if (D_0c29ef2c == 0) NextWindow(4);
            else NextWindow(5);
        } else if (D_0c29eed4.trg & 1) {
            w->flag |= 9;
            D_0c29ef24 = 0;
            NextWindow(9);
        }
    }
    windowEnterStep(20);
}

void windowSaveOff(void)
{
    WINDOW *w;

    windowOpenStep(60);
    PutVM_Message(32, 209.0f, 240.0f, 38, 0);
    w = &D_0c29eee0[1];
    if (w->flag & 4) w->flag |= 9;
    if (windowEnterStep(0) == 1) {
        SetScreen(4);
        SetWindow(0);
        D_0c29ef24 = 0;
    }
}

void windowPause(void)
{
    int off = 0;

    windowOpenStep(1);
    if (!D_0c0401f0()) off = 8;
    if (!(D_0c29eed4.trg & 4)) menuCursor(1, 4, off);
    putLevelCTFontAssist(0x2020, D_0c09d624, 4, (&D_0c29eee0[1])->cur[(&D_0c29eee0[1])->page], off);
    putString(36, 310.0f, 62.0f, 1.2f, D_0c0a0eec);
    windowEnterStep(20);
}

void windowTryAgain(void)
{
    WINDOW *p = &D_0c29eee0[1];
    int *v;
    int pad;
    int k;

    windowOpenStep(1);
    menuCursor(1, 2, 0);
    putLevelCTFontAssist(0x2026, D_0c09d5a0, 3, p->cur[p->page], 0);
    if (p->flag & 4) {
        k = D_0c29eed4.trg;
        pad = k;
        v = D_0c0ee328;
        if ((k & 2) && p->cur[p->page] == 0) {
            v[0] = 631;
            Voice_Request(D_0c0ee328, 0, 127, 0);
        } else if (((pad & 2) && p->cur[p->page] == 1) || (pad & 4)) {
            v[0] = 605;
            Voice_Request(D_0c0ee328, 0, 127, 0);
            NextWindow(3);
        }
    }
    windowEnterStep(90);
}

void windowRecordEntry(void)
{
    WINDOW *p = &D_0c29eee0[1];
    unsigned int off;
    int i, row, color, n;

    windowOpenStep(10);
    n = 6;
    off = 0xffffffff << D_0c2881f0.num;
    if (D_0c2881f0.num < 4) off &= ~0x10;
    off &= ~0x20;
    menuCursor(1, 6, off);
    PutVM_Message(32, 223.0f, 112.0f, 29, 0);
    for (i = 0, row = 0; i < n; i++) {
        if (!((1 << i) & off)) {
            if (i == p->cur[p->page]) color = 0x2044;
            else color = 0x2024;
            if (i < D_0c2881f0.num) {
                PutVM_Message(color, 240.0f, row * 32 + 144, 30, &D_0c2881f0.player[i]);
                row++;
            } else if (i == 4) {
                PutVM_Message(color, 240.0f, row * 32 + 144, 31, 0);
                row++;
            } else if (i == 5) {
                PutVM_Message(color, 240.0f, row * 32 + 144, 32, 0);
                row++;
            }
        }
    }
    if (p->flag & 4) {
        if (D_0c29eed4.trg & 2) {
            if (p->cur[p->page] < 4) {
                D_0c29eecc = p->cur[p->page];
                memmove(D_0c29ef50, &D_0c2881f0.player[D_0c29eecc], 4);
                memmove(D_0c29ef54, &D_0c2881f0.player[D_0c29eecc], 4);
            } else if (p->cur[p->page] == 4) {
                D_0c29eecc = D_0c2881f0.num;
                callNameEntry();
                return;
            }
        }
    }
    windowEnterStep(20);
}

void windowNameSelect(void)
{
    WINDOW *p, *q, *r;
    int off, old;

    windowOpenStep(10);
    q = &D_0c29eee0[0];
    if (q->cur[q->page] <= 1) off = 0;
    else if (q->cur[q->page] == 2) off = ~(1 << D_0c2881fe);
    else if (q->cur[q->page] <= 4) off = 0xffffffff << D_0c2881fe;
    else off = 15;
    p = &D_0c29eee0[1];
    old = p->cur[p->page];
    menuCursor(1, 4, off);
    D_0c29eecc = p->cur[p->page];
    if ((D_0c1ec050 & 16) || p->cur[p->page] != old) {
        menuPutSprites(D_0c0a0bf8, &D_0c29f75c, 400, D_0c29eecc * 80 + 136);
    }
    if (p->flag & 4) {
        if (D_0c29eed4.trg & 2) {
            memmove(D_0c29ef50, &D_0c288200[D_0c29eecc], 4);
            r = &D_0c29eee0[0];
            if (r->cur[r->page] == 2) callNameEntry();
            else if (r->cur[r->page] == 3) callNameDelete();
            else if (r->cur[r->page] == 4) callNameEntry();
            else windowEnterStep(20);
            return;
        }
    }
    windowEnterStep(20);
}

/* Not in this unit (+tail): the rest of the file, as far as the functions above call it. */
void menuFileRest(void)
{
    W1024 W1024 W1024 W256 W256 W4 W4 
}
void callNameEntry(void)
{
    W16 W1 W1 
}
void callNameDelete(void)
{
    W16 W1 W1 
}
void callSaveData(int n)
{
    W16 W1 W1 
}
void callWarnning(int n)
{
    W16 W1 W1 
}
int CheckBoxFlag(int n)
{
    W16 W1 W1 return 0; 
}
int D_0c0401f0(void)
{
    W16 W1 W1 return 0; 
}
int GetNowLanguage()
{
    W16 W1 W1 return 0; 
}
