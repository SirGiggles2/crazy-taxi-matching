/* @unit 0C022784-0C022DD4 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C022784-0C022DD4: the end of a mini game: the big result picture with its voice, the record screen with
   the three best results, and the two dispatchers that start a mini game and run it every frame. */

typedef struct {
    int no;                     /* 00 */
    float x, y, z;              /* 04 */
    float sx, sy;               /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int ang;                    /* 28 */
    float alpha;                /* 2C */
    int fade, flag;             /* 30 */
} SPR;

typedef struct {
    int kind;                   /* 00: 2 time, 3 and 4 distance, 5 combo */
    int limit;                  /* 04 */
    int unit;                   /* 08 */
} MINIGAME;

typedef struct {
    int mode;                   /* 00: 1 while the clock runs */
    int w4, w8;
    int left;                   /* 0C: time left */
} CLOCK;

typedef struct {                /* player car */
    char p0[0x54];
    int drive;                  /* 54: 0 takes the car away from the player */
    char p58[0x5B8];
} CAR;

extern CAR D_0c1739b4[];
extern int D_0c175dec;
extern int D_0c1ea820;                  /* game mode */
extern int D_0c1ea824;                  /* number of the mini game */
extern int D_0c1ea840, D_0c1ea844;      /* next step of the game */
extern int D_0c1ea93c;                  /* frame counter */
extern CLOCK D_0c1eada4;
extern int D_0c26ea24, D_0c26ea28, D_0c26ea2c, D_0c26ea30, D_0c26ea34, D_0c26ea38, D_0c26ea3c, D_0c26ea40;
extern SPR D_0c26ea44;                  /* the result picture */
extern int D_0c26ea94;                  /* frames since the mini game ended */
extern int D_0c26ea98;                  /* how it was lost: which voice */
extern int D_0c26ea9c;                  /* rank reached, 0 is a new record */
extern int D_0c26eaa0;                  /* place in the record table */
extern int D_0c26eaa4;                  /* 1 once the mini game runs */
extern int D_0c2a275c;                  /* save file in use */
extern int D_0c2a276c;                  /* 1: new record */
extern int D_0c2aa3f0;
extern MINIGAME D_0c09cff8[];
extern void (*D_0c09d0f8[])(void);      /* start of every mini game */
extern void (*D_0c09d138[])(void);      /* frame of every mini game */
extern char D_0c09cf14[], D_0c09cf20[], D_0c09cf28[], D_0c09cf30[];
extern int D_0c123140[], D_0c123158[], D_0c123170[], D_0c123188[], D_0c1231a0[], D_0c1231b8[];

float nlRoundUp(float x);
int FUN_0c03f154(int n);
int FUN_0c03ed46(int *result);
void FUN_0c03ea54(void);
int FUN_0c03ec48(int file, int game, int place);
void FUN_0c03e0dc(void);
void FUN_0c03f4bc(float x, float y, float w, float h, float p, float q, int a, int b, int c, int d);
void FUN_0c03341c(float z);
void FUN_0c027fdc(float z);
void FUN_0c027f28(int font);
void pfSize(float x, float y);
void FUN_0c02803a(int c0, int c1, int c2, int c3);
void FUN_0c02877a(int mode);
void FUN_0c058974(int x, int y, int time);
void pfCrazyBoxRecordComboPut(int x, int y, int combo, int unit);
void FUN_0c058aa0(int x, int y, int dist, int unit);
void pfTextCenterPut(int x, int y, char *text);
void pfTextPut(int x, int y, char *text);
void FUN_0c035560(int attr, float x, float y, int color, int game, int rank, int line, int font);
void FUN_0c050740(void);
void FUN_0c05072c(void);
void FUN_0c058f64(int *voice, int ch, int vol, int pan);
void Voice_ShutUp(int ch);
void FUN_0c07ada0(SPR *spr);

/* The result picture in the middle of the screen, in its first state. */
void FUN_0c02274c(void)
{
    D_0c26ea44.x = 320.0f;
    D_0c26ea44.y = 240.0f;
    D_0c26ea44.z = 0.2f;
    D_0c26ea44.sx = 1.0f;
    D_0c26ea44.sy = 1.0f;
    D_0c26ea44.u0 = 0.0f;
    D_0c26ea44.v0 = 0.0f;
    D_0c26ea44.u1 = 1.0f;
    D_0c26ea44.v1 = 1.0f;
    D_0c26ea44.ang = 0;
    D_0c26ea44.flag = 0x200A;
    D_0c26ea44.alpha = 1.0f;
    D_0c26ea44.fade = 2;
}

/* The mini game is lost, for this reason. */
void FUN_0c022794(int result)
{
    D_0c26ea94 = 0;
    D_0c26ea98 = result;
}

/* One frame of the lost screen: the picture, a voice after 20 frames, the end after 180. */
void FUN_0c0227a0(void)
{
    D_0c26ea44.no = 99;
    D_0c26ea44.flag = 10;
    D_0c26ea44.x = 320.0f;
    D_0c26ea44.y = 110.0f;
    D_0c26ea44.sy = D_0c26ea44.sx = 1.0f;
    FUN_0c07ada0(&D_0c26ea44);
    D_0c26ea44.flag = 0x200A;
    if (D_0c26ea94 == 20) {
        Voice_ShutUp(0);
        switch (D_0c26ea98) {
        case 0:
            FUN_0c058f64(D_0c123140, 0, 120, 0);
            break;
        case 1:
            FUN_0c058f64(D_0c123158, 0, 120, 0);
            break;
        case 2:
            FUN_0c058f64(D_0c123170, 0, 120, 0);
            break;
        case 3:
            FUN_0c058f64(D_0c123188, 0, 120, 0);
            break;
        }
    }
    if (D_0c26ea94 >= 180) FUN_0c03e0dc();
    D_0c26ea94++;
}

/* Frames to minutes, seconds and hundredths as one decimal number: MSSHH. */
int FUN_0c022884(int time)
{
    int t, min;

    t = nlRoundUp((float)time / 60.0f * 100.0f);
    min = t / 6000;
    t -= min * 6000;
    return min * 10000 + t;
}

/* The mini game is won. */
void FUN_0c0228cc(void)
{
    D_0c26ea94 = 0;
    D_0c1eada4.mode = 3;
    D_0c1eada4.left++;
    if (D_0c2aa3f0 == 1) FUN_0c05072c();
}

/* One frame of the won screen: enters the result in the records, then the picture, the result and the three best. */
void FUN_0c0228f0(int a, int time)
{
    int record;
    int i;

    if (D_0c2aa3f0 == 1) {
        if (D_0c26ea94 >= 300) {
            if (FUN_0c03f154(0) == 3) {
                D_0c1ea840 = 3;
                D_0c1ea844 = 0;
            } else {
                D_0c1ea844 = 2;
            }
            FUN_0c050740();
        }
        D_0c26ea94++;
        return;
    }
    if (D_0c26ea94 == 0) {
        if (D_0c09cff8[D_0c1ea824].kind == 2) {
            record = FUN_0c022884(time);
            D_0c26eaa0 = FUN_0c03ed46(&record);
        } else {
            D_0c26eaa0 = FUN_0c03ed46(&time);
        }
        FUN_0c03ea54();
        D_0c26ea9c = FUN_0c03ec48(D_0c2a275c, D_0c1ea820 + D_0c1ea824, D_0c26eaa0);
        Voice_ShutUp(0);
        if (D_0c26ea9c == 0) FUN_0c058f64(D_0c1231b8, 0, 120, 0);
        else FUN_0c058f64(D_0c1231a0, 0, 110, 0);
    }
    D_0c26ea44.flag = 10;
    if (D_0c26ea9c == 0) D_0c26ea44.no = 100;
    else D_0c26ea44.no = 98;
    if (D_0c26ea9c == 0) D_0c2a276c = 1;
    else D_0c2a276c = 0;
    D_0c26ea44.x = 320.0f;
    D_0c26ea44.y = 118.0f;
    D_0c26ea44.sx = 1.0f;
    D_0c26ea44.sy = 1.0f;
    FUN_0c07ada0(&D_0c26ea44);
    D_0c26ea44.sx = D_0c26ea44.sy = 1.0f;
    D_0c26ea44.flag = 0x200A;
    if (D_0c26ea94 >= 90) {
        FUN_0c03f4bc(320.0f, 371.0f, 0.2f, 24.0f, 6.0f, 0.4f, 10, 5, 0, 0);
        FUN_0c03341c(0.3f);
        FUN_0c027fdc(0.3f);
        FUN_0c027f28(2);
        pfSize(1.0f, 1.0f);
        FUN_0c02803a(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        switch (D_0c09cff8[D_0c1ea824].kind) {
        case 2:
        default:
            FUN_0c058974(320, 232, time);
            break;
        case 5:
            pfCrazyBoxRecordComboPut(320, 232, time, 1);
            break;
        case 3:
            FUN_0c058aa0(320, 232, time, 1);
            break;
        case 4:
            FUN_0c058aa0(320, 232, time, 2);
            break;
        }
        FUN_0c027f28(0);
        FUN_0c02803a(0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
        pfTextCenterPut(320, 214, D_0c09cf14);
        FUN_0c02803a(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        pfTextPut(156, 324, D_0c09cf20);
        pfTextCenterPut(304, 324, D_0c09cf28);
        pfTextPut(420, 324, D_0c09cf30);
        for (i = 0; i < 3; i++) {
            if (i == FUN_0c03ec48(D_0c2a275c, D_0c1ea820 + D_0c1ea824, D_0c26eaa0)) {
                if (D_0c1ea93c & 8) {
                    FUN_0c035560(0x20011A, 174.0f, (float)(i * 24 + 350), -1, D_0c1ea820 * 4 + D_0c1ea824, i, i, 2);
                } else {
                    FUN_0c035560(0x200112, 174.0f, (float)(i * 24 + 350), -1, D_0c1ea820 * 4 + D_0c1ea824, i, i, 2);
                }
            } else {
                FUN_0c035560(0x200112, 174.0f, (float)(i * 24 + 350), -1, D_0c1ea820 * 4 + D_0c1ea824, i, i, 2);
            }
        }
    }
    if (D_0c26ea94 >= 300) D_0c1ea844 = 2;
    D_0c26ea94++;
}

/* Starts the chosen mini game. */
void FUN_0c022cc4(void)
{
    void (*func)(void);

    D_0c26ea24 = 0;
    FUN_0c02274c();
    func = D_0c09d0f8[D_0c1ea824];
    if (func) func();
    D_0c26eaa4 = 0;
}

/* One frame of the chosen mini game. The car stands still until the clock runs. */
void FUN_0c022cee(void)
{
    void (*func)(void);

    FUN_0c02877a(1);
    if (D_0c1eada4.mode != 1 && D_0c26eaa4 == 0) D_0c1739b4[0].drive = 0;
    else D_0c26eaa4 = 1;
    func = D_0c09d138[D_0c1ea824];
    if (func) func();
}

/* Everything of the normal game on again after a mini game. */
void FUN_0c022d30(void)
{
    D_0c26ea24 = 1;
    D_0c26ea28 = 1;
    D_0c26ea2c = 1;
    D_0c26ea30 = 1;
    D_0c26ea38 = 1;
    D_0c26ea3c = 1;
    D_0c26ea40 = 1;
    D_0c26ea34 = 0;
    D_0c175dec = 0;
}
