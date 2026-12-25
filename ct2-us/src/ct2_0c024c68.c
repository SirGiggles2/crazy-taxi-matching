/* @unit 0C024C68-0C025988 +res00 +csym=0C09D214 */
/* Crazy Taxi 2 US 0C024C68-0C025988: mini games: bursting fifteen balloons in time, and reaching a goal in time.
   Each game has a function that sets it up (course, collision, where the car stands) and one that runs every frame. */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;

typedef struct {                /* player car */
    char p0[0x54];
    int drive;                  /* 54: 0 takes the car away from the player */
    char p58[0x24];
    VEC pos;                    /* 7C */
    SVEC ang;                   /* 88 */
    char p8e[0x72];
    VEC vel;                    /* 100 */
} CAR;

typedef struct {                /* event work of one balloon */
    char p0[0x14];
    int hit;                    /* 14: 1 after the car touched it, it flies off and shrinks */
    float size;                 /* 18 */
    VEC pos;                    /* 1C */
    VEC vel;                    /* 28 */
    float radius;               /* 34 */
    float r, g, b;              /* 38 */
    unsigned short ax, az;      /* 44 */
    unsigned short dax, daz;    /* 48 */
} BALLOON;

typedef struct {
    int mode;                   /* 00: 1 while the clock runs */
    int w4, w8;
    int left;                   /* 0C: time left */
} CLOCK;

extern CAR D_0c1739b4[];
extern int D_0c175df0;                  /* goals reached */
extern int D_0c175e58;
extern int D_0c1ea93c;                  /* frame counter */
extern CLOCK D_0c1eada4;
extern int D_0c26ea24;
extern int D_0c26ea38;
extern int D_0c26eaa8;                  /* step of the mini game */
extern int D_0c26eaac;                  /* balloons left */
extern int D_0c26eab4;                  /* time used */
extern int D_0c2aa3f0;
extern VEC D_0c097b20;
extern SVEC D_0c097b38;
extern char *D_0c09e124;
extern int D_0c3ba160[];
extern int D_0c404210[];
extern int D_0c4f4988[];

void *set_event(int size, void (*func)(BALLOON *));
void nlCloseEvent(BALLOON *e);
void FUN_0c022794(int result);
void FUN_0c0227a0(int a);
void FUN_0c0228cc(void);
void FUN_0c0228f0(int a, int time);
void FUN_0c022d9c(int count, int a);
void FUN_0c022de2(int left, int count, int a);
void FUN_0c026ce6(void);
void FUN_0c027f28(int font);
void FUN_0c027fbe(float x, float y);
void pfSize(float w, float h);
void FUN_0c02803a(int c0, int c1, int c2, int c3);
float FUN_0c02806c(char *s);
void FUN_0c028196(void);
void FUN_0c0281b6(char *s);
void FUN_0c0281d4(int n, int width);
void FUN_0c02842e(char *s);
void FUN_0c029574(int no);
void FUN_0c04b180(int route);
void FUN_0c058ca6(int no, int a);
void pfTextCenterPut(int x, int y, char *s);
float FUN_0c070e80(void);
float nlLength(VEC *a, VEC *b);
void nlPushMatrix(void *m);
void nlPopMatrix(int n);
void nlRotateAX(int ang);
void nlRotateAZ(int ang);
void nlScale(float x, float y, float z);
void FUN_0c073a30(float x, float y, float z);
void FUN_0c073a60(VEC *v);
void FUN_0c074f20(float s);
void FUN_0c076230(float r, float g, float b);
void nlObjPutUseViewMatrix(int *obj);
void nlObjPutUseViewMatrixTrnsl(int *obj, float alpha);

void FUN_0c024f94(float x, float y, float z, float r, float g, float b);
void FUN_0c025088(BALLOON *e);

/* start of the balloon game on route 4 */
void US_0c024c68(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 0;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    car->pos.x = 0.0f;
    car->pos.y = 0.0f;
    car->pos.z = 0.0f;
    car->ang = D_0c097b38;
    FUN_0c04b180(4);
    FUN_0c029574(4);
}

/* one step of it, and the number of balloons left on the screen */
void FUN_0c024c6c(void)
{
    CAR *car = D_0c1739b4;

    switch (D_0c26eaa8) {
    case 0:
        D_0c26eaa8++;
        D_0c26eab4 = 0;
        D_0c26eaac = 0;
        FUN_0c024f94(500.0f, 25.0f, 200.0f, 1.0f, 0.0f, 0.0f);
        FUN_0c024f94(-100.0f, 45.0f, -400.0f, 1.0f, 0.4f, 0.0f);
        FUN_0c024f94(-300.0f, 50.0f, 100.0f, 1.0f, 0.8f, 0.0f);
        FUN_0c024f94(150.0f, 40.0f, 200.0f, 0.8f, 1.0f, 0.0f);
        FUN_0c024f94(-800.0f, 45.0f, -180.0f, 0.4f, 1.0f, 0.0f);
        FUN_0c024f94(-120.0f, 25.0f, 300.0f, 0.0f, 1.0f, 0.0f);
        FUN_0c024f94(200.0f, 40.0f, 600.0f, 0.0f, 1.0f, 0.4f);
        FUN_0c024f94(100.0f, 45.0f, 550.0f, 0.0f, 1.0f, 0.8f);
        FUN_0c024f94(400.0f, 25.0f, -120.0f, 0.0f, 0.8f, 1.0f);
        FUN_0c024f94(425.0f, 25.0f, -145.0f, 0.0f, 0.4f, 1.0f);
        FUN_0c024f94(-650.0f, 25.0f, -420.0f, 0.0f, 0.0f, 1.0f);
        FUN_0c024f94(600.0f, 25.0f, -570.0f, 0.4f, 0.0f, 1.0f);
        FUN_0c024f94(0.0f, 60.0f, 0.0f, 0.8f, 0.0f, 1.0f);
        FUN_0c024f94(-294.0f, 20.0f, 391.0f, 1.0f, 0.0f, 0.8f);
        FUN_0c024f94(-294.0f, 60.0f, 391.0f, 1.0f, 0.0f, 0.4f);
        break;
    case 1:
        if (D_0c26eaac <= 0) {
            FUN_0c0228cc();
            D_0c26eaa8 = 3;
            break;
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
        break;
    }
    if (D_0c2aa3f0 != 1) {
        FUN_0c027f28(0);
        pfSize(1.2f, 1.2f);
        FUN_0c02803a(0xffffff00, 0xffffff00, 0xffffff00, 0xffffff00);
        pfTextCenterPut(510, 32, "remaining balloon(s)");
        FUN_0c027f28(2);
        pfSize(1.0f, 1.0f);
        FUN_0c02803a(0xffffff00, 0xffffff00, 0xffffff00, 0xffffff00);
        FUN_0c028196();
        FUN_0c0281d4(D_0c26eaac, 0);
        FUN_0c0281b6("/15");
        FUN_0c027fbe(-(FUN_0c02806c(D_0c09e124) * 0.5f) + 520.0f, 52.0f);
        FUN_0c02842e(D_0c09e124);
        FUN_0c02803a(0xffffff00, -1, -1, -1);
    }
}

/* puts up one balloon */
void FUN_0c024f94(float x, float y, float z, float r, float g, float b)
{
    BALLOON *e;

    e = set_event(sizeof(BALLOON), FUN_0c025088);
    if (e != 0) {
        e->hit = 0;
        e->pos.x = x;
        e->pos.y = y;
        e->pos.z = z;
        e->vel = D_0c097b20;
        e->radius = 40.0f;
        e->size = 1.0f;
        e->r = r;
        e->g = g;
        e->b = b;
        e->az = 0;
        e->ax = 0;
        D_0c26eaac++;
    }
}

/* one balloon */
void FUN_0c025088(BALLOON *e)
{
    CAR *car = D_0c1739b4;
    float len;

    if (e->hit == 0) {
        len = nlLength(&e->pos, &car->pos);
        if (len < e->radius + 5.0f) {
            e->hit = 1;
            D_0c26eaac--;
            FUN_0c058ca6(0xba9, 0);
            if (D_0c1ea93c & 1) {
                e->dax = (int)(FUN_0c070e80() * 1536.0f) + 0x600;
            } else {
                e->dax = -(int)(FUN_0c070e80() * 1536.0f) + 0xfa00;
            }
            if (D_0c1ea93c & 2) {
                e->daz = (int)(FUN_0c070e80() * 1024.0f) + 0x400;
            } else {
                e->daz = -(int)(FUN_0c070e80() * 1024.0f) + 0xfc00;
            }
            e->vel.x = car->vel.x * 0.7f;
            e->vel.z = car->vel.z * 0.7f;
        }
    }
    FUN_0c076230(e->r, e->g, e->b);
    if (e->hit == 1) {
        nlPushMatrix(0);
        FUN_0c073a60(&e->pos);
        nlPushMatrix(0);
        FUN_0c073a30(0.0f, e->size * 25.0f + -28.0f, 0.0f);
        nlScale(10.0f, e->size * 10.0f, 10.0f);
        nlRotateAX(e->ax);
        nlRotateAZ(e->az);
        FUN_0c074f20(10.0f);
        nlObjPutUseViewMatrixTrnsl(D_0c3ba160, 0.85f);
        nlPopMatrix(1);
        nlPushMatrix(0);
        nlRotateAX(0x8000);
        FUN_0c073a30(0.0f, e->size * 25.0f + -28.0f, 0.0f);
        nlScale(10.0f, e->size * 10.0f, 10.0f);
        nlRotateAX(e->ax);
        nlRotateAZ(e->az);
        FUN_0c074f20(10.0f);
        nlObjPutUseViewMatrixTrnsl(D_0c3ba160, 0.85f);
        nlPopMatrix(1);
        nlPopMatrix(1);
        e->ax += e->dax;
        e->az += e->daz;
        e->pos.x += e->vel.x;
        e->pos.z += e->vel.z;
        e->vel.x *= 0.9f;
        e->vel.z *= 0.9f;
        e->size -= 0.08f;
        if (e->size < 0.0f) {
            e->size = 0.0f;
            nlCloseEvent(e);
            return;
        }
    } else {
        nlPushMatrix(0);
        FUN_0c073a60(&e->pos);
        nlScale(4.0f, 4.0f, 4.0f);
        FUN_0c074f20(4.0f);
        nlObjPutUseViewMatrixTrnsl(D_0c404210, 0.85f);
        nlPopMatrix(1);
    }
    FUN_0c026ce6();
    nlPushMatrix(0);
    FUN_0c073a30(e->pos.x, 1.0f, e->pos.z);
    nlScale(4.5f, 4.5f, 4.5f);
    FUN_0c074f20(4.5f);
    nlObjPutUseViewMatrix(D_0c4f4988);
    nlPopMatrix(1);
}

/* start of the mini game on route 9: course, collision and where the car stands */
void FUN_0c0253a2(void)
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
    FUN_0c04b180(9);
    FUN_0c029574(9);
}

/* one step of it: won when D_0c175df0 is above 0, lost when the clock runs out */
void FUN_0c0253e8(void)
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

/* start of the mini game on route 6 */
void FUN_0c0254de(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 1;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    car->pos.x = 0.0f;
    car->pos.y = 0.0f;
    car->pos.z = 200.0f;
    car->ang = D_0c097b38;
    car->ang.y = 0x8000;
    FUN_0c04b180(6);
    FUN_0c029574(6);
}

/* one step of it: the car must not fall off either */
void FUN_0c025524(void)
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
        if (car->pos.y < -50.0f) {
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

/* start of the mini game on route 5 */
void FUN_0c02562c(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 1;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    car->pos.x = 0.0f;
    car->pos.y = 0.0f;
    car->pos.z = 0.0f;
    car->ang = D_0c097b38;
    car->ang.y = 0x8000;
    FUN_0c04b180(5);
    FUN_0c029574(5);
}

/* one step of it */
void FUN_0c02566e(void)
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

/* start of the mini game on route 13, with four goals */
void FUN_0c025754(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 1;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    car->pos.x = 0.0f;
    car->pos.y = 0.0f;
    car->pos.z = 300.0f;
    car->ang = D_0c097b38;
    car->ang.y = 0x8000;
    FUN_0c04b180(13);
    FUN_0c029574(13);
    FUN_0c022d9c(4, 1);
}

/* one step of it, and the number of goals left on the screen */
void FUN_0c0257a4(void)
{
    CAR *car = D_0c1739b4;

    switch (D_0c26eaa8) {
    case 0:
        D_0c26eaa8++;
        D_0c26eab4 = 0;
        break;
    case 1:
        if (D_0c175df0 > 3) {
            FUN_0c0228cc();
            car->drive = 0;
            D_0c26eaa8 = 3;
            break;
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
        break;
    }
    if (D_0c2aa3f0 != 1) FUN_0c022de2(4 - D_0c175df0, 4, 1);
}

/* start of the mini game on route 3, with four goals */
void FUN_0c0258a2(void)
{
    CAR *car = D_0c1739b4;

    D_0c26ea24 = 1;
    D_0c26ea38 = 1;
    D_0c26eaa8 = 0;
    car->pos.x = 0.0f;
    car->pos.y = 2000.0f;
    car->pos.z = -100.0f;
    car->ang = D_0c097b38;
    car->ang.y = 0x8000;
    FUN_0c04b180(3);
    FUN_0c029574(3);
    FUN_0c022d9c(4, 1);
}
