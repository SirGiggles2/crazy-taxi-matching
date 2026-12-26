/* @unit 0C02302C-0C023494 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C02302C-0C023494: mini games: one frame of the race down to a goal in time, and the long jump: how far the
   car flies, with the distance to beat and the distance flown on the screen; and the functions that set two games up. */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;

typedef struct {                /* one wheel */
    int ground;                 /* 00: what it stands on, 10 is the landing area */
    char p4[0x80];
} WHEEL;

typedef struct {                /* player car */
    char p0[0x54];
    int drive;                  /* 54: 0 takes the car away from the player */
    char p58[0x24];
    VEC pos;                    /* 7C */
    SVEC ang;                   /* 88 */
    char p8e[0x116];
    WHEEL wheel[4];             /* 1A4 */
} CAR;

typedef struct {
    int mode;                   /* 00: 1 while the clock runs */
    int w4, w8;
    int left;                   /* 0C: time left */
} CLOCK;

extern CAR D_0c1739b4[];
extern CLOCK D_0c1eada4;
extern int D_0c26ea24;
extern int D_0c26ea38;
extern int D_0c26eaa8;                  /* step of the mini game */
extern int D_0c26eaac;                  /* 1 once the car took off */
extern float D_0c26eab0;                /* distance flown */
extern int D_0c26eab4;                  /* time used, or the distance in hundredths */
extern int D_0c2aa3f0;
extern SVEC D_0c097b38;
extern char D_0c09d190[];               /* "target 250m." */
extern char D_0c09d19c[];               /* "  your leap" */

void FUN_0c022794(int result);
void FUN_0c0227a0(int a);
void FUN_0c0228cc(void);
void FUN_0c0228f0(int a, int time);
void FUN_0c027f28(int font);
void pfSize(float w, float h);
void FUN_0c02803a(int c0, int c1, int c2, int c3);
void FUN_0c029574(int no);
void FUN_0c04b180(int route);
void FUN_0c058974(int x, int y, int time);
void FUN_0c058aa0(int x, int y, int dist, int unit);
void pfTextCenterPut(int x, int y, char *s);

/* Start of the race on route 0. */
void FUN_0c022ff4(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 0;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    car->pos.x = 0.0f;
    car->pos.y = 0.0f;
    car->pos.z = -4.0f;
    car->ang = D_0c097b38;
    car->ang.y = 0x8000;
    FUN_0c04b180(0);
    FUN_0c029574(0);
}

/* One frame of the race: the time used so far; won behind the goal, lost when the clock has run out. */
void FUN_0c02303a(void)
{
    CAR *car = D_0c1739b4;

    switch (D_0c26eaa8) {
    case 0:
        D_0c26eaa8++;
        D_0c26eab4 = 0;
        break;
    case 1:
        if (D_0c1eada4.mode == 1) {
            D_0c26eab4++;
            FUN_0c027f28(2);
            pfSize(1.0f, 1.0f);
            FUN_0c02803a(0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00);
            FUN_0c058974(320, 232, D_0c26eab4);
        }
        if (car->pos.z < -4000.0f) {
            FUN_0c0228cc();
            car->drive = 0;
            D_0c26eaa8 = 3;
        } else if (D_0c1eada4.left <= 0) {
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

/* Start of the long jump on route 1. */
void FUN_0c023176(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 0;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    car->pos.x = 0.0f;
    car->pos.y = 5650.0f;
    car->pos.z = -70.0f;
    car->ang = D_0c097b38;
    car->ang.y = 0x8000;
    FUN_0c04b180(1);
    FUN_0c029574(1);
}

/* One frame of the long jump: more than 250 metres win. (Every arm needs its own break to match.) */
void FUN_0c0231c0(void)
{
    CAR *car = D_0c1739b4;

    switch (D_0c26eaa8) {
    case 0:
        D_0c26eaa8++;
        D_0c26eab0 = 0.0f;
        D_0c26eab4 = 0;
        D_0c26eaac = 0;
        break;
    case 1:
        if (car->pos.z < -3550.0f) {
            D_0c26eab0 = (-car->pos.z + -3500.0f) * 0.1f;
            D_0c26eab4 = D_0c26eab0 * 100.0f;
            D_0c26eaac = 1;
        }
        if (car->wheel[0].ground == 10 || car->wheel[1].ground == 10 || car->wheel[2].ground == 10
            || car->wheel[3].ground == 10) {
            D_0c26eab4 = D_0c26eab0 * 100.0f;
            if (D_0c26eab0 < 250.0f) {
                FUN_0c022794(0);
                D_0c26eaa8 = 2;
                break;
            } else {
                FUN_0c0228cc();
                D_0c26eaa8 = 3;
                break;
            }
            break;
        } else if (D_0c1eada4.left <= 0) {
            FUN_0c022794(1);
            car->drive = 0;
            D_0c26eaa8 = 2;
            break;
        }
        break;
    case 2:
        FUN_0c0227a0(0);
        break;
    case 3:
        FUN_0c0228f0(0, D_0c26eab4);
        break;
    }
    if (D_0c2aa3f0 != 1) {
        FUN_0c027f28(0);
        pfSize(1.2f, 1.2f);
        FUN_0c02803a(0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00);
        pfTextCenterPut(540, 32, D_0c09d190);
        pfTextCenterPut(540, 64, D_0c09d19c);
        FUN_0c027f28(2);
        pfSize(1.0f, 1.0f);
        if (D_0c26eab0 > 250.0f) FUN_0c02803a(0xFF00FF00, 0xFF00FF00, 0xFF00FF00, 0xFF00FF00);
        else FUN_0c02803a(0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
        FUN_0c058aa0(540, 84, D_0c26eab4, 1);
        FUN_0c02803a(-1, -1, -1, -1);
    }
}

/* Start of the game on route 7. */
void FUN_0c0233aa(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 0;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    D_0c26eaac = 0;
    car->pos.x = 0.0f;
    car->pos.y = 0.0f;
    car->pos.z = 400.0f;
    car->ang = D_0c097b38;
    car->ang.y = 0x8000;
    FUN_0c04b180(7);
    FUN_0c029574(7);
}
