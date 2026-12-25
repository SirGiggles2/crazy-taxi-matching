/* @unit 0C033798-0C033E44 -macsave=1 +res00 +asmfunc=FUN_0c033b12 */
/* Crazy Taxi 2 US 0C033798-0C033E44: a line on the screen; menus: the dark screen behind them, which menu is open, running its entries, the buttons.
 * From ct1_0c03a490.c (Crazy Taxi 1), whose first draft came from consolesplayingconsoles/crazy-taxi-decomp (European release). 
 * FUN_0c033b12 stays Sega's bytes: the C differs in the temporary registers of the two stick tests. */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
/* An entry of a menu. Entry 0 is the menu itself: its handler and the number of entries. */
typedef struct MENU { struct MENU *next; void (*exec)(int, int); } MENU;
typedef struct { int page, cur[6], flag, window; MENU *menu; int i28; } WINDOW;
typedef struct { int trg, rep, wait; } PAD;
typedef struct { short x, y; } STICK;
typedef struct { int on, trg, i8, ic; unsigned short x[4]; } PER;

typedef struct { float x, y, z; } VEC;

extern PAD D_0c2a2770;
extern int D_0c2a277c;              /* frames without a button */
extern WINDOW D_0c2a27ac;
extern MENU *D_0c2a27dc;            /* the menu this window starts from */
extern MENU *D_0c129224[];
extern STICK D_0c2a3978;            /* the stick at the last call */
extern PER D_0c1ea858[];
extern SPR D_0c2a3868;              /* the dark screen behind the menus */
extern float D_0c2a3970, D_0c2a3974; /* how dark it will be, and the step */
extern float D_0c2a3958;
extern int D_0c2a274c, D_0c2a27e0, D_0c2a30a0;
float nlTan(int ang);
void nlLineFog(int on);
void nlLineBlendFunc(int src, int dst);
void nlPopMatrix(int n);
void FUN_0c073360(void);
void FUN_0c078800(VEC *a, VEC *b, unsigned int color);
void FUN_0c078820(VEC *a, VEC *b, unsigned int color);
void FUN_0c07ada0(SPR *a);
void FUN_0c076230(float r, float g, float b);
void FUN_0c026ce6(void);
void FUN_0c027fdc(float z);
void FUN_0c03e792(int a, int b);
void FUN_0c01e6f8(int a);
void FUN_0c01ecaa(int a);

/* The game's own button bits from the pad's. */
#define BUTTONS(b) ((((b) & 8) != 0) | ((((b) & 16) != 0) << 3) | ((((b) & 32) != 0) << 4) | ((((b) & 64) != 0) << 5) \
    | ((((b) & 128) != 0) << 6) | ((((b) & 0x400) != 0) << 7) | ((((b) & 0x200) != 0) << 8) | ((((b) & 0x20000) != 0) << 9) \
    | ((((b) & 0x10000) != 0) << 10) | ((((b) & 2) != 0) << 2) | ((((b) & 4) != 0) << 1))

/* Draw a line between two points of the screen, at the depth z (0: that of the first point). */
void FUN_0c03378c(VEC *a, VEC *b, float z, int ang, int color)
{
    VEC q, p;
    float f = 320.0f / nlTan(ang >> 1);

    if (z == 0.0f) z = a->z;
    q.x = z * (a->x - 320.0f) / f;
    q.y = z * (240.0f - a->y) / f;
    p.x = z * (b->x - 320.0f) / f;
    p.y = z * (240.0f - b->y) / f;
    q.z = p.z = -z;
    nlLineFog(0);
    FUN_0c073360();
    if ((unsigned char)(char)(color >> 24) == 255) {
        FUN_0c078800(&q, &p, color);
    } else {
        nlLineBlendFunc(4, 5);
        FUN_0c078820(&q, &p, color);
    }
    nlPopMatrix(1);
    nlLineFog(1);
}

void FUN_0c03386a(int mode)
{
    switch (mode) {
    case 0:
        D_0c2a3868.tex = 95;
        D_0c2a3868.x = 0.0f;
        D_0c2a3868.y = 0.0f;
        D_0c2a3868.z = 1.0f;
        D_0c2a3868.w = 40.0f;
        D_0c2a3868.h = 30.0f;
        D_0c2a3868.u0 = 0.0f;
        D_0c2a3868.v0 = 0.0f;
        D_0c2a3868.u1 = 1.0f;
        D_0c2a3868.v1 = 1.0f;
        D_0c2a3868.turn = 0;
        D_0c2a3868.attr = 0x3005;
        D_0c2a3868.fade = 2;
        D_0c2a3868.alpha = 0.0f;
        D_0c2a3970 = 0.0f;
        D_0c2a3974 = 0.05f;
        FUN_0c027fdc(0.1f);
        break;
    case 1:
        D_0c2a3868.alpha = 0.0f;
    case 4:
        D_0c2a3970 = 0.0f;
        break;
    case 2:
        D_0c2a3868.alpha = 1.0f;
    case 5:
        D_0c2a3970 = 1.0f;
        break;
    case 3:
        D_0c2a3868.alpha = 0.8f;
    case 6:
        D_0c2a3970 = 0.8f;
        break;
    }
}

void FUN_0c03393c(float step)
{
    D_0c2a3974 = step;
}

void FUN_0c033942(float z)
{
    D_0c2a3868.z = z;
}

void FUN_0c033948(void)
{
    if (D_0c2a3868.alpha != D_0c2a3970) {
        if (D_0c2a3974 > _builtin_fabsf(D_0c2a3970 - D_0c2a3868.alpha)) {
            D_0c2a3868.alpha = D_0c2a3970;
        } else {
            D_0c2a3868.alpha +=
                ((D_0c2a3970 - D_0c2a3868.alpha) > 0.0f ? 1 : (D_0c2a3970 - D_0c2a3868.alpha) < 0.0f ? -1 : 0) * D_0c2a3974;
        }
    }
    if (D_0c2a3868.alpha != 0.0f) {
        FUN_0c076230(0.0f, 0.0f, 0.0f);
        FUN_0c07ada0(&D_0c2a3868);
        FUN_0c026ce6();
    }
}

void FUN_0c0339c0(int window)
{
    ((volatile WINDOW *)&D_0c2a27ac)->window = window;
}

void FUN_0c0339fc(int no)
{
    WINDOW *w = &D_0c2a27ac;
    int i;

    D_0c2a27dc = D_0c129224[no];
    if (no >= 1 && no <= 3) D_0c2a274c = 1;
    if (no == 0) {
        w->flag = 0;
        D_0c2a27e0 = 0;
        D_0c2a30a0 = 0;
        if (D_0c2a274c) {
            D_0c2a274c = 0;
            FUN_0c03e792(8, 1);
            FUN_0c01e6f8(0);
            FUN_0c01ecaa(0);
        }
    } else {
        w->flag &= ~15;
        w->flag |= 2;
        D_0c2a27e0 = 1;
    }
    w->page = 0;
    w->i28 = 0;
    for (i = 0; i < 6; i++) w->cur[i] = 0;
    FUN_0c0339c0(0);
}

void ExecWindow(void)
{
    WINDOW *w = &D_0c2a27ac;
    int i;
    void (*g)(void);
    void (*f)(int, int);

    if (D_0c2a27dc) {
        D_0c2a3958 = 0.5f;
        w->menu = D_0c2a27dc;
        for (i = 0; i < w->page; i++) w->menu = (w->menu + w->cur[i])[1].next;
        for (i = 0; i < (int)w->menu->exec; i++) {
            f = (w->menu + i)[1].exec;
            if (f) {
                if (i != w->cur[w->page]) f(0, i);
                else f(1, i);
            }
        }
        g = (void (*)(void))w->menu->next;
        if (g) g();
    }
}

void FUN_0c033b12(int on)
{
    short now[2];
    int rep, port;

    if (on == 0) {
        D_0c2a2770.trg = 0;
        D_0c2a2770.rep = 0;
        D_0c2a2770.wait = 0;
        D_0c2a3978.x = D_0c2a3978.y = 0;
        D_0c2a277c = 0;
        return;
    }
    port = 0;
    switch (port) {
    case 0:
        D_0c2a2770.trg = BUTTONS(D_0c1ea858[port].trg);
        rep = D_0c2a2770.rep;
        D_0c2a2770.rep = BUTTONS(D_0c1ea858[port].on);
        now[0] = (D_0c1ea858[port].x[0] >> 8) - 128;
        now[1] = (D_0c1ea858[port].x[3] >> 8) - 128;
        if (D_0c2a3978.x > -80 && D_0c2a3978.x < 80) {
            if (now[0] < -80) D_0c2a2770.trg |= 32;
            else if (now[0] > 80) D_0c2a2770.trg |= 64;
        }
        if (D_0c2a3978.y > -80 && D_0c2a3978.y < 80) {
            if (now[1] < -80) D_0c2a2770.trg |= 8;
            else if (now[1] > 80) D_0c2a2770.trg |= 16;
        }
        D_0c2a3978.x = now[0];
        D_0c2a3978.y = now[1];
        if (now[0] < -80) D_0c2a2770.rep |= 32;
        else if (now[0] > 80) D_0c2a2770.rep |= 64;
        if (now[1] < -80) D_0c2a2770.rep |= 8;
        else if (now[1] > 80) D_0c2a2770.rep |= 16;
    }
    if (D_0c2a2770.trg == 0 && D_0c2a2770.rep != 0 && D_0c2a2770.rep == rep) {
        if (D_0c2a2770.wait == 0) D_0c2a2770.wait = 6;
        else D_0c2a2770.wait--;
    } else {
        D_0c2a2770.wait = 20;
    }
    if (D_0c2a2770.trg != 0 || D_0c2a2770.rep != 0) D_0c2a277c = 0;
    else D_0c2a277c++;
}
