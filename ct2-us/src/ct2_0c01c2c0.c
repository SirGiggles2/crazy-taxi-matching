/* @unit 0C01C2C0-0C01CD6C -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C01C2C0-0C01CD6C: load a course, and the "now loading" screen. Only FUN_0c01c290 has a twin there: req_load
 * in ct1_0c02bbd4.c (Crazy Taxi 1), whose first draft came from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int D_0c1ea81c;                  /* course; 2: the mini games */
extern int D_0c1ea840;                  /* 0: the replay; else a player */
extern int D_0c173d80;                  /* driver */
extern char D_0c175ff4[], *D_0c175ff0;  /* heap */
extern int D_0c11c328;                  /* loaded course */
extern int D_0c11c374;                  /* dots after "now loading" */
extern int D_0c2aa3f0, D_0c2aa3f8;
extern char *D_0c2aa6fc;                /* place and size of the replay */
extern int D_0c2aa700;
extern char *D_0c11c32c[][2], *D_0c11c35c[][2];     /* replay files */
extern char D_0c097bf4[], D_0c097c00[], D_0c097c10[], D_0c097c20[], D_0c097c30[], D_0c097c40[], D_0c097c44[];

void nlInitHeapMemory(char *heap, int size);
void nlInitEvent(void);
void mpvvlc_InitMbai(void);
void gdc_FileLoad(char *to, char *name, int size);
void pfSize(float x, float y);
float FUN_0c02806c(char *s);
void FUN_0c027f28(int n);
void FUN_0c02803a(int a, int b, int c, int d);
void FUN_0c027fbe(float x, float y);
void FUN_0c02842e(char *s);
void FUN_0c06f240(void);
void FUN_0c01e6f0(void);
void FUN_0c020b54(void);
void FUN_0c0209b6(void);
void FUN_0c01ff48(int course, int n);
void FUN_0c020176(void);
void US_0c0200f8(int course, int n);
void FUN_0c048d70(int course);
void FUN_0c020244(void);
void FUN_0c020ae8(void);
void FUN_0c05ab5e(void);
void FUN_0c05f834(void);
void FUN_0c06cb24(void);
void FUN_0c05f788(int n, int a);
void FUN_0c0100c4(int n, int a);
void FUN_0c06cd60(void);
void FUN_0c05efcc(void);

#define REPLAY_DATA ((char *)0x0C318000)
#define LOCATE() FUN_0c027fbe(-(FUN_0c02806c(D_0c097bf4) * 0.5f) + 320.0f, 240.0f)
/* "now loading" with one more dot */
#define LOADING() \
    LOCATE(); \
    FUN_0c02842e(D_0c097c44); \
    D_0c11c374++; \
    FUN_0c01c4e2(); \
    FUN_0c06f240()

void FUN_0c01c290(void)
{
    D_0c175ff0 = D_0c175ff4;
    nlInitHeapMemory(D_0c175ff0, 0x30000);
    nlInitEvent();
    FUN_0c01e6f0();
    if (D_0c1ea840 != 0) {
        switch (D_0c1ea81c) {
        case 2:
            FUN_0c020b54();
            break;
        default:
            FUN_0c0209b6();
        }
    }
    mpvvlc_InitMbai();
    if (D_0c11c328 != D_0c1ea81c) {
        D_0c11c328 = D_0c1ea81c;
        if (D_0c1ea840 != 0) {
            FUN_0c027f28(0);
            FUN_0c02803a(-1, -1, -1, -1);
            pfSize(1.0f, 1.0f);
            LOCATE();
            FUN_0c02842e(D_0c097bf4);
            FUN_0c06f240();
            FUN_0c06f240();
        }
        FUN_0c01ff48(D_0c1ea81c, 0);
        FUN_0c020176();
        US_0c0200f8(D_0c1ea81c, 0);
        FUN_0c048d70(D_0c1ea81c);
    } else {
        if (D_0c1ea81c == 2) {
            FUN_0c020176();
            US_0c0200f8(D_0c1ea81c, 0);
        }
        FUN_0c020244();
    }
    if (D_0c1ea840 == 0) {
        if (D_0c1ea81c == 0) {
            gdc_FileLoad(REPLAY_DATA, D_0c097c00, 0x10000);
        } else {
            gdc_FileLoad(REPLAY_DATA, D_0c097c10, 0x10000);
        }
    } else if (D_0c1ea81c != 2 && D_0c2aa3f0 == 0) {
        if (D_0c1ea81c == 0) {
            gdc_FileLoad(REPLAY_DATA, D_0c097c20, 0x10000);
        } else {
            gdc_FileLoad(REPLAY_DATA, D_0c097c30, 0x10000);
        }
    }
}

void FUN_0c01c468(void)
{
    D_0c175ff0 = D_0c175ff4;
    nlInitHeapMemory(D_0c175ff0, 0x30000);
    nlInitEvent();
    FUN_0c01e6f0();
    mpvvlc_InitMbai();
    FUN_0c020ae8();
    FUN_0c05ab5e();
    FUN_0c05f834();
    FUN_0c06cb24();
    if (D_0c1ea840 == 0) {
        gdc_FileLoad(D_0c2aa6fc + 768, D_0c11c32c[D_0c2aa3f8 >> 4][D_0c1ea81c], D_0c2aa700 - 768);
    }
}

void FUN_0c01c4e2(void)
{
    int i;

    for (i = 0; i < D_0c11c374; i++) {
        FUN_0c02842e(D_0c097c40);
    }
}

/* The four cars of the replay, or the player's */
#define LOAD_CARS() \
    if (((D_0c2aa3f8 >> 4) & 1) == 0) { \
        for (i = 0; i < 4; i++) FUN_0c05f788(i, 0); \
    } else { \
        for (i = 4; i < 8; i++) FUN_0c05f788(i, 0); \
    } \
    switch (D_0c2aa3f8 >> 5) { \
    case 0: \
    default: \
        if (((D_0c2aa3f8 >> 4) & 1) == 0) { \
            for (i = 0; i < 4; i++) FUN_0c0100c4(i, 0); \
        } else { \
            for (i = 4; i < 8; i++) FUN_0c0100c4(i, 0); \
        } \
        break; \
    case 1: \
        FUN_0c0100c4(8, 0); \
        break; \
    case 2: \
        FUN_0c0100c4(16, 0); \
        break; \
    }

void FUN_0c01c568(void)
{
    int i;

    D_0c11c374 = 0;
    if (D_0c1ea840 != 0) {
        FUN_0c06f240();
        FUN_0c027f28(0);
        FUN_0c02803a(-1, -1, -1, -1);
        pfSize(1.0f, 1.0f);
        LOCATE();
        FUN_0c02842e(D_0c097c44);
        FUN_0c06f240();
        LOADING();
    }
    FUN_0c01e6f0();
    if (D_0c1ea840 != 0) {
        switch (D_0c1ea81c) {
        case 2:
            FUN_0c020b54();
            break;
        default:
            FUN_0c0209b6();
        }
        pfSize(1.0f, 1.0f);
        LOADING();
    }
    FUN_0c05ab5e();
    if (D_0c1ea840 == 0) {
        LOAD_CARS()
    } else {
        FUN_0c05f788(D_0c173d80, 0);
        FUN_0c0100c4(D_0c173d80, 1);
        pfSize(1.0f, 1.0f);
        LOADING();
    }
    FUN_0c06cd60();
    if (D_0c11c328 != D_0c1ea81c) {
        D_0c11c328 = D_0c1ea81c;
        FUN_0c01ff48(D_0c1ea81c, 0);
        FUN_0c048d70(D_0c1ea81c);
    } else {
        FUN_0c020244();
    }
    if (D_0c1ea840 != 0) {
        pfSize(1.0f, 1.0f);
        LOADING();
    }
    FUN_0c020176();
    US_0c0200f8(D_0c1ea81c, 0);
    if (D_0c1ea840 != 0 && D_0c1ea81c != 2 && D_0c2aa3f0 == 0) {
        gdc_FileLoad(D_0c2aa6fc + 768, D_0c11c35c[D_0c173d80 / 8][D_0c1ea81c], D_0c2aa700 - 768);
    }
    if (D_0c1ea81c == 1) {
        FUN_0c05efcc();
    }
}

void FUN_0c01c900(void)
{
    int i;

    if (D_0c1ea840 != 0) {
        FUN_0c06f240();
        FUN_0c027f28(0);
        FUN_0c02803a(-1, -1, -1, -1);
        pfSize(1.0f, 1.0f);
        LOCATE();
        FUN_0c02842e(D_0c097bf4);
        FUN_0c06f240();
        FUN_0c06f240();
    }
    FUN_0c01e6f0();
    /* The empty branch is a workaround: it gives Sega's scratch registers. */
    if (D_0c1ea840 == 0) {
    } else {
        if (D_0c1ea81c == 2) {
            FUN_0c020b54();
        } else {
            FUN_0c0209b6();
        }
    }
    FUN_0c05ab5e();
    if (D_0c1ea840 == 0) {
        LOAD_CARS()
    } else {
        FUN_0c05f788(D_0c173d80, 0);
        FUN_0c0100c4(D_0c173d80, 1);
    }
    FUN_0c06cd60();
}

void FUN_0c01ca48(void)
{
    if (D_0c11c328 != D_0c1ea81c) {
        D_0c11c328 = D_0c1ea81c;
        FUN_0c01ff48(D_0c1ea81c, 0);
        FUN_0c048d70(D_0c1ea81c);
    } else {
        FUN_0c020244();
    }
    FUN_0c020176();
    US_0c0200f8(D_0c1ea81c, 0);
    if (D_0c1ea81c == 1) {
        FUN_0c05efcc();
    }
}

void FUN_0c01cb08(void)
{
    D_0c11c374 = 0;
    if (D_0c1ea840 != 0) {
        FUN_0c06f240();
        FUN_0c027f28(0);
        FUN_0c02803a(-1, -1, -1, -1);
        pfSize(1.0f, 1.0f);
        LOCATE();
        FUN_0c02842e(D_0c097c44);
        FUN_0c06f240();
        LOADING();
    }
    D_0c175ff0 = D_0c175ff4;
    nlInitHeapMemory(D_0c175ff0, 0x30000);
    nlInitEvent();
    FUN_0c01e6f0();
    FUN_0c05ab5e();
    if (D_0c1ea840 != 0) {
        switch (D_0c1ea81c) {
        case 2:
            FUN_0c020b54();
            break;
        default:
            FUN_0c0209b6();
        }
        pfSize(1.0f, 1.0f);
        LOADING();
    }
    mpvvlc_InitMbai();
    FUN_0c06cd60();
    if (D_0c11c328 != D_0c1ea81c) {
        D_0c11c328 = D_0c1ea81c;
        FUN_0c01ff48(D_0c1ea81c, 0);
        FUN_0c048d70(D_0c1ea81c);
    } else {
        FUN_0c020244();
    }
    if (D_0c1ea840 != 0) {
        FUN_0c027f28(0);
        pfSize(1.0f, 1.0f);
        LOADING();
    }
    FUN_0c05f788(D_0c173d80, 0);
    FUN_0c0100c4(D_0c173d80, 1);
    FUN_0c020176();
    US_0c0200f8(D_0c1ea81c, 0);
}
