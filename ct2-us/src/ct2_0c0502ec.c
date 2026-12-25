/* @unit 0C0502EC-0C0524D4 @data 0C10BD08-0C10BDA8 -macsave=1 +res00 +tail=FUN_0c051dd4 +asmfunc=FUN_0c04fbf0,FUN_0c04fcf4,FUN_0c050958,FUN_0c050d20 */
/* Crazy Taxi 2 US 0C0502EC-0C0524D4: set up the screen display and turn its parts on and off (names from Crazy Taxi 1 where the twin has one).
 * From ct1_0c0514e0.c, ct1_0c051d84.c, ct1_0c0522e8.c, ct1_0c0527c8.c, ct1_0c05296c.c, ct1_0c054a18.c, ct1_0c054f94.c and ct1_0c055528.c (first drafts from consolesplayingconsoles/crazy-taxi-decomp).
 * Sega's source file goes on behind this unit. */
/* FUN_0c04fbf0 is kept as the game's own bytes: Sega copies the address D_0c12ffac into a second register for two of the seven pointers. FUN_0c04fcf4 (Init_Time_Count) is exact, but the constants of FUN_0c04fbf0 lie behind it.
 * FUN_0c050958 (the READY and GO signs) is kept too: only the order of its saved registers differs. FUN_0c050d20 is exact, but the constants of FUN_0c050958 lie behind it. */

typedef struct {
    int tex;
    float x, y, z;
    float sx, sy;                   /* 10 */
    float u0, v0, u1, v1;           /* 18 */
    int turn;                       /* 28 */
    float alpha;                    /* 2C */
    int fade;                       /* 30 */
    int mode;                       /* 34 */
} SPRITE;

extern SPRITE D_0c2b08dc, D_0c2b092c, D_0c2b097c, D_0c2b0a1c, D_0c2b0a6c, D_0c2b0abc, D_0c2b0b0c, D_0c2b0b5c;
extern int D_0c10bc64[7], D_0c10bc80[7], D_0c10bea4[10], D_0c12ffac[], D_0c130024[], D_0c13003c[], D_0c173d84, D_0c1ea81c;
extern int D_0c1ea820, D_0c1ea850, D_0c1eae0c, D_0c2afdf8, D_0c2afdfc, D_0c2b0030, D_0c2b005c, D_0c2b0060;
extern int D_0c2b0064, D_0c2b0068, D_0c2b0be0, D_0c2b0be4, D_0c2b0be8, D_0c2b0bec, D_0c2b0bf0;
extern int D_0c2b0bfc, D_0c2b0c00, D_0c2b0c04, D_0c2b0c38, D_0c2b0c3c, D_0c2b0c40, D_0c2b0c44, D_0c2b0c48;
extern int D_0c2b0c4c, D_0c2b0c50, D_0c2b0c54, D_0c2b0c58, D_0c2b0c68, D_0c2b0c74, D_0c2b0c78, D_0c2b0c7c;
extern int D_0c2b0c80, D_0c2b0c84, D_0c2b0c88, D_0c2b0c8c, D_0c2b0c90, D_0c2b0c94, D_0c2b0c98, D_0c2b0c9c;
extern int D_0c2b0ca0, D_0c2b0ca4, D_0c2b0ca8, D_0c2b0cac[10], D_0c2b0cd4, D_0c2b0cd8, D_0c2b0cdc, D_0c2b0ce0;
extern int D_0c2b0ce4, D_0c2b0ce8;
extern int *D_0c2b0bb8, *D_0c2b0050, *D_0c2b0bac, *D_0c2b0bb0, *D_0c2b0bb4, *D_0c2b0bbc, *D_0c2b0bd4, *D_0c2b0bd8;
extern float D_0c2b0054, D_0c2b0058, D_0c2b0bc0, D_0c2b0bc4, D_0c2b0bc8, D_0c2b0bcc, D_0c2b0bd0, D_0c2b0bdc;
extern float D_0c2b0bf4, D_0c2b0c6c, D_0c2b0c70;
extern short D_0c2b0bf8, D_0c2b0c64;
extern char D_0c10bcd4[], D_0c10bce0[], D_0c10bcec[], D_0c10bd00[];

extern int D_0c2aa3f0, D_0c10becc[10], D_0c1300f8[6], D_0c130110[4];
extern int D_0c12ffc4[], D_0c12ffdc[], D_0c12fff4[], D_0c1300b0[], D_0c1300c8[], D_0c1300e0[], D_0c130054[];
int FUN_0c03f154(int a);
void FUN_0c03b324(void);
void FUN_0c053d70(void);
void FUN_0c051dd4(void);
void FUN_0c026ce6(void);
void FUN_0c076230(float r, float g, float b);
void FUN_0c052dba(SPRITE *s, int tex, float x, float y);
void FUN_0c050db0(void);
void FUN_0c051034(void);
void FUN_0c051524(void);
void Put_Remain_Time_Add(void);
extern int D_0c12ffb8[], D_0c175de8, D_0c1eadb0;

typedef struct {                /* event work of one combo line */
    char pad[20];
    float x;                    /* 14 */
    int kind;                   /* 18 */
    int num;                    /* 1C */
    int time;                   /* 20 */
} COMBO;

extern COMBO *D_0c2b0cf0;
COMBO *set_event(int size, void (*f)(COMBO *));
void nlCloseEvent(COMBO *p);
float FUN_0c02806c(char *text);                     /* pfLength */
float FUN_0c072140(int ang);                        /* nlFastSin */
void Wobble_Record_Window(void);
void FUN_0c051844(COMBO *p, int kind, int num);
void FUN_0c0518b8(COMBO *p);
void FUN_0c051c58(void);
extern void _builtin_sleep(void);
#define fabsf(x) _builtin_fabsf(x)
extern float _builtin_fabsf(float);
extern char *D_0c09e124;
void FUN_0c052d5c(int *digit, int money, int n);
void FUN_0c028196(void);
void FUN_0c0281d4(int n, int keta);
void FUN_0c027fbe(float x, float y);
void FUN_0c02842e(char *s);
void FUN_0c07ada0(SPRITE *s);
int FUN_0c03b23e(void);
void FUN_0c053d20(void);
void FUN_0c0551a0(void);
void FUN_0c053f6a(void);
void FUN_0c051e22(void);
void FUN_0c0521dc(void);
void FUN_0c05163e(void);
void hudDrawJudgement2(void);
void FUN_0c0525d8(void);
void FUN_0c05268c(void);
void FUN_0c052722(void);
void FUN_0c052866(void);
void FUN_0c052ba6(void);
void FUN_0c052c00(void);
void FUN_0c027f28(int a);
void pfSize(float x, float y);
void FUN_0c027fdc(float z);
void FUN_0c02803a(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
void pfTextPut(int x, int y, char *text);
void FUN_0c058ca6(int id, int a);
void Voice_ShutUp(int a);
void FUN_0c058f64(int *v, int a, int time, int b);
void FUN_0c058be4(int a);
void FUN_0c058e82(void);
void US_0c0502ec(void);
void FUN_0c04fbf0(void);
void FUN_0c04fc7a(void);
void FUN_0c04fc92(void);
void Init_Standard(void);
void FUN_0c04fcf4(void);
void FUN_0c04fdb4(void);
void FUN_0c04fdfc(void);
void Init_Pass_Time(void);
void FUN_0c04feb0(void);
void FUN_0c04feca(void);
void Init_Shift(void);
void Init_TimeUp(void);
void FUN_0c04fffa(void);
void FUN_0c05004e(void);
void FUN_0c050104(void);
void US_0c050a60(int *p, int n);
void US_0c050a74(int n);
void FUN_0c050386(int *a, int *b, int *c, int d, int *e);
void US_0c050aa8(void);
void FUN_0c0503b4(int *time);
void FUN_0c0503d4(void);
void FUN_0c0503e6(float x, float y);
void FUN_0c0503f0(float x, float y);
void FUN_0c0503fa(float r, float g, float b);
void FUN_0c050408(void);
void FUN_0c050440(void);
void FUN_0c050448(void);
void FUN_0c05045a(void);
void US_0c050bbc(void);
void US_0c050bc8(void);
void US_0c050bd4(int sec);
void FUN_0c0504ea(void);
void Start_Pass_Judgement(int sec);
void FUN_0c050538(void);
void FUN_0c050544(int sec);
void US_0c050c4a(void);
void FUN_0c050552(void);
void FUN_0c050596(void);
void FUN_0c050600(void);
void FUN_0c05063e(void);
void US_0c050d4a(void);
void US_0c050d8e(void);
void Start_TimeUp(void);
void FUN_0c0506c2(void);
void FUN_0c0506de(int n, int sound);
void FUN_0c050720(void);
void FUN_0c05072c(void);
void FUN_0c050740(void);
void FUN_0c05074c(int big);
void FUN_0c050958(int time);
void FUN_0c050d20(void);

void US_0c0502ec(void)
{
}

void FUN_0c04fbf0(void)
{
    int i;

    D_0c2b0bd8 = D_0c2b0bd4 = D_0c2b0bbc = D_0c2b0050 = D_0c2b0bb4 = D_0c2b0bb0 = D_0c2b0bac = D_0c12ffac;
    for (i = 0; i < 10; i++) D_0c2b0cac[i] = 0;
    D_0c2b0ca0 = 1;
    D_0c2b0ca4 = 1;
    D_0c2b0ca8 = 1;
    FUN_0c04fc92();
    Init_Standard();
    FUN_0c04fcf4();
    FUN_0c04fdfc();
    FUN_0c04feca();
    FUN_0c04feb0();
    Init_Shift();
    Init_TimeUp();
    FUN_0c04fdb4();
    FUN_0c04fffa();
    D_0c2b0060 = 0;
    D_0c2b0064 = 0;
    D_0c2b0cdc = 0;
    D_0c2b0ce0 = 0;
    D_0c2b0ce4 = 0;
    D_0c2b0ce8 = 0;
    FUN_0c053d20();
}

void FUN_0c04fc7a(void)
{
    if (D_0c1eae0c == 0) {
        D_0c2b0068 = 1;
        FUN_0c0551a0();
    } else {
        D_0c2b0068 = 0;
    }
}

void FUN_0c04fc92(void)
{
    D_0c2b0030 = 0;
    D_0c2b0be4 = 0;
    D_0c2b0bec = 0;
    D_0c2b0cd4 = 0;
    D_0c2b0cd8 = 99;
}

void Init_Standard(void)
{
    D_0c2b08dc.x = 320.0f;
    D_0c2b08dc.y = 240.0f;
    D_0c2b08dc.z = 0.2f;
    D_0c2b08dc.sx = 1.0f;
    D_0c2b08dc.sy = 1.0f;
    D_0c2b08dc.u1 = 1.0f;
    D_0c2b08dc.v1 = 1.0f;
    D_0c2b08dc.alpha = 1.0f;
    D_0c2b08dc.u0 = 0.0f;
    D_0c2b08dc.v0 = 0.0f;
    D_0c2b08dc.turn = 0;
    D_0c2b08dc.mode = 10;
    D_0c2b08dc.fade = 2;
}

/* Init_Time_Count */
void FUN_0c04fcf4(void)
{
    D_0c2b092c.x = 0.0f;
    D_0c2b092c.y = 0.0f;
    D_0c2b092c.z = 0.2f;
    D_0c2b092c.sx = 1.0f;
    D_0c2b092c.sy = 1.0f;
    D_0c2b092c.u0 = 0.0f;
    D_0c2b092c.v0 = 0.0f;
    D_0c2b092c.u1 = 1.0f;
    D_0c2b092c.v1 = 1.0f;
    D_0c2b092c.turn = 0;
    D_0c2b092c.mode = 10;
    D_0c2b092c.alpha = 1.0f;
    D_0c2b092c.fade = 2;
}

void FUN_0c04fdb4(void)
{
    D_0c2b0a6c.x = 320.0f;
    D_0c2b0a6c.y = 240.0f;
    D_0c2b0a6c.z = 0.2f;
    D_0c2b0a6c.sx = 1.0f;
    D_0c2b0a6c.sy = 1.0f;
    D_0c2b0a6c.u0 = 0.0f;
    D_0c2b0a6c.v0 = 0.0f;
    D_0c2b0a6c.u1 = 1.0f;
    D_0c2b0a6c.v1 = 1.0f;
    D_0c2b0a6c.turn = 0;
    D_0c2b0a6c.mode = 0x200a;
    D_0c2b0a6c.alpha = 1.0f;
    D_0c2b0a6c.fade = 2;
}

/* Init_Remain_Time */
void FUN_0c04fdfc(void)
{
    D_0c2b0bdc = -2.0f;
    D_0c2b0be0 = 0;
    D_0c2b097c.x = 46.0f;
    D_0c2b097c.y = 92.0f;
    D_0c2b097c.z = 0.15f;
    D_0c2b097c.sx = 1.0f;
    D_0c2b097c.sy = 1.0f;
    D_0c2b097c.u0 = 0.0f;
    D_0c2b097c.v0 = 0.0f;
    D_0c2b097c.u1 = 1.0f;
    D_0c2b097c.v1 = 1.0f;
    D_0c2b097c.turn = 0;
    D_0c2b097c.mode = 0x200a;
    D_0c2b097c.alpha = 1.0f;
    D_0c2b097c.fade = 2;
    D_0c2b0be8 = 0;
}

void Init_Pass_Time(void)
{
    D_0c2b0a1c.x = D_0c2b0054;
    D_0c2b0a1c.y = D_0c2b0058;
    D_0c2b0a1c.z = 0.1f;
    D_0c2b0a1c.sx = 0.5f;
    D_0c2b0a1c.sy = 0.5f;
    D_0c2b0a1c.u0 = 0.0f;
    D_0c2b0a1c.v0 = 0.0f;
    D_0c2b0a1c.u1 = 1.0f;
    D_0c2b0a1c.v1 = 1.0f;
    D_0c2b0a1c.turn = 0;
    D_0c2b0a1c.mode = 0x300a;
    D_0c2b0a1c.alpha = 1.0f;
    D_0c2b0a1c.fade = 2;
    D_0c2b0bfc = 0;
    D_0c2b0c00 = 0;
    D_0c2b0c04 = 0;
    D_0c2b0c38 = 0;
}

void FUN_0c04feb0(void)
{
    D_0c2b0c54 = 0;
    D_0c2b0c40 = 1;
    D_0c2b0c44 = 0;
    D_0c2b0c48 = 0;
    D_0c2b0c4c = 0;
}

void FUN_0c04feca(void)
{
    D_0c2b0c54 = 0;
    D_0c2b0c40 = 0;
    D_0c2b0c44 = 0;
    D_0c2b0c48 = 0;
    D_0c2b0c4c = 0;
}

void Init_Shift(void)
{
    D_0c2b0abc.x = 582.0f;
    D_0c2b0abc.y = 420.0f;
    D_0c2b0abc.z = 0.2f;
    D_0c2b0abc.sx = 1.0f;
    D_0c2b0abc.sy = 1.0f;
    D_0c2b0abc.u0 = 0.0f;
    D_0c2b0abc.v0 = 0.0f;
    D_0c2b0abc.u1 = 1.0f;
    D_0c2b0abc.v1 = 1.0f;
    D_0c2b0abc.turn = 0;
    D_0c2b0abc.mode = 10;
    D_0c2b0abc.alpha = 1.0f;
    D_0c2b0abc.fade = 2;
    D_0c2b0bf0 = 0;
    D_0c2b0bf4 = 0.0f;
    D_0c2b0bf8 = 0;
}

void Init_TimeUp(void)
{
    D_0c2b0b0c.x = 320.0f;
    D_0c2b0b0c.y = 240.0f;
    D_0c2b0b0c.z = 0.2f;
    D_0c2b0b0c.sx = 1.0f;
    D_0c2b0b0c.sy = 1.0f;
    D_0c2b0b0c.u0 = 0.0f;
    D_0c2b0b0c.v0 = 0.0f;
    D_0c2b0b0c.u1 = 1.0f;
    D_0c2b0b0c.v1 = 1.0f;
    D_0c2b0b0c.turn = 0;
    D_0c2b0b0c.mode = 0x200a;
    D_0c2b0b0c.fade = 2;
    D_0c2b0c84 = -480;
    D_0c2b0c88 = 0;
    D_0c2b0b0c.alpha = 1.0f;
    D_0c2b0c8c = 0;
}

void FUN_0c04fffa(void)
{
    D_0c2b0b5c.tex = 21;
    D_0c2b0b5c.x = 320.0f;
    D_0c2b0b5c.y = 140.0f;
    D_0c2b0b5c.z = 0.2f;
    D_0c2b0b5c.sx = 1.0f;
    D_0c2b0b5c.sy = 1.0f;
    D_0c2b0b5c.u0 = 0.0f;
    D_0c2b0b5c.v0 = 0.0f;
    D_0c2b0b5c.u1 = 1.0f;
    D_0c2b0b5c.v1 = 1.0f;
    D_0c2b0b5c.turn = 0;
    D_0c2b0b5c.mode = 10;
    D_0c2b0b5c.fade = 2;
    D_0c2b0b5c.alpha = 0.0f;
    D_0c2b0c90 = 0;
    D_0c2b0c94 = 0;
}

void FUN_0c05004e(void)
{
    Init_TimeUp();
    D_0c2b0c9c = FUN_0c03b23e();
    if (D_0c1ea820 != 2) {
        D_0c2b0b0c.tex = D_0c10bc64[D_0c2b0c9c];
    } else {
        D_0c2b0b0c.tex = D_0c10bc80[D_0c2b0c9c];
    }
    if (D_0c2b0c9c < 3) {
        D_0c2b0c98 = 639;
    } else {
        D_0c2b0c98 = 0;
    }
    D_0c2b0c88 = 0;
}

void FUN_0c050104(void)
{
    if ((D_0c2b0030 & 1) == 1) {
        FUN_0c05074c(0);
    }
    if ((D_0c2b0030 & 0x80) == 0x80) {
        if ((D_0c2b0030 & 0x10000000) != 0x10000000) {
            if (D_0c1ea81c != 2) {
                FUN_0c051e22();
            }
        }
    }
    if ((D_0c2b0030 & 0x100) == 0x100) {
        FUN_0c0521dc();
    }
    if (D_0c1ea81c != 2) {
        if ((D_0c2b0030 & 0x400) == 0x400) {
            FUN_0c05163e();
        }
        if ((D_0c2b0030 & 0x800) == 0x800) {
            hudDrawJudgement2();
        }
    }
    if ((D_0c2b0030 & 0x20) == 0x20) {
        FUN_0c050d20();
    }
    if ((D_0c2b0030 & 0x1000000) == 0x1000000) {
        FUN_0c0525d8();
    }
    if ((D_0c2b0030 & 0x2000000) == 0x2000000) {
        FUN_0c05268c();
    }
    if ((D_0c2b0030 & 0x4000000) == 0x4000000) {
        FUN_0c052722();
    }
    if ((D_0c2b0030 & 0x10000000) == 0x10000000) {
        FUN_0c052866();
    }
    if ((D_0c2b0030 & 0x100000) == 0x100000) {
        FUN_0c052ba6();
    }
    if ((D_0c2b0030 & 0x200000) == 0x200000) {
        FUN_0c052c00();
    }
    if (D_0c173d84 != 0) {
        FUN_0c027f28(0);
        pfSize(1.0f, 1.0f);
        FUN_0c027fdc(0.15f);
        FUN_0c02803a(0xff00ff00, 0xffffff00, 0xff00ff00, 0xffffff00);
        pfTextPut(455, 415, D_0c10bcd4);
    }
    if (D_0c2afdfc == 0 && D_0c2afdf8 == 0) ; else {
        FUN_0c027f28(0);
        pfSize(1.0f, 1.0f);
        FUN_0c027fdc(0.15f);
        if (D_0c2afdfc && !D_0c2afdf8) {
            FUN_0c02803a(0xffffff00, 0xffffffff, 0xffffff00, 0xffffffff);
            pfTextPut(465, 433, D_0c10bce0);
        } else if (!D_0c2afdfc && D_0c2afdf8) {
            FUN_0c02803a(0xffff0000, 0xff88ffff, 0xffff0000, 0xff88ffff);
            pfTextPut(390, 433, D_0c10bcec);
        } else if (D_0c2afdfc && D_0c2afdf8) {
            FUN_0c02803a(0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);
            pfTextPut(485, 433, D_0c10bd00);
        }
    }
}

void US_0c050a60(int *p, int n)
{
    D_0c2b0bac = p;
    if (n == 0) D_0c2b0030 |= 1;
}

void US_0c050a74(int n)
{
    if (n == 0) D_0c2b0030 &= ~1;
}

void FUN_0c050386(int *a, int *b, int *c, int d, int *e)
{
    D_0c2b0bb4 = a;
    D_0c2b0bb8 = b;
    D_0c2b0050 = c;
    D_0c2b0bbc = e;
    D_0c2b0030 |= 0x20;
    FUN_0c04fdfc();
    Init_Shift();
}

void US_0c050aa8(void)
{
    D_0c2b0030 &= ~0x20;
}

void FUN_0c0503b4(int *time)
{
    D_0c2b0bd4 = time;
    D_0c2b0030 |= 0x80;
    Init_Pass_Time();
    FUN_0c04feb0();
    D_0c2b0c3c = 0;
    FUN_0c053f6a();
}

void FUN_0c0503d4(void)
{
    D_0c2b0030 &= ~0x80;
    D_0c2b0c3c = 0;
}

/* PTime_Pos_Set */
void FUN_0c0503e6(float x, float y)
{
    D_0c2b0054 = x;
    D_0c2b0058 = y;
}

/* PTime_Scale_Set */
void FUN_0c0503f0(float x, float y)
{
    D_0c2b0bc0 = x;
    D_0c2b0bc4 = y;
}

/* PTime_Color_Set */
void FUN_0c0503fa(float r, float g, float b)
{
    D_0c2b0bc8 = r;
    D_0c2b0bcc = g;
    D_0c2b0bd0 = b;
}

/* Pass_Rideoff */
void FUN_0c050408(void)
{
    int *time;

    D_0c2b0c40 = 3;
    D_0c2b0c3c = 1;
    time = D_0c2b0bd4;
    if (*time % 60 != 59) *time = *time - *time % 60 + 59;
}

/* Pass_Angry */
void FUN_0c050440(void)
{
    D_0c2b0c54 = 1;
}

/* Start_Time_Bonus */
void FUN_0c050448(void)
{
    D_0c2b0030 |= 0x100;
    D_0c2b0c50 = 0;
}

/* End_Time_Bonus */
void FUN_0c05045a(void)
{
    D_0c2b0030 &= ~0x100;
}

/* Start_Time_Plus */
void US_0c050bbc(void)
{
    D_0c2b0030 |= 0x200;
}

/* End_Time_Plus */
void US_0c050bc8(void)
{
    D_0c2b0030 &= ~0x200;
}

/* Start_Pass_Judgement2 */
void US_0c050bd4(int sec)
{
    D_0c2b0030 |= 0x800;
    D_0c2b005c = sec;
    D_0c2b0c58 = 0;
}

/* End_Pass_Judgement2 */
void FUN_0c0504ea(void)
{
    D_0c2b0030 &= ~0x800;
}

void Start_Pass_Judgement(int sec)
{
    if (D_0c1ea820 == 2) return;
    D_0c2b0030 |= 0x400;
    D_0c2b005c = sec;
    D_0c2b0c58 = 0;
    D_0c2b0c64 = 0;
    D_0c2b0c68 = 1;
    D_0c2b0c6c = 0.5f;
    D_0c2b0c70 = 0.0f;
    FUN_0c058ca6(0x405a9, 0);
}

/* End_Pass_Judgement */
void FUN_0c050538(void)
{
    D_0c2b0030 &= ~0x400;
}

void FUN_0c050544(int sec)
{
    D_0c2b005c = sec;
}

void US_0c050c4a(void)
{
    D_0c2b005c = -2;
}

/* Start_ReverseDriving */
void FUN_0c050552(void)
{
    if (D_0c1ea820 != 2 && D_0c2afdfc == 0) {
        D_0c2b0030 |= 0x1000000;
        Init_Standard();
        Voice_ShutUp(0);
        FUN_0c058f64(D_0c130024, 0, 120, 0);
        D_0c2b0c74 = 0;
        D_0c2b0c80 = D_0c1ea850;
    }
}

/* End_ReverseDriving */
void FUN_0c050596(void)
{
    D_0c2b0030 &= ~0x1000000;
}

/* hudShowPickUpNag */
void FUN_0c050600(void)
{
    if (D_0c1ea820 != 2) {
        D_0c2b0030 |= 0x2000000;
        Init_Standard();
        Voice_ShutUp(0);
        FUN_0c058f64(D_0c13003c, 0, 120, 0);
        D_0c2b0c78 = 0;
        D_0c2b0c80 = D_0c1ea850;
    }
}

/* hudHidePickUpNag */
void FUN_0c05063e(void)
{
    D_0c2b0030 &= ~0x2000000;
}

/* Start_OverArea */
void US_0c050d4a(void)
{
    if (D_0c1ea820 != 2 && D_0c2afdfc == 0) {
        D_0c2b0030 |= 0x4000000;
        Init_Standard();
        Voice_ShutUp(0);
        FUN_0c058f64(D_0c130024, 0, 120, 0);
        D_0c2b0c7c = 0;
        D_0c2b0c80 = D_0c1ea850;
    }
}

/* End_OverArea */
void US_0c050d8e(void)
{
    D_0c2b0030 &= ~0x4000000;
}

void Start_TimeUp(void)
{
    Init_TimeUp();
    D_0c2b0030 &= ~0x1000000;
    D_0c2b0030 &= ~0x2000000;
    D_0c2b0030 &= ~0x4000000;
    D_0c2b0030 |= 0x10000000;
}

/* End_TimeUp */
void FUN_0c0506c2(void)
{
    FUN_0c058be4(0);
    FUN_0c058e82();
    D_0c2b0030 &= ~0x10000000;
}

void FUN_0c0506de(int n, int sound)
{
    FUN_0c04fffa();
    D_0c2b0c94 = (n > 20 ? 20 : n) >> 1;
    D_0c2b0030 |= 0x100000;
    if (sound != 0) FUN_0c058ca6(0xa04a9, 0);
}

void FUN_0c050720(void)
{
    D_0c2b0030 &= ~0x100000;
}

void FUN_0c05072c(void)
{
    FUN_0c05004e();
    D_0c2b0030 |= 0x200000;
}

void FUN_0c050740(void)
{
    D_0c2b0030 &= ~0x200000;
}

/* Put_Time_Count: the last seconds as big numbers that breathe */
void FUN_0c05074c(int big)
{
    int dig[2] = { 0, 0 };
    int frame;
    float f;

    FUN_0c052d5c(dig, *D_0c2b0bac / 60, 2);
    frame = *D_0c2b0bac % 60;
    D_0c2b092c.x = 590.0f;
    D_0c2b092c.y = 430.0f;
    if (*D_0c2b0bac < 60 || big == 0) {
        FUN_0c028196();
        FUN_0c027f28(1);
        FUN_0c02803a(-1, -1, -1, -1);
        pfSize(1.0f, 1.0f);
        FUN_0c0281d4(*D_0c2b0bac / 60, 1);
        FUN_0c027fbe(574.0f, 414.0f);
        FUN_0c02842e(D_0c09e124);
    } else {
        if (frame >= 30) {
            D_0c2b092c.sx = 1.0f;
            D_0c2b092c.tex = D_0c10bea4[dig[0]];
        } else {
            f = *D_0c2b0bac % 30;
            D_0c2b092c.sx = fabsf((int)f - 15) / 15.0f;
            if (f < 15.0f) {
                if (dig[0] > 0) D_0c2b092c.tex = D_0c10bea4[(dig[0] - 1) % 10];
                else D_0c2b092c.tex = D_0c10bea4[0];
            } else {
                if (dig[0] > 0) D_0c2b092c.tex = D_0c10bea4[dig[0] % 10];
                else D_0c2b092c.tex = D_0c10bea4[0];
            }
        }
        D_0c2b092c.turn = 0;
        FUN_0c07ada0(&D_0c2b092c);
    }
}

/* Put_Here_We_Go: READY and GO at the start */
void FUN_0c050958(int time)
{
    int n, x;
    float t;

    D_0c2b08dc.mode = 0x200a;
    D_0c2b08dc.fade = 2;
    if (D_0c1ea820 != 2) {
        if (D_0c2aa3f0 == 0) {
            if (time == 330 && FUN_0c03f154(0) <= 1) {
                Voice_ShutUp(0);
                FUN_0c058f64(D_0c12ffc4, 0, 120, 0);
            }
            if (time == 300 && FUN_0c03f154(0) == 3 && FUN_0c03f154(1) == 0) {
                Voice_ShutUp(0);
                FUN_0c058f64(D_0c12ffdc, 0, 125, 0);
            }
        } else {
            if (time == 240) {
                Voice_ShutUp(0);
                FUN_0c058f64(D_0c12fff4, 0, 125, 0);
            }
        }
        if (D_0c2aa3f0 == 0) {
            if (time > 75 && time <= 100) {
                FUN_0c076230(1.0f, 164.0f / 255.0f, 41.0f / 255.0f);
                n = time - 90;
                t = n * 0.1f;
                if (t < 0.0f) t = 0.0f;
                D_0c2b08dc.alpha = 1.0f - t;
                t = n * 0.1f;
                if (t < 0.0f) t = 0.0f;
                D_0c2b08dc.sy = 1.0f - t;
                x = n * 30; x += 320;
                if (x < 320) x = 320;
                FUN_0c052dba(&D_0c2b08dc, 537, x, 240.0f);
                x = 320; x -= n * 30;
                if (x > 320) x = 320;
                FUN_0c052dba(&D_0c2b08dc, 537, x, 240.0f);
            }
            if (time > 50 && time <= 75) {
                FUN_0c076230(1.0f, 164.0f / 255.0f, 41.0f / 255.0f);
                n = time - 65;
                t = n * 0.1f;
                if (t < 0.0f) t = 0.0f;
                D_0c2b08dc.alpha = 1.0f - t;
                t = n * 0.1f;
                if (t < 0.0f) t = 0.0f;
                D_0c2b08dc.sy = 1.0f - t;
                x = n * 30; x += 320;
                if (x < 320) x = 320;
                FUN_0c052dba(&D_0c2b08dc, 538, x, 240.0f);
                x = 320; x -= n * 30;
                if (x > 320) x = 320;
                FUN_0c052dba(&D_0c2b08dc, 538, x, 240.0f);
            }
            if (time > 0 && time <= 50) {
                if (time < 40) {
                    D_0c2b08dc.sx = (40 - time) * 0.5f + 1.0f;
                    D_0c2b08dc.sy = (40 - time) * 0.5f + 1.0f;
                    D_0c2b08dc.alpha = 1.0f - (40 - time) * 0.025f;
                } else {
                    D_0c2b08dc.sx = 1.0f;
                    D_0c2b08dc.sy = 1.0f;
                    D_0c2b08dc.alpha = 1.0f;
                }
                FUN_0c076230(254.0f / 255.0f, 73.0f / 255.0f, 0.0f);
                FUN_0c052dba(&D_0c2b08dc, 96, 320.0f, 240.0f);
            }
        }
    } else {
        if (D_0c2aa3f0 == 0) {
            if (time == 115) {
                Voice_ShutUp(0);
                FUN_0c058f64(D_0c1300b0, 0, 120, 0);
            }
            if (time == 45) {
                Voice_ShutUp(0);
                FUN_0c058f64(D_0c1300c8, 0, 120, 0);
            }
        } else {
            if (time == 100) {
                Voice_ShutUp(0);
                FUN_0c058f64(D_0c1300e0, 0, 125, 0);
            }
        }
        if (D_0c2aa3f0 == 0) {
            if (time > 50 && time < 120) {
                FUN_0c076230(1.0f, 164.0f / 255.0f, 41.0f / 255.0f);
                n = time - 110;
                t = (time - 110) * 0.1f;
                if (t < 0.0f) t = 0.0f;
                D_0c2b08dc.alpha = 1.0f - t;
                t = n * 0.1f;
                if (t < 0.0f) t = 0.0f;
                D_0c2b08dc.sy = 1.0f - t;
                x = (time - 110) * 30; x += 320;
                if (x < 320) x = 320;
                FUN_0c052dba(&D_0c2b08dc, 101, x, 240.0f);
                x = 320; x -= n * 30;
                if (x > 320) x = 320;
                FUN_0c052dba(&D_0c2b08dc, 101, x, 240.0f);
            }
            if (time > 0 && time < 50) {
                FUN_0c076230(254.0f / 255.0f, 73.0f / 255.0f, 0.0f);
                if (time < 40) {
                    D_0c2b08dc.sx = (40 - time) * 0.5f + 1.0f;
                    D_0c2b08dc.sy = (40 - time) * 0.5f + 1.0f;
                    D_0c2b08dc.alpha = 1.0f - (40 - time) * 0.025f;
                } else {
                    D_0c2b08dc.sx = 1.0f;
                    D_0c2b08dc.sy = 1.0f;
                    D_0c2b08dc.alpha = 1.0f;
                }
                FUN_0c052dba(&D_0c2b08dc, 96, 320.0f, 240.0f);
            }
        }
    }
    FUN_0c026ce6();
}

void FUN_0c050d20(void)
{
    if (D_0c1eae0c == 0) FUN_0c050db0();
    else FUN_0c051034();
    if (D_0c2aa3f0 == 1 || D_0c1eae0c == 4) FUN_0c03b324();
    else if (D_0c1ea820 != 2) FUN_0c053d70();
    FUN_0c051dd4();
}

/* Put_Remain_Time */
void FUN_0c050db0(void)
{
    int sec, n, rest, hund = 0, ten, one, play;

    Put_Remain_Time_Add();
    sec = *D_0c2b0bb4 / 60;
    if (*D_0c2b0bb4 == 659) {
        Voice_ShutUp(0);
        FUN_0c058f64(D_0c130054, 0, 120, 0);
    }
    if (sec > 999) n = 999;
    else n = sec;
    rest = n;
    if (sec >= 100) {
        hund = rest / 100;
        rest -= hund * 100;
    }
    ten = rest / 10;
    one = rest % 10;
    D_0c2b097c.mode = 0x200e;
    D_0c2b097c.v1 = 1.0f;
    D_0c2b097c.sy = 1.0f;
    D_0c2b097c.turn = 0;
    if (D_0c2b0c3c == 1 || n >= 11 || n < 1) {
        if (n < 11) FUN_0c076230(1.0f, 0.0f, 0.0f);
        else FUN_0c076230(1.0f, 1.0f, 0.0f);
        D_0c2b097c.x = 46.0f;
        D_0c2b097c.y = 92.0f;
        if (hund != 0) {
            D_0c2b097c.tex = D_0c10becc[hund];
            FUN_0c07ada0(&D_0c2b097c);
        }
        D_0c2b097c.tex = D_0c10becc[ten];
        D_0c2b097c.x = 98.0f;
        FUN_0c07ada0(&D_0c2b097c);
        D_0c2b097c.tex = D_0c10becc[one];
        D_0c2b097c.x = 150.0f;
        FUN_0c07ada0(&D_0c2b097c);
    } else if ((D_0c2b0be8 < 10 && n < 11 && n > 6) || (D_0c2b0be8 < 7 && n < 7 && n > 3) ||
               (D_0c2b0be8 < 5 && n < 4 && n > 0)) {
        FUN_0c076230(1.0f, 0.0f, 0.0f);
        D_0c2b097c.x = 46.0f;
        D_0c2b097c.y = 92.0f;
        if (hund != 0) {
            D_0c2b097c.tex = D_0c10becc[hund];
            FUN_0c07ada0(&D_0c2b097c);
        }
        D_0c2b097c.tex = D_0c10becc[ten];
        D_0c2b097c.x = 98.0f;
        FUN_0c07ada0(&D_0c2b097c);
        D_0c2b097c.tex = D_0c10becc[one];
        D_0c2b097c.x = 150.0f;
        FUN_0c07ada0(&D_0c2b097c);
    }
    if (n < 11) FUN_0c076230(1.0f, 0.0f, 0.0f);
    FUN_0c051524();
    FUN_0c026ce6();
    if ((D_0c2b0be8 > 20 && n < 11 && n > 6) || (D_0c2b0be8 > 15 && n < 7 && n > 3) ||
        (D_0c2b0be8 > 10 && n < 4 && n > 0)) {
        if (D_0c2b0c3c == 0) {
            play = 0;
            if (n < 11 && n > 6) play = 1;
            if (n < 7 && n > 3) play = 1;
            if (n < 4 && n > 0) play = 1;
            if (play) FUN_0c058ca6(0x705a9, 0);
        }
        D_0c2b0be8 = 0;
    }
    D_0c2b0be8++;
}

/* Put_Remain_Time_Mode2 */
void FUN_0c051034(void)
{
    int dig[6];
    int off = 0, time, min, sec, cent, frame, i;

    time = *D_0c2b0bb4;
    if (time >= 360000) time = 359999;
    min = time / 3600;
    sec = (time - min * 3600) / 60;
    frame = time % 60;
    cent = frame * 100 / 60;
    if (time == 600) {
        Voice_ShutUp(0);
        FUN_0c058f64(D_0c130054, 0, 120, 0);
    }
    dig[0] = min / 10;
    dig[1] = min % 10;
    dig[2] = sec / 10;
    dig[3] = sec % 10;
    dig[4] = cent / 10;
    dig[5] = cent % 10;
    D_0c2b097c.mode = 0x200e;
    D_0c2b097c.v1 = 1.0f;
    D_0c2b097c.turn = 0;
    D_0c2b097c.z = 0.12f;
    if (time <= 600) FUN_0c076230(1.0f, 0.0f, 0.0f);
    else FUN_0c076230(1.0f, 1.0f, 0.0f);
    D_0c2b097c.y = 92.0f;
    if (dig[0] != 0 || dig[1] != 0) {
        D_0c2b097c.z = 0.12f;
        if (dig[0] != 0) {
            D_0c2b097c.x = D_0c1300f8[0];
            D_0c2b097c.tex = D_0c10becc[dig[0]];
            D_0c2b097c.sx = 1.0f;
            D_0c2b097c.sy = 1.0f;
            FUN_0c07ada0(&D_0c2b097c);
        } else {
            off = 52;
        }
        for (i = 1; i < 6; i++) {
            D_0c2b097c.z -= 0.01f;
            D_0c2b097c.x = D_0c1300f8[i] - off;
            D_0c2b097c.tex = D_0c10becc[dig[i]];
            if (i >= 4) {
                D_0c2b097c.sx = 0.6f;
                D_0c2b097c.sy = 0.6f;
            } else {
                D_0c2b097c.sx = 1.0f;
                D_0c2b097c.sy = 1.0f;
            }
            FUN_0c07ada0(&D_0c2b097c);
        }
        FUN_0c027f28(2);
        pfSize(1.0f, 1.0f);
        if (time <= 600) FUN_0c02803a(0xffff0000, 0xffff0000, 0xffff0000, 0xffff0000);
        else FUN_0c02803a(0xffffff00, 0xffffff00, 0xffffff00, 0xffffff00);
        D_0c2b097c.sy = 1.0f;
        D_0c2b097c.sx = 1.0f;
        if (dig[0] != 0) {
            D_0c2b097c.z = 0.105f;
            FUN_0c052dba(&D_0c2b097c, 59, 134.0f, 54.0f);
            D_0c2b097c.z = 0.08f;
            FUN_0c052dba(&D_0c2b097c, 59, 240.0f, 54.0f);
            D_0c2b097c.z = 0.07f;
            FUN_0c052dba(&D_0c2b097c, 59, 256.0f, 54.0f);
        } else {
            D_0c2b097c.z = 0.105f;
            FUN_0c052dba(&D_0c2b097c, 59, 78.0f, 54.0f);
            D_0c2b097c.z = 0.08f;
            FUN_0c052dba(&D_0c2b097c, 59, 190.0f, 54.0f);
            D_0c2b097c.z = 0.07f;
            FUN_0c052dba(&D_0c2b097c, 59, 206.0f, 54.0f);
        }
    } else {
        D_0c2b097c.z = 0.12f;
        for (i = 2; i < 6; i++) {
            D_0c2b097c.z -= 0.01f;
            D_0c2b097c.x = D_0c130110[i - 2];
            D_0c2b097c.tex = D_0c10becc[dig[i]];
            if (i >= 4) {
                D_0c2b097c.sx = 0.6f;
                D_0c2b097c.sy = 0.6f;
            } else {
                D_0c2b097c.sx = 1.0f;
                D_0c2b097c.sy = 1.0f;
            }
            FUN_0c07ada0(&D_0c2b097c);
        }
        FUN_0c027f28(2);
        pfSize(1.0f, 1.0f);
        D_0c2b097c.sy = 1.0f;
        D_0c2b097c.sx = 1.0f;
        if (time <= 600) FUN_0c02803a(0xffff0000, 0xffff0000, 0xffff0000, 0xffff0000);
        else FUN_0c02803a(0xffffff00, 0xffffff00, 0xffffff00, 0xffffff00);
        D_0c2b097c.z = 0.08f;
        FUN_0c052dba(&D_0c2b097c, 59, 192.0f, 46.0f);
        D_0c2b097c.z = 0.07f;
        FUN_0c052dba(&D_0c2b097c, 59, 208.0f, 46.0f);
    }
    if (time <= 600) FUN_0c076230(1.0f, 0.0f, 0.0f);
    FUN_0c051524();
    FUN_0c026ce6();
    if (time == 1 && D_0c2aa3f0 == 0 && FUN_0c03f154(0) == 3) {
        FUN_0c0506de(20, 0);
        FUN_0c058ca6(0xb04a9, 0);
    }
    if (time <= 600 && time > 0 && frame == 0) {
        if (D_0c2aa3f0 == 0 && FUN_0c03f154(0) == 3) {
            FUN_0c0506de(20, 1);
        } else if (D_0c2b0c3c == 0 && D_0c2b0bec == 0) {
            FUN_0c058ca6(0x705a9, 0);
            D_0c2b0bec = 1;
        }
    }
    if (frame != 0 && D_0c2b0bec == 1) D_0c2b0bec = 0;
}

/* Put_Remain_Time_Frame */
void FUN_0c051524(void)
{
    D_0c2b097c.x = 172.0f;
    D_0c2b097c.y = 98.0f;
    D_0c2b097c.mode = 0x200b;
    D_0c2b097c.tex = 0;
    D_0c2b097c.u0 = 0.0f;
    D_0c2b097c.u1 = 1.0f;
    D_0c2b097c.v0 = 0.0f;
    D_0c2b097c.v1 = 1.0f;
    D_0c2b097c.sx = 1.0f;
    D_0c2b097c.sy = 1.0f;
    D_0c2b097c.turn = 0;
    FUN_0c07ada0(&D_0c2b097c);
    D_0c2b097c.sx = 1.0f;
    D_0c2b097c.sy = 1.0f;
}

void Put_Remain_Time_Add(void)
{
    if (*D_0c2b0bb8 > 0) {
        if (*D_0c2b0bb8 < 60) {
            *D_0c2b0bb4 += *D_0c2b0bb8;
            *D_0c2b0bb8 = 0;
        } else {
            *D_0c2b0bb4 += 60;
            *D_0c2b0bb8 -= 60;
        }
    }
}

void hudDrawJudgement2(void)
{
    if (D_0c2b005c > -2 && D_0c2b005c <= 2) {
        D_0c2b08dc.tex = D_0c12ffb8[D_0c2b005c];
        D_0c2b08dc.x = 320.0f;
        D_0c2b08dc.y = 430.0f;
        D_0c2b08dc.sx = 1.0f;
        D_0c2b08dc.sy = 1.0f;
        D_0c2b08dc.alpha = 1.0f;
        D_0c2b08dc.turn = 0;
        D_0c2b08dc.mode = 10;
        FUN_0c07ada0(&D_0c2b08dc);
        D_0c2b0c58++;
        if (D_0c2b0c58 > 180) FUN_0c0504ea();
    }
}

/* hudDrawJudgement */
void FUN_0c05163e(void)
{
    if (D_0c2b005c <= -2) return;
    if (!(D_0c2b005c > 2)) { } else return;
    Wobble_Record_Window();
    D_0c2b08dc.tex = D_0c12ffb8[D_0c2b005c];
    D_0c2b08dc.x = 320.0f;
    D_0c2b08dc.y = 360.0f;
    D_0c2b08dc.z = 0.2f;
    D_0c2b08dc.sx = D_0c2b08dc.sy = 1.0f + D_0c2b0c70;
    D_0c2b08dc.alpha = 1.0f;
    D_0c2b08dc.turn = 0;
    D_0c2b08dc.mode = 0x200A;
    FUN_0c076230(0.0f, 0.0f, 0.0f);
    FUN_0c07ada0(&D_0c2b08dc);
    D_0c2b08dc.z = 0.1f;
    D_0c2b08dc.x = 318.0f;
    D_0c2b08dc.y = 358.0f;
    D_0c2b08dc.fade = 2;
    D_0c2b08dc.tex = D_0c12ffb8[D_0c2b005c];
    if (D_0c2b005c == 2) {
        FUN_0c076230(0.0f, 1.0f, 0.0f);
    } else if (D_0c2b005c == 1) {
        FUN_0c076230(1.0f, 230.0f / 255.0f, 0.0f);
    } else if (D_0c2b005c != 0 && D_0c2b005c == -1) {
        FUN_0c076230(175.0f / 255.0f, 25.0f / 255.0f, 143.0f / 255.0f);
    } else {
        FUN_0c076230(252.0f / 255.0f, 0.0f, 0.0f);
    }
    FUN_0c07ada0(&D_0c2b08dc);
    FUN_0c026ce6();
    D_0c2b0c58++;
    if (D_0c2b0c58 > 180) FUN_0c050538();
}

void Wobble_Record_Window(void)
{
    if (D_0c2b0c68 == 1) {
        D_0c2b0c64 += 0x4000;
        D_0c2b0c6c *= 0.9f;
        if (D_0c2b0c6c < 0.1f) {
            D_0c2b0c70 = 0.0f;
        } else {
            D_0c2b0c70 = -(D_0c2b0c6c * FUN_0c072140((unsigned short)D_0c2b0c64));
        }
    }
}

void Put_Combo_Entry(int kind, int num)
{
    COMBO *p;

    if (D_0c2b0cd4 == 1) {
        D_0c2b0cd8 = D_0c2b0cf0->kind;
        nlCloseEvent(D_0c2b0cf0);
        D_0c2b0cd4 = 0;
    }
    p = set_event(36, FUN_0c0518b8);
    FUN_0c051844(p, kind, num);
    D_0c2b0cd4 = 1;
    D_0c2b0cf0 = p;
}

/* Init_Combo_Entry */
void FUN_0c051844(COMBO *p, int kind, int num)
{
    p->x = 100.0f;
    p->kind = kind;
    p->num = num;
    p->time = 0;
}

/* Exec_Combo_Entry */
void FUN_0c0518b8(COMBO *p)
{
    int n[3] = { 0, 0, 0 };
    float w;
    int col = 0;

    if (p->time >= 80) {
        D_0c2b0cd8 = 99;
        nlCloseEvent(p);
        D_0c2b0cd4 = 0;
        return;
    }
    if (D_0c175de8 != 0) {
        FUN_0c027f28(0);
        FUN_0c02803a(0xffffaa00, 0xffffff00, 0xffffaa00, 0xffffff00);
        pfSize(1.0f, 1.0f);
        switch (p->kind) {
        case 0:
            w = FUN_0c02806c("Crazy Through!");
            if (D_0c2b0cd8 != p->kind) {
                FUN_0c027fbe(-(w * 0.5f) + p->x + 530.0f, 136.0f);
            } else {
                FUN_0c027fbe(530.0f - w * 0.5f, 136.0f);
            }
            FUN_0c02842e("Crazy Through!");
            break;
        case 1:
            w = FUN_0c02806c("Crazy Jump!");
            if (D_0c2b0cd8 != p->kind) {
                FUN_0c027fbe(-(w * 0.5f) + p->x + 530.0f, 136.0f);
            } else {
                FUN_0c027fbe(530.0f - w * 0.5f, 136.0f);
            }
            FUN_0c02842e("Crazy Jump!   ");
            break;
        case 2:
            w = FUN_0c02806c("Crazy Drift!");
            if (D_0c2b0cd8 != p->kind) {
                FUN_0c027fbe(-(w * 0.5f) + p->x + 530.0f, 136.0f);
            } else {
                FUN_0c027fbe(530.0f - w * 0.5f, 136.0f);
            }
            FUN_0c02842e("Crazy Drift!  ");
            break;
        case 3:
            w = FUN_0c02806c("Crazy Finish!");
            if (D_0c2b0cd8 != p->kind) {
                FUN_0c027fbe(-(w * 0.5f) + p->x + 530.0f, 136.0f);
            } else {
                FUN_0c027fbe(530.0f - w * 0.5f, 136.0f);
            }
            FUN_0c02842e("Crazy Finish! ");
            break;
        default:
            break;
        }
        D_0c2b0060 = p->num;
        if (D_0c1eadb0 > 0 && D_0c2b0064 < D_0c2b0060) {
            D_0c2b0064 = D_0c2b0060;
        }
        if (p->num > 1) {
            if (p->num > 99) p->num = 99;
            n[2] = p->num / 100;
            n[1] = p->num / 10 % 10;
            n[0] = (p->num - n[2] * 100) % 10;
            if (n[2] == 0) {
                col = 24;
                if (n[1] == 0) col = 48;
            }
            FUN_0c02803a(0xffffff00, -1, 0xffffff00, -1);
            pfSize(1.0f, 1.0f);
            FUN_0c027fbe(col + 480, 166.0f);
            FUN_0c02842e("COMBO");
            D_0c2b0a6c.tex = n[2] + 81;
            D_0c2b0a6c.x = p->x + 564.0f;
            D_0c2b0a6c.y = 166.0f;
            FUN_0c076230(1.0f, 1.0f, 0.0f);
            if (n[2] != 0) {
                FUN_0c07ada0(&D_0c2b0a6c);
            }
            if (n[1] != 0 || n[2] != 0) {
                D_0c2b0a6c.tex = n[1] + 81;
                D_0c2b0a6c.x = p->x + 586.0f;
                FUN_0c07ada0(&D_0c2b0a6c);
            }
            D_0c2b0a6c.tex = n[0] + 81;
            D_0c2b0a6c.x = p->x + 610.0f;
            FUN_0c07ada0(&D_0c2b0a6c);
            FUN_0c026ce6();
        }
    }
    p->x *= 0.7f;
    p->time++;
}

/* the best combo of the run */
void FUN_0c051c58(void)
{
    int n[3] = { 0, 0, 0 };
    int col = 0;

    if (D_0c2b0064 > 99) D_0c2b0064 = 99;
    n[2] = D_0c2b0064 / 100;
    n[1] = D_0c2b0064 / 10 % 10;
    n[0] = (D_0c2b0064 - n[2] * 100) % 10;
    if (n[2] == 0) {
        col = 24;
        if (n[1] == 0) col = 48;
    }
    FUN_0c027f28(0);
    FUN_0c02803a(0xffffff00, -1, 0xffffff00, -1);
    pfSize(1.0f, 1.0f);
    FUN_0c027fbe(col + 436, 98.0f);
    FUN_0c02842e("MAX COMBO");
    D_0c2b0a6c.tex = n[2] + 81;
    D_0c2b0a6c.x = 564.0f;
    D_0c2b0a6c.y = 98.0f;
    FUN_0c076230(1.0f, 1.0f, 0.0f);
    if (n[2] != 0) FUN_0c07ada0(&D_0c2b0a6c);
    if (n[1] != 0 || n[2] != 0) {
        D_0c2b0a6c.tex = n[1] + 81;
        D_0c2b0a6c.x = 586.0f;
        FUN_0c07ada0(&D_0c2b0a6c);
    }
    D_0c2b0a6c.tex = n[0] + 81;
    D_0c2b0a6c.x = 610.0f;
    FUN_0c07ada0(&D_0c2b0a6c);
    FUN_0c026ce6();
}

/* Stand-ins for the rest of Sega's file, with its size */
#define Z8 _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep(); _builtin_sleep();
#define Z64 Z8 Z8 Z8 Z8 Z8 Z8 Z8 Z8
#define Z512 Z64 Z64 Z64 Z64 Z64 Z64 Z64 Z64
void FUN_0c051dd4(void)
{
    Z512 Z512 Z512 Z64 Z64 Z64 Z64 Z64 Z64 Z64
}

void FUN_0c052dba(SPRITE *s, int tex, float x, float y)
{
}
