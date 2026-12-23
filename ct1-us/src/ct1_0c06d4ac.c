/* @unit 0C06D4AC-0C06D5F4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C06D4AC-0C06D5F4: draw a waiting passenger
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct {
    int kind;
    VEC pos;                        /* 04 */
    int ang;                        /* 10 */
    int i14[8];
    int motion;                     /* 34 */
    float frame;                    /* 38 */
    char c3c[0x149 - 0x3C];
    unsigned char f80 : 1, drawn : 1, f3f : 6;     /* 149 */
} PSG;
extern VEC D_0c1775c0;              /* camera */
extern short D_0c1775da;            /* camera angle */
extern float D_0c13dbd8;            /* far away from here */
extern int D_0c13e118[];            /* flat models, first kind is 23 */
extern int D_0c1ebf2c, D_0c1ebf34;
float nlLength(VEC *a, VEC *b);
void nlPushMatrix(int m);
void nlPopMatrix(int n);
void nlTranslateV(VEC *v);
void nlRotateAY(int a);
void nlObjPutUseViewMatrix(int model);
int CheckClipping(VEC *p, float r);
int IsBoyFriend(int kind, int n);
void psgFaceBoyFriend(PSG *p);
void psgFaceTaxi(PSG *p);
void psgPutShadow(PSG *p);
void psgUpdatePartTracks(PSG *p);
void humanDraw(int motion, int kind, int frame, int a);
void psgPutMarker(PSG *p, int on);

void psgFrameState0(PSG *p)
{
    float len;

    p->drawn = 1;
    len = nlLength(&D_0c1775c0, &p->pos);
    if (len > D_0c13dbd8) {
        nlPushMatrix(0);
        p->ang = (unsigned short)D_0c1775da;
        nlTranslateV(&p->pos);
        nlRotateAY(p->ang + 0x8000);
        nlObjPutUseViewMatrix(D_0c13e118[p->kind - 23]);
        nlPopMatrix(1);
    } else {
        if (CheckClipping(&p->pos, 5.0f)) {
            nlPushMatrix(0);
            if (D_0c1ebf2c == 2 && D_0c1ebf34 == 8 && IsBoyFriend(p->kind, 0) == 0) {
                psgFaceBoyFriend(p);
            } else {
                psgFaceTaxi(p);
            }
            psgPutShadow(p);
            psgUpdatePartTracks(p);
            humanDraw(p->motion, p->kind, (int)p->frame, 0);
            nlPopMatrix(1);
        }
        p->frame += 1.0f;
    }
    psgPutMarker(p, len > 1000.0f ? 0 : 1);
}
