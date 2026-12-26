/* @unit 0C010184-0C0106F4 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C010184-0C0106F4: draw the player's car: the body, its moving parts and the four wheels.
   FUN_0c010184 is the twin of putPlayerCarByView in ct1_0c0200e4.c: it takes other models when the camera sits in the car. */

typedef struct { float x, y, z; } VEC;
typedef struct { short x, y, z; } ANG;
typedef struct {                /* one wheel, 0x84 bytes */
    char p0[0x2c];
    VEC pos;                    /* 2C */
    char p38[0x24];
    VEC point;                  /* 5C, a point of the wheel in the world */
    char p68[0x18];
    short yaw;                  /* 80 */
    short turn;                 /* 82 */
} WHEEL;
typedef struct {                /* 0x3CC bytes */
    char p0[0x30];
    VEC rot[2];                 /* 30 */
    char p48[0x10];
    int flag;                   /* 58 */
    char p5c[0x14];
    VEC *axle;                  /* 70, places of the four wheels */
    int p74;
    int *model;                 /* 78 */
    VEC pos;                    /* 7C */
    ANG ang;                    /* 88 */
    char p8e[0x22];
    ANG roll;                   /* B0 */
    short pb6;
    float mtx[16];              /* B8 */
    char pf8[0x28];
    float brake;                /* 120 */
    char p124[0xc];
    float height;               /* 130 */
    char p134[0x38];
    float spin[2];              /* 16C, turn of the front and rear wheels */
    char p174[0x30];
    WHEEL wheel[4];             /* 1A4 */
    char p3b4[0x18];
} CAR;

extern CAR D_0c1739b4[];
extern int D_0c175e58;          /* camera mode */
extern ANG D_0c175e50;          /* camera angle */
extern int D_0c173d80;
extern VEC D_0c097518[4];

void nlPushMatrix(int m);
void nlPopMatrix(int n);
void FUN_0c0739a0(VEC *v);      /* nlSetTranslate */
void FUN_0c073a30(float x, float y, float z);   /* nlTranslate */
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlRotateAZ(int a);
void nlGetMatrix(float *m);
void nlObjPutUseViewMatrix(int model);
void FUN_0c072230(VEC *in, VEC *out);           /* nlCalcPoint */
void FUN_0c030b6c(int no);      /* PutMVObj */
void GetRotVec(VEC *v);

#define DIF(a, b) ((unsigned short)((a) - (b)))

void FUN_0c010184(int no)
{
    CAR *car = &D_0c1739b4[no];
    int inside, near;
    int i;
    int *model;
    VEC *axle;
    WHEEL *w;

    if (D_0c175e58 == 0
        && DIF(D_0c175e50.y, car->ang.y) > 0x6800 && DIF(D_0c175e50.y, car->ang.y) < 0x9800) {
        if ((DIF(D_0c175e50.x, car->ang.x) < 0x380 || DIF(D_0c175e50.x, car->ang.x) > 0xd000)
            && (DIF(D_0c175e50.z, car->ang.z) < 0x1800 || DIF(D_0c175e50.z, car->ang.z) > 0xe800)) {
            inside = 1;
        } else {
            inside = 0;
        }
        if (DIF(D_0c175e50.z, car->ang.z) < 0x2000 || DIF(D_0c175e50.z, car->ang.z) > 0xe000) {
            near = 1;
        } else {
            near = 0;
        }
    } else {
        inside = 0;
        near = 0;
    }
    nlPushMatrix(0);
    FUN_0c0739a0(&car->pos);
    nlRotateAY((unsigned short)car->ang.y);
    nlRotateAX((unsigned short)car->ang.x);
    nlRotateAZ((unsigned short)car->ang.z);
    nlPushMatrix(0);
    nlRotateAX((unsigned short)car->roll.x);
    nlRotateAZ((unsigned short)car->roll.z);
    FUN_0c073a30(0.0f, -2.3f, 0.0f);
    nlGetMatrix(car->mtx);
    if (inside == 1) {
        nlObjPutUseViewMatrix(car->model[13]);
    } else {
        nlObjPutUseViewMatrix(car->model[4]);
    }
    if (car->brake == 0.0f) {
        nlObjPutUseViewMatrix(car->model[5]);
    } else {
        nlObjPutUseViewMatrix(car->model[6]);
    }
    if (car->flag == 0) {
        nlObjPutUseViewMatrix(car->model[8]);
    } else {
        nlObjPutUseViewMatrix(car->model[7]);
    }
    FUN_0c030b6c(D_0c173d80);
    GetRotVec(car->rot);
    nlPopMatrix(1);
    axle = car->axle;
    w = car->wheel;
    if (near == 1) {
        model = car->model + 9;
    } else {
        model = car->model;
    }
    for (i = 0; i < 4; i++) {
        if (i < 2) {
            w->turn += (int)(car->spin[0] * 18.2041666f);
        } else {
            w->turn += (int)(car->spin[1] * 18.2041666f);
        }
        nlPushMatrix(0);
        FUN_0c073a30(axle->x, car->height - w->pos.y - 0.7f, axle->z);
        nlRotateAY((unsigned short)w->yaw);
        FUN_0c072230(&D_0c097518[i], &w->point);
        nlRotateAX((unsigned short)w->turn);
        nlObjPutUseViewMatrix(*model);
        nlPopMatrix(1);
        model++;
        w++;
        axle++;
    }
    nlPopMatrix(1);
}

/* the same for a car with one model for both front wheels */
void FUN_0c010454(int no)
{
    CAR *car = &D_0c1739b4[no];
    VEC *axle;
    WHEEL *front;

    nlPushMatrix(0);
    FUN_0c0739a0(&car->pos);
    nlRotateAY((unsigned short)car->ang.y);
    nlRotateAX((unsigned short)car->ang.x);
    nlRotateAZ((unsigned short)car->ang.z);
    nlPushMatrix(0);
    nlRotateAX((unsigned short)car->roll.x);
    nlRotateAZ((unsigned short)car->roll.z);
    FUN_0c073a30(0.0f, -1.2f, 0.0f);
    nlGetMatrix(car->mtx);
    nlObjPutUseViewMatrix(car->model[4]);
    if (car->flag == 0) {
        nlObjPutUseViewMatrix(car->model[6]);
    } else {
        nlObjPutUseViewMatrix(car->model[5]);
    }
    FUN_0c030b6c(D_0c173d80);
    GetRotVec(car->rot);
    nlPopMatrix(1);
    front = &car->wheel[0];
    axle = car->axle;
    front[0].turn += (int)(car->spin[0] * 18.2041666f);
    front[2].turn += (int)(car->spin[1] * 18.2041666f);

    nlPushMatrix(0);
    FUN_0c073a30(0.0f, car->height - (front[0].pos.y + front[1].pos.y) * 0.5f - 0.7f, axle[0].z);
    nlRotateAY(((unsigned short)front[0].yaw + (unsigned short)front[1].yaw) / 2);
    FUN_0c072230(&D_0c097518[0], &front[0].point);
    FUN_0c072230(&D_0c097518[1], &front[1].point);
    nlRotateAX((unsigned short)front[0].turn);
    nlObjPutUseViewMatrix(car->model[0]);
    nlPopMatrix(1);

    nlPushMatrix(0);
    FUN_0c073a30(axle[2].x, car->height - front[2].pos.y - 0.7f, axle[2].z);
    FUN_0c072230(&D_0c097518[2], &front[2].point);
    nlRotateAX((unsigned short)front[2].turn);
    nlObjPutUseViewMatrix(car->model[2]);
    nlPopMatrix(1);

    nlPushMatrix(0);
    FUN_0c073a30(axle[3].x, car->height - front[3].pos.y - 0.7f, axle[3].z);
    FUN_0c072230(&D_0c097518[3], &front[3].point);
    nlRotateAX((unsigned short)front[2].turn);
    nlObjPutUseViewMatrix(car->model[3]);
    nlPopMatrix(1);
    nlPopMatrix(1);
}
