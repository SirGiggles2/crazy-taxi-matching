/* @unit 0C05C3EC-0C05DA94 -macsave=1 -extra=a=400 -round=zero +r01 +asmfunc=Put_Remain_Icon,CheckNumRideon,Exec_Check_Point */
/* Crazy Taxi 1 US 0C05C3EC-0C05DA94: Crazy Box: the games with places or passengers left to reach, the couple at the pole,
 * the arrow to the next place, the row of icons, the check points, the lights of the mini games
 * First draft from consolesplayingconsoles/crazy-taxi-decomp, src/gen_agd.c, gen_xi.c, gen_pl.c, gen_afp.c, game_c.c,
 * game_d.c, gen_ags.c, gen_afk.c, gen_kn.c and game_p.c (European release).
 * The functions in +asmfunc keep their original instructions. Put_Remain_Icon loads the 535 anew for each icon where the game keeps it
 * in a register, Exec_Check_Point differs in many places, one of them a 60 it keeps in a register where the game does not; the CheckNumRideon has no C here. */

typedef struct { float x, y, z; } VEC;
typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct {
    int i0[21];
    int go;                         /* 54 */
    int i58[8];
    VEC pos;                        /* 78 */
    int i84[54];
    float speed;                    /* 15c */
    int i160[14];
    short turn;                     /* 198 */
} CAR;

extern int D_0c1ebf30;
extern int D_0c2a6de4;             /* passengers left */
extern int D_0c2a6df4;             /* the one to go to now */
extern int D_0c2a6df8;             /* number of icons */
extern int D_0c2a6e14;             /* the game is over */
extern int D_0c1ec4b4;             /* time left */
extern int D_0c177250, MiniGame_No, D_0c2a6f24, D_0c2a6e60, D_0c2a6f2c, D_0c2a6f30, D_0c2a6e20;
extern int D_0c2a6e68;
extern float D_0c2a6f1c;
extern int D_0c2a5244, D_0c2a6dec;
extern int D_0c2a7040;             /* frame of the kiss */
extern unsigned short D_0c2a6e24, D_0c2a6f5c, D_0c2a7044;
extern int D_0c2a6df0;             /* the clock */
extern int D_0c1306b8[], D_0c1306e4, D_0c1306e8, D_0c1306ec, D_0c1306f0, D_0c1306f4;
extern int D_0c2a6f54, D_0c2a6f58, D_0c2a7048, D_0c2a704c, D_0c2a7050, D_0c2a7054, D_0c2a7058;
extern int D_0c2a705c, D_0c2a7060; /* record window: x, place in the list */
extern int D_0c2a6e3c;             /* the record window swings */
extern unsigned short D_0c2a6e38;  /* angle, size and value of the swing */
extern float D_0c2a6e40, D_0c2a6e44;
extern float D_0c1775c4;           /* height of the camera */
extern char D_0c0d035c[];
extern int D_0c12fe88[];
extern VEC D_0c12fd38[7], D_0c12fd8c[8], D_0c12fdec, D_0c130678, D_0c130684, D_0c130690;
extern CAR D_0c176e4c[];
extern SPR D_0c2a6da8;
extern char mot_0c9c6c40[], mot_0cadbca8[], mot_0c9ef530[];
extern SPR D_0c2a6f64[3];
extern int D_0c2a700c[3];
extern int D_0c2a6e48, D_0c2a7064, D_0c29eecc, *D_0c2a6de8, D_0c1ec050;
extern char D_0c0d036c[], D_0c0d0378[], D_0c0d0384[], D_0c0d038c[], D_0c0d0394[];
extern char D_0c288200[4][1928];
void Wobble_Record_Window(void);
int CheckRanking(int *score);
void SetTotalRecords(void);
int SeachRankTotal(int a, int b, int c);
void nlSpritePut(SPR *s);
void pfTextPut(int x, int y, char *s);
void pfCrazyBoxRecordComboPut(int x, int y, int n, int a);
void pfCrazyBoxRecordDistPut(int x, int y, float dist, int unit);
void PutStringFixPfont(int color, float x, float y, void *text, float size, float w);
void PutRecords(int color, float x, float y, int course, int kind, int cur, int num, int n);
int Put_Window_SpriteXtoY(int x, int y, float z, float sx, float sy, float alpha, int tx, int ty, int no);
void Start_CrazyBox_Voice(int no);
void Start_JumpDistance(void *a);
void Start_Excellent(void);
void Start_Fault(int no);
int CheckKyakuArea(VEC *pos, int no);
void pfSetFont(int no);
void pfSize(float x, float y);
void pfColor(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
void pfTextCenterPut(int x, int y, char *s);
void pfCrazyBoxRecordTimePut(int x, int y, int time);
void LightEffect(int on, float y);
void ResetSpark(void);
void Const_Proposal(void);
void Put_Max_Combo(void);
void Sound_Request(int no, int a);
void InitArrow(VEC *pos);
void ExecArrow(float len, int a);
float nlLength(VEC *a, VEC *b);
int Current_to_Target_angleY(VEC from, VEC to);
float nlFastSin(int a);
void nlPushMatrix(int a);
void nlPopMatrix(int n);
void nlTranslateV(VEC *v);
void nlTranslate(float x, float y, float z);
void nlRotateAY(int a);
void FcvPlay(void *mot, int bones, float frame);
void humanDraw(void *mot, int bones, int a, int b);
void nd_SprPut(SPR *s, int tex, float x, float y);
void nlObjPutSetFadeColor(float r, float g, float b);
void ResetFadeColor(void);
void Init_Remain_Arrow(void);
void Exec_Remain_Arrow(void);
void Put_PoleMarriage(void);
void Count_Remain_Drop(void);
void Put_Remain_Icon(void);

void Exec_DCmini_Game8(void)
{
    if (D_0c2a6e14 == 0) {
        if (D_0c177250 >= 5) {
            Start_Excellent();
            D_0c2a6e14 = 1;
            D_0c176e4c[0].go = 0;
        }
        if (D_0c1ec4b4 == 0) {
            Start_Fault(1);
            D_0c2a6e14 = 1;
            D_0c176e4c[0].go = 0;
        }
    }
    Count_Remain_Drop();
    Put_Remain_Icon();
    Const_Proposal();
}

void Put_JumpDistance_Once(void)
{
    if (D_0c2a6e68 == 0) {
        Start_JumpDistance(&D_0c2a6f1c);
        D_0c2a6e68++;
    }
}

void Exec_DCmini_Game9(int num)
{
    if (MiniGame_No == 14 && D_0c2a6f24 < 7 && D_0c1ec4b4 != 0
        && (D_0c176e4c[0].pos.y >= -10.0f || D_0c176e4c[0].pos.z < 4000.0f)) {
        D_0c2a6e14 = 0;
    }
    if (D_0c2a6e14 == 0) {
        if (D_0c177250 >= num) {
            Start_Excellent();
            D_0c2a6e14 = 1;
            D_0c176e4c[0].go = 0;
        } else if (D_0c1ec4b4 == 0) {
            Start_Fault(0);
            D_0c2a6e14 = 1;
            D_0c176e4c[0].go = 0;
        } else if (MiniGame_No == 14 && D_0c176e4c[0].pos.y < -10.0f && D_0c176e4c[0].pos.z >= 4000.0f) {
            Start_Fault(3);
            D_0c2a6e14 = 1;
        }
    }
    if (MiniGame_No == 14 && D_0c1ec4b4 <= 0) D_0c176e4c[0].go = 0;
    if (MiniGame_No != 9) Exec_Remain_Arrow();
    else Count_Remain_Drop();
    Put_Remain_Icon();
    if (MiniGame_No == 10) Put_PoleMarriage();
}

void Put_PoleMarriage(void)
{
    D_0c2a7044 = Current_to_Target_angleY(D_0c176e4c[0].pos, D_0c130678) + 0x8000;
    nlPushMatrix(0);
    nlTranslateV(&D_0c130678);
    nlTranslate(0.0f, 0.0f, -10.0f);
    if ((D_0c2a6e24 & 0x100) == 0x100) nlRotateAY(D_0c2a6f5c);
    else nlRotateAY(D_0c2a7044);
    if ((D_0c2a6e24 & 0x100) == 0x100) FcvPlay(mot_0c9c6c40, 22, D_0c2a7040);
    else humanDraw(mot_0cadbca8, 22, 0, 0);
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&D_0c130690);
    nlRotateAY(D_0c2a7044);
    FcvPlay(mot_0c9ef530, 36, 0.0f);
    nlPopMatrix(1);
}

void Start_PoleMarriageKiss(void)
{
    D_0c2a6e24 |= 0x100;
    D_0c2a7040 = 0;
}

void Put_PoleMarriageKiss(void)
{
    nlPushMatrix(0);
    nlTranslateV(&D_0c130684);
    nlTranslate(-3.0f, 0.0f, 26.0f);
    nlRotateAY(D_0c2a6f5c + 0x8000);
    FcvPlay(mot_0c9c6c40, 33, D_0c2a7040);
    nlPopMatrix(1);
    if (D_0c2a7040 < 64) D_0c2a7040++;
}

void Exec_DCmini_Game7(void)
{
    if (D_0c2a6e14 == 0) {
        if (D_0c1ec4b4 == 0) {
            Start_Fault(1);
            D_0c2a6e14 = 1;
            D_0c176e4c[0].go = 0;
        } else if (D_0c176e4c[0].pos.y > 0.0f) {
            if ((MiniGame_No == 11 && D_0c177250 >= 7) || (MiniGame_No != 11 && D_0c177250 >= 1)) {
                if ((MiniGame_No == 11 && _builtin_fabsf(D_0c176e4c[0].speed) < 0.15f
                     && _builtin_fabsf((float)D_0c176e4c[0].turn) < 16.0f && D_0c2a6df4 == 6) || MiniGame_No != 11) {
                    Start_Excellent();
                    D_0c2a6e14 = 1;
                    D_0c176e4c[0].go = 0;
                }
            }
        } else {
            Start_Fault(2);
            D_0c2a6e14 = 1;
            Sound_Request(0x10fa9, 0);
        }
    }
    if (MiniGame_No == 11) {
        Put_Remain_Icon();
        Exec_Remain_Arrow();
    }
}

void Count_Remain_Drop(void)
{
    if (D_0c177250 == D_0c2a6df4) return;
    if (D_0c2a6de4 == 0) return;
    D_0c2a6de4--;
    D_0c2a6e60 = 0;
    D_0c2a6df4++;
    if (D_0c2a6de4 != 0) Start_CrazyBox_Voice(D_0c12fe88[D_0c2a6de4]);
}

void Start_Party_Remain_Voice(void)
{
    int n = D_0c2a6de4;

    if (n != 0 || (n == 0 && MiniGame_No == 14)) Start_CrazyBox_Voice(D_0c12fe88[n]);
}

void Exec_Remain_Arrow(void)
{
    float len;

    if ((D_0c177250 != D_0c2a6df4 && MiniGame_No != 14) || (D_0c2a6f24 != 7 - D_0c2a6de4 && MiniGame_No == 14)) {
        if (D_0c2a6de4 == 0) return;
        D_0c2a6de4--;
        D_0c2a6e60 = 0;
        if (MiniGame_No != 14) {
            D_0c2a6df4++;
            Init_Remain_Arrow();
        } else {
            D_0c2a6f2c = 1;
            D_0c2a6f30 = 0;
        }
        if (MiniGame_No != 14 && D_0c2a6de4 != 0) Start_CrazyBox_Voice(D_0c12fe88[D_0c2a6de4]);
    }
    if (MiniGame_No == 10) len = nlLength(&D_0c176e4c[0].pos, &D_0c12fd8c[D_0c2a6df4]);
    else if (MiniGame_No == 14) len = nlLength(&D_0c176e4c[0].pos, &D_0c12fdec);
    else len = nlLength(&D_0c176e4c[0].pos, &D_0c12fd38[D_0c2a6df4]);
    if (MiniGame_No != 14 || (MiniGame_No == 14 && len < 5000.0f && D_0c2a6f24 >= 7)) {
        nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
        ExecArrow(len, 1);
        ResetFadeColor();
    }
}

void Init_Remain_Arrow(void)
{
    if (MiniGame_No == 10) InitArrow(&D_0c12fd8c[D_0c2a6df4]);
    else InitArrow(&D_0c12fd38[D_0c2a6df4]);
}

void Start_Remain_Icon_Flash(void)
{
    D_0c2a6e20 = D_0c2a6de4;
    D_0c2a6f30 = 0;
}

void Put_Remain_Icon(void)
{
    int i, y;

    D_0c2a6e60++;
    for (i = 1; i <= D_0c2a6df8; i++) {
        if ((MiniGame_No != 14 && ((D_0c2a6f30 % 60 < 30 && D_0c2a6e20 == i) || D_0c2a6de4 < i))
            || (MiniGame_No == 14
                && ((D_0c2a6f30 % 60 < 30 && D_0c2a6f24 >= 1 && 8 - D_0c2a6f24 == i && D_0c2a6f2c == 1)
                    || (8 - D_0c2a6f24 < i && D_0c2a6f2c == 1) || (7 - D_0c2a6f24 < i && D_0c2a6f2c == 0)))) {
            nlObjPutSetFadeColor(0.3f, 0.3f, 0.3f);
        } else {
            nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
        }
        if (i >= 5) y = 36;
        else y = 0;
        D_0c2a6da8.w = 1.0f;
        D_0c2a6da8.h = 1.0f;
        nd_SprPut(&D_0c2a6da8, 535, (i - 1) * 36 - y * 4 + 466, y + 78);
    }
    ResetFadeColor();
    if (D_0c2a6f30 == 179) D_0c2a6f2c = 0;
    if (D_0c2a6f30 < 180) D_0c2a6f30++;
    nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
    nd_SprPut(&D_0c2a6da8, 544, 490.0f, 45.0f);
    nd_SprPut(&D_0c2a6da8, 545, 586.0f, 45.0f);
    ResetFadeColor();
}

int Get_Remain_Target(void)
{
    return D_0c2a6df4;
}

void Exec_DCmini_Game12(void)
{
    float one = 1.0f, zero = 0.0f, y = 55.0f;

    nlObjPutSetFadeColor(zero, 1.0f, 1.0f);
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
    nd_SprPut(&D_0c2a6da8, 83, 483.0f, 55.0f);
    nd_SprPut(&D_0c2a6da8, 80, 509.0f, 55.0f);
    nlObjPutSetFadeColor(zero, 0.3f, 1.0f);
    nd_SprPut(&D_0c2a6da8, 536, 458.0f, 67.0f);
    nd_SprPut(&D_0c2a6da8, 533, 559.0f, 60.0f);
    nd_SprPut(&D_0c2a6da8, 534, 595.0f, 60.0f);
    ResetFadeColor();
    Put_Max_Combo();
    if (D_0c1ec4b4 == 0 && D_0c2a6e14 == 0) {
        if (D_0c2a5244 >= 30) {
            D_0c2a6dec = D_0c2a5244;
            Start_Excellent();
        } else {
            Start_Fault(0);
        }
        D_0c2a6e14 = 1;
        D_0c176e4c[0].go = 0;
    }
}

int GetNumRideon(void)
{
    D_0c2a6e60 = -120;
    return ++D_0c2a6f24;
}

void CheckNumRideon(void)
{
}

void Exec_Check_Point(void)
{
    if (D_0c1ec4b4 == 0 && D_0c2a6e14 == 0) {
        Start_Fault(0);
        D_0c2a6e14 = 1;
        D_0c176e4c[0].go = 0;
    } else if (CheckKyakuArea(&D_0c176e4c[0].pos, D_0c2a6df4)) {
        if (D_0c2a6df4 == 7) D_0c2a6f58 = 1;
        else D_0c2a6f58 = 0;
        if (D_0c2a6df4 < 7 || (D_0c2a6df4 == 7 && _builtin_fabsf(D_0c176e4c[0].speed) < 0.15f
            && _builtin_fabsf((float)D_0c176e4c[0].turn) < 16.0f && D_0c2a6f54 == 0)) {
            D_0c2a7054 = D_0c2a6df0;
            D_0c2a7048 = D_0c2a6df0 / 3600;
            D_0c2a704c = D_0c2a6df0 % 3600 / 60;
            D_0c2a7050 = D_0c2a6df0 % 60;
            if (D_0c2a6df4 == 7) {
                Start_Excellent();
                D_0c2a6f54 = 1;
                Start_CrazyBox_Voice(61);
            } else {
                D_0c1306e8 = 0;
                Start_CrazyBox_Voice(53);
            }
        }
        if (D_0c2a6df4 < 7) D_0c2a6df4++;
        D_0c1306e4 = 0;
    }
    if (D_0c1306e8 <= 59) D_0c1306e8++;
    if (D_0c1306e8 == 59) {
        if (D_0c2a7058 == 0) {
            Start_CrazyBox_Voice(D_0c1306ec + 54);
            D_0c1306ec = (D_0c1306ec + 1) % 2;
        } else if (D_0c2a7058 == 1) {
            Start_CrazyBox_Voice(D_0c1306f0 + 58);
            D_0c1306f0 = (D_0c1306f0 + 1) % 2;
        } else {
            Start_CrazyBox_Voice(D_0c1306f4 + 56);
            D_0c1306f4 = (D_0c1306f4 + 1) % 2;
        }
    }
    if (D_0c1306e4 < 240) {
        if (D_0c1306e4 == 0) {
            if (D_0c1306b8[D_0c2a6df4] > D_0c2a6df0) D_0c2a7058 = 0;
            else if (D_0c1306b8[D_0c2a6df4] + 300 < D_0c2a6df0) D_0c2a7058 = 1;
            else D_0c2a7058 = 2;
        }
        D_0c1306e4++;
        if (D_0c2a6df4 >= 1 && D_0c2a6df4 <= 7 && D_0c2a6f58 == 0 && D_0c1306e4 % 60 < 50) {
            pfSetFont(2);
            pfSize(1.0f, 1.0f);
            if (D_0c2a7058 == 0) pfColor(0xff00ff00, 0xffccffcc, 0xff00ff00, 0xffccffcc);
            else if (D_0c2a7058 == 1) pfColor(0xffff0000, 0xffffcccc, 0xffff0000, 0xffffcccc);
            else pfColor(0xffffff00, 0xffffffff, 0xffffff00, 0xffffffff);
            pfTextCenterPut(320, 350, D_0c0d035c);
            pfCrazyBoxRecordTimePut(320, 400, D_0c2a7054);
        }
    }
}

void execMiniLight(void)
{
    int on = 0;
    float y = D_0c1775c4;

    switch (MiniGame_No) {
    case 1:
        if (y < -9.8f) on = 1;
        else on = 0;
        break;
    case 5:
    case 6:
    case 7:
    case 11:
    case 17:
        if (y < 0.0f) on = 1;
        else on = 0;
        break;
    }
    LightEffect(on, y);
    if (on) ResetSpark();
}

void Start_Record_Window(void)
{
    D_0c2a6e24 |= 0x40;
    D_0c2a705c = 640;
    D_0c2a7060 = 100;
}

void End_Record_Window(void)
{
    D_0c2a6e24 &= ~0x40;
}

void Put_Record_Window(void)
{
    int i, d;

    if (D_0c2a6e48 == 0) {
        D_0c2a7064 = CheckRanking(D_0c2a6de8);
        SetTotalRecords();
        D_0c2a7060 = SeachRankTotal(D_0c29eecc, MiniGame_No + D_0c1ebf30, D_0c2a7064);
        if (MiniGame_No != 15) {
            if (D_0c2a7060 == 0) Start_CrazyBox_Voice(5);
            else Start_CrazyBox_Voice(3);
        }
    }
    if (D_0c2a6e48 == 105 && MiniGame_No != 15) {
        if (D_0c2a7060 == 0) Start_CrazyBox_Voice(7);
        else Start_CrazyBox_Voice(8);
    }
    if (D_0c2a7060 == 0) D_0c2a6da8.tex = 116;
    else D_0c2a6da8.tex = 114;
    Wobble_Record_Window();
    D_0c2a6da8.x = 320.0f;
    D_0c2a6da8.y = 88.0f;
    D_0c2a6da8.h = D_0c2a6da8.w = D_0c2a6e44 + 1.0f;
    nlSpritePut(&D_0c2a6da8);
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
    if (D_0c2a6e48 >= 87) {
        Put_Window_SpriteXtoY(320, 371, 0.5f, 20.0f, 6.0f, 0.4f, 10, 5, 1);
        if (D_0c2a705c > 0) D_0c2a705c -= 32;
        pfSetFont(2);
        pfSize(1.0f, 1.0f);
        pfColor(0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);
        if (MiniGame_No == 12 || MiniGame_No == 4) pfCrazyBoxRecordComboPut(D_0c2a705c + 320, 232, D_0c2a5244, 1);
        else if (MiniGame_No == 0) pfCrazyBoxRecordDistPut(D_0c2a705c + 320, 232, D_0c2a6f1c, 1);
        else pfCrazyBoxRecordTimePut(D_0c2a705c + 320, 232, D_0c2a6df0);
        pfSetFont(0);
        pfColor(0xffffff00, 0xffffff00, 0xffffff00, 0xffffff00);
        pfTextCenterPut(320 - D_0c2a705c, 144, D_0c0d036c);
        pfColor(0xffff0000, 0xffff0000, 0xffff0000, 0xffff0000);
        pfTextCenterPut(320 - D_0c2a705c, 214, D_0c0d0378);
        pfColor(0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);
        pfTextPut(172 - D_0c2a705c, 324, D_0c0d0384);
        pfTextCenterPut(320 - D_0c2a705c, 324, D_0c0d038c);
        pfTextPut(420 - D_0c2a705c, 324, D_0c0d0394);
        PutStringFixPfont(38, 320.0f, 164.0f, D_0c288200[D_0c29eecc], 32.0f, 1.0f);
        for (i = 0; i < 3; i++) {
            if (i == 1) d = D_0c2a705c;
            else d = -D_0c2a705c;
            if (i == SeachRankTotal(D_0c29eecc, MiniGame_No + D_0c1ebf30, D_0c2a7064)) {
                if (D_0c1ec050 & 8) PutRecords(71, (float)(d + 190), (float)(i * 24 + 350), -1, D_0c1ebf30 * 4 + MiniGame_No, i, i, 1);
                else PutRecords(39, (float)(d + 190), (float)(i * 24 + 350), -1, D_0c1ebf30 * 4 + MiniGame_No, i, i, 1);
            } else PutRecords(39, (float)(d + 190), (float)(i * 24 + 350), -1, D_0c1ebf30 * 4 + MiniGame_No, i, i, 1);
        }
    }
    D_0c2a6e48++;
}

void Wobble_Record_Window(void)
{
    float v;

    if (D_0c2a6e3c == 1) {
        D_0c2a6e38 += 0x4000;
        D_0c2a6e40 *= 0.9f;
        v = D_0c2a6e40;
        if (v < 0.1f) D_0c2a6e44 = 0.0f;
        else D_0c2a6e44 = v * -nlFastSin(D_0c2a6e38);
    }
}

int Put_Window_SpriteXandY(int x, int y, int time, int no, float z, float sx, float sy, float alpha)
{
    float w, h;

    if (no <= 0 || no > 3) return -1;
    if (D_0c2a700c[no - 1] < time) {
        D_0c2a700c[no - 1]++;
        w = D_0c2a700c[no - 1] * (sx / time);
        h = D_0c2a700c[no - 1] * (sy / time);
    } else {
        w = sx;
        h = sy;
    }
    D_0c2a6f64[(unsigned char)(no - 1)].z = z;
    D_0c2a6f64[(unsigned char)(no - 1)].alpha = alpha;
    D_0c2a6f64[(unsigned char)(no - 1)].w = 1.0f;
    D_0c2a6f64[(unsigned char)(no - 1)].h = 1.0f;
    if (w > 0.0f || h > 0.0f) {
        D_0c2a6f64[(unsigned char)(no - 1)].w = w * 2.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].h = h * 2.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u0 = 0.9f;
        D_0c2a6f64[(unsigned char)(no - 1)].u1 = 0.9f;
        D_0c2a6f64[(unsigned char)(no - 1)].v0 = 0.9f;
        D_0c2a6f64[(unsigned char)(no - 1)].v1 = 0.9f;
        nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x, y);
        w += 0.5f;
        h += 0.5f;
        D_0c2a6f64[(unsigned char)(no - 1)].w = w * 2.0f - 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].h = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u0 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u1 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v0 = 0.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v1 = 1.0f;
        nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x, y - h * 8.0f);
        D_0c2a6f64[(unsigned char)(no - 1)].v0 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v1 = 0.0f;
        nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x, y + h * 8.0f);
        D_0c2a6f64[(unsigned char)(no - 1)].w = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].h = h * 2.0f - 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u0 = 0.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u1 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v0 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v1 = 1.0f;
        nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x - w * 8.0f, y);
        D_0c2a6f64[(unsigned char)(no - 1)].u0 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u1 = 0.0f;
        nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x + w * 8.0f, y);
        D_0c2a6f64[(unsigned char)(no - 1)].u0 = 0.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u1 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v0 = 0.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v1 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].w = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].h = 1.0f;
    } else {
        w += 0.5f;
        h += 0.5f;
    }
    nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x - w * 8.0f, y - h * 8.0f);
    D_0c2a6f64[(unsigned char)(no - 1)].turn = 0xc000;
    nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x + w * 8.0f, y - h * 8.0f);
    D_0c2a6f64[(unsigned char)(no - 1)].turn = 0x4000;
    nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x - w * 8.0f, y + h * 8.0f);
    D_0c2a6f64[(unsigned char)(no - 1)].turn = 0x8000;
    nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x + w * 8.0f, y + h * 8.0f);
    D_0c2a6f64[(unsigned char)(no - 1)].turn = 0;
    return D_0c2a700c[no - 1] >= time;
}

int Put_Window_SpriteXtoY(int x, int y, float z, float sx, float sy, float alpha, int tx, int ty, int no)
{
    float w, h;

    if (no <= 0 || no > 3) return -1;
    if (ty == 0) {
        if (D_0c2a700c[no - 1] < tx) {
            D_0c2a700c[no - 1]++;
            w = sx / tx * D_0c2a700c[no - 1];
            h = sy;
        } else {
            w = sx;
            h = sy;
        }
    } else if (D_0c2a700c[no - 1] >= tx && D_0c2a700c[no - 1] < tx + ty) {
        D_0c2a700c[no - 1]++;
        w = sx;
        h = (D_0c2a700c[no - 1] - tx) * (sy / ty);
    } else if (D_0c2a700c[no - 1] < tx) {
        D_0c2a700c[no - 1]++;
        w = sx / tx * D_0c2a700c[no - 1];
        h = 0.0f;
    } else {
        w = sx;
        h = sy;
    }
    D_0c2a6f64[(unsigned char)(no - 1)].z = z;
    D_0c2a6f64[(unsigned char)(no - 1)].alpha = alpha;
    D_0c2a6f64[(unsigned char)(no - 1)].w = 1.0f;
    D_0c2a6f64[(unsigned char)(no - 1)].h = 1.0f;
    if (w > 0.0f || h > 0.0f) {
        D_0c2a6f64[(unsigned char)(no - 1)].w = w * 2.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].h = h * 2.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u0 = 0.9f;
        D_0c2a6f64[(unsigned char)(no - 1)].u1 = 0.9f;
        D_0c2a6f64[(unsigned char)(no - 1)].v0 = 0.9f;
        D_0c2a6f64[(unsigned char)(no - 1)].v1 = 0.9f;
        nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x, y);
        w += 0.5f;
        h += 0.5f;
        D_0c2a6f64[(unsigned char)(no - 1)].w = w * 2.0f - 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].h = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u0 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u1 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v0 = 0.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v1 = 1.0f;
        nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x, y - h * 8.0f);
        D_0c2a6f64[(unsigned char)(no - 1)].v0 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v1 = 0.0f;
        nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x, y + h * 8.0f);
        D_0c2a6f64[(unsigned char)(no - 1)].w = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].h = h * 2.0f - 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u0 = 0.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u1 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v0 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v1 = 1.0f;
        nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x - w * 8.0f, y);
        D_0c2a6f64[(unsigned char)(no - 1)].u0 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u1 = 0.0f;
        nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x + w * 8.0f, y);
        D_0c2a6f64[(unsigned char)(no - 1)].u0 = 0.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].u1 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v0 = 0.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].v1 = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].w = 1.0f;
        D_0c2a6f64[(unsigned char)(no - 1)].h = 1.0f;
    } else {
        w += 0.5f;
        h += 0.5f;
    }
    nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x - w * 8.0f, y - h * 8.0f);
    D_0c2a6f64[(unsigned char)(no - 1)].turn = 0xc000;
    nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x + w * 8.0f, y - h * 8.0f);
    D_0c2a6f64[(unsigned char)(no - 1)].turn = 0x4000;
    nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x - w * 8.0f, y + h * 8.0f);
    D_0c2a6f64[(unsigned char)(no - 1)].turn = 0x8000;
    nd_SprPut(&D_0c2a6f64[(unsigned char)(no - 1)], 119, x + w * 8.0f, y + h * 8.0f);
    D_0c2a6f64[(unsigned char)(no - 1)].turn = 0;
    if (D_0c2a700c[no - 1] >= tx + ty) return 1;
    return 0;
}
