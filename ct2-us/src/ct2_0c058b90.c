/* @unit 0C058B90-0C058DBC -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C058B90-0C058DBC: the small screen of the memory card: the moving logo, and the load and save pictures.
 * From ct1_0c05f5e8.c (Crazy Taxi 1), whose first draft came from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int i0[12]; int *info; } PERIPHERAL;

extern int D_0c2b15d8, D_0c2b15dc, D_0c2b1620;
extern int D_0c2b15e0[], D_0c2b1600[];
extern int D_0c130650, D_0c130654;
extern char *D_0c130644[3];         /* pictures of the logo */
extern char D_0c10c574[], D_0c10c638[];
void FUN_0c05872e(int data, int port);
void FUN_0c058782(char *data, int x, int y, int mode, int port);
void lcdSync(int port);
PERIPHERAL *pdGetPeripheral(int port);
void FUN_0c0586bc(void);
void FUN_0c0584ea(void);
void FUN_0c058518(void);

void FUN_0c058490(void)
{
    int i;

    FUN_0c0586bc();
    for (i = 0; i < 8; i++) {
        D_0c2b15e0[i] = 0;
        D_0c2b1600[i] = 120;
    }
    D_0c2b1620 = D_0c2b15dc = 0;
    FUN_0c0584ea();
}

void Exec_LCD(void)
{
    if (D_0c2b1620) return;
    if ((D_0c2b15d8 & 2) == 2) return;
    if ((D_0c2b15d8 & 4) == 4) return;
    FUN_0c058518();
}

void FUN_0c0584da(void)
{
    D_0c2b1620 = 0;
}

void FUN_0c0584e2(void)
{
    D_0c2b1620 = 1;
}

void FUN_0c0584ea(void)
{
    D_0c2b15d8 |= 1;
}

void FUN_0c0584f4(void)
{
    D_0c2b15d8 &= ~1;
}

void FUN_0c058518(void)
{
    int port = D_0c130650 * 6 + D_0c130654;
    PERIPHERAL *p = pdGetPeripheral(port);

    if (*p->info & 4) {
        FUN_0c05872e(0, port);
        FUN_0c058782(D_0c130644[(D_0c2b15dc >> 1) % 3], 0, 0, 1, port);
        lcdSync(port);
    }
    if (D_0c130650 == 3 && D_0c130654 == 2) {
        D_0c2b15dc++;
        if (D_0c2b15dc == 640) D_0c2b15dc = 0;
    }
    D_0c130654++;
    if (D_0c130654 > 2) {
        D_0c130654 = 1;
        D_0c130650 = (D_0c130650 + 1) % 4;
    }
}

int FUN_0c0585ca(unsigned int port, int load)
{
    PERIPHERAL *p;
    int m = port % 6;

    if (m != 1 && m != 2) return 0;
    p = pdGetPeripheral(port);
    if (!(*p->info & 4)) return 0;
    if (load) D_0c2b15d8 |= 4;
    else D_0c2b15d8 |= 2;
    FUN_0c05872e(0, port);
    if (load) FUN_0c058782(D_0c10c638, 0, 0, 1, port);
    else FUN_0c058782(D_0c10c574, 0, 0, 1, port);
    lcdSync(port);
}

void FUN_0c058688(int load)
{
    if (load) D_0c2b15d8 &= ~4;
    else D_0c2b15d8 &= ~2;
}
