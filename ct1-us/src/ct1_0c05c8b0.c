/* @unit 0C05C8B0-0C05CA88 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05C8B0-0C05CA88: Crazy Box: voice for the passengers left, and the arrow to the next one
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int i0[30]; VEC pos; } CAR;

extern int D_0c2a6de4;             /* passengers left */
extern int D_0c2a6df4;             /* the one to go to now */
extern int D_0c177250, MiniGame_No, D_0c2a6f24, D_0c2a6e60, D_0c2a6f2c, D_0c2a6f30, D_0c2a6e20;
extern int D_0c12fe88[];
extern VEC D_0c12fd38[7], D_0c12fd8c[8], D_0c12fdec;
extern CAR D_0c176e4c[];
void Start_CrazyBox_Voice(int no);
void InitArrow(VEC *pos);
void ExecArrow(float len, int a);
float nlLength(VEC *a, VEC *b);
void nlObjPutSetFadeColor(float r, float g, float b);
void ResetFadeColor(void);
void Init_Remain_Arrow(void);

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
