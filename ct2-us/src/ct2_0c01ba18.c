/* @unit 0C01BA18-0C01C2C0 -macsave=1 +res00 */
/* Crazy Taxi 2 US 0C01BA18-0C01C2C0: what runs when nobody plays: the maker logos, the title screens and the replay.
 * Most of it has twins in Crazy Taxi 1 (ct1_0c02b48c.c, ct1_0c02b84c.c, ct1_0c02bad8.c); the first drafts of those come from
 * consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { char c[6]; } NAME;
typedef struct { int a, b; } VOICE;

extern int D_0c1ead84;                  /* the course of the next round */
extern int D_0c1ea81c, D_0c1ea820;      /* course */
extern int D_0c1ea844;                  /* step */
extern int D_0c1ea848;                  /* which title */
extern int D_0c1ea84c;                  /* frames in this step */
extern int D_0c1ea940, D_0c1ea948;
extern int D_0c1ead88, D_0c1ead8c, D_0c1ead90, D_0c1ead94;
extern int D_0c173d80, D_0c175e58, D_0c2b0f80, D_0c2aa3f8;
extern int D_0c11c324;
extern NAME D_0c1ead98, D_0c097b38;
extern int D_0c097b40[];                /* length of each course's replay */
extern char D_0c097b48[], D_0c097b88[], D_0c097ba8[], D_0c880000[];
extern VOICE D_0c11c2dc, D_0c11c2f4, D_0c11c30c;
extern void (*D_0c097bb4[])(void);

void mpvvlc_InitMbai(void);
void FUN_0c052fcc(void);
void FUN_0c03386a(int n);
void FUN_0c03393c(float x);
void FUN_0c033942(float x);
void FUN_0c033948(void);
void FUN_0c020be0(void);
void FUN_0c053992(void);
void FUN_0c01c468(void);
void FUN_0c01c900(void);
void FUN_0c01ca48(void);
void FUN_0c053c5c(void);
void FUN_0c053c98(void);
void InitAdvLogoSprite(void);
void PutAdvLogoSprite(void);
void gdc_FileLoad(void *to, char *name, int a);
int FUN_0c048262(int mode);
void US_0c01d4ec(void);
void FUN_0c01d7b0(void);
void FUN_0c047624(int type);
void FUN_0c01e990(char *name, int a, int b);
void FUN_0c030e54(void);
void FUN_0c01e9e2(int vol, int time);
void FUN_0c058f64(VOICE *voice, int ch, int vol, int pan);
void gdc_FadeManStreamSong(void);
void FUN_0c047a4a(int n);
void FUN_0c01e6f0(void);
void FUN_0c01e3cc(int n);
void nlInitEvent(void);
void FUN_0c058e82(void);
void FUN_0c05305e(int a, int b);
void FUN_0c05304a(void);
void FUN_0c02024c(void);
void gdc_FileLoadInit(void);
void FUN_0c047bda(int course, int no, VEC *pos);
void gdc_CoursePointLoadReq(VEC pos, float range);
void End_Adv_Title_LOGO(void);

/* The two courses take turns */
void FUN_0c01b9c4(void)
{
    D_0c1ea848 = 0;
    switch (D_0c1ead84) {
    case 0:
        D_0c173d80 = 0;
        D_0c1ea81c = D_0c1ead84;
        D_0c1ea820 = D_0c1ea81c;
        D_0c1ead84 = 1;
        break;
    case 1:
        D_0c173d80 = 0;
        D_0c1ea81c = D_0c1ead84;
        D_0c1ea820 = D_0c1ea81c;
        D_0c1ead84 = 0;
        break;
    }
}

void FUN_0c01ba02(void)
{
    D_0c1ead8c = 0;
    D_0c1ea844++;
    D_0c1ea84c = 0;
    FUN_0c01b9c4();
    D_0c1ea940 = 17;
    mpvvlc_InitMbai();
    FUN_0c052fcc();
    FUN_0c03386a(0);
    FUN_0c03393c(0.05f);
    FUN_0c033942(0.1f);
    FUN_0c03386a(2);
    FUN_0c03386a(4);
    D_0c1ead94 = 0;
    FUN_0c020be0();
}

/* The logos, loading meanwhile */
void FUN_0c01ba58(void)
{
    D_0c1ea84c++;
    switch (D_0c1ead8c) {
    case 0:
        D_0c2b0f80 = 120;
        FUN_0c053992();
        if (D_0c1ea84c == 23) {
            D_0c1ea948 = 0;
            FUN_0c01c468();
            FUN_0c01c900();
            D_0c1ea84c += D_0c1ea948;
        }
        if (D_0c1ea848 == 0 && D_0c1ea84c >= 170.0f) {
            if (D_0c1ead94++ == 0) {
                FUN_0c03386a(5);
            } else if (D_0c1ead94 > 20) {
                D_0c1ead8c++;
                D_0c1ea84c = 0;
            }
        } else if (D_0c1ea848 == 1 && D_0c1ea84c >= 410) {
            D_0c1ea844 = 6;
        }
        break;
    case 1:
        D_0c1ead8c++;
        FUN_0c053c5c();
        FUN_0c03386a(4);
        D_0c1ead94 = 0;
    case 2:
        FUN_0c053c98();
        if (D_0c1ea84c == 23) {
            D_0c1ea948 = 0;
            FUN_0c01ca48();
            D_0c1ea84c += D_0c1ea948;
        }
        if (D_0c1ea84c >= 170.0f) {
            if (D_0c1ead94++ == 0) {
                FUN_0c03386a(5);
            } else if (D_0c1ead94 > 20) {
                D_0c1ead8c++;
                D_0c1ea84c = 0;
            }
        }
        break;
    case 3:
        D_0c1ead8c++;
        InitAdvLogoSprite();
        FUN_0c03386a(4);
        D_0c1ead94 = 0;
    case 4:
        PutAdvLogoSprite();
        if (D_0c1ea84c == 23) if (D_0c1ead88 == -1) {
            D_0c1ea948 = 0;
            gdc_FileLoad(D_0c880000, D_0c097ba8, 0);
            D_0c1ea84c += D_0c1ea948;
            D_0c1ead88 = 1;
        }
        if (D_0c1ea84c >= 170.0f) {
            if (D_0c1ead94++ == 0) {
                FUN_0c03386a(5);
            } else if (D_0c1ead94 > 20) {
                D_0c1ea844 = 6;
            }
        }
        break;
    }
}

void FUN_0c01bc3a(void)
{
    void (*f)(void);

    FUN_0c048262(-1);
    f = US_0c01d4ec;
    f();
    D_0c1ea948 = 0;
    if (D_0c1ea81c == 0) {
        FUN_0c047624(1);
    } else {
        FUN_0c047624(2);
        FUN_0c01e990(D_0c097b88, 1, 0);
    }
    D_0c175e58 = 7;
    FUN_0c030e54();
    D_0c1ead90 = 0;
    D_0c1ea948 = 0;
    D_0c1ea84c = 0;
    D_0c1ea844++;
    D_0c1ea940 = 17;
}

void FUN_0c01bca2(void)
{
    void (*f)(void);
    int n;

    D_0c1ea84c++;
    if (D_0c1ea81c == 0) n = 1;
    else n = 2;
    if (FUN_0c048262(n) == 0) {
        f = FUN_0c01d7b0;
        f();
    }
    switch (D_0c1ead90) {
    case 0:
        if (D_0c1ea948 >= 3000) {
            goto next;
        }
        break;
    case 1:
        if (D_0c1ea948 >= D_0c097b40[D_0c1ea81c] - 600) {
            if (D_0c1ea81c == 0) {
                FUN_0c01e9e2(0, 700);
            } else {
                FUN_0c01e9e2(0, 700);
            }
next:
            D_0c1ead90++;
        }
        break;
    case 2:
        if (D_0c1ea948 >= D_0c097b40[D_0c1ea81c] - 400) {
            FUN_0c058f64(&D_0c11c2dc, 0, 120, 0);
            D_0c1ead90++;
        }
    case 3:
        gdc_FadeManStreamSong();
        break;
    }
    if (D_0c1ea948 >= D_0c097b40[D_0c1ea81c]) {
        D_0c1ea844 = 8;
        FUN_0c047a4a(0);
        FUN_0c01e6f0();
    } else {
        FUN_0c01e3cc(0);
    }
}

void FUN_0c01bdda(void)
{
}

void FUN_0c01bdde(void)
{
}

void FUN_0c01bde2(int on)
{
    if (on == 0) {
        D_0c11c324 = 0;
    } else {
        D_0c11c324 = 900;
    }
    D_0c2aa3f8 = 0;
}

void FUN_0c01be2c(void)
{
    D_0c1ea84c = 0;
    D_0c1ea940 = 17;
    D_0c1ead98 = D_0c097b38;
    D_0c1ea844++;
    nlInitEvent();
    FUN_0c01e6f0();
    FUN_0c058e82();
    mpvvlc_InitMbai();
    FUN_0c03386a(0);
    FUN_0c05305e(1, 0);
    if (D_0c11c324 > 0) {
        D_0c11c324 = 900;
        FUN_0c058f64(&D_0c11c30c, 0, 120, 0);
    }
    FUN_0c02024c();
    gdc_FileLoadInit();
    if (D_0c1ea81c == 0) FUN_0c047624(1);
    else FUN_0c047624(2);
}

/* The title, loading the course of the next replay meanwhile */
void FUN_0c01bf10(void)
{
    VEC v;
    int end;

    D_0c1ea84c++;
    if (D_0c11c324 > 0) {
        D_0c11c324--;
        if (D_0c1ea84c > 5) D_0c1ea84c = 5;
    }
    if (D_0c1ea848 == 0) {
        end = 421;
        if (D_0c1ea84c == 40) FUN_0c058f64(&D_0c11c2f4, 0, 120, 0);
        if (D_0c1ea81c == 0) {
            if (D_0c1ea84c == 121) FUN_0c01e990(D_0c097b48, 2, 0);
        }
        D_0c1ea948 = 0;
        if (D_0c1ea81c == 0) {
            FUN_0c047bda(1, 0, &v);
            gdc_CoursePointLoadReq(v, 1500.0f);
            FUN_0c047bda(1, 1, &v);
            gdc_CoursePointLoadReq(v, 1500.0f);
        } else {
            FUN_0c047bda(2, 0, &v);
            gdc_CoursePointLoadReq(v, 1000.0f);
            FUN_0c047bda(2, 1, &v);
            gdc_CoursePointLoadReq(v, 800.0f);
            FUN_0c047bda(2, 2, &v);
            gdc_CoursePointLoadReq(v, 600.0f);
            FUN_0c047bda(2, 3, &v);
            gdc_CoursePointLoadReq(v, 400.0f);
        }
        D_0c1ea84c += D_0c1ea948;
    } else if (D_0c1ea848 == 1) {
        if (D_0c1ea84c == 30) FUN_0c058f64(&D_0c11c2f4, 0, 120, 0);
        end = 279;
        FUN_0c047bda(2, 0, &v);
        gdc_CoursePointLoadReq(v, 800.0f);
    }
    if (D_0c1ea84c >= end) {
        if (D_0c1ea848 == 0) D_0c1ea844 = 2;
        else if (D_0c1ea848 == 1) D_0c1ea844 = 4;
        End_Adv_Title_LOGO();
    } else {
        FUN_0c01e3cc(0);
    }
}

void FUN_0c01c134(void)
{
    D_0c1ea844++;
    D_0c1ea84c = 0;
    D_0c1ea940 = 17;
    nlInitEvent();
    FUN_0c01e6f0();
    FUN_0c058e82();
    mpvvlc_InitMbai();
    FUN_0c03386a(0);
    FUN_0c03393c(0.05f);
    FUN_0c033942(0.1f);
    D_0c1ead94 = 0;
    FUN_0c05305e(0, 0);
    if (D_0c11c324 > 0) {
        D_0c11c324 = 900;
        FUN_0c058f64(&D_0c11c30c, 0, 120, 0);
    }
    FUN_0c02024c();
    gdc_FileLoadInit();
}

void FUN_0c01c1aa(void)
{
    D_0c1ea84c++;
    if (D_0c11c324 > 0) {
        D_0c11c324--;
        if (D_0c1ea84c > 5) D_0c1ea84c = 5;
    }
    if (D_0c1ea84c >= 240) {
        if (D_0c1ead94++ == 0) {
            FUN_0c03386a(5);
        } else if (D_0c1ead94 > 20) {
            D_0c1ea844 = 0;
            End_Adv_Title_LOGO();
        }
    } else {
        FUN_0c01e3cc(0);
    }
}

void FUN_0c01c200(void)
{
    void (*func)(void);

    func = D_0c097bb4[D_0c1ea844];
    if (func == 0) {
        D_0c1ea844 = 0;
    } else {
        func();
    }
    FUN_0c05304a();
    FUN_0c033948();
}
