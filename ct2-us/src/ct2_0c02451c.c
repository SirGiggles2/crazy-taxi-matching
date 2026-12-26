/* @unit 0C02451C-0C0247E0 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C02451C-0C0247E0: mini games: a bar across the road that the car knocks over and that slows it down
   (event function), and the function that sets the game on route 0 up. */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;

typedef struct {                /* player car */
    char p0[0x7C];
    VEC pos;                    /* 7C */
    SVEC ang;                   /* 88 */
    char p8e[0x6A];
    unsigned short dir;         /* F8: the way it moves */
    char pfa[6];
    VEC vel;                    /* 100 */
    char p10c[0x24];
    float radius;               /* 130: of a wheel */
    char p134[0x2C];
    float speed;                /* 160 */
    float rpm;                  /* 164 */
    char p168[4];
    float vx, vy;               /* 16C */
} CAR;

typedef struct {                /* event work of one bar */
    char p0[0x14];
    int step;                   /* 14: 0 stands, 1 falls, 2 lies */
    VEC pos;                    /* 18 */
    short ang;                  /* 24 */
    short dang;                 /* 26 */
} BAR;

extern CAR D_0c1739b4[];
extern int D_0c26ea24;
extern int D_0c26ea38;
extern int D_0c26eaa8;                  /* step of the mini game */
extern SVEC D_0c097b38;
extern int D_0c3c9988[];

void FUN_0c026ce6(void);
void FUN_0c029574(int no);
void FUN_0c04b180(int route);
void FUN_0c058ca6(int no, int a);
void FUN_0c072150(int ang, float *s, float *c);     /* nlFastSinCos */
void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlRotateAX(int ang);
void FUN_0c073a60(VEC *v);                          /* nlTranslateV */
void nlObjPutUseViewMatrix(int *obj);

/* One frame of a bar: did the car run into it, how it swings and settles, and drawing it. */
void FUN_0c0244e4(BAR *e)
{
    CAR *car = D_0c1739b4;
    float t, y;

    if (e->step == 0) {
        if ((car->pos.z >= e->pos.z && car->pos.z + car->vel.z - 10.0f <= e->pos.z)
            || (car->pos.z <= e->pos.z && e->pos.z <= car->pos.z + car->vel.z + 10.0f)) {
            t = (car->pos.z - e->pos.z) / car->pos.z;
            y = car->pos.y + car->vel.y * t;
            if (y < 40.0f) {
                e->step = 1;
                if (car->pos.z >= e->pos.z) e->dang = car->vel.z * y * 10.0f;
                else e->dang = car->vel.z * y * 7.5f;
                y += 5.0f;
                car->speed *= y / 45.0f * 0.85f;
                car->vx *= y / 45.0f * 0.85f;
                car->vy *= y / 45.0f * 0.85f;
                car->rpm = car->speed * 3600.0f / (car->radius * 6.283f);
                FUN_0c072150(car->dir, &car->vel.x, &car->vel.z);
                car->vel.x *= car->speed;
                car->vel.z *= car->speed;
                FUN_0c058ca6(0x10BA9, 0);
            }
        }
    }
    if (e->step == 1) {
        e->ang += e->dang;
        if (e->ang > 0) e->dang -= 4;
        else e->dang -= 128;
        if (e->ang > 0x2000) {
            e->ang = 0x2000;
            e->dang = -(e->dang * 0.6f);
            if (e->dang > -8) e->step = 2;
        }
        if (e->ang < -0x4000) {
            e->ang = -0x4000;
            e->dang = -(e->dang * 0.4f);
            if (e->dang < 0x100) e->step = 2;
        }
    }
    nlPushMatrix(0);
    FUN_0c073a60(&e->pos);
    nlRotateAX(e->ang);
    nlObjPutUseViewMatrix(D_0c3c9988);
    nlPopMatrix(1);
    FUN_0c026ce6();
}

/* Start of the game on route 0. */
void FUN_0c024708(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 0;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    car->pos.x = 0.0f;
    car->pos.y = 0.0f;
    car->pos.z = 500.0f;
    car->ang = D_0c097b38;
    car->ang.y = 0x8000;
    FUN_0c04b180(0);
    FUN_0c029574(0);
}
