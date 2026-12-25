/* @unit 0C01DBDC-0C01DDF0 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C01DBDC-0C01DDF0: "ready, set, go", and the clock of the taxi game.
 * From ct1_0c02c810.c (Crazy Taxi 1), whose first draft came from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { char c00[84]; int i54; } CAR;
typedef struct {
    int mode, ride, frames, time, bonus, i14, i18;
    float rate;                                     /* 1c */
    int i20, i24, i28, i2c, i30;
    float trip, combo;                              /* 34, 38 */
    int count, i40, limit, good, normal, bad;       /* 3c, 40, 44, 48, 4c, 50 */
    int in, i58, total, nag;                        /* 54, 58, 5c, 60 */
} GS;

extern int D_0c1ea820;                  /* kind of game */
extern GS D_0c1eada4;
extern int D_0c1eae08, D_0c1eae10, D_0c1eae14;
extern int D_0c11c398, D_0c11c39c, D_0c2a2768, D_0c2aa3f0;
extern CAR D_0c1739b4[];

void FUN_0c018b00(int n);
void FUN_0c019466(void);
void FUN_0c01ea8e(void);
void FUN_0c01ead0(int song, int n);
int FUN_0c03b318(int n);
int FUN_0c03f154(int n);
void FUN_0c050600(int n);
void FUN_0c05072c(void);
void Start_TimeUp(void);
void FUN_0c050958(void);
void FUN_0c053fde(void);

/* "Ready, set, go" */
void FUN_0c01db74(void)
{
    int n;

    D_0c1eae10--;
    if (D_0c1eada4.mode == 1) D_0c1eada4.time--;
    n = D_0c1eae10;
    if (!(n > 0)) {
        D_0c1eae08++;
        return;
    }
    FUN_0c050958();
    if (0) D_0c1eae10 = 0;          /* code left out of the release, by the order of the work registers */
    if (D_0c1ea820 != 2) {
        FUN_0c019466();
        if (D_0c1eae10 == 330) FUN_0c053fde();
    } else {
        FUN_0c018b00(0);
    }
    if (D_0c1eae10 == 45) {
        (*D_0c1739b4).i54 = 1;
        if (FUN_0c03f154(0) == 3 && D_0c1ea820 != 2) FUN_0c01ead0(D_0c2a2768, 0);
        else FUN_0c01ea8e();
        D_0c1eada4.mode = 1;
        D_0c1eada4.time--;
        FUN_0c03b318(2);
    }
}

void FUN_0c01dc1e(void)
{
    GS *g = &D_0c1eada4;
    int *kind = &D_0c1ea820;
    int *st;
    int one;

    if (g->ride == 1 && g->limit > 0 && D_0c11c39c) {
        if (*kind != 2) g->limit--;
        else g->normal = 0;
    }
    one = 1;
    if (g->combo > 1200.0f) {
        g->combo -= 1200.0f;
        g->count++;
        g->i40 = one;
    }
    g->frames++;
    st = &D_0c1eae08;
    if (D_0c11c398 == 0 && *st == 1 && D_0c1eada4.mode == 1) {
        if (g->time > 0) g->time--;
    }
    if (*kind == 2) return;
    if (g->time == 0 && D_0c1eae08 != 2) {
        *st = 2;
        D_0c1eae10 = 150;
        if (D_0c2aa3f0 == 1) FUN_0c05072c();
        else Start_TimeUp();
        g->mode = 3;
        FUN_0c03b318(3);
        return;
    }
    if (0) return;                  /* the same here */
    if (g->total <= one && g->ride != 1) {
        if (D_0c1eae14 >= g->nag) {
            FUN_0c050600(0);
            g->nag = 600;
            D_0c1eae14 = 0;
        }
        D_0c1eae14++;
    }
}
