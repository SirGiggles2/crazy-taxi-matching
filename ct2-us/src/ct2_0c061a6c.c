/* @unit 0C061A6C-0C061F0C -macsave=1 +res00 */
/* The cab driver: his motion follows the speed of the cab, he turns to the customers who board, and he goes back to driving. */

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

/* a customer */
typedef struct MAN {
    PLAY    play;
} MAN;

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
extern int   D_0c8810a4[], D_0c8819d4[], D_0c882dc4[], D_0c883820[], D_0c88404c[];
extern void (*D_0c10dc38[])(PARTY *);
extern void (*D_0c10dc44[])(CAR *);

extern float _builtin_fabsf(float);
extern float FUN_0c05b422(float, int *);
extern void  FUN_0c05f470(PLAY *, int *, float, float);
extern void  FUN_0c05f98c(void);
extern void  FUN_0c05f9b0(float);
extern void  FUN_0c05fab8(float, float);
extern void  FUN_0c06017e(void);
extern int   FUN_0c0621e0(PARTY *);
extern void  FUN_0c06aae4(int, int, int);

#pragma inline(set_act)
static void set_act(int act)
{
    D_0c2b7e7c.act = act;
    D_0c2b7e7c.state = 0;
}

void FUN_0c06136c(CAR *car)
{
    DRIVER_PLAY->speed = car->speed * 2.5f / 4.2f;
    if (car->speed > 4.2f) {
        D_0c2b7e7c.count++;
        if (D_0c2b7e7c.count > 16) {
            FUN_0c05f470(DRIVER_PLAY, D_0c8819d4, DRIVER_PLAY->frame, 20.0f);
            DRIVER_PLAY->a0 = 1;
            D_0c2b7e7c.state++;
        }
    } else {
        D_0c2b7e7c.count = 0;
    }
}

void FUN_0c0613d2(CAR *car)
{
    DRIVER_PLAY->speed = car->speed * 2.5f / 8.2f;
    if (car->speed > 8.2f) {
        D_0c2b7e7c.count++;
        if (D_0c2b7e7c.count > 16) {
            FUN_0c05f470(DRIVER_PLAY, D_0c882dc4, DRIVER_PLAY->frame, 20.0f);
            DRIVER_PLAY->a0 = 1;
            D_0c2b7e7c.state++;
        }
    } else if (car->speed < 4.2f) {
        D_0c2b7e7c.count++;
        if (D_0c2b7e7c.count > 16) {
            FUN_0c05f470(DRIVER_PLAY, D_0c8810a4, DRIVER_PLAY->frame, 20.0f);
            DRIVER_PLAY->a0 = 1;
            D_0c2b7e7c.state--;
        }
    } else {
        D_0c2b7e7c.count = 0;
    }
}

void FUN_0c0614ac(CAR *car)
{
    DRIVER_PLAY->speed = car->speed * 2.5f / 13.6f;
    if (car->speed < 8.2f) {
        D_0c2b7e7c.count++;
        if (D_0c2b7e7c.count > 16) {
            FUN_0c05f470(DRIVER_PLAY, D_0c8819d4, DRIVER_PLAY->frame, 20.0f);
            DRIVER_PLAY->a0 = 1;
            D_0c2b7e7c.state--;
        }
    } else {
        D_0c2b7e7c.count = 0;
    }
}

void FUN_0c061516(void)
{
    CAR *car = D_0c1739b4;

    if (D_0c2b7e7c.state == 0) {
        FUN_0c05f470(DRIVER_PLAY, D_0c883820, 0.0f, 10.0f);
        DRIVER_PLAY->a0 = 1;
        D_0c2b7e7c.state++;
    }
    DRIVER_PLAY->speed = _builtin_fabsf(car->speed) * 2.5f / 3.5f;
    if (DRIVER_PLAY->speed < 0.0f) {
        DRIVER_PLAY->speed = 0.0f;
    } else if (DRIVER_PLAY->speed > 3.0f) {
        DRIVER_PLAY->speed = 3.0f;
    }
    if (D_0c1739b4->back && !DRIVER_PLAY->a2) {
        set_act(9);
    }
    FUN_0c05f98c();
    FUN_0c05f9b0(-DRIVER_PLAY->frame + 59.0f);
}

void FUN_0c061608(void)
{
    if (D_0c2b7e7c.state >= 0 && D_0c2b7e7c.state < 3) {
        D_0c10dc38[D_0c2b7e7c.state](D_0c2b7e7c.party);
    }
    if (D_0c2b7e7c.party) {
        if (FUN_0c0621e0(D_0c2b7e7c.party)) FUN_0c06017e();
    } else if (D_0c2aa3f4 == 0) {
        FUN_0c06017e();
    }
    FUN_0c05f98c();
}

void FUN_0c06165a(void)
{
    FUN_0c05f470(DRIVER_PLAY, D_0c88404c, 0.0f, 20.0f);
    DRIVER_PLAY->speed = 1.0f;
    DRIVER_PLAY->a0 = 1;
    D_0c2b7e7c.state++;
}

void FUN_0c061686(PARTY *g)
{
    if (g) {
        if (g->step == 3) {
            FUN_0c06aae4(g->man->play.id, g->f2 ? 2 : g->mood, g->num);
        } else if (g->step <= 3) {
            return;
        }
    }
    D_0c2b7e7c.state = 2;
}

void FUN_0c06170a(void)
{
}

void FUN_0c06170e(void)
{
    CAR *car = D_0c1739b4;

    if (D_0c2b7e7c.state >= 0 && D_0c2b7e7c.state < 4) {
        D_0c10dc44[D_0c2b7e7c.state](car);
    }
    if (DRIVER_PLAY->speed < 0.0f) {
        DRIVER_PLAY->speed = 0.0f;
    } else if (DRIVER_PLAY->speed > 3.5f) {
        DRIVER_PLAY->speed = 3.5f;
    }
    if (DRIVER_PLAY->a2) {
        DRIVER_PLAY->frame += DRIVER_PLAY->speed;
        DRIVER_PLAY->frame = FUN_0c05b422(DRIVER_PLAY->frame, *DRIVER_PLAY->motion);
        DRIVER_PLAY->last = DRIVER_PLAY->frame;
    }
    if (car->back == 0 && car->speed < 0.1f && !DRIVER_PLAY->a2) {
        set_act(13);
    }
    FUN_0c05fab8(1.0f, 1.0f);
}
