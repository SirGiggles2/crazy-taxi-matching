/* @unit 0C054420-0C055A18 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C054420-0C055A18: the fare board in the corner of the screen: its state machine (it pops up, opens a second row,
   slides out and goes away again), the money that is added to the total, the sprites of its frame,
   and the numbers on it: the total, the fare of the ride going on, and the place in the ranking, from a table of 100 scores. */

typedef struct {
    int no;                     /* 00 */
    float x, y, z;              /* 04 */
    float sx, sy;               /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int ang;                    /* 28 */
    float alpha;                /* 2C */
    int fade, flag;             /* 30 */
    char pad[0x18];             /* 38 */
} SPR;

typedef struct {
    char pad0[0x20];
    int total;                  /* 20: all money earned */
    int w24;
    int fare;                   /* 28: money to be added at the end of a fare */
    int bonus;                  /* 2C: money to be added at once */
    int tip;                    /* 30 */
} GS;

typedef struct {
    int money;                  /* 00 */
    int p4, p8, pc;
} BEST;

typedef struct {
    int money;                  /* 00 */
    unsigned int date;          /* 04: probably when; the entry with the smallest is left out */
} LAST;

typedef struct {                /* saved scores of one kind of game */
    BEST best[20];              /* 000: the first 20 places */
    LAST last[80];              /* 140: places 21 to 100 */
} RECORD;

extern float D_0c2b1008;        /* offset of the board */
extern float D_0c2b100c;
extern float D_0c2b1010;        /* and its speed */
extern float D_0c2b1014;
extern float D_0c2b1018;        /* 0 to 1: the board grows */
extern float D_0c2b101c;        /* 0 to 1: the second row opens */
extern float D_0c2b1020;        /* 0 to 1: the board gets wider */
extern int D_0c2b1024;          /* time the board stays small */
extern int D_0c2b1028;          /* frames in the last phase */
extern int D_0c2b102c;
extern int D_0c2b1030;
extern int D_0c2b1034;          /* money shown */
extern int D_0c2b103c;
extern int D_0c2b1040;          /* phase: 0 off, 1 fare, 2 bonus, 3 total */
extern int D_0c2b1044;          /* how far the board is open */
extern SPR D_0c2b1048;
extern SPR D_0c2b1098;
extern GS D_0c1eada4;
extern int D_0c1eae0c;

extern int D_0c1ea820, D_0c173d84;      /* kind of game */
extern RECORD D_0c28d630[], D_0c28e0fc, D_0c28e82c;
extern int D_0c2b1038;                  /* place shown */
extern SPR D_0c2b10e8, D_0c2b1138;
extern int D_0c2b11d8[100];             /* the money of all 100 places */
extern int D_0c1ea960;                  /* place reached */

/* pictures: ten digits, 10 the point, 11 the comma, 12 a digit left blank, 13 a comma left blank */
extern int D_0c10c02c[], D_0c10c064[], D_0c10c09c[];
extern int D_0c10c0d0[];                /* digits of the place */
extern int D_0c10c0f8[];                /* st, nd, rd, th */

float _builtin_fabsf(float x);
void FUN_0c0503d4(void);
void FUN_0c058ca6(int voice, int n);
void FUN_0c07ada0(SPR *spr);

void FUN_0c054052(void);
void FUN_0c05407e(void);
void FUN_0c0540fc(void);
void FUN_0c0544cc(void);
void FUN_0c054504(void);
void FUN_0c054c24(void);
void FUN_0c054c7c(void);
void FUN_0c054f24(void);
void FUN_0c054f54(void);
int FUN_0c0552a8(void);

void FUN_0c053d20(void)
{
    D_0c2b1040 = 0;
    D_0c2b1044 = 0;
    D_0c2b101c = 0.0f;
    D_0c2b1020 = 0.0f;
    D_0c2b1018 = 0.0f;
    D_0c2b1024 = 300;
    D_0c2b1028 = 0;
    D_0c2b102c = 0;
    D_0c2b1030 = 0;
    D_0c2b103c = 0;
    D_0c2b1008 = 0.0f;
    D_0c2b100c = 0.0f;
    D_0c2b1010 = 0.0f;
    D_0c2b1014 = 0.0f;
    FUN_0c05407e();
    FUN_0c0544cc();
    FUN_0c054c24();
    FUN_0c054f24();
}

void FUN_0c053d70(void)
{
    int n;

    D_0c2b1008 += D_0c2b1010;
    D_0c2b100c += D_0c2b1014;
    if (_builtin_fabsf(D_0c2b1008) < 1.0f) {
        D_0c2b1008 = D_0c2b1010 = 0.0f;
    }
    if (_builtin_fabsf(D_0c2b100c) < 1.0f) {
        D_0c2b100c = D_0c2b1014 = 0.0f;
    }
    D_0c2b1010 *= 0.7f;
    D_0c2b1014 *= 0.7f;
    D_0c2b1008 *= 0.7f;
    D_0c2b100c *= 0.7f;
    switch (D_0c2b1040) {
    case 0:
        return;
        break;                  /* never reached, but it decides scratch registers */
    case 1:
        if (D_0c2b1044 == 0) {
            D_0c2b1024--;
            if (D_0c2b1024 < 0) D_0c2b1044 = 1;
            D_0c2b1018 += 0.08f;
            if (D_0c2b1018 >= 1.0f) D_0c2b1018 = 1.0f;
        }
        if (D_0c2b1044 == 2) {
            D_0c2b101c -= 0.2f;
            if (D_0c2b101c <= 0.0f) {
                D_0c2b101c = 0.0f;
                D_0c2b1014 = -5.0f;
                D_0c2b1044 = 1;
            }
        }
        break;
    case 2:
        if (D_0c2b1044 == 1) {
            D_0c2b101c += 0.2f;
            if (D_0c2b101c >= 1.0f) {
                D_0c2b101c = 1.0f;
                D_0c2b1044 = 2;
            }
        }
        break;
    case 3:
        if (D_0c2b1044 == 2) {
            D_0c2b1020 += 0.2f;
            if (D_0c2b1020 >= 1.0f) {
                D_0c2b1020 = 1.0f;
                D_0c2b1044 = 3;
            }
        } else {
            D_0c2b1028++;
            n = D_0c2b1028;
            if (D_0c2b1020 > 0.0f) {
                if (D_0c1eae0c == 0) {
                    if (n == 170) FUN_0c058ca6(0xf04a9, 0);
                }
                if (D_0c2b1028 > 170) {
                    D_0c2b1020 -= 0.2f;
                    if (D_0c2b1020 < 0.0f) {
                        D_0c2b1020 = 0.0f;
                        if (D_0c1eae0c == 0) D_0c2b1010 = 5.0f;
                        D_0c2b1028 = 0;
                    }
                }
            } else if (n > 30) {
                D_0c2b1044 = 2;
                FUN_0c054052();
            }
        }
        break;
    }
    FUN_0c0540fc();
    FUN_0c054504();
    FUN_0c054c7c();
    FUN_0c054f54();
}

/* the bonus of a stunt */
void FUN_0c053f6a(void)
{
    if (D_0c2b1040 == 3 || D_0c2b1044 == 3) {
        D_0c2b1034 = 0;
        D_0c2b1034 += D_0c1eada4.bonus;
        D_0c1eada4.bonus = 0;
        D_0c2b1040 = 2;
        D_0c2b1044 = 1;
        D_0c2b1020 = 0.0f;
    } else if (D_0c2b1040 != 1 || D_0c2b1044 != 1) {
        D_0c2b1034 = 0;
        D_0c2b1034 += D_0c1eada4.bonus;
        D_0c1eada4.bonus = 0;
        D_0c2b1040 = 2;
        D_0c2b1044 = 1;
    } else {
        D_0c2b1034 = 0;
        D_0c2b1034 += D_0c1eada4.bonus;
        D_0c1eada4.bonus = 0;
        D_0c2b1040 = 2;
    }
    FUN_0c058ca6(0xe04a9, 0);
}

void FUN_0c053fde(void)
{
    FUN_0c058ca6(0xe04a9, 0);
    D_0c2b1040 = 1;
}

/* the end of a fare: everything goes to the total */
void FUN_0c053ff2(void)
{
    D_0c2b1034 += D_0c1eada4.fare;
    D_0c2b1034 += D_0c1eada4.tip;
    if (D_0c2b1034 > 9999999) D_0c2b1034 = 9999999;
    D_0c1eada4.fare = 0;
    D_0c1eada4.tip = 0;
    D_0c1eada4.total += D_0c2b1034;
    if (D_0c1eada4.total > 99999999) D_0c1eada4.total = 99999999;
    D_0c2b1028 = 0;
    D_0c2b1040 = 3;
    if (D_0c1eae0c == 0) {
        FUN_0c0552a8();
        FUN_0c058ca6(0xe04a9, 0);
    }
}

void FUN_0c054052(void)
{
    D_0c2b1040 = 1;
    FUN_0c058ca6(0xf04a9, 0);
    FUN_0c0503d4();
}

void FUN_0c054068(void)
{
    D_0c2b1040 = 1;
    FUN_0c058ca6(0xf04a9, 0);
    FUN_0c0503d4();
}

void FUN_0c05407e(void)
{
    SPR *p = &D_0c2b1048;

    p->z = 0.3f;
    p->sx = 1.0f;
    p->sy = 1.0f;
    p->u0 = 0.0f;
    p->v0 = 0.0f;
    p->u1 = 1.0f;
    p->v1 = 1.0f;
    p->ang = 0;
    p->flag = 10;
    p->alpha = 1.0f;
    p->fade = 2;
}

/* the frame: a middle part, two rows and the corners */
void FUN_0c0540fc(void)
{
    if (D_0c2b1044 == 0) {
        D_0c2b1048.x = D_0c2b1008 + 512.0f;
        D_0c2b1048.sx = D_0c2b1018 * 13.0f;
        D_0c2b1048.y = D_0c2b100c + 32.0f;
        D_0c2b1048.no = 335;
        FUN_0c07ada0(&D_0c2b1048);
        D_0c2b1048.y = D_0c2b100c + 72.0f;
        D_0c2b1048.no = 340;
        FUN_0c07ada0(&D_0c2b1048);
        D_0c2b1048.y = D_0c2b100c + 52.0f;
        D_0c2b1048.sx = D_0c2b1018 * 1.0f;
        D_0c2b1048.x = D_0c2b1008 - D_0c2b1018 * 112.0f + 512.0f;
        D_0c2b1048.no = 332;
        FUN_0c07ada0(&D_0c2b1048);
        D_0c2b1048.x = D_0c2b1008 + D_0c2b1018 * 112.0f + 512.0f;
        D_0c2b1048.no = 337;
        FUN_0c07ada0(&D_0c2b1048);
        D_0c2b1048.y = D_0c2b100c + 32.0f;
        D_0c2b1048.x = D_0c2b1008 + D_0c2b1018 * 112.0f + 512.0f;
        D_0c2b1048.no = 336;
        FUN_0c07ada0(&D_0c2b1048);
        D_0c2b1048.x = D_0c2b1008 - D_0c2b1018 * 112.0f + 512.0f;
        D_0c2b1048.no = 334;
        FUN_0c07ada0(&D_0c2b1048);
        D_0c2b1048.y = D_0c2b100c + 72.0f;
        D_0c2b1048.x = D_0c2b1008 + D_0c2b1018 * 112.0f + 512.0f;
        D_0c2b1048.no = 331;
        FUN_0c07ada0(&D_0c2b1048);
        D_0c2b1048.x = D_0c2b1008 - D_0c2b1018 * 112.0f + 512.0f;
        D_0c2b1048.no = 339;
        FUN_0c07ada0(&D_0c2b1048);
    } else {
        if ((D_0c2b1040 > 2 || D_0c2b1044 > 2) && D_0c1eae0c == 0) {
            D_0c2b1048.x = D_0c2b1008 - D_0c2b1020 * 48.0f + 512.0f;
            D_0c2b1048.sx = D_0c2b1020 * 6.0f + 13.0f;
        } else {
            D_0c2b1048.x = D_0c2b1008 + 512.0f;
            D_0c2b1048.sx = 13.0f;
        }
        D_0c2b1048.y = D_0c2b100c + 32.0f;
        D_0c2b1048.no = 335;
        FUN_0c07ada0(&D_0c2b1048);
        if (D_0c2b1040 <= 1 && D_0c2b1044 <= 1) D_0c2b1048.y = D_0c2b100c + 72.0f;
        else D_0c2b1048.y = D_0c2b100c + D_0c2b101c * 32.0f + 72.0f;
        D_0c2b1048.no = 340;
        FUN_0c07ada0(&D_0c2b1048);
        D_0c2b1048.y = D_0c2b100c + 52.0f;
        D_0c2b1048.sx = 1.0f;
        if ((D_0c2b1040 > 2 || D_0c2b1044 > 2) && D_0c1eae0c == 0) D_0c2b1048.x = D_0c2b1008 - D_0c2b1020 * 86.0f + 400.0f;
        else D_0c2b1048.x = D_0c2b1008 + 400.0f;
        D_0c2b1048.no = 332;
        FUN_0c07ada0(&D_0c2b1048);
        D_0c2b1048.x = D_0c2b1008 + 624.0f;
        D_0c2b1048.no = 337;
        FUN_0c07ada0(&D_0c2b1048);
        if (D_0c2b1040 > 1 || D_0c2b1044 > 1) {
            D_0c2b1048.y = D_0c2b100c + D_0c2b101c * 32.0f + 52.0f;
            if ((D_0c2b1040 > 2 || D_0c2b1044 > 2) && D_0c1eae0c == 0) D_0c2b1048.x = D_0c2b1008 - D_0c2b1020 * 86.0f + 400.0f;
            else D_0c2b1048.x = D_0c2b1008 + 400.0f;
            D_0c2b1048.no = 333;
            FUN_0c07ada0(&D_0c2b1048);
            D_0c2b1048.x = D_0c2b1008 + 624.0f;
            D_0c2b1048.no = 338;
            FUN_0c07ada0(&D_0c2b1048);
        }
        D_0c2b1048.y = D_0c2b100c + 32.0f;
        D_0c2b1048.x = D_0c2b1008 + 624.0f;
        D_0c2b1048.no = 336;
        FUN_0c07ada0(&D_0c2b1048);
        if ((D_0c2b1040 > 2 || D_0c2b1044 > 2) && D_0c1eae0c == 0) D_0c2b1048.x = D_0c2b1008 - D_0c2b1020 * 86.0f + 400.0f;
        else D_0c2b1048.x = D_0c2b1008 + 400.0f;
        D_0c2b1048.no = 334;
        FUN_0c07ada0(&D_0c2b1048);
        if (D_0c2b1040 > 1 || D_0c2b1044 > 1) D_0c2b1048.y = D_0c2b100c + D_0c2b101c * 32.0f + 72.0f;
        else D_0c2b1048.y = D_0c2b100c + 72.0f;
        D_0c2b1048.x = D_0c2b1008 + 624.0f;
        D_0c2b1048.no = 331;
        FUN_0c07ada0(&D_0c2b1048);
        if ((D_0c2b1040 > 2 || D_0c2b1044 > 2) && D_0c1eae0c == 0) D_0c2b1048.x = D_0c2b1008 - D_0c2b1020 * 86.0f + 400.0f;
        else D_0c2b1048.x = D_0c2b1008 + 400.0f;
        D_0c2b1048.no = 339;
        FUN_0c07ada0(&D_0c2b1048);
    }
}

void FUN_0c0544cc(void)
{
    SPR *p = &D_0c2b1098;

    p->z = 0.21f;
    p->sx = 1.0f;
    p->sy = 1.0f;
    p->u0 = 0.0f;
    p->v0 = 0.0f;
    p->u1 = 1.0f;
    p->v1 = 1.0f;
    p->ang = 0;
    p->flag = 10;
    p->alpha = 1.0f;
    p->fade = 2;
}

/* The total: count it up and draw it. */
void FUN_0c054504(void)
{
    int on = 0;
    int n;
    int val;
    int *tbl;

    if (D_0c2b1030 > 0) {
        if (D_0c2b1030 < 100) {
            D_0c2b102c++;
            D_0c2b1034--;
        } else {
            D_0c2b102c += D_0c2b1030 / 80;
            D_0c2b1034 -= D_0c2b1030 / 80;
        }
        if (D_0c2b1034 < 0) D_0c2b1034 = 0;
        if (D_0c2b102c >= D_0c1eada4.total) {
            D_0c2b1030 = 0;
            D_0c2b102c = D_0c1eada4.total;
            FUN_0c058ca6(0x1204A9, 0);
        }
    } else if (D_0c1eada4.total > D_0c2b102c) {
        D_0c2b1030 = D_0c1eada4.total - D_0c2b102c;
        FUN_0c058ca6(0x1104A9, 0);
    }
    val = D_0c2b102c;
    if (D_0c2b1044 == 0) {
        if (D_0c2b1024 < 180) {
            if (D_0c2b1024 > 50 && D_0c2b1024 % 40 == 0) FUN_0c058ca6(0xD04A9, 0);
            val = 88888888;
            if (D_0c2b1024 < 60) tbl = D_0c10c064;
            else if (D_0c2b1024 < 80) tbl = D_0c10c02c;
            else if (D_0c2b1024 < 100) tbl = D_0c10c064;
            else if (D_0c2b1024 < 120) tbl = D_0c10c02c;
            else if (D_0c2b1024 < 140) tbl = D_0c10c064;
            else if (D_0c2b1024 < 160) tbl = D_0c10c02c;
            else tbl = D_0c10c064;
        } else {
            tbl = D_0c10c09c;
            if (D_0c2b1024 < 310 && D_0c2b1024 >= 220) {
                if (D_0c2b1024 % 10 == 0) FUN_0c058ca6(0xC04A9, 0);
            }
            if (D_0c2b1024 < 220) val = 888888888;
            else if (D_0c2b1024 < 230) val = 888888880;
            else if (D_0c2b1024 < 240) val = 888888800;
            else if (D_0c2b1024 < 250) val = 888888000;
            else if (D_0c2b1024 < 260) val = 888880000;
            else if (D_0c2b1024 < 270) val = 888800000;
            else if (D_0c2b1024 < 280) val = 888000000;
            else if (D_0c2b1024 < 290) val = 880000000;
            else if (D_0c2b1024 < 300) val = 800000000;
            else val = 0;
        }
        D_0c2b1098.y = D_0c2b100c + 52.0f;
        D_0c2b1098.sx = D_0c2b1018;
        n = val / 10000000 % 10;
        if (on || n != 0) {
            D_0c2b1098.no = tbl[n];
            on = 1;
        } else {
            D_0c2b1098.no = tbl[12];
        }
        D_0c2b1098.x = D_0c2b1008 - D_0c2b1018 * 32.0f + 512.0f;
        FUN_0c07ada0(&D_0c2b1098);
        n = val / 1000000 % 10;
        if (on || n != 0) {
            D_0c2b1098.no = tbl[n];
            on = 1;
        }
        D_0c2b1098.x = D_0c2b1008 - D_0c2b1018 * 16.0f + 512.0f;
        FUN_0c07ada0(&D_0c2b1098);
        n = val / 100000 % 10;
        if (on || n != 0) {
            D_0c2b1098.no = tbl[n];
            on = 1;
        }
        D_0c2b1098.x = D_0c2b1008 + D_0c2b1018 * 0.0f + 512.0f;
        FUN_0c07ada0(&D_0c2b1098);
        n = val / 10000 % 10;
        if (on || n != 0) {
            D_0c2b1098.no = tbl[n];
            on = 1;
        }
        D_0c2b1098.x = D_0c2b1008 + D_0c2b1018 * 24.0f + 512.0f;
        FUN_0c07ada0(&D_0c2b1098);
        n = val / 1000 % 10;
        if (on || n != 0) {
            D_0c2b1098.no = tbl[n];
            on = 1;
        }
        D_0c2b1098.x = D_0c2b1008 + D_0c2b1018 * 40.0f + 512.0f;
        FUN_0c07ada0(&D_0c2b1098);
        n = val / 100 % 10;
        D_0c2b1098.x = D_0c2b1008 + D_0c2b1018 * 56.0f + 512.0f;
        D_0c2b1098.no = tbl[n];
        FUN_0c07ada0(&D_0c2b1098);
        n = val / 10 % 10;
        D_0c2b1098.x = D_0c2b1008 + D_0c2b1018 * 80.0f + 512.0f;
        D_0c2b1098.no = tbl[n];
        FUN_0c07ada0(&D_0c2b1098);
        n = val % 10;
        D_0c2b1098.x = D_0c2b1008 + D_0c2b1018 * 96.0f + 512.0f;
        D_0c2b1098.no = tbl[n];
        FUN_0c07ada0(&D_0c2b1098);
        D_0c2b1098.x = D_0c2b1008 + D_0c2b1018 * 12.0f + 512.0f;
        D_0c2b1098.no = tbl[11];
        FUN_0c07ada0(&D_0c2b1098);
        D_0c2b1098.x = D_0c2b1008 + D_0c2b1018 * 68.0f + 512.0f;
        D_0c2b1098.no = tbl[10];
        FUN_0c07ada0(&D_0c2b1098);
        D_0c2b1098.x = D_0c2b1008 - D_0c2b1018 * 72.0f + 512.0f;
        D_0c2b1098.no = 329;
        FUN_0c07ada0(&D_0c2b1098);
        D_0c2b1098.sx = 1.0f;
    } else {
        if (D_0c2b1040 <= 1 || D_0c2b1040 == 3) tbl = D_0c10c02c;
        else tbl = D_0c10c064;
        D_0c2b1098.y = D_0c2b100c + 52.0f;
        n = val / 10000000 % 10;
        if (on || n != 0) {
            D_0c2b1098.no = tbl[n];
            on = 1;
        } else {
            D_0c2b1098.no = tbl[12];
        }
        D_0c2b1098.x = D_0c2b1008 + 480.0f;
        FUN_0c07ada0(&D_0c2b1098);
        n = val / 1000000 % 10;
        if (on || n != 0) {
            D_0c2b1098.no = tbl[n];
            on = 1;
        }
        D_0c2b1098.x = D_0c2b1008 + 496.0f;
        FUN_0c07ada0(&D_0c2b1098);
        n = val / 100000 % 10;
        if (on || n != 0) {
            D_0c2b1098.no = tbl[n];
            on = 1;
        }
        D_0c2b1098.x = D_0c2b1008 + 512.0f;
        FUN_0c07ada0(&D_0c2b1098);
        n = val / 10000 % 10;
        if (on || n != 0) {
            D_0c2b1098.no = tbl[n];
            on = 1;
        }
        D_0c2b1098.x = D_0c2b1008 + 536.0f;
        FUN_0c07ada0(&D_0c2b1098);
        n = val / 1000 % 10;
        if (on || n != 0) {
            D_0c2b1098.no = tbl[n];
            on = 1;
        }
        D_0c2b1098.x = D_0c2b1008 + 552.0f;
        FUN_0c07ada0(&D_0c2b1098);
        n = val / 100 % 10;
        D_0c2b1098.x = D_0c2b1008 + 568.0f;
        D_0c2b1098.no = tbl[n];
        FUN_0c07ada0(&D_0c2b1098);
        n = val / 10 % 10;
        D_0c2b1098.x = D_0c2b1008 + 592.0f;
        D_0c2b1098.no = tbl[n];
        FUN_0c07ada0(&D_0c2b1098);
        n = val % 10;
        D_0c2b1098.x = D_0c2b1008 + 608.0f;
        D_0c2b1098.no = tbl[n];
        FUN_0c07ada0(&D_0c2b1098);
        D_0c2b1098.x = D_0c2b1008 + 524.0f;
        if (val >= 100000) D_0c2b1098.no = tbl[11];
        else D_0c2b1098.no = tbl[13];
        FUN_0c07ada0(&D_0c2b1098);
        D_0c2b1098.x = D_0c2b1008 + 580.0f;
        D_0c2b1098.no = tbl[10];
        FUN_0c07ada0(&D_0c2b1098);
        D_0c2b1098.x = D_0c2b1008 + 440.0f;
        D_0c2b1098.no = 329;
        FUN_0c07ada0(&D_0c2b1098);
    }
}

/* Set up the picture for the fare. */
void FUN_0c054c24(void)
{
    D_0c2b10e8.z = 0.23f;
    D_0c2b10e8.sx = 1.0f;
    D_0c2b10e8.sy = 1.0f;
    D_0c2b10e8.u0 = 0.0f;
    D_0c2b10e8.v0 = 0.0f;
    D_0c2b10e8.u1 = 1.0f;
    D_0c2b10e8.v1 = 1.0f;
    D_0c2b10e8.ang = 0;
    D_0c2b10e8.flag = 10;
    D_0c2b10e8.alpha = 1.0f;
    D_0c2b10e8.fade = 2;
}

/* The fare: add the new money to it and draw it. */
void FUN_0c054c7c(void)
{
    int on = 0;
    int n;
    int val;
    int *tbl;

    if (D_0c2b1040 > 1 || D_0c2b1044 > 1) {
        if (D_0c2b1040 != 3) {
            D_0c2b1034 += D_0c1eada4.fare;
            D_0c2b1034 += D_0c1eada4.tip;
            if (D_0c2b1034 > 9999999) D_0c2b1034 = 9999999;
            D_0c1eada4.fare = 0;
            D_0c1eada4.tip = 0;
        }
        val = D_0c2b1034;
        tbl = D_0c10c02c;
        D_0c2b10e8.y = D_0c2b100c + D_0c2b101c * 32.0f + 52.0f;
        n = val / 1000000 % 10;
        if (on || n != 0) {
            D_0c2b10e8.no = tbl[n];
            on = 1;
        } else {
            D_0c2b10e8.no = 324;
        }
        D_0c2b10e8.x = D_0c2b1008 + 496.0f;
        FUN_0c07ada0(&D_0c2b10e8);
        n = val / 100000 % 10;
        if (on || n != 0) {
            D_0c2b10e8.no = tbl[n];
            on = 1;
        }
        D_0c2b10e8.x = D_0c2b1008 + 512.0f;
        FUN_0c07ada0(&D_0c2b10e8);
        n = val / 10000 % 10;
        if (on || n != 0) {
            D_0c2b10e8.no = tbl[n];
            on = 1;
        }
        D_0c2b10e8.x = D_0c2b1008 + 536.0f;
        FUN_0c07ada0(&D_0c2b10e8);
        n = val / 1000 % 10;
        if (on || n != 0) {
            D_0c2b10e8.no = tbl[n];
            on = 1;
        }
        D_0c2b10e8.x = D_0c2b1008 + 552.0f;
        FUN_0c07ada0(&D_0c2b10e8);
        n = val / 100 % 10;
        D_0c2b10e8.x = D_0c2b1008 + 568.0f;
        D_0c2b10e8.no = tbl[n];
        FUN_0c07ada0(&D_0c2b10e8);
        n = val / 10 % 10;
        D_0c2b10e8.x = D_0c2b1008 + 592.0f;
        D_0c2b10e8.no = tbl[n];
        FUN_0c07ada0(&D_0c2b10e8);
        n = val % 10;
        D_0c2b10e8.x = D_0c2b1008 + 608.0f;
        D_0c2b10e8.no = tbl[n];
        FUN_0c07ada0(&D_0c2b10e8);
        D_0c2b10e8.x = D_0c2b1008 + 524.0f;
        if (val >= 100000) D_0c2b10e8.no = tbl[11];
        else D_0c2b10e8.no = tbl[13];
        FUN_0c07ada0(&D_0c2b10e8);
        D_0c2b10e8.x = D_0c2b1008 + 580.0f;
        D_0c2b10e8.no = tbl[10];
        FUN_0c07ada0(&D_0c2b10e8);
        D_0c2b10e8.x = D_0c2b1008 + 440.0f;
        D_0c2b10e8.no = 327;
        FUN_0c07ada0(&D_0c2b10e8);
        D_0c2b10e8.x = D_0c2b1008 + 480.0f;
        D_0c2b10e8.no = 328;
        FUN_0c07ada0(&D_0c2b10e8);
    }
}

/* Set up the picture for the ranking. */
void FUN_0c054f24(void)
{
    D_0c2b1138.sx = 1.0f;
    D_0c2b1138.sy = 1.0f;
    D_0c2b1138.u0 = 0.0f;
    D_0c2b1138.v0 = 0.0f;
    D_0c2b1138.u1 = 1.0f;
    D_0c2b1138.v1 = 1.0f;
    D_0c2b1138.ang = 0;
    D_0c2b1138.flag = 10;
    D_0c2b1138.alpha = 1.0f;
    D_0c2b1138.fade = 2;
}

/* The ranking: count the place down to the one reached and draw it. */
void FUN_0c054f54(void)
{
    int on = 0;
    int n;
    int place;

    if (D_0c1eae0c == 0 && D_0c2b1040 > 2) {
        if (D_0c2b103c > 0) {
            if (D_0c2b103c / 60 < 1) D_0c2b1038--;
            else D_0c2b1038 -= D_0c2b103c / 50;
            if (D_0c1ea960 >= D_0c2b1038) {
                D_0c2b103c = 0;
                D_0c2b1038 = D_0c1ea960;
                FUN_0c058ca6(0x1004A9, 0);
            }
        } else if (D_0c2b1028 > 40) {
            if (D_0c1ea960 < D_0c2b1038) D_0c2b103c = D_0c2b1038 - D_0c1ea960;
        }
        D_0c2b1138.z = 0.28f;
        D_0c2b1138.y = D_0c2b100c + 68.0f;
        D_0c2b1138.x = D_0c2b1008 - D_0c2b1020 * 88.0f + 440.0f;
        D_0c2b1138.no = 318;
        FUN_0c07ada0(&D_0c2b1138);
        D_0c2b1138.x = D_0c2b1008 - D_0c2b1020 * 88.0f + 488.0f;
        D_0c2b1138.no = 319;
        FUN_0c07ada0(&D_0c2b1138);
        if (D_0c2b1020 >= 1.0f) {
            D_0c2b1138.z = 0.27f;
            place = D_0c2b1038;
            if (place > 99) place = 99;
            n = place / 10 % 10;
            if (n != 0) {
                if (n == 1) on = 1;
                D_0c2b1138.no = D_0c10c0d0[n];
                D_0c2b1138.x = D_0c2b1008 + 339.0f;
                FUN_0c07ada0(&D_0c2b1138);
            }
            n = place % 10;
            D_0c2b1138.no = D_0c10c0d0[n];
            D_0c2b1138.x = D_0c2b1008 + 371.0f;
            FUN_0c07ada0(&D_0c2b1138);
            if (on || place > 3) n = 3;
            else n = place - 1;
            D_0c2b1138.no = D_0c10c0f8[n];
            D_0c2b1138.x = D_0c2b1008 + 395.0f;
            D_0c2b1138.y = D_0c2b100c + 88.0f;
            FUN_0c07ada0(&D_0c2b1138);
        }
        D_0c2b1138.z = 0.26f;
        D_0c2b1138.y = D_0c2b100c + 44.0f;
        D_0c2b1138.x = D_0c2b1008 - D_0c2b1020 * 88.0f + 440.0f;
        D_0c2b1138.no = 330;
        FUN_0c07ada0(&D_0c2b1138);
    }
}

/* Make the list of 100 scores for this kind of game: the best 20, then the last 80 without the one with the smallest date. */
void FUN_0c0551a0(void)
{
    RECORD *rec;
    int i;
    int old;
    int kind = D_0c1ea820;

    if (D_0c173d84 == 0) rec = &D_0c28d630[kind];
    else if (kind == 0) rec = &D_0c28e0fc;
    else rec = &D_0c28e82c;
    for (i = 0; i < 20; i++) D_0c2b11d8[i] = rec->best[i].money;
    old = 0;
    for (i = 1; i < 80; i++) {
        if (rec->last[old].date > rec->last[i].date) old = i;
    }
    for (i = 0; i <= old - 1; i++) D_0c2b11d8[i + 20] = rec->last[i].money;
    if (old != 79) {
        for (i = old; i < 79; i++) (&D_0c2b11d8[i])[20] = (&rec->last[i])[1].money;
    }
    D_0c2b11d8[99] = 0;
    D_0c2b1038 = 100;
    D_0c1ea960 = 100;
}

/* Look up the place of the money earned so far; 1 when there is a new place, 0 when it stays as it is or is not in the list. */
int FUN_0c0552a8(void)
{
    int last;
    int i;
    int place;

    last = place = D_0c2b1038;
    if (last == 100) last = 99;
    for (i = 0; i < place; i++) {
        if (D_0c1eada4.total > D_0c2b11d8[i]) {
            if ((i + 1 == last && place != 100) || i + 1 == 100) return 0;
            D_0c1ea960 = i + 1;
            return 1;
        }
    }
    return 0;
}
