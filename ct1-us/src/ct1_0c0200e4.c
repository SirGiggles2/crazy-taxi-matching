/* Partial, not a build unit yet: 0C0200E4-0C020A10, options +r01 -round=zero -extra=a=400 -macsave=1. */
/* Crazy Taxi 1 US 0C0200E4-0C020A10: draw the player's car, its rumble, and the start of its sound */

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
typedef struct {
    char p0[0x30];
    VEC rot[2];                 /* 30 */
    char p48[0x10];
    int flag;                   /* 58 */
    char p5c[0x10];
    VEC *axle;                  /* 6C, places of the four wheels */
    int p70;
    int *model;                 /* 74 */
    VEC pos;                    /* 78 */
    ANG ang;                    /* 84 */
    char p8a[0x22];
    ANG roll;                   /* AC */
    short pb2;
    float mtx[16];              /* B4 */
    char pf4[0x24];
    float speed;                /* 118 */
    float brake;                /* 11C */
    char p120[0xc];
    float height;               /* 12C */
    char p130[0x38];
    float spin[2];              /* 168, turn of the front and rear wheels */
    char p170[0x30];
    WHEEL wheel[4];             /* 1A0 */
    int state;                  /* 3B0, rumble */
    int count;                  /* 3B4 */
    float old;                  /* 3B8 */
} CAR;
typedef struct {
    char p0[24];
    unsigned char steer;        /* 18 */
    char p19[2];
    char b1b;                   /* 1B */
    char b1c;                   /* 1C */
    char p1d[2];
    char b1f;                   /* 1F */
    char b20;                   /* 20 */
    char p21[10];
    unsigned char kind;         /* 2B */
    unsigned char port;         /* 2C */
    unsigned char x, y;         /* 2D */
    unsigned char oldx, oldy;   /* 2F */
} PAD;
typedef struct { char p0[5]; unsigned char volume; } SAVEDATA;

extern CAR D_0c176e4c[4];
extern int D_0c1775e0;          /* camera mode */
extern short D_0c1775d8, D_0c1775da, D_0c1775dc;        /* camera angle */
extern int D_0c177208;
extern VEC D_0c08a004[4];
extern PAD D_0c1ebf6c[];
extern int D_0c1ebf54;
extern SAVEDATA D_0c2881f0;
extern int D_0c17722c;
extern char D_0c177228;
extern float D_0c177224;

void nlPushMatrix(int m);
void nlPopMatrix(int n);
void nlSetTranslate(VEC *v);
void nlTranslate(float x, float y, float z);
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlRotateAZ(int a);
void nlGetMatrix(float *m);
void nlObjPutUseViewMatrix(int model);
void nlCalcPoint(VEC *in, VEC *out);
void PutMVObj(int no);
void GetRotVec(VEC *v);
void TOANG2(float x, float y, short *ang);
void Sound_Request(int no, int n);
void ndPuru2Start(int port, int kind, int n);
void nlsndIcsControl(int port, int no, int val);

#define DIF(a, b) ((unsigned short)((a) - (b)))

void putPlayerCarByView(int no)
{
    CAR *car = &D_0c176e4c[no];
    int inside, near;
    int i;
    int *model;
    VEC *axle;
    WHEEL *w;

    if (D_0c1775e0 == 0
        && DIF(D_0c1775da, car->ang.y) > 0x6800 && DIF(D_0c1775da, car->ang.y) < 0x9800
        && (DIF(D_0c1775d8, car->ang.x) < 0x380 || DIF(D_0c1775d8, car->ang.x) > 0xd000)
        && (DIF(D_0c1775dc, car->ang.z) < 0x1800 || DIF(D_0c1775dc, car->ang.z) > 0xe800)) {
        inside = 1;
    } else {
        inside = 0;
    }
    if (D_0c1775e0 == 0
        && DIF(D_0c1775da, car->ang.y) > 0x6800 && DIF(D_0c1775da, car->ang.y) < 0x9800
        && (DIF(D_0c1775dc, car->ang.z) < 0x2000 || DIF(D_0c1775dc, car->ang.z) > 0xe000)) {
        near = 1;
    } else {
        near = 0;
    }
    nlPushMatrix(0);
    nlSetTranslate(&car->pos);
    nlRotateAY((unsigned short)car->ang.y);
    nlRotateAX((unsigned short)car->ang.x);
    nlRotateAZ((unsigned short)car->ang.z);
    nlPushMatrix(0);
    nlRotateAX((unsigned short)car->roll.x);
    nlRotateAZ((unsigned short)car->roll.z);
    nlTranslate(0.0f, -2.3f, 0.0f);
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
    PutMVObj(D_0c177208);
    GetRotVec(car->rot);
    nlPopMatrix(1);
    axle = car->axle;
    w = car->wheel;
    model = near == 1 ? car->model + 9 : car->model;
    for (i = 0; i < 4; i++) {
        if (i < 2) {
            w->turn += (int)(car->spin[0] * 18.2041666f);
        } else {
            w->turn += (int)(car->spin[1] * 18.2041666f);
        }
        nlPushMatrix(0);
        nlTranslate(axle->x, car->height - w->pos.y - 0.7f, axle->z);
        nlRotateAY((unsigned short)w->yaw);
        nlCalcPoint(&D_0c08a004[i], &w->point);
        nlRotateAX((unsigned short)w->turn);
        nlObjPutUseViewMatrix(*model);
        model = model + 1;
        nlPopMatrix(1);
        w = w + 1;
        axle++;
    }
    nlPopMatrix(1);
}

void putPlayerCar(int no)
{
    CAR *car = &D_0c176e4c[no];
    VEC *axle;
    WHEEL *front, *rear;
    short ang;

    nlPushMatrix(0);
    nlSetTranslate(&car->pos);
    nlRotateAY((unsigned short)car->ang.y);
    nlRotateAX((unsigned short)car->ang.x);
    nlRotateAZ((unsigned short)car->ang.z);
    nlPushMatrix(0);
    nlRotateAX((unsigned short)car->roll.x);
    nlRotateAZ((unsigned short)car->roll.z);
    nlTranslate(0.0f, -1.2f, 0.0f);
    nlGetMatrix(car->mtx);
    nlObjPutUseViewMatrix(car->model[4]);
    if (car->flag == 0) {
        nlObjPutUseViewMatrix(car->model[6]);
    } else {
        nlObjPutUseViewMatrix(car->model[5]);
    }
    PutMVObj(D_0c177208);
    GetRotVec(car->rot);
    nlPopMatrix(1);
    front = &car->wheel[0];
    axle = car->axle;
    front->turn += (int)(car->spin[0] * 18.2041666f);
    rear = &front[2];
    rear->turn += (int)(car->spin[0] * 18.2041666f);

    nlPushMatrix(0);
    nlTranslate(0.0f, car->height - (front[0].pos.y + front[1].pos.y) * 0.5f - 0.7f, axle[0].z);
    nlRotateAY(((unsigned short)car->wheel[0].yaw + (unsigned short)car->wheel[1].yaw) / 2);
    nlCalcPoint(&D_0c08a004[0], &car->wheel[0].point);
    nlCalcPoint(&D_0c08a004[1], &car->wheel[1].point);
    nlRotateAX((unsigned short)car->wheel[0].turn);
    nlObjPutUseViewMatrix(car->model[0]);
    nlPopMatrix(1);

    nlPushMatrix(0);
    nlTranslate(axle[2].x, car->height - front[2].pos.y - 0.7f, axle[2].z);
    nlCalcPoint(&D_0c08a004[2], &rear->point);
    nlPopMatrix(1);

    nlPushMatrix(0);
    nlTranslate(axle[3].x, car->height - front[3].pos.y - 0.7f, axle[3].z);
    nlCalcPoint(&D_0c08a004[3], &front[3].point);
    nlPopMatrix(1);

    nlPushMatrix(0);
    nlTranslate(0.0f, car->height - (rear->pos.y + front[3].pos.y) * 0.5f - 0.7f, axle[3].z);
    TOANG2(rear->pos.y - front[3].pos.y, axle[2].x - axle[3].x, &ang);
    nlRotateAZ((unsigned short)ang);
    nlRotateAX((unsigned short)front->turn);
    nlObjPutUseViewMatrix(car->model[3]);
    nlPopMatrix(1);
    nlPopMatrix(1);
}

void carRumble(CAR *car)
{
    int wheel;
    int v;
    float limit;
    PAD *pad = &D_0c1ebf6c[0];

    wheel = (pad->kind == 2 && D_0c1ebf54 != 0) ? 1 : 0;
    switch (car->state) {
    case 0:
        if (wheel != 0) {
            if ((int)_builtin_fabsf((float)(D_0c1ebf6c[0].y - D_0c1ebf6c[0].oldy)) > 64) {
                car->state = 2;
                car->count = 90;
                Sound_Request(0x108a9, 0);
                ndPuru2Start(D_0c1ebf6c[0].port, 0x100000, 0);
                return;
            }
            if ((int)_builtin_fabsf((float)(D_0c1ebf6c[0].x - D_0c1ebf6c[0].oldx)) > 64) {
                car->state = 4;
                Sound_Request(0x102a9, 0);
                break;
            }
        }
        if (D_0c1ebf6c[0].b1f) {
            car->count = 8;
            car->old = car->speed;
            car->state = 1;
        } else if (D_0c1ebf6c[0].b20 != 0) {
            car->count = 10;
            car->state = 3;
        }
        break;
    case 3:
        if (car->count > 0) {
            if (D_0c1ebf6c[0].b1f != 0) {
                car->state = 4;
                Sound_Request(0x102a9, 0);
            }
            car->count--;
        } else {
            car->state = 0;
        }
        break;
    case 4:
        if (wheel != 0) {
            v = pad->steer;
            if (v > 125) {
                if (v < 131) {
                    car->state = 0;
                }
            }
        } else {
            /* open: Sega ends this test with bt to the store and bra to the exit, we get bf and bra */
            if (pad->b1b != 0) break;
            if (pad->b1c == 0) {
                car->state = 0;
            }
        }
        break;
    case 1:
        if (car->count > 0) {
            if (car->count > 3) {
                limit = wheel != 0 ? 0.2f : 0.8f;
                if (limit < car->speed - car->old) {
                    car->state = 2;
                    car->count = 90;
                    Sound_Request(0x108a9, 0);
                    ndPuru2Start(D_0c1ebf6c[0].port, 0x100000, 3);
                    break;
                }
            }
            if (pad->b1c) {
                car->state = 4;
                Sound_Request(0x102a9, 0);
            }
            car->count--;
        } else {
            car->state = 0;
        }
        break;
    case 2:
        car->count--;
        if (car->count <= 0) {
            car->state = 0;
        }
        break;
    default:
        break;
    }
}

#define VOLUME(n) ((char)((float)D_0c2881f0.volume / 8.0f * (n)))

void init_CarSound(void)
{
    int v;

    D_0c17722c = 0;
    if (D_0c177208 < 4) {
        nlsndIcsControl(0, 165, 0x400);
        v = VOLUME(55.0f);
        nlsndIcsControl(0, 4261, v);
    } else {
        nlsndIcsControl(0, 165, 0x300);
        v = VOLUME(120.0f);
        nlsndIcsControl(0, 4261, v);
        nlsndIcsControl(3, 165, 0x301);
        v = VOLUME(120.0f);
        nlsndIcsControl(3, 4261, v);
    }
    nlsndIcsControl(1, 165, 0x100);
    v = VOLUME(103.0f);
    nlsndIcsControl(1, 4261, v);
    nlsndIcsControl(2, 165, 0x101);
    v = VOLUME(85.0f);
    nlsndIcsControl(2, 4261, v);
    D_0c177228 = 0;
    D_0c177224 = 0.0f;
}
