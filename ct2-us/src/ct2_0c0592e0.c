/* @unit 0C0592E0-0C059520 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C0592E0-0C059520: the sound request queues. From ct1_0c071260.c (Crazy Taxi 1), whose first draft came from
 * consolesplayingconsoles/crazy-taxi-decomp (European release).
 * The empty function in front belongs to this file: without its 4 bytes SHC puts the first literal pool 6 bytes later. */

extern int D_0c2b4628[3][72];       /* queues */
extern int *D_0c2b4988[3];          /* write places */
extern int *D_0c2b4994[3];          /* read places */
extern int D_0c2b49a0[3];           /* waiting */
extern int D_0c1ea840;
extern int D_0c2aa3f4[];            /* as an array: Sega loads its address into r1 */
void FUN_0c07c738(int port, int cmd, int val);
void FUN_0c07c5b8(int port, int cmd, int val);
int FUN_0c07c8be(int no);
void FUN_0c03e776(void);
void FUN_0c03e792(int a, int b);

void FUN_0c058be0(void)
{
}

void FUN_0c058be4(int all)
{
    register int i;

    for (i = 0; i < 216; i++) {
        D_0c2b4628[0][i] = 0;
    }
    for (i = 0; i < 3; i++) {
        D_0c2b4994[i] = D_0c2b4988[i] = D_0c2b4628[i];
        D_0c2b49a0[i] = 0;
    }
    FUN_0c07c738(0, 0xA6, 0);
    FUN_0c07c738(1, 0xA6, 0);
    FUN_0c07c738(2, 0xA6, 0);
    FUN_0c07c738(3, 0xA6, 0);
    FUN_0c07c5b8(0, 0x1100A0, 0);
    if (!all) FUN_0c07c5b8(1, 0x1100A0, 0);
    FUN_0c07c5b8(2, 0x1100A0, 0);
    FUN_0c07c5b8(3, 0x1100A0, 0);
    FUN_0c07c5b8(4, 0x1100A0, 0);
    FUN_0c07c5b8(5, 0x1100A0, 0);
    FUN_0c07c5b8(6, 0x1100A0, 0);
    FUN_0c07c5b8(7, 0x1100A0, 0);
    FUN_0c07c5b8(0, 0x1A0, 127);
    FUN_0c03e776();
    FUN_0c03e792(8, 1);
}

int FUN_0c058ca6(int no, int ch)
{
    if (D_0c1ea840 == 1 && D_0c2aa3f4[0] == 0) {
        if (*D_0c2b4988[ch] == 0) {
            *D_0c2b4988[ch] = no;
            D_0c2b49a0[ch]++;
            D_0c2b4988[ch]++;
            if (D_0c2b4988[ch] - D_0c2b4628[ch] >= 72) D_0c2b4988[ch] = D_0c2b4628[ch];
        } else return 0;
    }
    return 1;
}

void FUN_0c058d4e(void)
{
    int i, ret, n;

    for (i = 0; i < 3; i++) {
        while (D_0c2b49a0[i] > 0) {
            ret = FUN_0c07c8be(*D_0c2b4994[i]);
            if (ret == -1) break;
            *D_0c2b4994[i] = 0;
            D_0c2b49a0[i]--;
            D_0c2b4994[i]++;
            n = D_0c2b4994[i] - D_0c2b4628[i];
            if (n >= 72 || n <= -72) {
                D_0c2b4994[i] = D_0c2b4628[i];
            }
        }
        if (ret == -1) break;
    }
    for (i = 144; i < 216; i++) {
        D_0c2b4628[0][i] = 0;
    }
}
