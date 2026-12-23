/* @unit 0C03AFB0-0C03B1D8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C03AFB0-0C03B1D8: menus: move the cursor over the 4 by 4 grid of the CRAZY BOX screen
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int func, i4; } MENU;
typedef struct { int page, cur[4], flag; MENU *menu; } WINDOW;                  /* 28 bytes */
typedef struct { int trg, rep, wait; } PAD;
extern WINDOW D_0c29eee0[2];
extern PAD D_0c29eed4;               /* buttons: new, repeated, wait before the repeat */
extern int D_0c29eed8, D_0c29eedc;   /* rep and wait of the same struct */
extern int D_0c29ef1c;
extern int D_0c29ef38;              /* row of the grid */
void nlsndSeqRequest(int no);

int menuCursorBox(int win, int num, int mask)
{
    WINDOW *w = &D_0c29eee0[win];
    int *cur = &w->cur[w->page];
    int old = *cur;
    int in, n, func;

    if (D_0c29ef1c == 1 && win == 0) return 0;
    if (!(w->flag & 4)) goto test;
    else if (D_0c29eed4.trg & 2) {
        func = w->menu[*cur + 1].func;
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
