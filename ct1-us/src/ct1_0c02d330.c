/* @unit 0C02D330-0C02D438 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02D330-0C02D438: blinking PRESS START and the start button check
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int i0; int push; } PAD;
extern int D_0c0e4130;              /* blink counter */
extern int D_0c1ec054, D_0c1ebf50, D_0c1ec058, D_0c1ebf58, D_0c1ebf60;
extern PAD D_0c1ebf6c[];
void Put_Press_Start(void);
void GotoMenu(void);
void TitleWaitSet(int n);
int Start_chk(int port);

int DispCredit(int mode)
{
    int t, on;

    if (D_0c1ec054 & 1) {
        D_0c0e4130 = 0;
        D_0c1ec054 &= ~1;
    }
    if (mode != 1) {
        on = 50;
        t = D_0c0e4130 % 60;
        if (D_0c1ebf50 == 1) {
            if (t < on) Put_Press_Start();
        } else {
            if (t < on) Put_Press_Start();
        }
    }
    D_0c0e4130++;
    return 1;
}

int Chk_DispCredit(int mode)
{
    if (D_0c1ec058 != 0) {
        DispCredit(mode);
        if (Start_chk(0) == 1) {
            if (D_0c1ebf58 == 7 || D_0c1ebf58 == 9) {
                if (D_0c1ebf60 >= 5) {
                    GotoMenu();
                } else {
                    return 0;
                }
            } else {
                D_0c1ebf58 = 8;
                TitleWaitSet(1);
            }
            return 1;
        }
    } else {
        if (DispCredit(mode)) {
            if (D_0c1ebf58 == 7 || D_0c1ebf58 == 9) {
                if (D_0c1ebf60 >= 5) {
                    GotoMenu();
                } else {
                    return 0;
                }
            } else {
                D_0c1ebf58 = 8;
                TitleWaitSet(1);
            }
            return 1;
        }
    }
    return 0;
}

int Start_chk(int port)
{
    int on = 0;

    if (D_0c1ebf6c[0].push & 8) on = 1;
    return on;
}

void initPlayer(void)
{
    D_0c1ec054 = 129;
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
