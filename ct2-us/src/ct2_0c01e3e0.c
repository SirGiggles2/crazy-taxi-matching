/* @unit 0C01E3E0-0C01E4E8 -macsave=1 +res00 */
/* Port of CT1 US 0C02D330-0C02D438 to CT2: blinking PRESS START and start button check.
 * CT2 US pool 0C01E4BC-0C01E4E8 gives the globals and calls.
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int i0; int push; char pad08[35]; unsigned char kind; unsigned char port; } PAD;
extern int D_0c11c3a0;              /* blink counter */
extern int D_0c1ea940, D_0c1ea83c, D_0c1ea944, D_0c1ea844, D_0c1ea84c;
extern PAD D_0c1ea858[];
void Put_Adv_FreePlay(void);
void GotoMenu(void);
void FUN_0c01bde2(int n);
int FUN_0c01e42c(int port);

int DispCredit(int mode)
{
    int t, on;

    if (D_0c1ea940 & 1) {
        D_0c11c3a0 = 0;
        D_0c1ea940 &= ~1;
    }
    if (mode != 1) {
        on = 50;
        t = D_0c11c3a0 % 60;
        if (D_0c1ea83c == 1) {
            if (t < on) Put_Adv_FreePlay();
        } else {
            if (t < on) Put_Adv_FreePlay();
        }
    }
    D_0c11c3a0++;
    return 1;
}

int FUN_0c01e3cc(int mode)
{
    if (D_0c1ea944 != 0) {
        DispCredit(mode);
        if (FUN_0c01e42c(0) == 1) {
            if (D_0c1ea844 == 7 || D_0c1ea844 == 9) {
                if (D_0c1ea84c >= 5) {
                    GotoMenu();
                } else {
                    return 0;
                }
            } else {
                D_0c1ea844 = 8;
                FUN_0c01bde2(1);
            }
            return 1;
        }
    } else {
        if (DispCredit(mode)) {
            if (D_0c1ea844 == 7 || D_0c1ea844 == 9) {
                if (D_0c1ea84c >= 5) {
                    GotoMenu();
                } else {
                    return 0;
                }
            } else {
                D_0c1ea844 = 8;
                FUN_0c01bde2(1);
            }
            return 1;
        }
    }
    return 0;
}

int FUN_0c01e42c(int port)
{
    int on = 0;

    if (D_0c1ea858[0].push & 8) on = 1;
    return on;
}

void FUN_0c01e43c(void)
{
    D_0c1ea940 = 129;
}

void execPlayerADV(void)
{
}

void initPlayerADV(void)
{
}

void execPlayer(void)
{
}
