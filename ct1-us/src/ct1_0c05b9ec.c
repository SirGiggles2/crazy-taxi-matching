/* @unit 0C05B9EC-0C05C308 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05B9EC-0C05C308: Crazy Bowling: pin count, gates, arrow, strike message, pin panel, and the end check of a Crazy Box game
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { char a[84]; int go; char b[32]; VEC pos; } CAR;
typedef struct { int x, y; } XY;
extern SPR D_0c2a6da8;
extern CAR D_0c176e4c[];
extern VEC D_0c130084[7];
extern int D_0c130034[10][2];
extern int D_0c12ff1c[7][10];
extern int D_0c12ff0c[], D_0c12ff10[], D_0c12ff14[];
extern int D_0c2a6e4c, D_0c2a6e50, D_0c2a6e54, D_0c2a6e58, D_0c2a6e5c;
extern int D_0c2a6e14, D_0c177250, D_0c1ec4b4, MiniGame_No;
void nlObjPutSetFadeColor(float r, float g, float b);
void nd_SprPut(SPR *s, int tex, float x, float y);
void ResetFadeColor(void);
int ReturnBreakPinNum(void);
int ReturnBreakPin(int no);
void InitArrow(VEC *p);
void ExecArrow(float len, int a);
float nlLength(VEC *a, VEC *b);
void Start_CrazyBox_Voice(int no);
void Start_Excellent(void);
void Start_Fault(int no);
void Sound_Request(int no, int a);
void Check_Bowling_Pins(void);
void Start_Bowling_Message(void);
void Put_Bowling_Message(void);
void Reset_Bowling_Timer(void);
void Put_Bowling_Pins(void);

void Put_Pin_Count(void)
{
    int d[2], n;

    nlObjPutSetFadeColor(0.0f, 1.0f, 1.0f);
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
    nd_SprPut(&D_0c2a6da8, 540, 477.0f, 66.0f);
    nd_SprPut(&D_0c2a6da8, 541, 501.0f, 66.0f);
    ResetFadeColor();
    n = ReturnBreakPinNum();
    d[1] = n / 10;
    d[0] = n % 10;
    if (d[1] != 0) nd_SprPut(&D_0c2a6da8, d[1] + 80, 474.0f, 90.0f);
    nd_SprPut(&D_0c2a6da8, d[0] + 80, 498.0f, 90.0f);
    nd_SprPut(&D_0c2a6da8, 531, 523.0f, 90.0f);
    nd_SprPut(&D_0c2a6da8, 87, 550.0f, 90.0f);
    nd_SprPut(&D_0c2a6da8, 80, 574.0f, 90.0f);
}

void Exec_Bowling_Pins(void)
{
    if (D_0c176e4c[0].pos.z > D_0c130084[6].z + 50.0f) {
        if (D_0c2a6e54 < 7) {
            D_0c2a6e54 = 7;
            Check_Bowling_Pins();
        }
    } else if (D_0c176e4c[0].pos.x < D_0c130084[4].x + 450.0f && D_0c176e4c[0].pos.z > D_0c130084[5].z + 100.0f) {
        if (D_0c2a6e54 < 6) {
            D_0c2a6e54 = 6;
            Check_Bowling_Pins();
        }
    } else if (D_0c176e4c[0].pos.x < D_0c130084[4].x - 300.0f && D_0c176e4c[0].pos.z > D_0c130084[4].z - 300.0f) {
        if (D_0c2a6e54 < 5) {
            D_0c2a6e54 = 5;
            Check_Bowling_Pins();
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[3].z + 150.0f) {
        if (D_0c2a6e54 < 4) {
            D_0c2a6e54 = 4;
            Check_Bowling_Pins();
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[2].z + 150.0f) {
        if (D_0c2a6e54 < 3) {
            D_0c2a6e54 = 3;
            Check_Bowling_Pins();
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[1].z + 150.0f) {
        if (D_0c2a6e54 < 2) {
            D_0c2a6e54 = 2;
            Check_Bowling_Pins();
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[0].z + 150.0f) {
        if (D_0c2a6e54 < 1) {
            D_0c2a6e54 = 1;
            Check_Bowling_Pins();
        }
    }
    Put_Bowling_Message();
    Put_Bowling_Pins();
}

void Exec_Bowling_Arrow(void)
{
    float len;

    if (D_0c176e4c[0].pos.z > D_0c130084[5].z) {
        if (D_0c2a6e4c < 6) {
            D_0c2a6e4c = 6;
            InitArrow(&D_0c130084[6]);
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[4].z) {
        if (D_0c2a6e4c < 5) {
            D_0c2a6e4c = 5;
            InitArrow(&D_0c130084[5]);
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[3].z) {
        if (D_0c2a6e4c < 4) {
            D_0c2a6e4c = 4;
            InitArrow(&D_0c130084[4]);
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[2].z) {
        if (D_0c2a6e4c < 3) {
            D_0c2a6e4c = 3;
            InitArrow(&D_0c130084[3]);
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[1].z) {
        if (D_0c2a6e4c < 2) {
            D_0c2a6e4c = 2;
            InitArrow(&D_0c130084[2]);
        }
    } else if (D_0c176e4c[0].pos.z > D_0c130084[0].z) {
        if (D_0c2a6e4c < 1) {
            D_0c2a6e4c = 1;
            InitArrow(&D_0c130084[1]);
        }
    } else {
        if (D_0c2a6e4c < 0) {
            D_0c2a6e4c = 0;
            InitArrow(&D_0c130084[0]);
        }
    }
    len = nlLength(&D_0c176e4c[0].pos, &D_0c130084[D_0c2a6e4c]);
    nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
    ExecArrow(len, 1);
    ResetFadeColor();
}

int Get_Bowling_Gate(void)
{
    return D_0c2a6e4c;
}

void Check_Bowling_Pins(void)
{
    if (ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 1)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 2)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 3)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 4)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 5)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 6)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 7)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 8)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 9)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 10)) {
        Start_Bowling_Message();
        if (ReturnBreakPinNum() > 0) {
            Start_CrazyBox_Voice(D_0c12ff0c[0] + 23);
            D_0c12ff0c[0] = (D_0c12ff0c[0] + 1) % 3;
        }
    } else {
        if (!ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 1)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 2)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 3)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 4)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 5)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 6)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 7)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 8)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 9)
        && !ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 10)) {
            Start_CrazyBox_Voice(D_0c12ff10[0] + 29);
            D_0c12ff10[0] = (D_0c12ff10[0] + 1) % 2;
        } else if (ReturnBreakPinNum() > 0) {
            Start_CrazyBox_Voice(D_0c12ff14[0] + 26);
            D_0c12ff14[0] = (D_0c12ff14[0] + 1) % 3;
        }
        Reset_Bowling_Timer();
    }
    D_0c2a6e50 = ReturnBreakPinNum();
}

void Start_Bowling_Message(void)
{
    D_0c2a6e58 = 0;
}

void Put_Bowling_Message(void)
{
    if (++D_0c2a6e58 < 120) {
        D_0c2a6da8.w = 1.4f;
        D_0c2a6da8.h = 1.4f;
        nd_SprPut(&D_0c2a6da8, 547, 525.0f, 154.0f);
        nd_SprPut(&D_0c2a6da8, 548, 525.0f, 221.0f);
        D_0c2a6da8.w = 1.0f;
        D_0c2a6da8.h = 1.0f;
    }
}

void Reset_Bowling_Timer(void)
{
    D_0c2a6e5c = 0;
}

void Put_Bowling_Pins(void)
{
    int i;
    float b;

    if (++D_0c2a6e5c < 120) {
        if (ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 1)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 2)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 3)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 4)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 5)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 6)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 7)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 8)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 9)
        && ReturnBreakPin((D_0c2a6e54 - 1) * 10 + 10)) {
            D_0c2a6e5c = 120;
            Start_Bowling_Message();
            Start_CrazyBox_Voice(D_0c12ff0c[0] + 23);
            D_0c12ff0c[0] = (D_0c12ff0c[0] + 1) % 3;
            return;
        }
        for (i = 0; i < 10; i++) {
            D_0c2a6da8.w = 2.0f;
            D_0c2a6da8.h = 2.0f;
            if (ReturnBreakPin(D_0c12ff1c[D_0c2a6e54 - 1][i])) { b = 0.75f; nlObjPutSetFadeColor(0.75f, 0.75f, b); }
            else { b = 0.0f; nlObjPutSetFadeColor(1.0f, 1.0f, b); }
            nd_SprPut(&D_0c2a6da8, 552, D_0c130034[i][0], D_0c130034[i][1]);
        }
        D_0c2a6da8.w = 1.0f;
        D_0c2a6da8.h = 1.0f;
    }
    ResetFadeColor();
}

void Check_DCmini_End(void)
{
    if (D_0c2a6e14 == 0) {
        if (D_0c177250 >= 1) {
            Start_Excellent();
            D_0c176e4c[0].go = 0;
        }
        if (D_0c1ec4b4 == 0) {
            Start_Fault(1);
            D_0c2a6e14 = 1;
            D_0c176e4c[0].go = 0;
        } else if ((MiniGame_No == 6 && D_0c176e4c[0].pos.y <= 20.0f) || (MiniGame_No == 5 && D_0c176e4c[0].pos.y <= 0.0f)) {
            Start_Fault(2);
            D_0c2a6e14 = 1;
            Sound_Request(0x10fa9, 0);
        }
    }
}
