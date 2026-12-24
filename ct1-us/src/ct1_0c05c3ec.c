/* @unit 0C05C3EC-0C05CDB0 -macsave=1 -extra=a=400 -round=zero +r01 +asmfunc=Put_Remain_Icon,CheckNumRideon */
/* Crazy Taxi 1 US 0C05C3EC-0C05CDB0: Crazy Box: the games with places or passengers left to reach, the couple at the pole,
 * the arrow to the next place, the row of icons
 * First draft from consolesplayingconsoles/crazy-taxi-decomp, src/gen_agd.c, gen_xi.c, gen_ags.c, gen_afk.c, gen_kn.c and game_p.c (European release).
 * Put_Remain_Icon keeps its original instructions: the 535 of its C is loaded anew for each icon where the game keeps it in a register. */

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

extern int D_0c2a6de4;             /* passengers left */
extern int D_0c2a6df4;             /* the one to go to now */
extern int D_0c2a6df8;             /* number of icons */
extern int D_0c2a6e14;             /* the game is over */
extern int D_0c1ec4b4;             /* time left */
extern int D_0c177250, MiniGame_No, D_0c2a6f24, D_0c2a6e60, D_0c2a6f2c, D_0c2a6f30, D_0c2a6e20;
extern int D_0c2a6e68, D_0c2a6f1c;
extern int D_0c2a5244, D_0c2a6dec;
extern int D_0c2a7040;             /* frame of the kiss */
extern unsigned short D_0c2a6e24, D_0c2a6f5c, D_0c2a7044;
extern int D_0c12fe88[];
extern VEC D_0c12fd38[7], D_0c12fd8c[8], D_0c12fdec, D_0c130678, D_0c130684, D_0c130690;
extern CAR D_0c176e4c[];
extern SPR D_0c2a6da8;
extern char mot_0c9c6c40[], mot_0cadbca8[], mot_0c9ef530[];
void Start_CrazyBox_Voice(int no);
void Start_JumpDistance(void *a);
void Start_Excellent(void);
void Start_Fault(int no);
void Const_Proposal(void);
void Put_Max_Combo(void);
void Sound_Request(int no, int a);
void InitArrow(VEC *pos);
void ExecArrow(float len, int a);
float nlLength(VEC *a, VEC *b);
int Current_to_Target_angleY(VEC from, VEC to);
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
