/* @unit 0C0714B8-0C071750 @data 0C0D4F88-0C0D4F94 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0714B8-0C071750: the two tennis courts and their players, and the man who says HES LATE
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC a, b; } COURT;
extern COURT D_0c0d4f40;              /* middle of each court */
extern VEC D_0c0d4f58[4];              /* two players on each court */
extern VEC D_0c1775c0;                 /* camera */
extern int D_0c13e1c4;                 /* frame */
extern int D_0c13e1c8;                 /* swing */
extern int D_0c13e1cc[];               /* two motions for each swing */
extern int D_0c13e1ec[4];              /* player angles */
extern int mot_0cadbca8[];
float nlLength(VEC *a, VEC *b);
int CheckClipping(VEC *p, float r);
void nlPushMatrix(int m);
void nlPopMatrix(int n);
void nlTranslateV(VEC *v);
void nlRotateAY(int a);
void humanDraw(int motion, int kind, int frame, int a);
void DrawTennisPlayers(int no);

void LetsPlayTennis(void)
{
    float r = 200.0f, len = 750.0f;
    COURT *p = &D_0c0d4f40;

    if (len > nlLength(&p->a, &D_0c1775c0) && CheckClipping(&p->a, r)) {
        DrawTennisPlayers(0);
    }
    if (len > nlLength(&p->b, &D_0c1775c0) && CheckClipping(&p->b, r)) {
        DrawTennisPlayers(1);
    }
    D_0c13e1c4++;
}

void DrawTennisPlayers(int no)
{
    no <<= 1;
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d4f58[no]);
    nlRotateAY(D_0c13e1ec[no]);
    humanDraw(D_0c13e1cc[D_0c13e1c8 * 2], 16, D_0c13e1c4, 0);
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&D_0c0d4f58[no + 1]);
    nlRotateAY(D_0c13e1ec[no + 1]);
    humanDraw((D_0c13e1cc + 1)[D_0c13e1c8 * 2], 16, D_0c13e1c4, 0);
    nlPopMatrix(1);
    D_0c13e1c4 %= 60;
    if (D_0c13e1c4 == 0) {
        D_0c13e1c8 = (D_0c13e1c8 + 1) % 4;
    }
}

typedef struct { int i0[8], state, step, i28[70], motion; } MAN;
extern int D_0c13e1c0;             /* bit 0: he is standing there */
extern MAN *D_0c13e1fc, *D_0c2aa670;
extern char D_0c2aa677[];

void HesLate(void)
{
    VEC pos = { 11052.7393f, -971.86f, 246.17f };
    float len = 350.0f;

    if (!(D_0c13e1c0 & 1)) {
        if ((D_0c2aa677[0] & 2) && nlLength(&pos, &D_0c1775c0) < len) {
            D_0c13e1fc = D_0c2aa670;
            if (D_0c13e1fc->motion == 15) D_0c13e1c0 |= 1;
        }
    } else {
        if (CheckClipping(&pos, 10.0f)) {
            nlPushMatrix(0);
            nlTranslateV(&pos);
            nlRotateAY(0xd680);
            humanDraw((int)mot_0cadbca8, 22, 0, 0);
            nlPopMatrix(1);
        }
        if (D_0c13e1fc != 0 && D_0c13e1fc->state == 4 && D_0c13e1fc->step == 3) {
            D_0c13e1c0 &= ~1;
            D_0c13e1fc = 0;
        }
        if (nlLength(&pos, &D_0c1775c0) > len) {
            D_0c13e1c0 &= ~1;
            D_0c13e1fc = 0;
        }
    }
}

float breathFrameTime(float n)
{
    return n * 10.0f;
}

typedef struct { VEC pos; int i0c, i10, i14; float f18, f1c; int i20, i24; } BREATH;

void breathResetOne(BREATH *b, VEC *pos)
{
    b->pos = *pos;
    b->i0c = b->i10 = b->i14 = 0;
    b->f18 = 0.0f;
    b->f1c = 0.0f;
    b->i20 = 240;
    b->i24 = 0;
}
