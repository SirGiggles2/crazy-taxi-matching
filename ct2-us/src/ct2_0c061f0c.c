/* @unit 0C061F0C-0C062268 -macsave=1 +res00 */
/* The cab driver while the cab goes backwards: his motion follows the speed of the cab, he turns round again when it goes forward, and what he does while customers get off. */

struct MAN;

/* a group of customers */
typedef struct PARTY {
    struct MAN *man;
    int     num;            /* 0x04 */
    int     n08;
    int     step;           /* 0x0c */
    int     result;         /* 0x10 */
    int     mood;           /* 0x14 */
    int     w18[18];
    unsigned int f0:1, f1:1, f2:1, f3:1, f4:28;         /* 0x60 */
} PARTY;

/* the part that every person has: the motion that plays */
typedef struct {
    int   **motion;         /* 0x00 */
    float   frame;          /* 0x04 */
    float   speed;          /* 0x08 */
    int     loop;           /* 0x0c */
    int     id;             /* 0x10 */
    int     w14;
    float   last;           /* 0x18 */
    int     w1c[8];
    unsigned int a0:1, a1:1, a2:1, end:1, a4:28;        /* 0x3c */
} PLAY;

/* the driver */
typedef struct {
    PLAY    play;
    int     mat[16];        /* 0x40 */
    int     act;            /* 0x80 what he does */
    int     state;          /* 0x84 */
    PARTY  *party;          /* 0x88 the customers */
    int     w8c;
    int     count;          /* 0x90 frames the cab has been fast or slow enough for another motion */
} DRIVER;

typedef struct {
    int     w00[73];
    int     back;           /* 0x124 */
    int     w128[14];
    float   speed;          /* 0x160 */
} CAR;

extern CAR   D_0c1739b4[];
extern DRIVER D_0c2b7e7c;

#define DRIVER_PLAY ((PLAY *)&D_0c2b7e7c)

extern int   D_0c2aa3f4;
extern int   D_0c8847d8[], D_0c885384[], D_0c885ee0[], D_0c886b54[];
extern int   D_0c887638[];
extern void (*D_0c10dc54[])(PARTY *);

extern float _builtin_fabsf(float);
extern void  FUN_0c05f470(PLAY *, int *, float, float);
extern void  FUN_0c05fab8(float, float);
extern void  FUN_0c06017e(void);
extern int   FUN_0c0621e0(PARTY *);

#pragma inline(set_act)
static void set_act(int act)
{
    D_0c2b7e7c.act = act;
    D_0c2b7e7c.state = 0;
}

void FUN_0c06180c(void)
{
    FUN_0c05f470(DRIVER_PLAY, D_0c8847d8, 0.0f, 10.0f);
    DRIVER_PLAY->a0 = 1;
    D_0c2b7e7c.count = 0;
    D_0c2b7e7c.state++;
}

void FUN_0c06183a(CAR *car)
{
    DRIVER_PLAY->speed = car->speed * 3.5f / 8.4f;
    if (car->speed > 2.4f) {
        D_0c2b7e7c.count++;
        if (D_0c2b7e7c.count > 16) {
            FUN_0c05f470(DRIVER_PLAY, D_0c885384, DRIVER_PLAY->frame, 20.0f);
            DRIVER_PLAY->a0 = 1;
            D_0c2b7e7c.state++;
        }
    } else {
        D_0c2b7e7c.count = 0;
    }
}

void FUN_0c0618a4(CAR *car)
{
    DRIVER_PLAY->speed = car->speed * 3.5f / 8.4f;
    if (car->speed > 8.4f) {
        D_0c2b7e7c.count++;
        if (D_0c2b7e7c.count > 16) {
            FUN_0c05f470(DRIVER_PLAY, D_0c885ee0, DRIVER_PLAY->frame, 20.0f);
            DRIVER_PLAY->a0 = 1;
            D_0c2b7e7c.state++;
        }
    } else if (car->speed < 2.4f) {
        D_0c2b7e7c.count++;
        if (D_0c2b7e7c.count > 16) {
            FUN_0c05f470(DRIVER_PLAY, D_0c8847d8, DRIVER_PLAY->frame, 20.0f);
            DRIVER_PLAY->a0 = 1;
            D_0c2b7e7c.state--;
        }
    } else {
        D_0c2b7e7c.count = 0;
    }
}

void FUN_0c061980(CAR *car)
{
    DRIVER_PLAY->speed = car->speed * 3.5f / 8.4f;
    if (car->speed < 8.4f) {
        D_0c2b7e7c.count++;
        if (D_0c2b7e7c.count > 16) {
            FUN_0c05f470(DRIVER_PLAY, D_0c885384, DRIVER_PLAY->frame, 20.0f);
            DRIVER_PLAY->a0 = 1;
            D_0c2b7e7c.state--;
        }
    } else {
        D_0c2b7e7c.count = 0;
    }
}

void FUN_0c061a10(void)
{
    if (D_0c2b7e7c.state == 0) {
        FUN_0c05f470(DRIVER_PLAY, D_0c886b54, 0.0f, 10.0f);
        DRIVER_PLAY->speed = 1.0f;
        DRIVER_PLAY->a0 = 1;
        D_0c2b7e7c.state++;
    }
    DRIVER_PLAY->speed = _builtin_fabsf(D_0c1739b4->speed) * 3.5f / 2.4f;
    if (D_0c1739b4->back && !DRIVER_PLAY->a2) {
        set_act(12);
    }
    FUN_0c05fab8(1.0f, 0.0f);
}

void FUN_0c061a96(void)
{
    if (D_0c2b7e7c.state >= 0 && D_0c2b7e7c.state < 3) {
        D_0c10dc54[D_0c2b7e7c.state](D_0c2b7e7c.party);
    }
    if (D_0c2b7e7c.party) {
        if (FUN_0c0621e0(D_0c2b7e7c.party)) FUN_0c06017e();
    } else if (D_0c2aa3f4 == 0) {
        FUN_0c06017e();
    }
    FUN_0c05fab8(1.0f, 1.0f);
}

/* 0C0621F2, 44 bytes: not in functions.txt */
void FUN_0c061af2(void)
{
    FUN_0c05f470(DRIVER_PLAY, D_0c887638, 0.0f, 20.0f);
    DRIVER_PLAY->speed = 1.0f;
    DRIVER_PLAY->a0 = 1;
    D_0c2b7e7c.state++;
}
