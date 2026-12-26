/* @unit 0C025BE0-0C0265B4 -macsave=1 +res00 +asmfunc=FUN_0c025ffc */
/* FUN_0c025ffc is not solved yet (6 instructions off, only their order at its start): the build keeps Sega's instructions for it. */
/* Mini games: three races to a goal in time (routes 8, 11 and 12), and taking 29 customers to their goals in time.
   Each game has a function that sets it up (course, collision, where the car stands) and one that runs every frame. */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;

typedef struct {                /* player car */
    char p0[0x54];
    int drive;                  /* 54: 0 takes the car away from the player */
    char p58[0x24];
    VEC pos;                    /* 7C */
    SVEC ang;                   /* 88 */
    char p8e[0xd2];
    float speed;                /* 160 */
    char p164[0x38];
    short w19c;                 /* 19C */
    char p19e[0x22a];
    int ground;                 /* 3C8 */
} CAR;

typedef struct {
    int mode;                   /* 00: 1 while the clock runs */
    int w4, w8;
    int left;                   /* 0C: time left */
} CLOCK;

typedef struct {                /* place where a customer wants to go */
    char type;
    VEC pos;                    /* 04 */
    int w10, w14, w18;
} GOAL;

extern char D_0c09d178[];               /* "remaining customer(s)" */
extern char D_0c09dd48[];               /* "/29" */
extern CAR D_0c1739b4[];
extern int D_0c173d80;                  /* driver */
extern GOAL D_0c175a14[];              /* the first one is not a goal */
extern int D_0c175df0;                  /* goals reached */
extern int D_0c175e58;
extern int D_0c1ea81c;                  /* course */
extern CLOCK D_0c1eada4;
extern int D_0c26ea24;
extern int D_0c26ea38;
extern int D_0c26eaa8;                  /* step of the mini game */
extern int D_0c26eaac;                  /* 0: on the way, 1: goal just shown, 2: customer just dropped off */
extern int D_0c26eab4;                  /* time used */
extern int D_0c26eab8;                  /* time used at the last goal */
extern int D_0c26eabc;                  /* frames in this state */
extern int D_0c26eb28;                  /* customers done */
extern short D_0c26eb2c;                /* direction of the arrow */
extern int D_0c2aa3f0;
extern int D_0c2abfc0;
extern int D_0c2b8148;
extern SVEC D_0c097b38;
extern char *D_0c09e124;
extern int D_0c1234a4[];                /* order of the goals */

void FUN_0c0166c0(short ang, float len, int color);
unsigned short FUN_0c021476(GOAL *goal, short *ang);
void FUN_0c022794(int result);
void FUN_0c0227a0(int a);
void FUN_0c0228cc(void);
void FUN_0c0228f0(int a, int time);
void FUN_0c022d9c(int count, int a);
void FUN_0c022de2(int left, int count, int a);
void FUN_0c027f28(int font);
void FUN_0c027fbe(float x, float y);
void pfSize(float w, float h);
void FUN_0c02803a(int c0, int c1, int c2, int c3);
float FUN_0c02806c(char *s);
void FUN_0c028196(void);
void FUN_0c0281b6(char *s);
void FUN_0c0281d4(int n, int width);
void FUN_0c02842e(char *s);
void FUN_0c02897a(int n);
void FUN_0c0293d4(int a);
void FUN_0c0293da(int goal, int a);
void FUN_0c0293ea(float len, int a);
void FUN_0c0293f2(int a);
void FUN_0c029528(void);
void FUN_0c029574(int no);
void FUN_0c02d3e8(int goal, int a, float size);
int FUN_0c02d694(VEC *pos, int goal);
void FUN_0c02d826(VEC *pos);
void FUN_0c0491d8(int course);
void FUN_0c04b180(int route);
void FUN_0c058974(int x, int y, int time);
void FUN_0c058ca6(int no, int a);
void pfTextCenterPut(int x, int y, char *s);
void FUN_0c069040(int n);
void FUN_0c069230(int goal);
void FUN_0c069890(void);
int FUN_0c06989a(void);
float nlLength(VEC *a, VEC *b);
void nlPushMatrix(void *m);
void nlPopMatrix(int n);
int FUN_0c07ffac(int x);                /* abs */
float _builtin_fabsf(float x);

/* start of the mini game on route 8 */
void FUN_0c025ba8(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 1;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    car->pos.x = -540.0f;
    car->pos.y = 0.0f;
    car->pos.z = -500.0f;
    car->ang = D_0c097b38;
    car->ang.y = 0x8000;
    FUN_0c04b180(8);
    FUN_0c029574(8);
}

/* one step of it: the car must not fall off either */
void FUN_0c025bf2(void)
{
    CAR *car = D_0c1739b4;

    switch (D_0c26eaa8) {
    case 0:
        D_0c26eaa8++;
        D_0c26eab4 = 0;
        break;
    case 1:
        if (D_0c175df0 >= 1) {
            FUN_0c0228cc();
            car->drive = 0;
            D_0c26eaa8 = 3;
            break;
        }
        if (D_0c1eada4.mode == 1) D_0c26eab4++;
        if (car->pos.y < -500.0f) {
            FUN_0c022794(3);
            D_0c26eaa8 = 2;
            D_0c175e58 = 8;
            break;
        }
        if (D_0c1eada4.left <= 0) {
            FUN_0c022794(1);
            car->drive = 0;
            D_0c26eaa8 = 2;
        }
        break;
    case 2:
        FUN_0c0227a0(0);
        break;
    case 3:
        FUN_0c0228f0(0, D_0c26eab4);
        break;
    }
}

/* start of the mini game on route 11 */
void FUN_0c025cfe(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 1;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    car->pos.x = 0.0f;
    car->pos.y = 0.0f;
    car->pos.z = -4.0f;
    car->ang = D_0c097b38;
    car->ang.y = 0x8000;
    FUN_0c04b180(11);
    FUN_0c029574(11);
}

/* one step of it */
void FUN_0c025d44(void)
{
    CAR *car = D_0c1739b4;

    switch (D_0c26eaa8) {
    case 0:
        D_0c26eaa8++;
        D_0c26eab4 = 0;
        break;
    case 1:
        if (D_0c175df0 > 0) {
            FUN_0c0228cc();
            car->drive = 0;
            D_0c26eaa8 = 3;
            break;
        }
        if (D_0c1eada4.mode == 1) D_0c26eab4++;
        if (car->pos.y < -300.0f) {
            FUN_0c022794(2);
            D_0c26eaa8 = 2;
            D_0c175e58 = 8;
            break;
        }
        if (D_0c1eada4.left <= 0) {
            FUN_0c022794(1);
            car->drive = 0;
            D_0c26eaa8 = 2;
        }
        break;
    case 2:
        FUN_0c0227a0(0);
        break;
    case 3:
        FUN_0c0228f0(0, D_0c26eab4);
        break;
    }
}

/* start of the mini game on route 12 */
void FUN_0c025e4e(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 1;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    car->pos.x = 0.0f;
    car->pos.y = 0.0f;
    car->pos.z = -4.0f;
    car->ang = D_0c097b38;
    car->ang.y = 0x8000;
    FUN_0c04b180(12);
    FUN_0c029574(12);
}

/* one step of it */
void FUN_0c025e94(void)
{
    CAR *car = D_0c1739b4;

    switch (D_0c26eaa8) {
    case 0:
        D_0c26eaa8++;
        D_0c26eab4 = 0;
        break;
    case 1:
        if (D_0c175df0 > 0) {
            FUN_0c0228cc();
            car->drive = 0;
            D_0c26eaa8 = 3;
            break;
        }
        if (D_0c1eada4.mode == 1) D_0c26eab4++;
        if (car->pos.y < -300.0f) {
            FUN_0c022794(2);
            D_0c26eaa8 = 2;
            D_0c175e58 = 8;
            break;
        }
        if (D_0c1eada4.left <= 0) {
            FUN_0c022794(1);
            car->drive = 0;
            D_0c26eaa8 = 2;
        }
        break;
    case 2:
        FUN_0c0227a0(0);
        break;
    case 3:
        FUN_0c0228f0(0, D_0c26eab4);
        break;
    }
}

/* start of the game with 29 customers, in the first course */
void FUN_0c025fa4(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 1;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    car->pos.x = -8651.0f;
    car->pos.y = 2.0f;
    car->pos.z = 3817.0f;
    car->ang.x = 0;
    car->ang.y = 0x5fff;
    car->ang.z = 0;
    D_0c1ea81c = 0;
    FUN_0c029528();
    FUN_0c0491d8(D_0c1ea81c);
    FUN_0c022d9c(29, 0);
}

/* one step of it: shows the next goal, points the arrow at it, and counts it when the car stops there */
void FUN_0c025ffc(void)
{
    int col = 0xffffff00;
    GOAL *tab = D_0c175a14;
    int *order = D_0c1234a4;
    CAR *car = D_0c1739b4;
    GOAL *goal;
    float len;
    int n;

    switch (D_0c26eaa8) {
    case 0:
        D_0c26eaa8++;
        D_0c26eab4 = 0;
        D_0c26eaac = 1;
        D_0c26eabc = 0;
        D_0c26eabc = 0;         /* again: no code comes out, but it settles the register numbers */
        D_0c26eb28 = 0;
        D_0c26eb2c = 0;
        goal = &tab[order[0]] + 1;
        FUN_0c02d826(&goal->pos);
        FUN_0c0293ea(nlLength(&goal->pos, &car->pos), 0);
        FUN_0c0293da(order[D_0c26eb28], 0);
        FUN_0c0293d4(1);
        FUN_0c0293f2(0);
        FUN_0c02897a(0);
        FUN_0c069040(29);
        break;
    case 1:
        if (D_0c26eaac == 1) {
            D_0c26eabc++;
            if (D_0c26eabc > 90) {
                FUN_0c02897a(1);
                D_0c26eaac = 0;
                D_0c26eabc = 0;
            }
        } else if (D_0c26eaac == 2) {
            D_0c26eabc++;
            FUN_0c027f28(2);
            pfSize(1.0f, 1.0f);
            FUN_0c02803a(col, col, col, col);
            FUN_0c058974(320, 332, D_0c26eab8);
            if (FUN_0c06989a()) {
                goal = &tab[order[D_0c26eb28]] + 1;
                FUN_0c02d826(&goal->pos);
                FUN_0c0293da(order[D_0c26eb28], 0);
                FUN_0c0293d4(1);
                FUN_0c02897a(0);
                D_0c26eaac = 1;
                D_0c26eabc = 0;
                car->drive = 1;
            }
        }
        nlPushMatrix(0);
        FUN_0c02d3e8(order[D_0c26eb28], 4, 100.0f);
        nlPopMatrix(1);
        goal = &tab[order[D_0c26eb28]] + 1;
        len = nlLength(&goal->pos, &car->pos);
        FUN_0c0293ea(len, 0);
        n = FUN_0c021476(goal, &D_0c26eb2c);
        D_0c2b8148 = n;
        if (FUN_0c02d694(&car->pos, order[D_0c26eb28])) {
            if (D_0c2abfc0) FUN_0c0166c0(D_0c26eb2c, len, 2);
            else FUN_0c0166c0(D_0c26eb2c, len, 1);
            if (_builtin_fabsf(car->speed) <= 0.15f) {
                if (FUN_0c07ffac(car->w19c) < 16) {
                    if (car->pos.y - goal->pos.y < 40.0f
                        || (D_0c1ea81c == 0 && (goal->type == 17 || goal->type == 28))
                        || (D_0c1ea81c == 1 && (goal->type == 19 || goal->type == 30))) {
                        if (car->pos.y - goal->pos.y > -40.0f && car->ground) {
                            FUN_0c0293f2(0);
                            FUN_0c02897a(2);
                            if (D_0c173d80 < 8) {
                                FUN_0c058ca6(0x300a9, 0);
                            } else if (D_0c173d80 < 16) {
                                FUN_0c058ca6(0xa05a9, 0);
                            } else {
                                FUN_0c058ca6(0xb05a9, 0);
                            }
                            D_0c26eb28++;
                            D_0c26eab8 = D_0c26eab4;
                            FUN_0c069890();
                            if (D_0c26eb28 >= 29) {
                                FUN_0c0228cc();
                                car->drive = 0;
                                car->drive = 0;         /* again: no code comes out, but it settles the register numbers */
                                D_0c26eaa8 = 3;
                                D_0c26eabc = 0;
                                break;
                            } else {
                                D_0c26eaac = 2;
                                D_0c26eabc = 0;
                                car->drive = 0;
                            }
                        }
                    }
                }
            }
        } else {
            FUN_0c0166c0(D_0c26eb2c, len, 0);
        }
        if (D_0c1eada4.mode == 1) D_0c26eab4++;
        if (D_0c1eada4.left <= 0) {
            FUN_0c022794(1);
            car->drive = 0;
            D_0c26eaa8 = 2;
        }
        break;
    case 2:
        FUN_0c0227a0(0);
        break;
    case 3:
        FUN_0c0228f0(0, D_0c26eab4);
        D_0c26eabc++;
        if (D_0c26eabc == 60) FUN_0c02897a(4);
        break;
    }
    FUN_0c069230(order[D_0c26eb28]);
    if (D_0c2aa3f0 != 1) {
        FUN_0c027f28(0);
        pfSize(1.2f, 1.2f);
        FUN_0c02803a(col, col, col, col);
        pfTextCenterPut(510, 32, D_0c09d178);
        FUN_0c027f28(2);
        pfSize(1.2f, 1.2f);
        FUN_0c02803a(col, col, col, col);
        FUN_0c028196();
        FUN_0c0281d4(29 - D_0c26eb28, 0);
        FUN_0c0281b6(D_0c09dd48);
        FUN_0c027fbe(-(FUN_0c02806c(D_0c09e124) * 0.5f) + 520.0f, 52.0f);
        FUN_0c02842e(D_0c09e124);
        FUN_0c02803a(col, -1, -1, -1);
    }
    FUN_0c022de2(29 - D_0c26eb28, 29, 0);
}
