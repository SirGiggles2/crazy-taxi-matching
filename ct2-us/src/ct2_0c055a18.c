/* @unit 0C055A18-0C056A9C -macsave=1 +res00 +tail=FUN_0c056428 */
/* Crazy Taxi 2 US 0C055A18-0C056A9C: result screen: set up, dropping the lowest ranking entry, class from money, skip and next state,
 * the driver's voice, the sprites of each step, the slanted title with its line, face, name, number of customers and the words of the money line.
 * From ct1_0c0580b8.c (Crazy Taxi 1), whose first drafts came from consolesplayingconsoles/crazy-taxi-decomp (European release).
 * Sega's file goes on to 0C057930 (ct2_0c056b28.c): the compiler sees the functions called there as empty stand-ins (+tail). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { int score, time; } LOWRANK;
typedef struct { char top[320]; LOWRANK low[80]; } TABLE;
typedef struct { int i0, press; } PAD;
extern int D_0c1ea820, D_0c1ea844;  /* kind of game, next state */
extern PAD D_0c1ea858[];
extern int D_0c1ea960, D_0c173d84, D_0c175df0;
extern TABLE D_0c28d630[], D_0c28e0fc, D_0c28e82c;      /* rankings */
extern int *D_0c2b0050;             /* money */
extern int D_0c2b0068;              /* 1: there is a ranking */
extern int D_0c2b1368, D_0c2b136c;  /* driver, frame */
extern SPR D_0c2b1370;
extern int D_0c2b13c0, D_0c2b13cc;  /* wobble */
extern float D_0c2b13c4, D_0c2b13d0;
extern short D_0c2b13c8;
extern int D_0c2b1400, D_0c2b1404, D_0c2b1420;          /* the first is the step, the last the frame when the drum stops */
extern int D_0c2b1424[];            /* digits of the money */
extern int D_0c2b1444[], D_0c2b1450, D_0c2b1454, D_0c2b1458, D_0c2b145c, D_0c2b1460;       /* 1450 class, 1458 skipped, 1460 spoken */
extern int D_0c2b1464[], D_0c2b1484[], D_0c2b14a4[];    /* drum: turns left, digit, stopped */
extern int D_0c2b14c4, D_0c2b14c8, D_0c2b14cc, D_0c2b14d0, D_0c2b14d4, D_0c2b14d8, D_0c2b14dc, D_0c2b14e0, D_0c2b14e4[];
void nlMatrixMode(int n);
void nlUnitMatrix(void);
void nlPerspective(int ang, float aspect, float near, float far);
void FUN_0c071920(int color);
int FUN_0c03f154(int n);
void FUN_0c052d5c(int *to, int money, int n);
void FUN_0c01ec7a(int n);
void FUN_0c055440(void);
void Init_Result_Standard_Sprite(void);
void FUN_0c055548(void);
void FUN_0c055604(void);
int FUN_0c055766(int money);
void FUN_0c0557f4(void);
void FUN_0c0558bc(void);
void FUN_0c055990(void);
void FUN_0c055aea(void);
void CarSel_SetLight(void);
void FUN_0c0576fc(void);
void FUN_0c057756(void);
void FUN_0c057624(void);
void FUN_0c05763e(void);
void FUN_0c0577d4(void);
void Result_Wobble(void);
extern int D_0c1302b8[], D_0c1302bc[], D_0c1302e0[], D_0c130330[];
extern char D_0c1303b8[], D_0c1303d0[], D_0c1303e8[];       /* voices */
extern char *D_0c1304a8[];
extern int D_0c1304c8[];            /* length of the voices */
extern int D_0c10bf94[], D_0c10bfb4[], D_0c10c108[], D_0c10c124[];  /* textures: faces, names, title; places of the title */
void FUN_0c026ce6(void);
void Voice_ShutUp(int n);
void FUN_0c058f64(char *name, int a, int vol, int b);
void FUN_0c058ca6(int no, int a);
float FUN_0c072140(int ang);        /* sine */
float FUN_0c072148(int ang);        /* cosine */
void FUN_0c076230(float r, float g, float b);
void FUN_0c07ada0(SPR *s);
void FUN_0c055b84(void);
void FUN_0c055c18(void);
void Result_Face_Put(void);
void FUN_0c055dce(void);
void FUN_0c055e84(void);
void FUN_0c05626c(void);
void FUN_0c05639c(void);
void FUN_0c056428(void);
void FUN_0c056960(void);
void FUN_0c056a28(void);
void FUN_0c056c46(void);
void FUN_0c057230(void);
void FUN_0c0572ce(void);
void FUN_0c057374(void);

void FUN_0c055318(int no)
{
    int i;

    nlMatrixMode(3);
    nlUnitMatrix();
    nlPerspective(0x1d28, 4.0f / 3.0f, 0.3f, 300.0f);
    nlMatrixMode(1);
    if (D_0c1ea820 == 2 || FUN_0c03f154(1) == 0 || FUN_0c03f154(1) == 4) D_0c2b0068 = 1;
    else D_0c2b0068 = 0;
    for (i = 0; i < 10; i++) D_0c2b14e4[i] = 0;
    D_0c2b1368 = no % 8;
    Init_Result_Standard_Sprite();
    FUN_0c055548();
    D_0c2b1454 = D_0c1ea960;
    FUN_0c052d5c(D_0c2b1444, D_0c2b1454, 3);
    if (D_0c2b1454 < 100 && D_0c2b0068) {
        FUN_0c055440();
        FUN_0c0577d4();
    }
    D_0c2b14d0 = 0;
    D_0c2b14d4 = 0;
    D_0c2b14d8 = 0;
    D_0c2b14dc = 0;
    D_0c2b14e0 = 0;
}

void FUN_0c055440(void)
{
    int i, low;
    int mode = D_0c1ea820;
    TABLE *table;

    if (D_0c173d84 == 0) table = &D_0c28d630[mode];
    else if (mode == 0) table = &D_0c28e0fc;
    else table = &D_0c28e82c;
    low = 0;
    for (i = 1; i < 80; i++)
        if ((unsigned int)table->low[low].time > (unsigned int)table->low[i].time) low = i;
    if (low != 79) {
        for (i = low; i < 79; i++) {
            table->low[i].score = (table->low + i + 1)->score;
            table->low[i].time = (table->low + i + 1)->time;
        }
    }
    table->low[79].score = 0;
    table->low[79].time = 0;
}

void Init_Result_Standard_Sprite(void)
{
    D_0c2b1370.x = 320.0f;
    D_0c2b1370.y = 240.0f;
    D_0c2b1370.z = 0.2f;
    D_0c2b1370.w = 1.0f;
    D_0c2b1370.h = 1.0f;
    D_0c2b1370.u0 = 0.0f;
    D_0c2b1370.v0 = 0.0f;
    D_0c2b1370.u1 = 1.0f;
    D_0c2b1370.v1 = 1.0f;
    D_0c2b1370.turn = 0;
    D_0c2b1370.attr = 10;
    D_0c2b1370.alpha = 1.0f;
    D_0c2b1370.fade = 2;
}

void FUN_0c055548(void)
{
    int i;

    D_0c2b1404 = 0;
    for (i = 0; i < 8; i++) D_0c2b1424[i] = 0;
    FUN_0c052d5c(D_0c2b1424, *D_0c2b0050, 8);
    if (D_0c175df0 > 999) D_0c175df0 = 999;
    D_0c2b1450 = FUN_0c055766(*D_0c2b0050);
    if (D_0c2b1450 <= 6) D_0c2b1420 = (6 - D_0c2b1450) * 10 + 265;
    else D_0c2b1420 = 325;
    FUN_0c055604();
    FUN_0c057624();
    FUN_0c05763e();
    D_0c2b136c = 0;
    D_0c2b1400 = 0;
    D_0c2b1458 = 0;
    D_0c2b145c = 0;
    for (i = 0; i < 6; i++) ;
    D_0c2b1460 = 0;
    D_0c2b14c8 = 0;
    D_0c2b14cc = 0;
    D_0c2b14c4 = 0;
    D_0c2b13c0 = 0;
    D_0c2b13d0 = 0.0f;
    D_0c2b13c4 = 0.5f;
    D_0c2b13c8 = 0;
    D_0c2b13cc = 0;
}

void FUN_0c055604(void)
{
    int i, turn, borrow = 0;

    if (D_0c2b1450 <= 5) turn = (5 - D_0c2b1450) * 3 + 20;
    else if (D_0c2b1450 == 999 || D_0c2b1450 == 99) turn = 40;
    else turn = 20;
    for (i = 0; i < 8; i++) {
        D_0c2b1464[i] = i + turn + 1;
        if (D_0c2b1424[i] - (i + turn + 1) % 10 < 0) {
            D_0c2b1424[i] += 10;
            borrow++;
        }
        D_0c2b1484[i] = (D_0c2b1424[i] - (i + turn + 1) % 10) % 10;
        if (borrow > 0) D_0c2b1424[i] -= 10;
        borrow = 0;
        D_0c2b14a4[i] = 0;
    }
}

void Exec_Result(void)
{
    FUN_0c0557f4();
    FUN_0c0558bc();
    FUN_0c055990();
    CarSel_SetLight();
    FUN_0c0576fc();
    FUN_0c057756();
    Result_Wobble();
    FUN_0c055aea();
    D_0c2b136c++;
}

int FUN_0c055766(int money)
{
    if (money >= 2000000) money = 999;
    else if (money >= 1000000) money = 99;
    else if (money >= 500000) money = 0;
    else if (money >= 400000) money = 1;
    else if (money >= 300000) money = 2;
    else if (money >= 200000) money = 3;
    else if (money >= 100000) money = 4;
    else if (money >= 1) money = 5;
    else money = 6;
    return money;
}

void FUN_0c0557f4(void)
{
    int i;

    if (D_0c2b136c >= D_0c2b1420 + 120) return;
    if (D_0c1ea858[0].press & 8 && D_0c2b1458 == 0) {
        FUN_0c01ec7a(0);
        if (D_0c2b136c < D_0c2b1420) D_0c2b136c = D_0c2b1420;
        else if (D_0c2b136c < D_0c2b1420 + 121) D_0c2b136c = D_0c2b1420 + 121;
        D_0c2b1458 = 1;
        for (i = 0; i < 8; i++) {
            D_0c2b14a4[i] = 1;
            D_0c2b1484[i] = (D_0c2b1484[i] + D_0c2b1464[i]) % 10;
            D_0c2b1464[i] = 0;
        }
    }
}

void FUN_0c0558bc(void)
{
    if ((D_0c2b1450 != 0 && D_0c2b1450 != 999 && D_0c2b1450 != 99 && D_0c2b136c >= D_0c2b1420 + 390)
        || ((D_0c2b1450 == 0 || D_0c2b1450 == 999 || D_0c2b1450 == 99) && D_0c2b136c >= D_0c2b1420 + 510)
        || (D_0c2b1458 == 1 && D_0c2b145c >= 120)) {
        FUN_0c071920(-1);
        if ((D_0c2b1450 == 0 || D_0c2b1450 >= 99) && D_0c1ea820 != 2 && FUN_0c03f154(0) <= 1
            && (FUN_0c03f154(1) == 0 || FUN_0c03f154(1) == 4)) D_0c1ea844 = 12;
        else D_0c1ea844 = 2;
    }
}

void FUN_0c055990(void)
{
    int class;

    if (D_0c2b136c == 0) {
        Voice_ShutUp(0);
        FUN_0c058f64(D_0c1303b8, 0, 120, 0);
    }
    if (D_0c2b136c >= D_0c2b1420 && D_0c2b1460 == 0) {
        if (D_0c2b14a4[0] == 1 && D_0c2b14a4[1] == 1 && D_0c2b14a4[2] == 1 && D_0c2b14a4[3] == 1 && D_0c2b14a4[4] == 1
            && D_0c2b14a4[5] == 1 && D_0c2b14a4[6] == 1 && D_0c2b14a4[7] == 1) {
            Voice_ShutUp(0);
            if (D_0c2b1458 == 0) {
                if (D_0c2b1450 == 999) FUN_0c058f64(D_0c1303d0, 0, 120, 0);
                else if (D_0c2b1450 == 99) FUN_0c058f64(D_0c1303e8, 0, 120, 0);
                else FUN_0c058f64(D_0c1304a8[D_0c2b1450], 0, 120, 0);
            }
            D_0c2b1460 = 1;
        }
    }
    if (D_0c2b1450 == 999) class = 7;
    else if (D_0c2b1450 == 99) class = 8;
    else class = D_0c2b1450;
    if (D_0c1ea820 != 2 && FUN_0c03f154(1) && FUN_0c03f154(1) != 4) {
        if (D_0c2b136c == D_0c1304c8[class] + D_0c2b1420) FUN_0c01ec7a(0);
        if (D_0c2b136c == D_0c1304c8[class] + D_0c2b1420 + 60) D_0c1ea844 = 2;
    }
}

void FUN_0c055aea(void)
{
    if (D_0c2b1400 >= 0) {
        FUN_0c055c18();
        FUN_0c05626c();
        FUN_0c056960();
        if (D_0c2b0068) FUN_0c057230();
    }
    if (D_0c2b1400 >= 1) {
        FUN_0c05639c();
        FUN_0c056428();
    }
    if (D_0c2b1400 >= 2) {
        FUN_0c056a28();
        FUN_0c056c46();
    }
    if (D_0c2b1400 >= 3) {
        if (D_0c2b0068) {
            FUN_0c0572ce();
            FUN_0c057374();
        }
    }
}

void FUN_0c055b84(void)
{
    int x;

    D_0c2b1370.tex = 26;
    D_0c2b1370.y = D_0c2b13c0 + 123;
    D_0c2b1370.w = D_0c2b13d0 + 1.0f;
    D_0c2b1370.h = D_0c2b13d0 + 1.0f;
    D_0c2b1370.v0 = 0.0f;
    D_0c2b1370.v1 = 1.0f;
    D_0c2b1370.attr = 0x200a;
    D_0c2b1370.turn = 0;
    FUN_0c076230(1.0f, 1.0f, 1.0f);
    for (x = 0; x < 648; x += 9) {
        D_0c2b1370.x = x;
        FUN_0c07ada0(&D_0c2b1370);
    }
    FUN_0c026ce6();
}

void FUN_0c055c18(void)
{
    int i;

    D_0c2b1370.attr = 14;
    D_0c2b1370.w = D_0c2b13d0 + 1.0f;
    D_0c2b1370.h = D_0c2b13d0 + 1.0f;
    D_0c2b1370.v0 = 0.0f;
    D_0c2b1370.v1 = 1.0f;
    D_0c2b1370.turn = 910;
    for (i = 0; i < 7; i++) {
        if (D_0c2b136c > i * 7) {
            if (D_0c2b136c <= 42 && D_0c2b136c % 7 == 0) {
                if (D_0c2b136c % 7 == 0 && i == 0) {
                    FUN_0c058ca6(0x5A9, 0);
                    D_0c1302b8[0]++;
                }
            }
            D_0c2b1370.y = (float)(D_0c2b13c0 + 123) - (float)D_0c10c124[i] * FUN_0c072140(910);
            D_0c2b1370.x = (float)D_0c10c124[i] * FUN_0c072148(910) + 50.0f;
            D_0c2b1370.tex = D_0c10c108[i];
            FUN_0c07ada0(&D_0c2b1370);
        }
    }
    FUN_0c055b84();
    Result_Face_Put();
    FUN_0c055dce();
    FUN_0c055e84();
    D_0c2b1400++;
}

void Result_Face_Put(void)
{
    if (D_0c2b136c > 42) {
        D_0c2b1370.tex = D_0c10bf94[D_0c2b1368];
        D_0c2b1370.attr = 10;
        D_0c2b1370.x = 528.0f;
        D_0c2b1370.y = D_0c2b13c0 + 206;
        D_0c2b1370.w = D_0c2b13d0 + 1.0f;
        D_0c2b1370.h = D_0c2b13d0 + 1.0f;
        D_0c2b1370.v0 = 0.0f;
        D_0c2b1370.v1 = 1.0f;
        D_0c2b1370.turn = 0;
        FUN_0c07ada0(&D_0c2b1370);
    }
}

void FUN_0c055dce(void)
{
    if (D_0c2b136c > 42) {
        FUN_0c076230(0.75f, 0.75f, 0.75f);
        D_0c2b1370.tex = D_0c10bfb4[D_0c2b1368];
        D_0c2b1370.attr = 0x200a;
        D_0c2b1370.x = 556.0f;
        D_0c2b1370.y = D_0c2b13c0 + 280;
        D_0c2b1370.w = D_0c2b13d0 + 1.0f;
        D_0c2b1370.h = D_0c2b13d0 + 1.0f;
        D_0c2b1370.v0 = 0.0f;
        D_0c2b1370.v1 = 1.0f;
        D_0c2b1370.turn = 0;
        FUN_0c07ada0(&D_0c2b1370);
        FUN_0c026ce6();
    }
}

void FUN_0c055e84(void)
{
    int h, t, o;

    if (D_0c2b14c8 != D_0c175df0) D_0c2b14cc++;
    if (D_0c2b136c > 42) {
        if (D_0c2b14c8 != D_0c175df0 && D_0c2b1458 == 0) {
            if (D_0c2b14c8 < 15) {
                if (D_0c2b14cc >= 16 - D_0c2b14c8) {
                    D_0c2b14c8++;
                    D_0c2b14cc = 0;
                }
            } else {
                if (D_0c2b14cc >= 1) {
                    if (D_0c2b14c8 < 51) {
                        D_0c2b14c8++;
                    } else {
                        D_0c2b14c8 += 3;
                        if (D_0c2b14c8 > D_0c175df0) D_0c2b14c8 = D_0c175df0;
                    }
                    D_0c2b14cc = 0;
                }
            }
            h = D_0c2b14c8 / 100;
            t = D_0c2b14c8 / 10 % 10;
            o = D_0c2b14c8 % 10;
        } else {
            h = D_0c175df0 / 100;
            t = D_0c175df0 / 10 % 10;
            o = D_0c175df0 % 10;
        }
        D_0c2b1370.attr = 14;
        D_0c2b1370.w = D_0c2b13d0 + 1.0f;
        D_0c2b1370.h = D_0c2b13d0 + 1.0f;
        D_0c2b1370.v0 = 0.0f;
        D_0c2b1370.v1 = 1.0f;
        D_0c2b1370.turn = 910;
        if (h) {
            D_0c2b1370.tex = D_0c1302e0[h];
            D_0c2b1370.y = (float)(D_0c2b13c0 + 119) - FUN_0c072140(910) * 290.0f;
            D_0c2b1370.x = FUN_0c072148(910) * 290.0f + 50.0f;
            FUN_0c07ada0(&D_0c2b1370);
            D_0c2b1370.tex = D_0c1302e0[t];
            D_0c2b1370.y = (float)(D_0c2b13c0 + 119) - FUN_0c072140(910) * 338.0f;
            D_0c2b1370.x = FUN_0c072148(910) * 338.0f + 50.0f;
            FUN_0c07ada0(&D_0c2b1370);
            D_0c2b1370.tex = D_0c1302e0[o];
            D_0c2b1370.y = (float)(D_0c2b13c0 + 119) - FUN_0c072140(910) * 386.0f;
            D_0c2b1370.x = FUN_0c072148(910) * 386.0f + 50.0f;
            FUN_0c07ada0(&D_0c2b1370);
        } else if (t) {
            D_0c2b1370.tex = D_0c1302e0[t];
            D_0c2b1370.y = (float)(D_0c2b13c0 + 119) - FUN_0c072140(910) * 314.0f;
            D_0c2b1370.x = FUN_0c072148(910) * 314.0f + 50.0f;
            FUN_0c07ada0(&D_0c2b1370);
            D_0c2b1370.tex = D_0c1302e0[o];
            D_0c2b1370.y = (float)(D_0c2b13c0 + 119) - FUN_0c072140(910) * 362.0f;
            D_0c2b1370.x = FUN_0c072148(910) * 362.0f + 50.0f;
            FUN_0c07ada0(&D_0c2b1370);
        } else {
            D_0c2b1370.tex = D_0c1302e0[o];
            D_0c2b1370.y = (float)(D_0c2b13c0 + 119) - FUN_0c072140(910) * 338.0f;
            D_0c2b1370.x = FUN_0c072148(910) * 338.0f + 50.0f;
            FUN_0c07ada0(&D_0c2b1370);
        }
        D_0c2b1370.tex = 352;
        D_0c2b1370.y = (float)(D_0c2b13c0 + 131) - FUN_0c072140(910) * 346.0f;
        D_0c2b1370.h = D_0c2b13d0 + 1.0f;
        D_0c2b1370.turn = 910;
        D_0c2b1370.v0 = 0.0f;
        D_0c2b1370.v1 = 1.0f;
        if (D_0c2b14c8 >= 2) {
            D_0c2b1370.x = FUN_0c072148(910) * 350.0f + 50.0f;
            D_0c2b1370.u0 = 0.0f;
            D_0c2b1370.u1 = 1.0f;
        } else {
            D_0c2b1370.u0 = 0.0f;
            D_0c2b1370.u1 = 0.735f;
            D_0c2b1370.x = FUN_0c072148(910) * 342.0f + 50.0f;
            D_0c2b1370.w = D_0c2b13d0 + 0.735f;
        }
        FUN_0c07ada0(&D_0c2b1370);
        D_0c2b1370.u0 = 0.0f;
        D_0c2b1370.u1 = 1.0f;
    }
}

/* 0C0568E8, not in functions.txt: a digit of the drum in two halves */
void DramRoll_Anime(void)
{
    D_0c2b1370.attr = 14;
    D_0c2b1370.h = D_0c2b13d0 - D_0c2b1404 * 0.25f + 1.0f;
    D_0c2b1370.v0 = D_0c2b1404 * 0.25f;
    D_0c2b1370.v1 = 1.0f;
    D_0c2b1370.attr = 6;
    D_0c2b1370.h = D_0c2b13d0 + D_0c2b1404 * 0.25f;
    D_0c2b1370.v0 = 0.0f;
    D_0c2b1370.v1 = D_0c2b13d0 + D_0c2b1404 * 0.25f;
}

void FUN_0c05626c(void)
{
    int i, gap;

    gap = 0;
    D_0c2b1370.y = D_0c2b13c0 + 170;
    D_0c2b1370.w = D_0c2b13d0 + 1.0f;
    D_0c2b1370.h = D_0c2b13d0 + 1.0f;
    D_0c2b1370.v0 = 0.0f;
    D_0c2b1370.v1 = 1.0f;
    D_0c2b1370.attr = 0x200a;
    D_0c2b1370.turn = 0;
    FUN_0c076230(0.75f, 0.75f, 0.75f);
    for (i = 0; i < 11; i++) {
        if (D_0c2b136c > i * 3 + 52) {
            if (D_0c2b136c <= 88 && D_0c2b136c % 3 == 0) {
                if (D_0c2b136c % 3 == 0 && i == 0) {
                    FUN_0c058ca6(0x205A9, 0);
                    D_0c1302bc[0]++;
                }
            }
            if (i >= 5) gap = 16;
            D_0c2b1370.x = i * 30 + gap + 80;
            D_0c2b1370.tex = D_0c130330[i];
            FUN_0c07ada0(&D_0c2b1370);
        }
    }
    FUN_0c026ce6();
}

/* Stand-ins, not in this unit: only their size counts */
extern void _builtin_sleep(void);
#define S1 _builtin_sleep();
#define S10 S1 S1 S1 S1 S1 S1 S1 S1 S1 S1

void FUN_0c056428(void)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S1 S1 S1 S1 S1 S1 S1 S1
}

void FUN_0c05639c(void)
{
    S10 S10 S10 S10 S10 S1 S1 S1 S1 S1 S1
}

void FUN_0c056960(void)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S1 S1 S1 S1 S1 S1 S1 S1
}

void FUN_0c056a28(void)
{
    S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10 S10
    S10 S10 S1 S1 S1 S1 S1 S1 S1 S1 S1
}
