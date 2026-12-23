/* Partial, not a build unit yet: 0C055528-0C0568A4, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* Crazy Taxi 1 US 0C055528-0C0568A4: combo counter, on-screen clock, time bonus and warning sprites */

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

typedef struct {                /* event work of one combo line */
    char pad[20];
    float x;                    /* 14 */
    int kind;                   /* 18 */
    int num;                    /* 1C */
    int time;                   /* 20 */
} COMBO;

extern int D_0c2a5210;
extern float D_0c2a5234;
extern float D_0c2a5238;
extern int D_0c2a523c;
extern SPR D_0c2a586c;
extern SPR D_0c2a5984;
extern SPR D_0c2a5fa4;
extern SPR D_0c2a5fdc;
extern int *D_0c2a61e8;
extern float D_0c2a61ec;
extern float D_0c2a61f0;
extern int *D_0c2a6200;
extern int D_0c2a6370;
extern int D_0c2a637c;
extern int D_0c2a6380;
extern int D_0c2a63b8;
extern int D_0c2a6420;
extern int D_0c2a6438;
extern int D_0c2a64e8;
extern int D_0c2a64ec;
extern int D_0c2a64f0;
extern int D_0c2a64f8;
extern int D_0c2a6538;
extern int D_0c2a653c;
extern int D_0c2a6540;
extern int D_0c2a6544;
extern int D_0c2a654c;
extern int D_0c2a6550;
extern int D_0c1ec4f4;
extern int D_0c1ebf30;
extern int D_0c0cfa68[10];
extern int D_0c12f838[];
extern int D_0c12f898[];
extern int D_0c0e9a10[];
extern int D_0c2a5240;
extern int D_0c2a5244;
extern int D_0c2a6410;
extern int D_0c2a6464;
extern int D_0c2a6468;
extern int D_0c2a646c;
extern int D_0c2a6470;
extern int D_0c2a6474;
extern int D_0c2a6478;
extern int D_0c2a647c;
extern int D_0c2a6480;
extern int D_0c2a6554;
extern int D_0c2a6558;
extern int D_0c2a655c;
extern int D_0c2a673c;
extern int D_0c2a6740;
extern SPR D_0c2a5f6c;
extern SPR D_0c2a6014[8];
extern int D_0c0cfa90[10];
extern int D_0c12f8b0[];
extern int D_0c1ec4b4;
extern int CourseMode;
extern int MiniGame_No;

void pfSetFont(int font);
void pfColor(int c0, int c1, int c2, int c3);
void pfSize(float w, float h);
void pfLocate(float x, float y);
void pfPuts(char *s);
float pfLength(char *s);
int GS_GuestResult(void);
int GetMenuMode(int a);
void *set_event(int size, void (*exec)(SPARK *));
void nlCloseEvent(void *p);
void ResetFadeColor(void);
void Start_Time_Bonus(void);
void End_Time_Bonus(void);
void hudHidePickUpNag(void);
void Sound_Request(int no, int arg);
void Voice_ShutUp(int ch);
void Voice_Request(int *voice, int ch, int vol, int pan);
void Drv_PickSomeoneUp(void);
void nlSetBackColor(int a, int b, int c);
float nlPow(float x, float y);
int nlRand(void);
void nlPopMatrix(int n);
void nlPushMatrix(float *m);
void nlAddVector(VEC *a, VEC *b);
void nlScaleUnitVector(VEC *out, VEC *in, float s);
void nlSubVector(VEC *a, VEC *b);
void nlObjPutSetFadeColor(float r, float g, float b);
void D_0c07d018(SPR *spr);
void Model_Put_Sprite3D(int x, int y, float scale, void *obj, SVEC ang);

void Count_Down_Clock(void);
void Put_Time_Bonus_Sprite(int n);
void Start_Time_Sparks(int no);
void Init_Time_Spark(SPARK *p, int no);
void Exec_Time_Spark(SPARK *p);
void Put_Time_Spark(SPARK *p);
void thunk_nlCloseEvent(SPARK *p);
void nd_SprPut(SPR *spr, int no, float x, float y);

void Exec_Combo_Entry(COMBO *p)
{
    int n[3] = { 0, 0, 0 };
    float w;
    int col = 0;

    if (p->time >= 80) {
        D_0c2a6740 = 99;
        nlCloseEvent(p);
        D_0c2a673c = 0;
        return;
    }
    pfSetFont(0);
    pfColor(0xffffaa00, 0xffffff00, 0xffffaa00, 0xffffff00);
    pfSize(1.0f, 1.0f);
    switch (p->kind) {
    case 0:
        w = pfLength("Crazy Through");
        if (D_0c2a6740 != p->kind) {
            pfLocate(-(w * 0.5f) + p->x + 530.0f, 136.0f);
        } else {
            pfLocate(530.0f - w * 0.5f, 136.0f);
        }
        pfPuts("Crazy Through");
        break;
    case 1:
        w = pfLength("Crazy Jump!");
        if (D_0c2a6740 != p->kind) {
            pfLocate(-(w * 0.5f) + p->x + 530.0f, 136.0f);
        } else {
            pfLocate(530.0f - w * 0.5f, 136.0f);
        }
        pfPuts("Crazy Jump!!  ");
        break;
    case 2:
        w = pfLength("Crazy Drift!");
        if (D_0c2a6740 != p->kind) {
            pfLocate(-(w * 0.5f) + p->x + 530.0f, 136.0f);
        } else {
            pfLocate(530.0f - w * 0.5f, 136.0f);
        }
        pfPuts("Crazy Drift!  ");
        break;
    case 3:
        w = pfLength("Crazy Finish!");
        if (D_0c2a6740 != p->kind) {
            pfLocate(-(w * 0.5f) + p->x + 530.0f, 136.0f);
        } else {
            pfLocate(530.0f - w * 0.5f, 136.0f);
        }
        pfPuts("Crazy Finish!!");
        break;
    default:
        break;
    }
    D_0c2a5240 = p->num;
    if (D_0c1ec4b4 > 0 && D_0c2a5244 < D_0c2a5240) {
        D_0c2a5244 = D_0c2a5240;
    }
    if (p->num > 1) {
        if (p->num > 999) p->num = 999;
        n[2] = p->num / 100;
        n[1] = p->num / 10 % 10;
        n[0] = (p->num - n[2] * 100) % 10;
        if (n[2] == 0) {
            col = 24;
        if (n[1] == 0) col = 48;
        }
        pfColor(0xffffff00, -1, 0xffffff00, -1);
        pfSize(1.0f, 1.0f);
        pfLocate(col + 480, 166.0f);
        pfPuts("COMBO");
        D_0c2a5f6c.no = n[2] + 80;
        D_0c2a5f6c.x = p->x + 564.0f;
        D_0c2a5f6c.y = 166.0f;
        nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
        if (n[2] != 0) {
            D_0c07d018(&D_0c2a5f6c);
        }
        if (n[1] != 0 || n[2] != 0) {
            D_0c2a5f6c.no = n[1] + 80;
            D_0c2a5f6c.x = p->x + 586.0f;
            D_0c07d018(&D_0c2a5f6c);
        }
        D_0c2a5f6c.no = n[0] + 80;
        D_0c2a5f6c.x = p->x + 610.0f;
        D_0c07d018(&D_0c2a5f6c);
        ResetFadeColor();
    }
    p->x *= 0.7f;
    p->time++;
}

void Put_Max_Combo(void)
{
    int n[3] = { 0, 0, 0 };
    int col = 0;

    if (D_0c2a5244 > 999) D_0c2a5244 = 999;
    n[2] = D_0c2a5244 / 100;
    n[1] = D_0c2a5244 / 10 % 10;
    n[0] = (D_0c2a5244 - n[2] * 100) % 10;
    if (n[2] == 0) {
        col = 24;
        if (n[1] == 0) col = 48;
    }
    pfSetFont(0);
    if ((CourseMode == 2 && MiniGame_No == 12 && D_0c2a5244 >= 30) || (CourseMode == 2 && MiniGame_No == 4 && D_0c2a5244 >= 15)) {
        pfColor(0xff0088ff, 0xff88ffff, 0xff0088ff, 0xff88ffff);
    } else {
        pfColor(0xffffff00, -1, 0xffffff00, -1);
    }
    pfSize(1.0f, 1.0f);
    pfLocate(col + 436, 98.0f);
    pfPuts("MAX COMBO");
    D_0c2a5f6c.no = n[2] + 80;
    D_0c2a5f6c.x = 564.0f;
    D_0c2a5f6c.y = 98.0f;
    if ((CourseMode == 2 && MiniGame_No == 12 && D_0c2a5244 >= 30) || (CourseMode == 2 && MiniGame_No == 4 && D_0c2a5244 >= 15)) {
        nlObjPutSetFadeColor(0.0f, 1.0f, 1.0f);
    } else {
        nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
    }
    if (n[2] != 0) {
        D_0c07d018(&D_0c2a5f6c);
    }
    if (n[1] != 0 || n[2] != 0) {
        D_0c2a5f6c.no = n[1] + 80;
        D_0c2a5f6c.x = 586.0f;
        D_0c07d018(&D_0c2a5f6c);
    }
    D_0c2a5f6c.no = n[0] + 80;
    D_0c2a5f6c.x = 610.0f;
    D_0c07d018(&D_0c2a5f6c);
    ResetFadeColor();
}

void Put_GearBox(void)
{
    int gear;

    if (*D_0c2a61e8) gear = 1; else gear = 0;
    if (D_0c2a6370 != gear) {
        Sound_Request(0xba9, 0);
        D_0c2a6370 = gear;
    }
    if (gear == 0) {
        D_0c2a5fa4.no = 18;
    } else {
        D_0c2a5fa4.no = 17;
    }
    D_0c07d018(&D_0c2a5fa4);
}

void Put_Pass_Time(void)
{
    int n, t, ten, one, r;
    int hund = 0;
    float red, blue;
    int pos[3];

    if (D_0c2a6420 == 0 && D_0c2a6438 <= 3) {
        D_0c2a63b8 = *D_0c2a6200;
    }
    if (D_0c2a63b8 <= 0) {
        if ((D_0c2a5210 & 0x80) == 0x80) {
            if (D_0c2a6438 == 2 && D_0c2a64f8 == 1) {
                D_0c2a6438 = 6;
                return;
            }
            if (D_0c2a6438 == 3 && D_0c2a6410 == 7) {
                D_0c2a6438 = 4;
                D_0c2a64ec = 0;
                D_0c2a64e8 = 0;
            }
        } else {
            if (D_0c2a6438 == 2 && D_0c2a64f8 == 1) {
                D_0c2a6438 = 6;
                return;
            }
            if (D_0c2a6438 == 3) {
            if (D_0c2a6464 != 0) return;
            else if (D_0c2a6468 == 0) {} else return;
            if (D_0c2a646c == 0) {} else return;
            if (D_0c2a6470 == 0) {} else return;
            if (D_0c2a6474 == 0) {} else return;
            if (D_0c2a6478 == 0) {} else return;
            if (D_0c2a647c == 0) {} else return;
            if (D_0c2a6480 == 0) {
            {
                D_0c2a6438 = 4;
                D_0c2a64ec = 0;
                D_0c2a64e8 = 0;
            }
            } else return;
            }
        }
        return;
    }
    n = D_0c2a63b8 / 60;
    if (n > 999) t = 999; else t = n;
    if (n >= 100) {
        hund = t / 100;
        t -= hund * 100;
    }
    ten = t / 10;
    one = t % 10;
    red = 0.988235294f;
    blue = 0.560784313f;
    if (D_0c2a6420 == 0) {
        r = GS_GuestResult();
        if (r == 2) {
            nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
        } else if (r == 1) {
            nlObjPutSetFadeColor(1.0f, 0.901960784f, 0.0f);
        } else if (r == 0) {
            nlObjPutSetFadeColor(red, 0.0f, 0.0f);
        } else if (r == -1) {
            nlObjPutSetFadeColor(0.686274509f, 0.098039215f, blue);
        } else {
            nlObjPutSetFadeColor(red, 0.0f, 0.0f);
        }
        if (D_0c2a63b8 <= D_0c1ec4f4 && D_0c2a63b8 % 60 == 0) {
            Sound_Request(0x4a9, 0);
        }
    } else {
        r = D_0c2a523c;
        if (r == 2) {
            nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
        } else if (r == 1) {
            nlObjPutSetFadeColor(1.0f, 0.901960784f, 0.0f);
        } else if (r == 0) {
            nlObjPutSetFadeColor(red, 0.0f, 0.0f);
        } else if (r == -1) {
            nlObjPutSetFadeColor(0.686274509f, 0.098039215f, blue);
        } else {
            nlObjPutSetFadeColor(red, 0.0f, 0.0f);
        }
    }
    if (D_0c2a6438 == 3) {
        D_0c2a5984.f2c = 0.0f;
        Count_Down_Clock();
    }
    D_0c2a637c = D_0c2a5234;
    D_0c2a6380 = D_0c2a5238;
    if (D_0c2a61ec > 0.8f) D_0c2a61ec = 0.8f;
    if (D_0c2a61f0 > 0.8f) D_0c2a61f0 = 0.8f;
    D_0c2a5984.sx = D_0c2a61ec;
    D_0c2a5984.sy = D_0c2a61f0;
    D_0c2a5984.f2c = 1.0f;
    D_0c2a5984.ang = 0;
    if (hund != 0) {
        D_0c2a5984.x = D_0c2a637c;
        D_0c2a5984.y = D_0c2a6380;
        D_0c2a5984.z = 0.15f;
        D_0c2a5984.no = D_0c0cfa68[hund];
        D_0c07d018(&D_0c2a5984);
    }
    if (hund != 0 || ten != 0) {
        if (hund != 0) {
            D_0c2a5984.x = D_0c2a637c + D_0c2a61ec * 40.0f;
        } else {
            D_0c2a5984.x = D_0c2a637c;
        }
        D_0c2a5984.y = D_0c2a6380;
        D_0c2a5984.z = 0.225f;
        D_0c2a5984.no = D_0c0cfa68[ten];
        D_0c07d018(&D_0c2a5984);
    }
    if (hund != 0) {
        D_0c2a5984.x = D_0c2a637c + D_0c2a61ec * 80.0f;
    } else if (ten != 0) {
        D_0c2a5984.x = D_0c2a637c + D_0c2a61ec * 40.0f;
    } else {
        D_0c2a5984.x = D_0c2a637c;
    }
    D_0c2a5984.y = D_0c2a6380;
    D_0c2a5984.z = 0.2f;
    D_0c2a5984.no = D_0c0cfa68[one];
    if (D_0c2a63b8 > 0) {
        D_0c07d018(&D_0c2a5984);
    }
    D_0c2a5984.f2c = 1.0f;
    ResetFadeColor();
}

void Count_Down_Clock(void)
{
    if (D_0c2a63b8 > 0) {
        if (D_0c2a64ec == 0) {
            D_0c2a64ec = 1;
            Start_Time_Bonus();
        }
        D_0c2a64e8++;
        if (D_0c2a64e8 == 3) {
            Start_Time_Sparks(0);
            D_0c2a64e8 = 0;
        }
        if (D_0c2a63b8 % 60 == 59) {
            D_0c2a63b8 -= 29;
        } else {
            D_0c2a63b8 -= 30;
        }
    }
}

void Put_Time_Bonus(void)
{
    int n;

    if (D_0c2a523c == 2) {
        n = 5;
    } else if (D_0c2a523c == 1) {
        n = 2;
    } else {
        End_Time_Bonus();
        return;
    }
    D_0c2a586c.ang = 0;
    if (D_0c2a523c >= 1) {
        if (D_0c1ebf30 != 2 && GetMenuMode(1) == 0) {
            if (D_0c2a64f0 == 1) {
                Voice_ShutUp(0);
                Voice_Request(D_0c12f838, 0, 127, 0);
            }
            if (D_0c2a64f0 % 60 < 30) {
                D_0c2a586c.sx = 1.0f;
                D_0c2a586c.sy = 1.0f;
                D_0c2a586c.flag = 10;
                Put_Time_Bonus_Sprite(n);
            }
        }
        D_0c2a64f0++;
        if (D_0c2a64f0 >= 180) {
            End_Time_Bonus();
        }
    }
}

void Put_Time_Bonus_Sprite(int n)
{
    nlObjPutSetFadeColor(1.0f, 0.5f, 0.0f);
    D_0c2a586c.sx = 1.0f;
    D_0c2a586c.sy = D_0c2a586c.sx;
    D_0c2a586c.ang = 0;
    D_0c2a586c.flag = 0x200a;
    nd_SprPut(&D_0c2a586c, 413, 175.0f, 68.0f);
    nd_SprPut(&D_0c2a586c, 414, 242.0f, 74.0f);
    nd_SprPut(&D_0c2a586c, 412, 210.0f, 96.0f);
    D_0c2a586c.sy = D_0c2a586c.sx = 0.7f;
    D_0c2a586c.flag = 0x2005;
    D_0c2a586c.f2c = 1.0f;
    nd_SprPut(&D_0c2a586c, D_0c0cfa90[n], 184.0f, 44.0f);
    ResetFadeColor();
}

void Start_Time_Sparks(int no)
{
    SPARK *ev[10];
    int i, n;

    n = nlRand() % 4;
    for (i = 0; i < n; i++) {
        if (i >= 10) break;
        ev[i] = set_event(64, Exec_Time_Spark);
        Init_Time_Spark(ev[i], i);
    }
}

void Init_Time_Spark(SPARK *p, int no)
{
    VEC v;

    p->no = no;
    p->pos.x = D_0c2a637c;
    p->pos.y = D_0c2a6380;
    p->pos.z = 0.2f;
    p->ang.x = 0;
    p->ang.y = 0;
    p->ang.z = 0;
    p->f38 = 0.0f;
    p->f3c = nlRand() % 20 / 20.0f + 1.5f;
    v.x = nlRand() % 128 + 450;
    v.y = 120.0f;
    v.z = 0.2f;
    nlSubVector(&v, &p->pos);
    nlScaleUnitVector(&p->vel, &v, 20.0f);
    p->dang = nlRand() % 4 * 1024;
}

void Exec_Time_Spark(SPARK *p)
{
    Put_Time_Spark(p);
    if (p->pos.y < 120.0f) {
        Sound_Request(0x5a9, 0);
        thunk_nlCloseEvent(p);
    }
}

void Put_Time_Spark(SPARK *p)
{
    SVEC a;

    nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
    nlPushMatrix(0);
    Model_Put_Sprite3D(p->pos.x, p->pos.y, 1.2f, D_0c0e9a10, p->ang);
    a = p->ang;
    a.y += 0x8000;
    nlPopMatrix(1);
    nlAddVector(&p->pos, &p->vel);
    p->ang.y += p->dang;
    ResetFadeColor();
}

void thunk_nlCloseEvent(SPARK *p)
{
    nlCloseEvent(p);
}

void Put_ReverseDriving(void)
{
    D_0c2a586c.sx = 1.0f;
    D_0c2a586c.sy = 1.0f;
    D_0c2a586c.flag = 10;
    D_0c2a586c.ang = 0;
    D_0c2a6538 = (D_0c2a6538 + 1) % 120;
    if (D_0c2a6538 < 60) {
        if (D_0c2a6544 == 0) {
            nd_SprPut(&D_0c2a586c, 510, 320.0f, 180.0f);
        } else {
            nd_SprPut(&D_0c2a586c, 521, 320.0f, 180.0f);
        }
    }
}

void Put_PickUp_Nag(void)
{
    D_0c2a653c++;
    D_0c2a586c.sx = 1.0f;
    D_0c2a586c.sy = 1.0f;
    D_0c2a586c.flag = 10;
    D_0c2a586c.ang = 0;
    if (D_0c2a653c % 61 < 50) {
        if (D_0c2a6544 == 0) {
            nd_SprPut(&D_0c2a586c, 512, 280.0f, 240.0f);
            nd_SprPut(&D_0c2a586c, 513, 440.0f, 240.0f);
            nd_SprPut(&D_0c2a586c, 514, 480.0f, 240.0f);
        } else {
            nd_SprPut(&D_0c2a586c, 520, 320.0f, 240.0f);
        }
    }
    if (D_0c2a653c > 180) {
        D_0c2a653c = 0;
        hudHidePickUpNag();
    }
    if (D_0c2a653c == 105) {
        Drv_PickSomeoneUp();
    }
}

void Put_OverArea(void)
{
    D_0c2a586c.sx = 1.0f;
    D_0c2a586c.sy = 1.0f;
    D_0c2a586c.flag = 10;
    D_0c2a586c.ang = 0;
    D_0c2a6540 = (D_0c2a6540 + 1) % 120;
    if (D_0c2a6540 < 60) {
        if (D_0c2a6544 == 0) {
            nd_SprPut(&D_0c2a586c, 511, 320.0f, 180.0f);
        } else {
            nd_SprPut(&D_0c2a586c, 521, 320.0f, 180.0f);
        }
    }
}

void Put_Stop_and_Brake(int kind, int lang)
{
    nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
    D_0c2a586c.sx = 1.0f;
    D_0c2a586c.sy = 1.0f;
    D_0c2a586c.f2c = 1.0f;
    D_0c2a586c.flag = 0x200a;
    D_0c2a586c.ang = 0;
    if (kind == 0) {
        if (lang == 0) {
            nd_SprPut(&D_0c2a586c, 516, 320.0f, 70.0f);
        } else {
            nd_SprPut(&D_0c2a586c, 523, 320.0f, 70.0f);
        }
    } else {
        if (lang == 0) {
            nd_SprPut(&D_0c2a586c, 515, 320.0f, 70.0f);
        } else {
            nd_SprPut(&D_0c2a586c, 522, 320.0f, 70.0f);
        }
    }
    ResetFadeColor();
    D_0c2a586c.flag = 10;
}

void Put_TimeUp(void)
{
    if (D_0c2a654c < 10) {
        D_0c2a654c++;
    } else {
        D_0c2a654c = 10;
    }
    D_0c2a5fdc.sy = D_0c2a5fdc.sx = D_0c2a654c / 10.0f;
    nlObjPutSetFadeColor(1.0f, 1.0f, 0.7f);
    D_0c2a5fdc.no = 419;
    D_0c2a5fdc.x = 320.0f - D_0c2a5fdc.sx * 32.0f;
    D_0c2a5fdc.ang = 0;
    D_0c07d018(&D_0c2a5fdc);
    D_0c2a5fdc.no = 420;
    D_0c2a5fdc.x = 320.0f + D_0c2a5fdc.sx * 128.0f;
    D_0c07d018(&D_0c2a5fdc);
    ResetFadeColor();
    if (D_0c2a654c == 10 && D_0c2a6550 == 0) {
        Voice_ShutUp(0);
        Voice_Request(D_0c12f898, 0, 127, 0);
        D_0c2a6550 = 1;
    }
}

void Put_GameOver2(void)
{
    int i;
    SPR *p;
    SPR *q;
    float d;
    int j;

    nlSetBackColor(0xff000000, 0xff000000, 0xff000000);
    if (D_0c2a655c == 0) {
        Voice_ShutUp(0);
        Voice_Request(D_0c12f8b0, 0, 127, 0);
        D_0c2a655c = 1;
    }
    p = D_0c2a6014;
    for (j = 0; j < 8; j++) {
        p->ang = 0;
        D_0c07d018(p);
        p++;
    }
    if (D_0c2a6554 < 8) {
        d = 1.0f / 6.0f;
        q = D_0c2a6014;
        for (i = 0; i < 8; i++) {
            if (D_0c2a6554 == i) {
                q->x += (i - 3.5f) * 64.0f / 6.0f;
                q->sx += d;
                q->sy += d;
                q->z -= d;
                q->f2c += d;
                if (++D_0c2a6558 == 6) {
                    D_0c2a6554++;
                    D_0c2a6558 = 0;
                }
            }
            q++;
        }
    }
}

void Money_Array(int *out, int money, int n)
{
    int i, d;

    for (i = n - 1; i >= 0; i--) {
        d = nlPow(10.0f, i);
        out[i] = money / d;
        money -= out[i] * d;
    }
}

void nd_SprPut(SPR *spr, int no, float x, float y)
{
    spr->no = no;
    spr->x = x;
    spr->y = y;
    D_0c07d018(spr);
}
