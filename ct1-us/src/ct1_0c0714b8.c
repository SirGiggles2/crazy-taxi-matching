/* @unit 0C0714B8-0C07160C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0714B8-0C07160C: the two tennis courts and their players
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
