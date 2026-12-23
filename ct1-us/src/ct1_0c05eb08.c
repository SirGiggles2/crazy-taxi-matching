/* @unit 0C05EB08-0C05EF3C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05EB08-0C05EF3C: the walkers of the proposal scene: made at the start, placed, drawn and moved to their spot
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct {
    char c0[20];
    int type, mode;
    VEC pos, dir;
    short ax, ay, az, h58;
    int frame, side;
    VEC shadow;
} WALKER;
typedef struct { VEC pos; short ang, h14; } PLACE;
typedef struct { char c0[12]; VEC normal; float y; int area; } COLLI;
typedef struct { char c0[120]; VEC pos; } CAR;

extern WALKER *D_0c2a71c8[10];
extern int D_0c2a71f0, D_0c2a71f4;
extern VEC D_0c130818[5];
extern int **D_0c1308ac[2];
extern PLACE D_0c1308b4[];
extern int D_0c130904[10], D_0c130930[10];
extern CAR D_0c176e4c[1];
extern short D_0c1775da;
extern int D_0c5aa038[];
int set_event(int size, void (*func)());
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
void nlUnitVector(VEC *v);
void nlScaleVector(VEC *out, VEC *in, float scale);
void nlAddVector(VEC *to, VEC *v);
float nlLength(VEC *a, VEC *b);
void nlPushMatrix(int);
void nlPopMatrix(int n);
void nlTranslate(float x, float y, float z);
void nlTranslateV(VEC *v);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlObjPutUseViewMatrix(int obj);
COLLI *GetCollision2D(VEC *pos, float r);
void CalcShadow4Normal(VEC *out, VEC *normal);
void CalcShadow2Matrix(VEC *shadow);
void FcvPlay(int motion, int model, float frame);
void humanDraw(int motion, int model, int frame, int);
int Set_ProposalWalker(int no);
void Init_ProposalWalker(WALKER *w, int no);
void Exec_ProposalWalker(WALKER *w);
void Put_ProposalWalker(WALKER *w);
void Move_ProposalWalker(WALKER *w);

void Proposal_Initialize(void)
{
    int i;

    D_0c2a71f0 = 0;
    D_0c2a71f4 = 0;
    for (i = 0; i < 10; i++) Set_ProposalWalker(i);
}

void Start_Proposal(int no, int side, VEC pos)
{
    VEC dir;
    unsigned int bit = 1;
    int ofs = side * 5;

    if (side) {
        D_0c2a71f4 |= bit << (no * 4);
        D_0c2a71c8[no + ofs]->mode = 1;
    } else {
        D_0c2a71f0 |= bit << (no * 4);
        D_0c2a71c8[no]->mode = 2;
    }
    D_0c2a71c8[no + ofs]->pos = pos;
    nlSubVector3op(&dir, &D_0c130818[no % 5], &D_0c2a71c8[no + ofs]->pos);
    nlUnitVector(&dir);
    D_0c2a71c8[no + ofs]->dir = dir;
}

void Const_Proposal(void)
{
}

int Set_ProposalWalker(int no)
{
    if ((D_0c2a71c8[no] = (WALKER *)set_event(80, Exec_ProposalWalker)) != 0) {
        Init_ProposalWalker(D_0c2a71c8[no], no);
        return 1;
    }
    return 0;
}

void Init_ProposalWalker(WALKER *w, int no)
{
    w->type = no % 5;
    w->mode = 0;
    w->pos.x = 0.0f;
    w->pos.y = 0.0f;
    w->pos.z = 0.0f;
    w->dir = w->pos;
    w->ax = 0;
    w->ay = D_0c1308b4[no % 5].ang + ((unsigned short)((1 - no / 5) * 0x8000));
    w->az = 0;
    w->frame = 0;
    w->side = no / 5;
}

void Exec_ProposalWalker(WALKER *w)
{
    unsigned int bit = 1;

    if (w->mode) {
        bit <<= w->type * 4;
        if ((D_0c2a71f0 & bit && w->side == 0) || (D_0c2a71f4 & bit && w->side == 1)) {
            Put_ProposalWalker(w);
            if (w->mode == 1) Move_ProposalWalker(w);
        }
    }
}

void Put_ProposalWalker(WALKER *w)
{
    COLLI *c;
    float len = nlLength(&D_0c176e4c[0].pos, &w->pos);

    if (len > 500.0f) {
        nlPushMatrix(0);
        nlTranslateV(&w->pos);
        nlRotateAY((unsigned short)D_0c1775da + 0x8000);
        nlObjPutUseViewMatrix(D_0c130930[w->side * 5 + w->type]);
        nlPopMatrix(1);
        return;
    }
    c = GetCollision2D(&w->pos, 16.5f);
    if (c->area != -1) CalcShadow4Normal(&w->shadow, &c->normal);
    nlPushMatrix(0);
    nlTranslateV(&w->pos);
    nlRotateAY((unsigned short)w->ay);
    nlRotateAX((unsigned short)w->ax);
    nlRotateAZ((unsigned short)w->az);
    nlTranslate(0.0f, 0.0f, 3.0f);
    if (w->mode == 1) FcvPlay(D_0c1308ac[w->side][w->type][w->mode - 1], D_0c130904[w->side * 5 + w->type], (float)w->frame);
    else humanDraw(D_0c1308ac[w->side][w->type][w->mode - 1], D_0c130904[w->side * 5 + w->type], w->frame, 0);
    CalcShadow2Matrix(&w->shadow);
    nlObjPutUseViewMatrix((int)D_0c5aa038);
    nlPopMatrix(1);
    w->frame++;
}

void Move_ProposalWalker(WALKER *w)
{
    VEC v;

    nlScaleVector(&v, &w->dir, 0.625f);
    nlAddVector(&w->pos, &v);
    if (nlLength(&D_0c130818[w->type], &w->pos) < 3.0f) w->mode++;
}
