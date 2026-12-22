/* @unit 0C0568A4-0C057A80 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0568A4-0C057A80: attract and title screens, high score table */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { char c[6]; } STR6;
typedef struct { VEC pos; SVEC ang; } LETTER;       /* one model of the SEGA logo */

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

typedef struct { int i0; float f4, f8, fc, f10, f14, f18, f1c, f20; char pad[176 - 36]; } LIGHT;

extern unsigned short D_0c2a6798;
extern SPR D_0c2a679c;
extern SPR D_0c2a680c;
extern int D_0c2a6844;
extern int D_0c2a6848;
extern int D_0c2a684c;
extern int D_0c2a6850;
extern LETTER D_0c2a6854[10];
extern int D_0c2a691c;
extern VEC D_0c2a6920;
extern float D_0c2a6bf0;
extern float D_0c2a6bf4;
extern float D_0c2a6bf8;
extern float D_0c2a6bec;
extern float D_0c2a6bfc;
extern float D_0c2a6c00;
extern float D_0c2a6c04;
extern char *D_0c08cbe8;
extern char D_0c0cf87c[];
extern char D_0c0cf88c[];
extern char D_0c0cf8a0[];
extern char D_0c0cf870[];
extern char D_0c0cf8b4[];
extern char D_0c0cf8d0[];
extern char D_0c0cf8e8[];
extern char D_0c0cf914[];
extern char D_0c0cf920[];
extern char D_0c0cf924[];
extern STR6 D_0c0cf926;
extern int D_0c12fac8[];
void pfSetFont(int font);
void pfColor(int c0, int c1, int c2, int c3);
void pfSize(float w, float h);
void pfLocate(float x, float y);
void pfPuts(char *s);
float pfLength(char *s);
void pfCleanString(void);
void pfAddString(char *s);
void pfAddNumber(int n, int width);
void pfPutSEGALogo(void);
void ResetFadeColor(void);
void Voice_Request(int *voice, int ch, int vol, int pan);
void nlSetBackColor(int a, int b, int c);
float D_0c075010(float x);
void nlMatrixMode(int mode);
void nlUnitMatrix(void);
void nlPerspective(int ang, float aspect, float n, float f);
void nlObjPutSetFadeColor(float r, float g, float b);
void D_0c0790d0(float a, float b, float c);
void D_0c07d018(SPR *spr);
typedef struct { int money; char c4, face; char name[10]; } RANK;   /* one line of the high score table */
typedef struct { RANK rank[60]; } COURSERANK;                      /* the table of one course */
typedef struct { int d[8]; } DIGITS;

extern SPR D_0c2a6760;
extern int D_0c2a692c[20][8];
extern int D_0c2a6bac;
extern int D_0c2a6bb0;
extern int D_0c2a6bb4;
extern int D_0c2a6bb8[5];
extern int D_0c2a6bcc;
extern int D_0c2a6bd0;
extern short D_0c2a6bd4;
extern float D_0c2a6bd8;
extern float D_0c2a6bdc;
extern int D_0c2a6be0;
extern int D_0c2a6be4;
extern int D_0c2a6be8;
extern int D_0c12fa88[13];
extern DIGITS D_0c0cf92c;
extern char D_0c0cf900[];
extern int D_0c0cf950[];
extern int D_0c0cfb30[10];
extern int D_0c0cfb58[10];
extern int D_0c0cfb80[];
extern COURSERANK D_0c28a020[2];
extern short CourseMode;

void nd_SprPut(SPR *spr, int no, float x, float y);
void Money_Array(int *digit, int money, int n);
void SEGA_LOGO_SetColor(void);
void SEGA_LOGO_SetFog(int color);

void Init_Adv_Title_LOGO(void);
void Init_Adv_Global_Parm(void);
void Init_Adv_Standard(void);
void Init_Ranking(void);
void execAdvSprite(void);
void Put_Adv_Logo_Sprite(void);
void Put_Ranking(void);
void Put_Ranking_Header(void);
void Reset_Ranking_Wave(void);
int Check_Digit_Disp(int *digit, int n);

void Init_Adv_Sprite(void)
{
    Init_Adv_Title_LOGO();
    Init_Adv_Global_Parm();
    Init_Adv_Standard();
    Init_Ranking();
}

void Init_Adv_Global_Parm(void)
{
    float w;

    D_0c2a6798 = 0;
    D_0c2a6844 = 0;
    pfSetFont(1);
    pfSize(1.0f, 1.0f);
    w = pfLength(D_0c0cf870);
    D_0c2a6bec = D_0c075010(320.0f - w * 0.5f);
    w = pfLength(D_0c0cf87c);
    D_0c2a6bf0 = D_0c075010(320.0f - w * 0.5f);
    w = pfLength(D_0c0cf88c);
    D_0c2a6bf4 = D_0c075010(320.0f - w * 0.5f);
    w = pfLength(D_0c0cf8a0);
    D_0c2a6bf8 = D_0c075010(320.0f - w * 0.5f);
    pfSize(1.0f, 1.0f);
    w = pfLength(D_0c0cf8b4);
    D_0c2a6bfc = D_0c075010(320.0f - w * 0.5f);
    pfSize(1.0f, 1.0f);
    w = pfLength(D_0c0cf8d0);
    D_0c2a6c00 = D_0c075010(320.0f - w * 0.5f);
    pfSize(1.5f, 1.5f);
    w = pfLength(D_0c0cf8e8);
    D_0c2a6c04 = D_0c075010(320.0f - w * 0.5f);
}

void Init_Adv_Title_LOGO(void)
{
    SPR *p = &D_0c2a679c;

    p->x = 0.0f;
    p->y = 0.0f;
    p->z = 500.0f;
    p->sx = 1.0f;
    p->sy = 1.0f;
    p->u0 = 0.0f;
    p->v0 = 0.0f;
    p->u1 = 1.0f;
    p->v1 = 1.0f;
    p->ang = 0;
    p->flag = 10;
    p->f2c = 1.0f;
    p->i30 = 2;
    D_0c2a6848 = 640;
    D_0c2a684c = 0;
    D_0c2a6850 = -1;
}

void Init_Adv_Standard(void)
{
    SPR *p = &D_0c2a680c;

    p->x = 0.0f;
    p->y = 0.0f;
    p->z = 0.15f;
    p->sx = 1.0f;
    p->sy = 1.0f;
    p->u0 = 0.0f;
    p->v0 = 0.0f;
    p->u1 = 1.0f;
    p->v1 = 1.0f;
    p->ang = 0;
    p->flag = 10;
    p->f2c = 1.0f;
    p->i30 = 2;
}

void Init_SEGA_LOGO(void)
{
    LETTER *p;
    int i;

    nlMatrixMode(3);
    nlUnitMatrix();
    nlPerspective(0x1d28, 1.3333333f, 0.3f, 300.0f);
    nlMatrixMode(1);
    p = D_0c2a6854;
    for (i = 0; i < 10; i++) {
        p->pos.x = 320.0f;
        p->pos.y = 240.0f;
        p->pos.z = 0.0f;
        p->ang.x = 0;
        p->ang.y = 0;
        p->ang.z = 0;
        p++;
    }
    D_0c2a691c = 0;
    D_0c2a6920.x = 0.0f;
    D_0c2a6920.z = 0.0f;
    D_0c2a6920.y = 36.0f;
    SEGA_LOGO_SetColor();
    SEGA_LOGO_SetFog(0xffffff);
    D_0c0790d0(0.0f, 0.6f, 0.8f);
}

void Init_Ranking(void)
{
    int i, j;

    D_0c2a6760.z = 0.2f;
    D_0c2a6760.sx = 1.0f;
    D_0c2a6760.sy = 1.0f;
    D_0c2a6760.u0 = 0.0f;
    D_0c2a6760.v0 = 0.0f;
    D_0c2a6760.u1 = 1.0f;
    D_0c2a6760.v1 = 1.0f;
    D_0c2a6760.ang = 0;
    D_0c2a6760.flag = 10;
    D_0c2a6760.f2c = 1.0f;
    D_0c2a6760.i30 = 2;
    for (i = 0; i < 20; i++) {
        if (i < 5) {
            D_0c2a6bb8[i] = 0;
        }
        for (j = 0; j < 9; j++) {       /* Sega's bug: a row has 8 */
            D_0c2a692c[i][j] = 0;
        }
    }
    D_0c2a6bac = 0;
    D_0c2a6bb0 = 400;
    D_0c2a6bb4 = 640;
    D_0c2a6bcc = 0;
    D_0c2a6bd0 = 0;
    D_0c2a6bd4 = 0;
    D_0c2a6bd8 = 0.5f;
    D_0c2a6bdc = 0.0f;
    D_0c2a6be0 = 0;
    D_0c2a6be4 = 0;
    D_0c2a6be8 = 0;
}

void Start_Ranking(void)
{
    D_0c2a6798 = 8;
    Init_Ranking();
}

void End_Ranking(void)
{
    D_0c2a6798 = 0;
}

void Advtise(void)
{
    if ((D_0c2a6798 & 1) == 1) {
        execAdvSprite();
    }
    if ((D_0c2a6798 & 8) == 8) {
        Put_Ranking();
    }
}

void Start_Adv_Title_LOGO(int no, int press)
{
    nlSetBackColor(0xffffc500, 0xffffc500, 0xffffc500);
    Init_Adv_Title_LOGO();
    D_0c2a684c = press;
    D_0c2a6798 |= 1;
    if (no == 0) {
        Voice_Request(D_0c12fac8, 0, 127, 0);
    } else if (no == -1) {
        D_0c2a6844 = 1;
        D_0c2a6848 = 0;
    }
    D_0c2a6850 = no;
}

void End_Adv_Title_LOGO(void)
{
    nlSetBackColor(0xff000000, 0xff000000, 0xff000000);
    D_0c2a6798 &= 0xfffe;
}

void execAdvSprite(void)
{
    int i;

    if (D_0c2a6844 == 1) {
        Put_Adv_Logo_Sprite();
    }
    if (D_0c2a6848 > 0) {
        D_0c2a6848 -= 128;
    }
    D_0c2a679c.ang = 0;
    for (i = 0; i < 4; i++) {
        nd_SprPut(&D_0c2a679c, D_0c12fa88[i], D_0c2a6848 + (i - 2) * 128 + 368, 208.0f);
    }
    nd_SprPut(&D_0c2a679c, D_0c12fa88[4], D_0c2a6848 + 592, 176.0f);
    nd_SprPut(&D_0c2a679c, D_0c12fa88[5], D_0c2a6848 + 592, 240.0f);
    for (i = 0; i < 7; i++) {
        nd_SprPut(&D_0c2a679c, D_0c12fa88[i + 6], D_0c2a6848 + (i - 4) * 64 + 336, 304.0f);
    }
    D_0c2a679c.sy = 0.25f;
    D_0c2a679c.v0 = 0.0f;
    D_0c2a679c.v1 = 0.25f;
    nd_SprPut(&D_0c2a679c, 221, D_0c2a6848 + 392, 440.0f);
    D_0c2a679c.v0 = 0.25f;
    D_0c2a679c.v1 = 0.5f;
    nd_SprPut(&D_0c2a679c, 221, D_0c2a6848 + 456, 440.0f);
    D_0c2a679c.v0 = 0.5f;
    D_0c2a679c.v1 = 0.75f;
    nd_SprPut(&D_0c2a679c, 221, D_0c2a6848 + 520, 440.0f);
    D_0c2a679c.v0 = 0.75f;
    D_0c2a679c.v1 = 1.0f;
    nd_SprPut(&D_0c2a679c, 221, D_0c2a6848 + 584, 440.0f);
    D_0c2a679c.v0 = 0.0f;
    D_0c2a679c.v1 = 1.0f;
    D_0c2a679c.sy = 1.0f;
    if (D_0c2a684c == 1) {
        if (D_0c2a6850 != -1) {
            pfSetFont(1);
            pfColor(-1, -1, -1, -1);
            pfSize(1.0f, 1.0f);
            pfLocate(380.0f, 320.0f);
            pfPuts(D_0c0cf900);
        }
    }
}

void Put_Adv_Logo_Sprite(void)
{
    D_0c2a680c.no = 98;
    D_0c2a680c.flag = 0x2005;
    D_0c2a680c.sx = 40.0f;
    D_0c2a680c.sy = 30.0f;
    D_0c2a680c.z = 490.0f;
    D_0c2a680c.f2c = 0.5f;
    nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
    D_0c07d018(&D_0c2a680c);
}

void Put_Adv_FreePlay(void)
{
    pfSetFont(1);
    pfColor(-1, -1, -1, -1);
    pfSize(1.0f, 1.0f);
    pfLocate(D_0c2a6bec, 424.0f);
    pfPuts(D_0c0cf870);
}

void Put_Adv_InsertCoin(void)
{
    pfSetFont(1);
    pfColor(-1, -1, -1, -1);
    pfSize(1.0f, 1.0f);
    pfLocate(D_0c2a6bf0, 376.0f);
    pfPuts(D_0c0cf87c);
}

void Put_Adv_InsertMoreCoin(void)
{
    pfSetFont(1);
    pfColor(-1, -1, -1, -1);
    pfSize(1.0f, 1.0f);
    pfLocate(D_0c2a6bf4, 376.0f);
    pfPuts(D_0c0cf88c);
}

void Put_Press_Start(void)
{
    pfSetFont(1);
    pfColor(-1, -1, -1, -1);
    pfSize(1.0f, 1.0f);
    pfLocate(D_0c2a6bf8, 378.0f);
    pfPuts(D_0c0cf8a0);
}

void Put_Adv_Credits(int credit, int num, int den)
{
    float w;

    if (credit > 99) credit = 99;
    if (num > 9) num = 9;
    if (den > 9) den = 9;
    pfCleanString();
    pfSetFont(1);
    pfColor(-1, -1, -1, -1);
    pfSize(1.0f, 1.0f);
    pfAddString(D_0c0cf914);
    if (credit != 0 || num == 0) {
        pfAddNumber(credit, 0);
    }
    if (num != 0) {
        pfAddString(D_0c0cf920);
        pfAddNumber(num, 0);
        pfAddString(D_0c0cf924);
        pfAddNumber(den, 0);
    }
    w = pfLength(D_0c08cbe8) * 0.5f;
    pfLocate(D_0c075010(320.0f - w), 422.0f);
    pfPuts(D_0c08cbe8);
}

void Put_Adv_Rating(void)
{
    STR6 s;

    s = D_0c0cf926;
    pfSetFont(1);
    pfColor(0xff00ff00, 0xff00ff00, 0xff00ff00, 0xff00ff00);
    pfSize(1.0f, 1.0f);
    pfLocate(D_0c2a6bfc, 70.0f);
    pfPuts(D_0c0cf8b4);
    pfSize(1.0f, 1.0f);
    pfLocate(D_0c2a6c00, 200.0f);
    pfPuts(D_0c0cf8d0);
    pfSize(1.5f, 1.5f);
    pfLocate(D_0c2a6c04, 250.0f);
    pfPuts(D_0c0cf8e8);
    pfColor(-1, -1, -1, -1);
    pfSize(1.0f, 1.0f);
    pfLocate(239.0f, 386.0f);
    pfPutSEGALogo();
    nlObjPutSetFadeColor(0.0f, 0.0f, 1.0f);
    ResetFadeColor();
}

void Put_Ranking(void)
{
    int dig[8];
    int i, j, n, tens, ones, off;
    char c;

    *(DIGITS *)dig = D_0c0cf92c;
    if (D_0c2a6bcc == 2) {
        D_0c2a6bb8[0] -= 64;
        D_0c2a6bb8[1] += 64;
        D_0c2a6bb8[2] -= 64;
        D_0c2a6bb8[3] += 64;
        D_0c2a6bb8[4] -= 64;
        if (D_0c2a6bb8[0] == -640) {
            D_0c2a6bcc = 3;
        }
    }
    if (D_0c2a6bcc == 3) {
        if (++D_0c2a6be4 >= 60) {
            D_0c2a6bb8[0] = 0;
            D_0c2a6bb8[1] = 0;
            D_0c2a6bb8[2] = 0;
            D_0c2a6bb8[3] = 0;
            D_0c2a6bb8[4] = 0;
            D_0c2a6bcc = 1;
            D_0c2a6be4 = 0;
            D_0c2a6bac = 10;
            D_0c2a6be8++;
        }
    }
    if (D_0c2a6bcc == 4) {
        if (++D_0c2a6be4 >= 60) {
            End_Ranking();
        }
    }
    Put_Ranking_Header();
    Reset_Ranking_Wave();
    if (D_0c2a6bcc >= 1) {
        for (i = 0; i < 5; i++) {
            if (D_0c2a6bac - 10 >= i * 10) {
                if (D_0c2a6bac - 10 < 60 && (D_0c2a6bac - 10) % 10 == 0) {
                    D_0c2a6bd0 = 1;
                    D_0c2a6bd4 = 0;
                    D_0c2a6bd8 = 0.5f;
                    D_0c2a6bdc = 0.0f;
                    D_0c2a6be0++;
                }
                D_0c2a6760.no = 75;
                if (D_0c2a6bac - 10 < 60 && (D_0c2a6bac - 10) / 10 == i) {
                    D_0c2a6760.sx = D_0c2a6bb8[i] + D_0c2a6bdc + 0.5f;
                    D_0c2a6760.sy = D_0c2a6bdc + 0.5f;
                } else {
                    D_0c2a6760.sx = 0.5f;
                    D_0c2a6760.sy = 0.5f;
                }
                D_0c2a6760.x = D_0c2a6bb8[i] + 78;
                D_0c2a6760.y = i * 60 + 96;
                D_0c2a6760.z = 0.25f;
                D_0c2a6760.flag = 10;
                D_0c2a6760.ang = 0;
                D_0c07d018(&D_0c2a6760);
                n = D_0c2a6be8 * 5 + i + 1;
                tens = n / 10;
                ones = n % 10;
                nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
                D_0c2a6760.z = 0.125f;
                if (tens != 0) {
                    D_0c2a6760.no = D_0c0cfb30[tens];
                    D_0c2a6760.x = D_0c2a6bb8[i] + 54;
                    D_0c07d018(&D_0c2a6760);
                }
                D_0c2a6760.no = D_0c0cfb30[ones];
                D_0c2a6760.x = D_0c2a6bb8[i] + 86;
                D_0c07d018(&D_0c2a6760);
                D_0c2a6760.no = 79;
                D_0c2a6760.x = D_0c2a6bb8[i] + 114;
                D_0c2a6760.y = i * 60 + 100;
                if (tens == 0) {
                    if (ones == 1) {
                        D_0c2a6760.no = 78;
                    } else if (ones == 2) {
                        D_0c2a6760.no = 76;
                    } else if (ones == 3) {
                        D_0c2a6760.no = 77;
                    }
                }
                D_0c07d018(&D_0c2a6760);
                ResetFadeColor();
                if (D_0c2a6bac >= 70 && (D_0c2a6bac - 70) / 10 >= i) {
                    D_0c2a6760.flag = 10;
                    D_0c2a6760.sx = 1.0f;
                    D_0c2a6760.sy = 1.0f;
                    for (j = 0; j < 3; j++) {
                        c = D_0c28a020[CourseMode].rank[D_0c2a6be8 * 5 + i].name[j] - 32;
                        if (D_0c0cf950[c] == 99999999) continue;
                        D_0c2a6760.x = j * 34 + D_0c2a6bb8[i] + 164;
                        D_0c2a6760.y = i * 60 + 96;
                        nd_SprPut(&D_0c2a6760, D_0c0cf950[c], D_0c2a6760.x, i * 60 + 96);
                    }
                    Money_Array(&dig[0], D_0c28a020[CourseMode].rank[D_0c2a6be8 * 5 + i].money, 8);
                    nd_SprPut(&D_0c2a6760, 91, D_0c2a6bb8[i] + 274, i * 60 + 96);
                    for (j = 0; j < 8; j++) {
                        off = 0;
                        if (j < 5) off = 8;
                        if (j < 2) off += 8;
                        if (Check_Digit_Disp(&dig[0], j) == 1) {
                            D_0c2a6760.x = (8 - j) * 26 + D_0c2a6bb8[i] + off + 278;
                            D_0c2a6760.y = i * 60 + 96;
                            nd_SprPut(&D_0c2a6760, D_0c0cfb58[dig[j]], D_0c2a6760.x, i * 60 + 96);
                        }
                    }
                    if (dig[5] != 0 || dig[6] != 0 || dig[7] != 0) {
                        nd_SprPut(&D_0c2a6760, 90, D_0c2a6bb8[i] + 374, i * 60 + 114);
                    }
                    nd_SprPut(&D_0c2a6760, 92, D_0c2a6bb8[i] + 460, i * 60 + 114);
                    D_0c2a6760.flag = 10;
                    D_0c2a6760.no = D_0c0cfb80[D_0c28a020[CourseMode].rank[D_0c2a6be8 * 5 + i].face];
                    D_0c2a6760.x = D_0c2a6bb8[i] + 588;
                    D_0c2a6760.y = i * 60 + 96;
                    D_0c2a6760.sx = 1.0f;
                    D_0c2a6760.sy = 1.0f;
                    D_0c07d018(&D_0c2a6760);
                    D_0c2a6760.flag = 10;
                }
            }
        }
        if (D_0c2a6bcc == 1 && D_0c2a6bac >= 290) {
            if (D_0c2a6be8 == 3) {
                D_0c2a6bcc = 4;
            } else {
                D_0c2a6bcc = 2;
            }
        }
    }
    D_0c2a6bac++;
}

void Put_Ranking_Header(void)
{
    if (D_0c2a6bb4 > 0) {
        D_0c2a6bb4 -= 64;
    }
    if (D_0c2a6bcc == 0 && D_0c2a6bb4 == 0) {
        D_0c2a6bcc = 1;
    }
    D_0c2a6760.no = 212;
    D_0c2a6760.x = D_0c2a6bb4 + 8;
    D_0c2a6760.y = 50.0f;
    D_0c2a6760.z = 0.1f;
    D_0c2a6760.sx = 1.4f;
    D_0c2a6760.sy = 1.0f;
    D_0c2a6760.ang = 0;
    D_0c2a6760.flag = 10;
    D_0c07d018(&D_0c2a6760);
    D_0c2a6760.no = 217;
    D_0c2a6760.sx = 1.0f;
    D_0c2a6760.x = D_0c2a6bb4 + 83;
    D_0c07d018(&D_0c2a6760);
    D_0c2a6760.no = 216;
    D_0c2a6760.x = D_0c2a6bb4 + 211;
    D_0c07d018(&D_0c2a6760);
    D_0c2a6760.no = 218;
    D_0c2a6760.x = D_0c2a6bb4 + 326;
    D_0c07d018(&D_0c2a6760);
    D_0c2a6760.no = 212;
    D_0c2a6760.x = D_0c2a6bb4 + 458;
    D_0c2a6760.sx = 8.5f;
    D_0c07d018(&D_0c2a6760);
    D_0c2a6760.sx = 1.0f;
    D_0c2a6760.no = 213;
    D_0c2a6760.x = D_0c2a6bb4 + 588;
    D_0c07d018(&D_0c2a6760);
}

void Reset_Ranking_Wave(void)
{
    if (D_0c2a6bd0 == 1) {
        D_0c2a6bdc = 0.0f;
    }
}

int Check_Digit_Disp(int *digit, int n)
{
    switch (n) {
    case 0:
    case 1:
    case 2:
        return 1;
    case 3:
        if (digit[3] != 0) return 1;
    case 4:
        if (digit[4] != 0) return 1;
    case 5:
        if (digit[5] != 0) return 1;
    case 6:
        if (digit[6] != 0) return 1;
    case 7:
        if (digit[7] != 0) return 1;
        return 0;
    }
}
