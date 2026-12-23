/* @unit 0C05DA94-0C05E0C0 @data 0C0D1950-0C0D1974 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05DA94-0C05E0C0: the balloons of Crazy Box
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC a, b; } AXIS;
typedef struct {
    int tex;
    float x, y, z;
    float sx, sy;                   /* 10 */
    float u0, v0, u1, v1;           /* 18 */
    int turn;                       /* 28 */
    float alpha;                    /* 2C */
    int fade;                       /* 30 */
    int mode;                       /* 34 */
} SPRITE;
typedef struct {
    int i0[5];
    int no;                         /* 14 */
    AXIS axis;                      /* 18 */
    VEC turn;                       /* 30 */
    VEC old;                        /* 3C */
    VEC pos;                        /* 48, the hit object starts here */
    VEC speed;                      /* 54 */
    int i60[2];
    int hit;                        /* 68 */
    int i6c;
    AXIS *dir;                      /* 70 */
    int i74;
    int count;                      /* 78 */
    int burst;                      /* 7C */
} BALLOON;
extern int D_0c130700;              /* balloons left */
extern int D_0c2a6e14;              /* failed */
extern int D_0c1ec4b4;              /* time left */
extern SPRITE D_0c2a70c0, D_0c2a6da8;
extern struct { int i0[21]; int driving; } D_0c176e4c[];
extern BALLOON *D_0c2a7070[20];
extern VEC D_0c0d17e8[20];          /* places */
extern VEC D_0c0d18d8[10];          /* colours */
extern VEC D_0c095b68;              /* zero */
#define MODEL_BURST ((void *)0x0C5E1998)
#define MODEL_BALLOON ((void *)0x0C46F828)
void Start_Excellent(void);
void Start_Fault(int n);
void nlObjPutSetFadeColor(float r, float g, float b);
void nlObjPutSetFadeColorBase(float r, float g, float b);
void ResetFadeColor(void);
void nd_SprPut(SPRITE *s, int no, float x, float y);
BALLOON *set_event(int size, void (*func)(BALLOON *b));
void nlCloseEvent(BALLOON *b);
void SetColliObj(VEC *pos, int kind);
void KillColliObj(VEC *pos);
void nlPushMatrix(float *m);
void nlPopMatrix(int n);
void nlTranslateV(VEC *v);
float nlScalor(VEC *v);
void nlRotate(VEC *axis, int ang);
void MultiRot4Vec(AXIS *a);
void GetRotVec(AXIS *a);
void nlScale(float x, float y, float z);
void nlSetScaleFactor(float f);
void nlObjPutUseViewMatrixTrnsl(void *model, float f);
void nlScaleVector(VEC *out, VEC *in, float f);
void nlAddVector(VEC *out, VEC *in);
void nlOuterProduct(VEC *out, VEC *a, VEC *b);
float nlLength(VEC *a, VEC *b);
void SetSpark(VEC *pos, VEC *dir, int n);
void Sound_Request(int no, int n);
void initBalloonSprite(void);
void putBalloonCount(void);
int Set_Balloon(int no);
void Init_Balloon_Obj(BALLOON *b, int no);
void Exec_Balloon_Event(BALLOON *b);
void checkBalloonBurst(BALLOON *b);
void Exec_Balloon(BALLOON *b);
void Move_Balloon(BALLOON *b);

void Init_Balloon(void)
{
    int i;

    for (i = 0; i < 20; i++) {
        Set_Balloon(i);
    }
    D_0c130700 = 20;
    initBalloonSprite();
}

void initBalloonSprite(void)
{
    D_0c2a70c0.x = 320.0f;
    D_0c2a70c0.y = 240.0f;
    D_0c2a70c0.z = 0.2f;
    D_0c2a70c0.sx = 1.0f;
    D_0c2a70c0.sy = 1.0f;
    D_0c2a70c0.u0 = 0.0f;
    D_0c2a70c0.v0 = 0.0f;
    D_0c2a70c0.u1 = 1.0f;
    D_0c2a70c0.v1 = 1.0f;
    D_0c2a70c0.turn = 0;
    D_0c2a70c0.mode = 0x200A;
    D_0c2a70c0.alpha = 1.0f;
    D_0c2a70c0.fade = 2;
}

void Exec_Crazy_Balloons(void)
{
    if (D_0c130700 == 0) {
        Start_Excellent();
    }
    if (D_0c2a6e14 == 0 && D_0c1ec4b4 <= 0) {
        Start_Fault(1);
        D_0c2a6e14 = 1;
        D_0c176e4c[0].driving = 0;
    }
    putBalloonCount();
}

void putBalloonCount(void)
{
    int digit[2];

    nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
    nd_SprPut(&D_0c2a6da8, 542, 506.0f, 55.0f);
    nd_SprPut(&D_0c2a6da8, 543, 602.0f, 55.0f);
    ResetFadeColor();
    digit[1] = D_0c130700 / 10;
    digit[0] = D_0c130700 % 10;
    if (digit[1] != 0) {
        nd_SprPut(&D_0c2a70c0, digit[1] + 80, 474.0f, 90.0f);
    }
    nd_SprPut(&D_0c2a70c0, digit[0] + 80, 498.0f, 90.0f);
    nd_SprPut(&D_0c2a70c0, 531, 523.0f, 90.0f);
    nd_SprPut(&D_0c2a70c0, 82, 550.0f, 90.0f);
    nd_SprPut(&D_0c2a70c0, 80, 574.0f, 90.0f);
}

int Set_Balloon(int no)
{
    if ((D_0c2a7070[no] = set_event(sizeof(BALLOON), Exec_Balloon_Event)) != 0) {
        Init_Balloon_Obj(D_0c2a7070[no], no);
        return 1;
    }
    return 0;
}

void Init_Balloon_Obj(BALLOON *b, int no)
{
    b->no = no;
    b->pos = D_0c0d17e8[no];
    b->speed.x = 0.0f;
    b->speed.y = 0.0f;
    b->speed.z = 0.0f;
    b->old.x = 0.0f;
    b->old.y = 0.0f;
    b->old.z = 0.0f;
    b->axis.a.x = 0.0f;
    b->axis.a.y = 0.0f;
    b->axis.a.z = 1.0f;
    b->axis.b.x = 0.0f;
    b->axis.b.y = 1.0f;
    b->axis.b.z = 0.0f;
    b->turn = D_0c095b68;
    b->dir = &b->axis;
    b->burst = 0;
    b->count = 0;
    SetColliObj(&b->pos, 17);
}

void Exec_Balloon_Event(BALLOON *b)
{
    Exec_Balloon(b);
    checkBalloonBurst(b);
}

void checkBalloonBurst(BALLOON *b)
{
    if (b->burst == 1) {
        if (++b->count >= 20) {
            KillColliObj(&b->pos);
            nlCloseEvent(b);
        }
    }
}

void Exec_Balloon(BALLOON *b)
{
    float turn;
    VEC *color;

    nlPushMatrix(0);
    nlTranslateV(&b->pos);
    turn = nlScalor(&b->turn);
    if (turn > 0.001f) {
        nlRotate(&b->turn, (int)(turn * 65536.0f / 6.28318531f + 0.5f) & 0xFFFF);
    }
    MultiRot4Vec(&b->axis);
    GetRotVec(&b->axis);
    color = &D_0c0d18d8[b->no % 10];
    nlObjPutSetFadeColorBase(color->x, color->y, color->z);
    if (b->burst == 1) {
        nlScale(4.8f, 4.8f, 4.8f);
        nlSetScaleFactor(4.8f);
        nlObjPutUseViewMatrixTrnsl(MODEL_BURST, 0.8f);
    } else {
        nlScale(2.4f, 2.4f, 2.4f);
        nlSetScaleFactor(2.4f);
        nlObjPutUseViewMatrixTrnsl(MODEL_BALLOON, 0.8f);
    }
    if (b->hit != 0) {
        Move_Balloon(b);
    } else {
        Move_Balloon(b);
    }
    nlScaleVector(&b->turn, &b->turn, 0.995f);
    nlPopMatrix(1);
    ResetFadeColor();
}

void Move_Balloon(BALLOON *b)
{
    VEC move;
    VEC wind = { 0.0f, 1.0f, 0.0f };

    b->speed.y -= 0.1666f;
    nlScaleVector(&b->speed, &b->speed, 0.995f);
    nlScaleVector(&move, &b->speed, 1.0f);
    nlAddVector(&b->pos, &move);
    if (b->pos.y < 11.9999999f) {
        VEC up = { 0.0f, -11.9999999f, 0.0f };

        move = b->speed;
        nlOuterProduct(&move, &up, &move);
        if (b->speed.y * 0.9f > -0.1666f) {
            nlScaleVector(&b->turn, &move, 0.006944446f);
        } else {
            nlScaleVector(&move, &move, 0.0005787039f);
            nlAddVector(&b->turn, &move);
        }
        nlScaleVector(&b->speed, &b->speed, 0.98f);
        b->pos.y = 11.9999999f;
        b->speed.y *= -0.9f;
    }
    if ((b->hit & 1) && b->burst == 0) {
        VEC dir = { 0.0f, 5.0f, 0.0f };
        VEC pos;

        b->burst = 1;
        if (D_0c130700 > 0) {
            pos = b->pos;
            pos.y -= 20.0f;
            SetSpark(&pos, &dir, 50);
            if (D_0c2a6e14 == 0) {
                D_0c130700--;
            }
            Sound_Request(0x20FA9, 0);
        }
        b->speed.y += nlLength(&b->speed, &b->old) * 0.4f;
    }
    b->old = b->speed;
}
