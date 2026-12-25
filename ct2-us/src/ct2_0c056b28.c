/* @unit 0C056B28-0C057930 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C056B28-0C057930: result screen: the money and its rolling digits, CLASS, its line and letter, and the
 * two special classes.
 * From ct1_0c05900c.c and ct1_0c0596a8.c (Crazy Taxi 1), whose first drafts came from
 * consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
extern SPR D_0c2b1370;
extern int D_0c2b136c, D_0c2b13c0, D_0c2b13cc;
extern short D_0c2b13c8;
extern float D_0c2b13c4, D_0c2b13d0;
extern int D_0c2b1400, D_0c2b1404, D_0c2b1420, D_0c2b1450, D_0c2b1458, D_0c2b145c, D_0c2b14c4, D_0c2b14d0, D_0c2b14d4, D_0c2b14dc;
extern int D_0c2b1424[], D_0c2b1464[], D_0c2b1484[], D_0c2b14a4[], D_0c2b14c0[], D_0c2b14e8[], D_0c2b14ec[];
extern int D_0c1302c0[], D_0c1302c4[], D_0c1302c8[], D_0c1302cc[];
extern int D_0c130308[], D_0c13035c[], D_0c130370[], D_0c1304ec[], D_0c130500[];
void FUN_0c026ce6(void);
void FUN_0c076230(float r, float g, float b);
void FUN_0c07ada0(SPR *s);
void FUN_0c058ca6(int no, int a);
void FUN_0c0565d6(void);
int FUN_0c0568fc(int no);
void FUN_0c056e00(void);
void FUN_0c057064(void);

void FUN_0c056428(void)
{
    FUN_0c076230(0.0f, 0.0f, 0.0f);
    if (D_0c2b136c > 88) {
        if (D_0c2b136c == 89) {
            FUN_0c058ca6(0x104A9, 0);
            D_0c1302c0[0]++;
        }
        if (D_0c2b14c0[0] == 1 && D_0c2b14d0 == 0) {
            FUN_0c058ca6(0x204A9, 0);
            D_0c1302c4[0]++;
            D_0c2b14d0 = 1;
        }
        D_0c2b1370.tex = 434;
        D_0c2b1370.attr = 0x200a;
        D_0c2b1370.x = 80.0f;
        D_0c2b1370.y = D_0c2b13c0 + 222;
        D_0c2b1370.w = D_0c2b13d0 + 1.0f;
        D_0c2b1370.h = D_0c2b13d0 + 1.0f;
        D_0c2b1370.v0 = 0.0f;
        D_0c2b1370.v1 = 1.0f;
        D_0c2b1370.turn = 0;
        FUN_0c07ada0(&D_0c2b1370);
        FUN_0c0565d6();
        D_0c2b1370.attr = 0x200a;
        if (D_0c2b1424[7] != 0 || D_0c2b1424[6] != 0 || D_0c2b1424[5] != 0) {
            D_0c2b1370.tex = 433;
            D_0c2b1370.x = 214.0f;
            D_0c2b1370.y = D_0c2b13c0 + 238;
            D_0c2b1370.w = D_0c2b13d0 + 1.0f;
            D_0c2b1370.h = D_0c2b13d0 + 1.0f;
            D_0c2b1370.v0 = 0.0f;
            D_0c2b1370.v1 = 1.0f;
            D_0c2b1370.turn = 0;
            FUN_0c07ada0(&D_0c2b1370);
        }
        D_0c2b1370.tex = 435;
        D_0c2b1370.x = 332.0f;
        D_0c2b1370.y = D_0c2b13c0 + 238;
        D_0c2b1370.w = D_0c2b13d0 + 1.0f;
        D_0c2b1370.h = D_0c2b13d0 + 1.0f;
        D_0c2b1370.v0 = 0.0f;
        D_0c2b1370.v1 = 1.0f;
        FUN_0c07ada0(&D_0c2b1370);
        D_0c2b1400++;
    }
    FUN_0c076230(1.0f, 1.0f, 1.0f);
}

void FUN_0c0565d6(void)
{
    int i, dx;

    D_0c2b1404 = (D_0c2b1404 + 1) % 4;
    if (D_0c2b1404 == 0) {
        for (i = 0; i < 8; i++) {
            if (D_0c2b1464[i] > 0) {
                D_0c2b1464[i]--;
                D_0c2b1484[i] = (D_0c2b1484[i] + 1) % 10;
            } else if (D_0c2b14a4[i] == 0) {
                FUN_0c058ca6(0x304A9, 0);
                D_0c1302c8[0]++;
                D_0c2b14a4[i] = 1;
            }
        }
    }
    D_0c2b1370.w = 1.0f;
    for (i = 0; i < 8; i++) {
        if (i >= 5) dx = -4;
        if (i <= 4) dx = 16;
        if (i <= 1) dx = 32;
        if (FUN_0c0568fc(i) == 1) {
            D_0c2b1370.tex = D_0c130308[D_0c2b1484[i]];
            D_0c2b1370.attr = 0x200a;
            D_0c2b1370.v0 = 0.0f;
            D_0c2b1370.v1 = 1.0f;
            if (D_0c2b14a4[i] == 0) {
                D_0c2b1370.h = D_0c2b13d0 + D_0c2b1404 * 0.05f + 0.85f;
                D_0c2b1370.w = D_0c2b13d0 + D_0c2b1404 * 0.05f + 0.85f;
            } else {
                D_0c2b1370.h = 1.0f;
                D_0c2b1370.w = 1.0f;
            }
            D_0c2b1370.x = (7 - i) * 34 + dx + 122;
            D_0c2b1370.y = D_0c2b13c0 + 224;
            D_0c2b1370.turn = 0;
            FUN_0c07ada0(&D_0c2b1370);
            if (D_0c2b14a4[i] == 0) {
                D_0c2b1370.z = 0.25f;
                D_0c2b1370.tex = D_0c130308[(D_0c2b1484[i] + 1) % 10];
                D_0c2b1370.attr = 0x200a;
                D_0c2b1370.h = D_0c2b13d0 + D_0c2b1404 * 0.05f + 0.7f;
                D_0c2b1370.w = D_0c2b13d0 + D_0c2b1404 * 0.05f + 0.7f;
                D_0c2b1370.v0 = 0.0f;
                D_0c2b1370.v1 = 1.0f;
                D_0c2b1370.alpha = D_0c2b1404 * 0.1f + 0.6f;
                FUN_0c07ada0(&D_0c2b1370);
            }
            if (D_0c2b14a4[i] == 0) {
                D_0c2b1370.z = 0.3f;
                D_0c2b1370.tex = D_0c130308[(D_0c2b1484[i] + 2) % 10];
                D_0c2b1370.attr = 0x200a;
                D_0c2b1370.h = D_0c2b13d0 + D_0c2b1404 * 0.05f + 0.55f;
                D_0c2b1370.w = D_0c2b13d0 + D_0c2b1404 * 0.05f + 0.55f;
                D_0c2b1370.v0 = 0.0f;
                D_0c2b1370.v1 = 1.0f;
                D_0c2b1370.alpha = D_0c2b1404 * 0.1f + 0.2f;
                FUN_0c07ada0(&D_0c2b1370);
            }
            D_0c2b1370.alpha = 1.0f;
            D_0c2b1370.z = 0.2f;
        }
    }
    if (D_0c2b136c < D_0c2b1420 && D_0c2b14a4[D_0c2b14c4] == 1) D_0c2b14c4++;
}

int FUN_0c0568fc(int no)
{
    if (D_0c2b14a4[no] == 0) return 1;
    switch (no) {
    case 0:
        return 1;
    case 1:
        return 1;
    case 2:
        return 1;
    case 3:
        if (D_0c2b1424[3]) return 1;
    case 4:
        if (D_0c2b1424[4]) return 1;
    case 5:
        if (D_0c2b1424[5]) return 1;
    case 6:
        if (D_0c2b1424[6]) return 1;
    case 7:
        if (D_0c2b1424[7]) return 1;
        return 0;
    }
}

void FUN_0c056960(void)
{
    int i;

    D_0c2b1370.attr = 0x200a;
    FUN_0c076230(0.75f, 0.75f, 0.75f);
    for (i = 0; i < 5; i++) {
        if (D_0c2b136c > i * 3 + 52) {
            D_0c2b1370.tex = D_0c13035c[i];
            D_0c2b1370.x = i * 30 + 98;
            D_0c2b1370.y = D_0c2b13c0 + 328;
            D_0c2b1370.w = D_0c2b13d0 + 1.0f;
            D_0c2b1370.h = D_0c2b13d0 + 1.0f;
            D_0c2b1370.v0 = 0.0f;
            D_0c2b1370.v1 = 1.0f;
            D_0c2b1370.turn = 0;
            FUN_0c07ada0(&D_0c2b1370);
        }
    }
    FUN_0c026ce6();
}

void FUN_0c056a28(void)
{
    int i;

    if (D_0c2b136c > 88) {
        D_0c2b1370.tex = 94;
        D_0c2b1370.y = D_0c2b13c0 + 444;
        D_0c2b1370.w = D_0c2b13d0 + 1.0f;
        D_0c2b1370.h = D_0c2b13d0 + 1.0f;
        D_0c2b1370.v0 = 0.0f;
        D_0c2b1370.v1 = 1.0f;
        D_0c2b1370.turn = 0;
        D_0c2b1370.attr = 10;
        for (i = 0; i < 10; i++) {
            D_0c2b1370.x = i * 17 + 70;
            FUN_0c07ada0(&D_0c2b1370);
        }
        D_0c2b1370.z = 0.2f;
        D_0c2b1370.w = D_0c2b13d0 + 1.0f;
        D_0c2b1370.h = D_0c2b13d0 + 1.0f;
        D_0c2b1370.v0 = 0.0f;
        D_0c2b1370.v1 = 1.0f;
        D_0c2b1370.attr = 0x200a;
        FUN_0c076230(0.75f, 0.75f, 0.75f);
        D_0c2b1370.x = 108.0f;
        D_0c2b1370.y = D_0c2b13c0 + 384;
        D_0c2b1370.tex = 402;
        FUN_0c07ada0(&D_0c2b1370);
        D_0c2b1370.x = 172.0f;
        D_0c2b1370.y = D_0c2b13c0 + 384;
        D_0c2b1370.tex = 403;
        FUN_0c07ada0(&D_0c2b1370);
        D_0c2b1370.x = 236.0f;
        D_0c2b1370.y = D_0c2b13c0 + 384;
        D_0c2b1370.tex = 404;
        FUN_0c07ada0(&D_0c2b1370);
        D_0c2b1370.x = 108.0f;
        D_0c2b1370.y = D_0c2b13c0 + 448;
        D_0c2b1370.tex = 405;
        FUN_0c07ada0(&D_0c2b1370);
        D_0c2b1370.x = 172.0f;
        D_0c2b1370.y = D_0c2b13c0 + 448;
        D_0c2b1370.tex = 406;
        FUN_0c07ada0(&D_0c2b1370);
        D_0c2b1370.x = 220.0f;
        D_0c2b1370.y = D_0c2b13c0 + 432;
        D_0c2b1370.tex = 407;
        FUN_0c07ada0(&D_0c2b1370);
        D_0c2b1370.z = 0.2f;
        D_0c2b1370.attr = 10;
        D_0c2b1370.tex = 484;
        D_0c2b1370.x = 276.0f;
        D_0c2b1370.y = D_0c2b13c0 + 436;
        D_0c2b1370.w = D_0c2b13d0 + 1.0f;
        D_0c2b1370.h = D_0c2b13d0 + 1.0f;
        D_0c2b1370.v0 = 0.0f;
        D_0c2b1370.v1 = 1.0f;
        FUN_0c07ada0(&D_0c2b1370);
        FUN_0c076230(1.0f, 1.0f, 1.0f);
    }
}

void FUN_0c056c46(void)
{
    if (D_0c2b136c > D_0c2b1420) {
        if (D_0c2b14a4[0] == 1 && D_0c2b14a4[1] == 1 && D_0c2b14a4[2] == 1 && D_0c2b14a4[3] == 1 && D_0c2b14a4[4] == 1
            && D_0c2b14a4[5] == 1 && D_0c2b14a4[6] == 1 && D_0c2b14a4[7] == 1) {
            if (D_0c2b1458 == 1) D_0c2b145c++;
            if (D_0c2b136c == D_0c2b1420 + 1) {
                FUN_0c058ca6(0x405A9, 0);
                D_0c1302cc[0]++;
                D_0c2b13cc = 1;
            }
            if (D_0c2b1450 == 999) {
                FUN_0c056e00();
            } else if (D_0c2b1450 == 99) {
                FUN_0c076230(0.75f, 0.0f, 0.0f);
                FUN_0c057064();
                FUN_0c026ce6();
            } else {
                D_0c2b1370.tex = D_0c130370[D_0c2b1450];
                D_0c2b1370.x = 164.0f;
                D_0c2b1370.y = D_0c2b13c0 + 396;
                D_0c2b1370.w = D_0c2b13d0 + 1.0f;
                D_0c2b1370.h = D_0c2b13d0 + 1.0f;
                D_0c2b1370.v0 = 0.0f;
                D_0c2b1370.v1 = 1.0f;
                D_0c2b1370.turn = 0;
                FUN_0c07ada0(&D_0c2b1370);
            }
        } else {
            D_0c2b136c = D_0c2b1420;
        }
    }
}

void FUN_0c056d8e(void)
{
    FUN_0c076230(0.0f, 0.0f, 0.0f);
    D_0c2b1370.attr = 0x200a;
    D_0c2b1370.y = D_0c2b13c0 + 413;
    D_0c2b1370.w = D_0c2b13d0 + 1.0f;
    D_0c2b1370.h = D_0c2b13d0 + 1.0f;
    D_0c2b1370.v0 = 0.0f;
    D_0c2b1370.v1 = 1.0f;
    D_0c2b1370.turn = 0;
    D_0c2b1370.tex = 341;
    D_0c2b1370.x = 100.0f;
    FUN_0c07ada0(&D_0c2b1370);
    D_0c2b1370.tex = 342;
    D_0c2b1370.x = 228.0f;
    FUN_0c07ada0(&D_0c2b1370);
}

void FUN_0c056e00(void)
{
    int i;

    FUN_0c076230(0.75f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        if (D_0c2b14dc > i * 7) {
            if (D_0c2b14dc < 56 && D_0c2b14dc % 7 == 0) {
                FUN_0c058ca6(0x5A9, 0);
                D_0c2b14e8[0]++;
                D_0c2b13cc = 1;
                D_0c2b13c8 = 0;
                D_0c2b13c4 = 0.5f;
                D_0c2b13d0 = 0.0f;
            }
            if (i < 5) {
                D_0c2b1370.tex = D_0c1304ec[i];
                if (i > 2) D_0c2b1370.x = (i - 2) * 32 - (i - 2) * 4 + i * 2 + 156;
                else D_0c2b1370.x = (i - 2) * 32 + i * 2 + 156;
                D_0c2b1370.attr = 0x200a;
                D_0c2b1370.y = D_0c2b13c0 + 396;
                D_0c2b1370.z = 0.15f;
                D_0c2b1370.w = D_0c2b13d0 + 1.0f;
                D_0c2b1370.h = D_0c2b13d0 + 1.0f;
                D_0c2b1370.v0 = 0.0f;
                D_0c2b1370.v1 = 1.0f;
                D_0c2b1370.turn = 0;
                FUN_0c07ada0(&D_0c2b1370);
            } else {
                D_0c2b1370.attr = 10;
                D_0c2b1370.tex = 493;
                D_0c2b1370.x = (i - 4) * 16 + 230;
                D_0c2b1370.y = D_0c2b13c0 + 395;
                D_0c2b1370.w = D_0c2b13d0 + 0.4f;
                D_0c2b1370.h = D_0c2b13d0 + 1.5f;
                D_0c2b1370.u0 = 0.6f;
                D_0c2b1370.u1 = 1.0f;
                D_0c2b1370.turn = 0;
                FUN_0c07ada0(&D_0c2b1370);
            }
            D_0c2b1370.w = D_0c2b13d0 + 1.0f;
            D_0c2b1370.h = D_0c2b13d0 + 1.0f;
            D_0c2b1370.u0 = 0.0f;
        }
    }
    if (D_0c2b14dc >= 61) {
        if (D_0c2b14dc == 61) {
            D_0c2b14ec[0]++;
            FUN_0c058ca6(0x105A9, 0);
            D_0c2b13cc = 1;
            D_0c2b13c8 = 0;
            D_0c2b13c4 = 0.5f;
            D_0c2b13d0 = 0.0f;
        }
        FUN_0c056d8e();
    }
    D_0c2b14dc++;
    D_0c2b1370.z = 0.2f;
    FUN_0c026ce6();
}

void FUN_0c057064(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (D_0c2b14d4 > i * 7) {
            if (D_0c2b14d4 < 49 && D_0c2b14d4 % 7 == 0) {
                FUN_0c058ca6(0x5A9, 0);
                D_0c2b14e8[0]++;
                D_0c2b13cc = 1;
                D_0c2b13c8 = 0;
                D_0c2b13c4 = 0.5f;
                D_0c2b13d0 = 0.0f;
            }
            D_0c2b1370.tex = D_0c130500[i];
            if (i > 3) D_0c2b1370.x = (i - 2) * 32 - (i - 3) * 3 + i * 2 + 142;
            else if (i == 3) D_0c2b1370.x = (i - 2) * 32 + i * 2 + 146;
            else D_0c2b1370.x = (i - 2) * 32 + i * 2 + 156;
            D_0c2b1370.attr = 0x200a;
            D_0c2b1370.y = D_0c2b13c0 + 396;
            D_0c2b1370.z = 0.15f;
            D_0c2b1370.w = D_0c2b13d0 + 1.0f;
            D_0c2b1370.h = D_0c2b13d0 + 1.0f;
            D_0c2b1370.v0 = 0.0f;
            D_0c2b1370.v1 = 1.0f;
            D_0c2b1370.turn = 0;
            FUN_0c07ada0(&D_0c2b1370);
        }
    }
    if (D_0c2b14d4 >= 49) {
        if (D_0c2b14d4 == 49) {
            D_0c2b14ec[0]++;
            FUN_0c058ca6(0x105A9, 0);
            D_0c2b13cc = 1;
            D_0c2b13c8 = 0;
            D_0c2b13c4 = 0.5f;
            D_0c2b13d0 = 0.0f;
        }
        FUN_0c056d8e();
    }
    D_0c2b1370.z = 0.2f;
    D_0c2b14d4++;
}
