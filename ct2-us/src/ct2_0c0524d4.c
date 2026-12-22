/* Partial, not a build unit yet: 0C0524D4-0C0534D8, options -macsave=1 +res00. */
/* Linked, all 21 functions are exact except FUN_0c051e22 (Put_Pass_Time): fr12 and fr13 (red and blue of the clock colors) are swapped, 6 words. */
/* Crazy Taxi 2 US 0C0524D4-0C0534D8: on-screen clock, time bonus and warning sprites (names from Crazy Taxi 1 where the twin has one) */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;

typedef struct {
    int no;                     /* 00 */
    float x, y, z;              /* 04 */
    float sx, sy;               /* 10 */
    float u0, v0, u1, v1;       /* 18 */
    int ang;                    /* 28 */
    float f2c;                  /* 2C */
    int i30, flag;              /* 30 */
    char pad[0x18];             /* 38 */
} SPR;

typedef struct {                /* event work of one spark */
    char pad[20];
    int no;                     /* 14 */
    VEC pos;                    /* 18 */
    VEC vel;                    /* 24 */
    SVEC ang;                   /* 30 */
    short dang;                 /* 36 */
    float f38, f3c;             /* 38 */
} SPARK;

extern int D_0c2b0030;
extern float D_0c2b0054;
extern float D_0c2b0058;
extern int D_0c2b005c;
extern SPR D_0c2b08dc;
extern SPR D_0c2b0a1c;
extern SPR D_0c2b0abc;
extern SPR D_0c2b0b0c;
extern SPR D_0c2b0b5c;
extern int *D_0c2b0bbc;
extern float D_0c2b0bc0;
extern float D_0c2b0bc4;
extern int *D_0c2b0bd4;
extern int D_0c2b0bf0;
extern int D_0c2b0bfc;
extern int D_0c2b0c00;
extern int D_0c2b0c38;
extern int D_0c2b0c3c;
extern int D_0c2b0c40;
extern int D_0c2b0c48;
extern int D_0c2b0c4c;
extern int D_0c2b0c50;
extern int D_0c2b0c54;
extern int D_0c2b0c74;
extern int D_0c2b0c78;
extern int D_0c2b0c7c;
extern int D_0c2b0c80;
extern int D_0c2b0c88;
extern int D_0c2b0c8c;
extern int D_0c2b0c90;
extern int D_0c2b0c94;
extern int D_0c2b0c98;
extern int D_0c2b0c9c;
extern SPR D_0c2b0cf4;
extern int D_0c2b0d44;
extern float D_0c2b0d48;
extern short D_0c2b0d4c[8];
extern int D_0c1ea820;
extern int D_0c1eadf0;
extern int D_0c1eae0c;
extern int D_0c10bc8c[8];
extern int D_0c10bcac[7];
extern int D_0c10bcc8[7];
extern int D_0c10becc[10];
extern int D_0c13000c[];
extern int D_0c13006c[];
extern int D_0c130084[];
extern int D_0c3cc208[];

int GS_GuestResult(void);
void *set_event(int size, void (*exec)(SPARK *));
void nlCloseEvent(SPARK *p);
void FUN_0c026ce6(void);
void FUN_0c050448(void);
void FUN_0c05045a(void);
void FUN_0c05063e(void);
void FUN_0c050720(void);
void FUN_0c058ca6(int no, int arg);
void Voice_ShutUp(int ch);
void FUN_0c058f64(int *voice, int ch, int vol, int pan);
void FUN_0c06032a(int a);
void FUN_0c06f550(int a, int b, int c);
float FUN_0c070db0(float x, float y);
int FUN_0c070e60(void);
void nlPopMatrix(int n);
void nlPushMatrix(float *m);
void nlAddVector(VEC *a, VEC *b);
void nlScaleUnitVector(VEC *out, VEC *in, float s);
void nlSubVector(VEC *a, VEC *b);
void FUN_0c076230(float r, float g, float b);
void FUN_0c07ada0(SPR *spr);
void Model_Put_Sprite3D(int x, int y, float scale, void *obj, SVEC ang);

void FUN_0c052186(void);
void Put_Time_Bonus_Sprite(int n);
void FUN_0c0523b0(int no);
void FUN_0c052416(SPARK *p, int no);
void FUN_0c05251c(SPARK *p);
void Put_Time_Spark(SPARK *p);
void thunk_FUN_0c019c6c(SPARK *p);
void FUN_0c052dba(SPR *spr, int no, float x, float y);

/* Put_GearBox */
void FUN_0c051dd4(void)
{
    int gear;

    if (*D_0c2b0bbc) gear = 1; else gear = 0;
    if (D_0c2b0bf0 != gear) {
        if (gear == 0) {
            FUN_0c058ca6(0x200a9, 0);
        } else {
            FUN_0c058ca6(0x100a9, 0);
        }
        D_0c2b0bf0 = gear;
    }
    if (gear == 0) {
        D_0c2b0abc.no = 79;
    } else {
        D_0c2b0abc.no = 78;
    }
    FUN_0c07ada0(&D_0c2b0abc);
}

/* Put_Pass_Time */
void FUN_0c051e22(void)
{
    int n, t, ten, one, r;
    int hund = 0;
    int pos[3];

    if (D_0c2b0c3c == 0 && D_0c2b0c40 <= 3) {
        D_0c2b0c38 = *D_0c2b0bd4;
    }
    if (D_0c2b0c38 <= 0) {
        if ((D_0c2b0030 & 0x80) == 0x80) {      /* both arms are the same here; Crazy Taxi 1 has more tests in each */
            if (D_0c2b0c40 == 2 && D_0c2b0c54 == 1) {
                D_0c2b0c40 = 6;
            } else if (D_0c2b0c40 == 3) {
                D_0c2b0c40 = 4;
                D_0c2b0c4c = 0;
                D_0c2b0c48 = 0;
            }
        } else {
            if (D_0c2b0c40 == 2 && D_0c2b0c54 == 1) {
                D_0c2b0c40 = 6;
            } else if (D_0c2b0c40 == 3) {
                D_0c2b0c40 = 4;
                D_0c2b0c4c = 0;
                D_0c2b0c48 = 0;
            }
        }
        return;
    }
    n = D_0c2b0c38 / 60;
    if (n > 999) t = 999; else t = n;
    if (n >= 100) {
        hund = t / 100;
        t -= hund * 100;
    }
    ten = t / 10;
    one = t % 10;
    if (D_0c2b0c3c == 0) {
        r = GS_GuestResult();
        if (r == 2) {
            FUN_0c076230(0.0f, 1.0f, 0.0f);
        } else if (r == 1) {
            FUN_0c076230(1.0f, 0.9019608f, 0.0f);
        } else if (r == 0) {
            FUN_0c076230(0.9882353f, 0.0f, 0.0f);
        } else if (r == -1) {
            FUN_0c076230(0.6862745f, 0.09803922f, 0.56078434f);
        } else {
            FUN_0c076230(0.9882353f, 0.0f, 0.0f);
        }
        if (D_0c2b0c38 <= D_0c1eadf0 && D_0c2b0c38 % 60 == 0) {
            FUN_0c058ca6(0x4a9, 0);
        }
    } else {
        r = D_0c2b005c;
        if (r == 2) {
            FUN_0c076230(0.0f, 1.0f, 0.0f);
        } else if (r == 1) {
            FUN_0c076230(1.0f, 0.9019608f, 0.0f);
        } else if (r == 0) {
            FUN_0c076230(0.9882353f, 0.0f, 0.0f);
        } else if (r == -1) {
            FUN_0c076230(0.6862745f, 0.09803922f, 0.56078434f);
        } else {
            FUN_0c076230(0.9882353f, 0.0f, 0.0f);
        }
    }
    if (D_0c2b0c40 == 3) {
        D_0c2b0a1c.f2c = 0.0f;
        FUN_0c052186();
    }
    D_0c2b0bfc = D_0c2b0054;
    D_0c2b0c00 = D_0c2b0058;
    if (D_0c2b0bc0 > 0.8f) D_0c2b0bc0 = 0.8f;
    if (D_0c2b0bc4 > 0.8f) D_0c2b0bc4 = 0.8f;
    D_0c2b0a1c.sx = D_0c2b0bc0;
    D_0c2b0a1c.sy = D_0c2b0bc4;
    D_0c2b0a1c.f2c = 1.0f;
    D_0c2b0a1c.ang = 0;
    if (hund != 0) {
        D_0c2b0a1c.x = D_0c2b0bfc;
        D_0c2b0a1c.y = D_0c2b0c00;
        D_0c2b0a1c.z = 0.15f;
        D_0c2b0a1c.no = D_0c10becc[hund];
        FUN_0c07ada0(&D_0c2b0a1c);
    }
    if (hund != 0 || ten != 0) {
        if (hund != 0) {
            D_0c2b0a1c.x = D_0c2b0bfc + D_0c2b0bc0 * 40.0f;
        } else {
            D_0c2b0a1c.x = D_0c2b0bfc;
        }
        D_0c2b0a1c.y = D_0c2b0c00;
        D_0c2b0a1c.z = 0.225f;
        D_0c2b0a1c.no = D_0c10becc[ten];
        FUN_0c07ada0(&D_0c2b0a1c);
    }
    if (hund != 0) {
        D_0c2b0a1c.x = D_0c2b0bfc + D_0c2b0bc0 * 80.0f;
    } else if (ten != 0) {
        D_0c2b0a1c.x = D_0c2b0bfc + D_0c2b0bc0 * 40.0f;
    } else {
        D_0c2b0a1c.x = D_0c2b0bfc;
    }
    D_0c2b0a1c.y = D_0c2b0c00;
    D_0c2b0a1c.z = 0.2f;
    D_0c2b0a1c.no = D_0c10becc[one];
    if (D_0c2b0c38 > 0) {
        FUN_0c07ada0(&D_0c2b0a1c);
    }
    D_0c2b0a1c.f2c = 1.0f;
    FUN_0c026ce6();
}

/* Count_Down_Clock */
void FUN_0c052186(void)
{
    if (D_0c2b0c38 > 0) {
        if (D_0c2b0c4c == 0) {
            D_0c2b0c4c = 1;
            FUN_0c050448();
        }
        D_0c2b0c48++;
        if (D_0c2b0c48 == 3) {
            FUN_0c0523b0(0);
            D_0c2b0c48 = 0;
        }
        if (D_0c2b0c38 % 60 == 59) {
            D_0c2b0c38 -= 29;
        } else {
            D_0c2b0c38 -= 30;
        }
    }
}

/* Put_Time_Bonus */
void FUN_0c0521dc(void)
{
    int n;

    if (D_0c2b005c == 2) {
        n = 5;
    } else if (D_0c2b005c == 1) {
        n = 2;
    } else {
        FUN_0c05045a();
        return;
    }
    D_0c2b08dc.ang = 0;
    if (D_0c2b005c >= 1) {
        if (D_0c1eae0c == 0) {
            if (D_0c2b0c50 == 1) {
                Voice_ShutUp(0);
                FUN_0c058f64(D_0c13000c, 0, 120, 0);
            }
            if (D_0c2b0c50 % 60 < 30) {
                D_0c2b08dc.sx = 1.0f;
                D_0c2b08dc.sy = 1.0f;
                D_0c2b08dc.flag = 10;
                Put_Time_Bonus_Sprite(n);
            }
        }
        D_0c2b0c50++;
        if (D_0c2b0c50 >= 180) {
            FUN_0c05045a();
        }
    }
}

void Put_Time_Bonus_Sprite(int n)
{
    FUN_0c076230(1.0f, 0.5f, 0.0f);
    D_0c2b08dc.sx = 1.0f;
    D_0c2b08dc.sy = D_0c2b08dc.sx;
    D_0c2b08dc.ang = 0;
    D_0c2b08dc.flag = 0x200a;
    FUN_0c052dba(&D_0c2b08dc, 540, 175.0f, 68.0f);
    FUN_0c052dba(&D_0c2b08dc, 541, 242.0f, 74.0f);
    FUN_0c052dba(&D_0c2b08dc, 539, 210.0f, 96.0f);
    D_0c2b08dc.sy = D_0c2b08dc.sx = 0.7f;
    D_0c2b08dc.flag = 0x2005;
    D_0c2b08dc.f2c = 1.0f;
    FUN_0c052dba(&D_0c2b08dc, D_0c10becc[n], 184.0f, 44.0f);
    FUN_0c026ce6();
}

/* Start_Time_Sparks */
void FUN_0c0523b0(int no)
{
    SPARK *ev[10];
    int i, n;

    n = FUN_0c070e60() % 4;
    for (i = 0; i < n; i++) {
        if (i >= 10) break;
        ev[i] = set_event(64, FUN_0c05251c);
        FUN_0c052416(ev[i], i);
    }
}

/* Init_Time_Spark */
void FUN_0c052416(SPARK *p, int no)
{
    VEC v;

    p->no = no;
    p->pos.x = D_0c2b0bfc;
    p->pos.y = D_0c2b0c00;
    p->pos.z = 0.2f;
    p->ang.x = 0;
    p->ang.y = 0;
    p->ang.z = 0;
    p->f38 = 0.0f;
    p->f3c = FUN_0c070e60() % 20 / 20.0f + 1.5f;
    v.x = FUN_0c070e60() % 128 + 450;
    v.y = 120.0f;
    v.z = 0.2f;
    nlSubVector(&v, &p->pos);
    nlScaleUnitVector(&p->vel, &v, 20.0f);
    p->dang = FUN_0c070e60() % 4 * 1024;
}

/* Exec_Time_Spark */
void FUN_0c05251c(SPARK *p)
{
    Put_Time_Spark(p);
    if (p->pos.y < 120.0f) {
        FUN_0c058ca6(0x404a9, 0);
        thunk_FUN_0c019c6c(p);
    }
}

void Put_Time_Spark(SPARK *p)
{
    SVEC a;

    FUN_0c076230(1.0f, 1.0f, 0.0f);
    nlPushMatrix(0);
    Model_Put_Sprite3D(p->pos.x, p->pos.y, 1.2f, D_0c3cc208, p->ang);
    a = p->ang;
    a.y += 0x8000;
    nlPopMatrix(1);
    nlAddVector(&p->pos, &p->vel);
    p->ang.y += p->dang;
    FUN_0c026ce6();
}

void thunk_FUN_0c019c6c(SPARK *p)
{
    nlCloseEvent(p);
}

/* Put_ReverseDriving */
void FUN_0c0525d8(void)
{
    D_0c2b08dc.sx = 1.0f;
    D_0c2b08dc.sy = 1.0f;
    D_0c2b08dc.flag = 10;
    D_0c2b08dc.ang = 0;
    D_0c2b0c74 = (D_0c2b0c74 + 1) % 120;
    if (D_0c2b0c74 < 60) {
        if (D_0c2b0c80 == 0) {
            FUN_0c052dba(&D_0c2b08dc, 611, 320.0f, 180.0f);
        } else {
            FUN_0c052dba(&D_0c2b08dc, 622, 320.0f, 180.0f);
        }
    }
}

/* Put_PickUp_Nag */
void FUN_0c05268c(void)
{
    D_0c2b0c78++;
    D_0c2b08dc.sx = 1.0f;
    D_0c2b08dc.sy = 1.0f;
    D_0c2b08dc.flag = 10;
    D_0c2b08dc.ang = 0;
    if (D_0c2b0c78 % 61 < 50) {
        if (D_0c2b0c80 == 0) {
            FUN_0c052dba(&D_0c2b08dc, 613, 280.0f, 240.0f);
            FUN_0c052dba(&D_0c2b08dc, 614, 440.0f, 240.0f);
            FUN_0c052dba(&D_0c2b08dc, 615, 480.0f, 240.0f);
        } else {
            FUN_0c052dba(&D_0c2b08dc, 620, 320.0f, 240.0f);
        }
    }
    if (D_0c2b0c78 > 180) {
        D_0c2b0c78 = 0;
        FUN_0c05063e();
    }
    if (D_0c2b0c78 == 105) {
        FUN_0c06032a(0);
    }
}

/* Put_OverArea */
void FUN_0c052722(void)
{
    D_0c2b08dc.sx = 1.0f;
    D_0c2b08dc.sy = 1.0f;
    D_0c2b08dc.flag = 10;
    D_0c2b08dc.ang = 0;
    D_0c2b0c7c = (D_0c2b0c7c + 1) % 120;
    if (D_0c2b0c7c < 60) {
        if (D_0c2b0c80 == 0) {
            FUN_0c052dba(&D_0c2b08dc, 612, 320.0f, 180.0f);
        } else {
            FUN_0c052dba(&D_0c2b08dc, 622, 320.0f, 180.0f);
        }
    }
}

/* Put_Stop_and_Brake */
void FUN_0c0527c4(int kind, int lang)
{
    FUN_0c076230(1.0f, 0.0f, 0.0f);
    D_0c2b08dc.sx = 1.0f;
    D_0c2b08dc.sy = 1.0f;
    D_0c2b08dc.f2c = 1.0f;
    D_0c2b08dc.flag = 0x200a;
    D_0c2b08dc.ang = 0;
    switch (kind) {
    case 2:
        if (lang == 0) {
            FUN_0c052dba(&D_0c2b08dc, 610, 320.0f, 70.0f);
        } else {
            FUN_0c052dba(&D_0c2b08dc, 621, 320.0f, 70.0f);
        }
        break;
    case 0:
        if (lang == 0) {
            FUN_0c052dba(&D_0c2b08dc, 616, 320.0f, 70.0f);
        } else {
            FUN_0c052dba(&D_0c2b08dc, 623, 320.0f, 70.0f);
        }
        break;
    case 1:
    default:
        if (lang == 0) {
            FUN_0c052dba(&D_0c2b08dc, 616, 320.0f, 70.0f);
        } else {
            FUN_0c052dba(&D_0c2b08dc, 623, 320.0f, 70.0f);
        }
        break;
    }
    FUN_0c026ce6();
    D_0c2b08dc.flag = 10;
}

/* Put_TimeUp */
void FUN_0c052866(void)
{
    if (D_0c2b0c88 < 10) {
        D_0c2b0c88++;
    } else {
        D_0c2b0c88 = 10;
    }
    D_0c2b0b0c.sy = D_0c2b0b0c.sx = D_0c2b0c88 / 10.0f;
    FUN_0c076230(1.0f, 1.0f, 0.7f);
    D_0c2b0b0c.no = 546;
    D_0c2b0b0c.x = 320.0f - D_0c2b0b0c.sx * 32.0f;
    D_0c2b0b0c.ang = 0;
    FUN_0c07ada0(&D_0c2b0b0c);
    D_0c2b0b0c.no = 547;
    D_0c2b0b0c.x = 320.0f + D_0c2b0b0c.sx * 128.0f;
    FUN_0c07ada0(&D_0c2b0b0c);
    FUN_0c026ce6();
    if (D_0c2b0c88 == 10 && D_0c2b0c8c == 0) {
        Voice_ShutUp(0);
        D_0c13006c[0] = 135;
        FUN_0c058f64(D_0c13006c, 0, 120, 0);
        D_0c2b0c8c = 1;
    }
}

void FUN_0c052942(void)
{
    int i;

    D_0c2b0cf4.x = 320.0f;
    D_0c2b0cf4.y = 240.0f;
    D_0c2b0cf4.z = 2.0f;
    D_0c2b0cf4.sx = 1.0f;
    D_0c2b0cf4.sy = 1.0f;
    D_0c2b0cf4.u0 = 0.0f;
    D_0c2b0cf4.v0 = 0.0f;
    D_0c2b0cf4.u1 = 1.0f;
    D_0c2b0cf4.v1 = 1.0f;
    D_0c2b0cf4.f2c = 1.0f;
    D_0c2b0cf4.ang = 0;
    D_0c2b0cf4.i30 = 2;
    for (i = 0; i < 8; i++) {
        D_0c2b0d4c[i] = 0;
    }
    D_0c2b0d48 = 0.0f;
    D_0c2b0d44 = 0;
}

void FUN_0c0529ec(void)
{
    int i;

    if (D_0c2b0d44 == 0) {
        FUN_0c058ca6(0x500a9, 0);
    }
    if (D_0c2b0d44 == 60) {
        Voice_ShutUp(0);
        FUN_0c058f64(D_0c130084, 0, 120, 0);
    }
    FUN_0c06f550(0xff000000, 0xff000000, 0xff000000);
    for (i = 0; i < 8; i++) {
        D_0c2b0cf4.no = D_0c10bc8c[i];
        if (D_0c2b0d48 > 0.997f) {
            D_0c2b0d4c[i] = D_0c2b0d4c[i] * 0.5f;
        } else if (D_0c2b0d48 > 0.7f) {
            if (i < 4) {
                D_0c2b0d4c[i] -= i * 40 + 40;
            } else {
                D_0c2b0d4c[i] += (i - 4) * 40 + 40;
            }
        }
        D_0c2b0cf4.ang = D_0c2b0d4c[i];
        if (i < 4) {
            D_0c2b0cf4.flag = 0x200f;
            D_0c2b0cf4.x = (i * 60 + 120) * D_0c2b0d48 - (1.0f - D_0c2b0d48) * 180.0f;
        } else {
            D_0c2b0cf4.flag = 0x200d;
            D_0c2b0cf4.x = (1.0f - D_0c2b0d48) * 180.0f - ((7 - i) * 60 + 120) * D_0c2b0d48 + 640.0f;
        }
        FUN_0c07ada0(&D_0c2b0cf4);
    }
    D_0c2b0d44++;
    if (D_0c2b0d48 > 0.7f) {
        D_0c2b0d48 += (1.0f - D_0c2b0d48) * 0.17f;
    } else {
        D_0c2b0d48 += 0.05f;
    }
}

void FUN_0c052ba6(void)
{
    if (D_0c2b0c90 == 0) {
        D_0c2b0b5c.f2c += 0.5f;
    } else if (D_0c2b0c90 > D_0c2b0c94) {
        D_0c2b0b5c.f2c -= 0.3f;
    }
    if (D_0c2b0b5c.f2c >= 1.0f) {
        D_0c2b0b5c.f2c = 1.0f;
        D_0c2b0c90++;
    } else if (D_0c2b0b5c.f2c <= 0.0f) {
        D_0c2b0b5c.f2c = 0.0f;
        FUN_0c050720();
    }
    FUN_0c07ada0(&D_0c2b0b5c);
}

void FUN_0c052c00(void)
{
    int flag, n;

    flag = D_0c2b0b0c.flag;
    D_0c2b0b0c.flag = 10;
    if (D_0c2b0c88 < 10) {
        D_0c2b0c88++;
    } else {
        D_0c2b0c88 = 10;
    }
    D_0c2b0b0c.sy = D_0c2b0b0c.sx = D_0c2b0c88 / 10.0f;
    if ((n = D_0c2b0c98) != 0) {
        if (n > 0) {
            D_0c2b0c98 -= 40;
        } else {
            D_0c2b0c98 = 0;
        }
        D_0c2b0b5c.f2c = 0.5f;
        D_0c2b0b0c.x = 320 - D_0c2b0c98;
        FUN_0c07ada0(&D_0c2b0b0c);
    } else {
        D_0c2b0b5c.f2c = 1.0f;
    }
    D_0c2b0b0c.x = D_0c2b0c98 + 320;
    FUN_0c07ada0(&D_0c2b0b0c);
    if (D_0c2b0c88 == 10 && D_0c2b0c8c == 0) {
        Voice_ShutUp(0);
        if (D_0c1ea820 != 2) {
            D_0c13006c[0] = D_0c10bcac[D_0c2b0c9c];
        } else {
            D_0c13006c[0] = D_0c10bcc8[D_0c2b0c9c];
        }
        FUN_0c058f64(D_0c13006c, 0, 120, 0);
        D_0c2b0c8c = 1;
    }
    D_0c2b0b0c.flag = flag;
}

/* Money_Array */
void FUN_0c052d5c(int *out, int money, int n)
{
    int i, d;

    for (i = n - 1; i >= 0; i--) {
        d = FUN_0c070db0(10.0f, i);
        out[i] = money / d;
        money -= out[i] * d;
    }
}

/* nd_SprPut */
void FUN_0c052dba(SPR *spr, int no, float x, float y)
{
    spr->no = no;
    spr->x = x;
    spr->y = y;
    FUN_0c07ada0(spr);
}
