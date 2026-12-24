/* @unit 0C05F5E8-0C05F820 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05F5E8-0C05F820: the small screen of the memory card: the walking logo, and the load and save pictures
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int i0[12]; int *info; } PERIPHERAL;

extern int D_0c2a7440, D_0c2a7444, D_0c2a7488;
extern int D_0c2a7448[], D_0c2a7468[];
extern int D_0c131028, D_0c13102c;
extern char D_0c0d1b78[], D_0c0d1c3c[], D_0c0d1d00[], D_0c0d1dc4[];
void lcdInit(void);
void lcdFillData(int data, int port);
void lcdSetData(char *data, int x, int y, int mode, int port);
void lcdSync(int port);
PERIPHERAL *pdGetPeripheral(int port);
void Set_LCDLogoFlag(void);
void Exec_LCDLogoDemo(void);

void Init_LCD(void)
{
    int i;

    lcdInit();
    for (i = 0; i < 8; i++) {
        D_0c2a7448[i] = 0;
        D_0c2a7468[i] = 120;
    }
    D_0c2a7444 = 0;
    D_0c2a7488 = 0;
    Set_LCDLogoFlag();
}

void Exec_LCD(void)
{
    if (D_0c2a7488) return;
    if ((D_0c2a7440 & 2) == 2 || (D_0c2a7440 & 4) == 4) return;
    Exec_LCDLogoDemo();
}

void LCDAccessOK(void)
{
    D_0c2a7488 = 0;
}

void DO_NOT_LCDAccess(void)
{
    D_0c2a7488 = 1;
}

void Set_LCDLogoFlag(void)
{
    D_0c2a7440 |= 1;
}

void EndVM_CTLogo(void)
{
    D_0c2a7440 &= ~1;
}

void Exec_LCDLogoDemo(void)
{
    int port = D_0c131028 * 6 + D_0c13102c;
    PERIPHERAL *p = pdGetPeripheral(port);

    if (*p->info & 4) {
        lcdFillData(0, port);
        if (D_0c2a7444 % 4 < 2) lcdSetData(D_0c0d1b78, 0, 0, 1, port);
        else lcdSetData(D_0c0d1c3c, 0, 0, 1, port);
        lcdSync(port);
    }
    if (D_0c131028 == 3 && D_0c13102c == 2) {
        D_0c2a7444++;
        if (D_0c2a7444 == 640) D_0c2a7444 = 0;
    }
    D_0c13102c++;
    if (D_0c13102c > 2) {
        D_0c13102c = 1;
        D_0c131028 = (D_0c131028 + 1) % 4;
    }
}

int Start_LoadSave(unsigned int port, int load)
{
    PERIPHERAL *p;
    int m = port % 6;

    if (m != 1 && m != 2) return 0;
    p = pdGetPeripheral(port);
    if (!(*p->info & 4)) return 0;
    if (load) D_0c2a7440 |= 4;
    else D_0c2a7440 |= 2;
    lcdFillData(0, port);
    if (load) lcdSetData(D_0c0d1dc4, 0, 0, 1, port);
    else lcdSetData(D_0c0d1d00, 0, 0, 1, port);
    lcdSync(port);
}

void End_LoadSave(int load)
{
    if (load) D_0c2a7440 &= ~4;
    else D_0c2a7440 &= ~2;
}
