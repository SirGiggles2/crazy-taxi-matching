/* @unit 0C05D264-0C05D744 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C05D264-0C05D744: the camera behind the player's car, and the show camera that changes between four fixed views
   of the car, either picked with the pad or shuffled and changed after a random time. */

typedef struct { float x, y, z; } VEC;

typedef struct { float m[16]; } MTX;

typedef struct {                /* player car */
    char p0[0xB8];
    MTX mat;                    /* B8 */
    char pF8[0x68];
    float f160;                 /* 160 */
    char p164[0x4AC];
} CAR;

typedef struct {
    VEC pos;                    /* 00 */
    VEC normal;                 /* 0C */
    int n18;
    int n1C;                    /* 1C: -1 no ground here */
} GROUND;

typedef struct {                /* a view fixed to the car */
    VEC eye, at;
    float angle;                /* 18: angle of view */
} VIEW1;

typedef struct {                /* a view that moves from the first pair to the second */
    VEC eye0, at0, eye1, at1;
    float angle;                /* 30 */
} VIEW2;

typedef struct {
    void (*func)(CAR *car, void *view);
    void *view;
} VIEW;

#define ROW(mtx, r) ((VEC *)((mtx).m + (r) * 4))  /* a row of a matrix: 1 up, 2 back, 3 place */

extern CAR D_0c1739b4[];
extern VEC D_0c175e38;                  /* where the eye is now */
extern float D_0c175e9c;                /* angle of view */
extern VEC D_0c10ccac;
extern VIEW D_0c10ceb8[];
extern int D_0c134e38;                  /* view picked with the pad */
extern int D_0c134e3c;                  /* frames in this view */
extern int D_0c134e40;                  /* frames until the next view */
extern int D_0c134e44;                  /* place in the shuffled list */
extern int D_0c134e48;                  /* 1: change views by itself */
extern int D_0c1ea8c0[];                 /* buttons pressed */
extern int D_0c2b7938[4];               /* the shuffled list */
extern VEC D_0c2b7948;                  /* place of the car in the frame before */

void FUN_0c018b1c(int mode);
void FUN_0c018b22(VEC *v, int a);
void FUN_0c018c18(VEC *v);
void FUN_0c018c2a(float a, float b);
void camSetTarget(VEC *v, int a);
void FUN_0c018c8a(float a, float b);
GROUND *FUN_0c029b12(VEC *pos, float h);
int FUN_0c06e700(VEC *out, VEC *in, float s);
int FUN_0c070e60(void);
void FUN_0c072230(VEC *in, VEC *out);
void nlPopMatrix(int n);
void nlPushMatrix(MTX *m);
void FUN_0c073c40(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
void nlSubVector(VEC *a, VEC *b);
void FUN_0c05b77e(VEC *a, VEC *b, float t, VEC *out);
void FUN_0c05cd80(void);
void FUN_0c05ce16(void);

/* The camera behind the car: init puts it there, later it is only kept over the ground and not too high. */
void FUN_0c05cb64(int init)
{
    VEC v;
    GROUND *g;
    CAR *car;
    int moved;
    float dist;

    if (init) {
        FUN_0c018b1c(1);
        dist = 30.0f;
        car = D_0c1739b4;
        FUN_0c073c40(&v, ROW(car->mat, 2), dist);
        nlAddVector(&v, ROW(car->mat, 3));
        FUN_0c018b22(&v, 0);
        FUN_0c073c40(&v, ROW(car->mat, 2), car->f160 * 3.0f + 5.0f);
        FUN_0c06e700(&v, ROW(car->mat, 1), 2.5f);
        FUN_0c018c18(&v);
        FUN_0c018c2a(0.0f, 0.9675f);
        D_0c175e9c = 41.0f;
    } else {
        moved = 0;
        v = D_0c175e38;
        g = FUN_0c029b12(&v, 50.0f);
        if (g->n1C == -1) {
            FUN_0c018c18(&D_0c10ccac);
            FUN_0c018c2a(0.0f, 0.0f);
            moved = 1;
        } else if (v.y < g->pos.y) {
            v.y = g->pos.y;
            moved = 1;
        }
        if (v.y > D_0c1739b4->mat.m[13] + 80.0f) {
            v.y = D_0c1739b4->mat.m[13] + 80.0f;
            moved = 1;
        }
        if (moved) FUN_0c018b22(&v, 0);
    }
    camSetTarget(ROW(D_0c1739b4->mat, 3), 0);
    FUN_0c018c8a(0.1f, 0.0f);
}

/* One frame of the show camera. */
void FUN_0c05ccce(int init)
{
    int n;
    VIEW *p;
    CAR *car;

    if (init) {
        FUN_0c05cd80();
        D_0c134e48 = 0;
        D_0c2b7948 = *ROW(D_0c1739b4->mat, 3);
    }
    if (D_0c134e48) {
        if (D_0c134e44 < 0 || D_0c134e44 >= 4) FUN_0c05cd80();
        n = D_0c2b7938[D_0c134e44];
    } else n = D_0c134e38;
    (p = &D_0c10ceb8[n])->func(car = D_0c1739b4, p->view);
    D_0c2b7948 = *ROW(car->mat, 3);
}

/* Shuffle the views and start again with the first. */
void FUN_0c05cd80(void)
{
    int i, a, b, t;

    if (D_0c134e48) {
        for (i = 0; i < 4; i++) D_0c2b7938[i] = i;
        for (i = 0; i < 4; i++) {
            a = FUN_0c070e60() % 4;
            b = FUN_0c070e60() % 4;
            t = D_0c2b7938[a];
            D_0c2b7938[a] = D_0c2b7938[b];
            D_0c2b7938[b] = t;
        }
        D_0c134e44 = 0;
    }
    D_0c134e38 = 0;
    D_0c134e3c = 0;
    D_0c134e40 = (FUN_0c070e60() & 127) + 60;
}

/* Go to the next view when its time is over, and let the pad pick one. */
void FUN_0c05ce16(void)
{
    if (D_0c134e48) {
        D_0c134e3c++;
        if (D_0c134e3c > D_0c134e40) {
            D_0c134e44++;
            D_0c134e3c = 0;
            D_0c134e40 = (FUN_0c070e60() & 127) + 60;
        }
    }
    if (D_0c1ea8c0[0] & 0x10) {
        D_0c134e38 = 2;
        D_0c134e48 = 0;
    } else if (D_0c1ea8c0[0] & 0x20) {
        if (D_0c134e48 == 0) {
            D_0c134e48 = 1;
            FUN_0c05cd80();
        }
    } else if (D_0c1ea8c0[0] & 0x40) {
        D_0c134e38 = 0;
        D_0c134e48 = 0;
    } else if (D_0c1ea8c0[0] & 0x80) {
        D_0c134e38 = 1;
        D_0c134e48 = 0;
    }
}

/* A view fixed to the car. */
void FUN_0c05ceb0(CAR *car, void *data)
{
    VIEW1 *view = data;
    VEC eye, at;

    nlPushMatrix(&car->mat);
    FUN_0c072230(&view->eye, &eye);
    FUN_0c072230(&view->at, &at);
    nlPopMatrix(1);
    nlAddVector(&eye, ROW(car->mat, 3));
    nlSubVector(&eye, &D_0c2b7948);
    nlAddVector(&at, ROW(car->mat, 3));
    nlSubVector(&at, &D_0c2b7948);
    FUN_0c018b1c(1);
    FUN_0c018b22(&eye, 2);
    FUN_0c018c2a(0.8f, 0.0f);
    camSetTarget(&at, 2);
    FUN_0c018c8a(0.8f, 0.0f);
    D_0c175e9c = view->angle;
    FUN_0c05ce16();
}

/* A view that moves along the car while its time runs. */
void FUN_0c05cf54(CAR *car, VIEW2 *view)
{
    VEC a, b;
    float t;

    t = (float)D_0c134e3c / (float)D_0c134e40;
    FUN_0c018b1c(1);
    nlPushMatrix(&car->mat);
    FUN_0c072230(&view->eye0, &a);
    FUN_0c072230(&view->eye1, &b);
    FUN_0c05b77e(&a, &b, t, &a);
    FUN_0c018b22(&a, 0);
    FUN_0c072230(&view->at0, &a);
    FUN_0c072230(&view->at1, &b);
    FUN_0c05b77e(&a, &b, t, &a);
    camSetTarget(&a, 0);
    nlPopMatrix(1);
    D_0c175e9c = view->angle;
    FUN_0c05ce16();
}
