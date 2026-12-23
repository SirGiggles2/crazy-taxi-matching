/* @unit 0C054A18-0C054C00 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C054A18-0C054C00: draw the mark a passenger gives, and make it wobble
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct {
    int tex;
    float x, y, z;
    float sx, sy;                   /* 10 */
    int i18[4];
    int turn;                       /* 28 */
    float alpha;                    /* 2C */
    int fade;                       /* 30 */
    int mode;                       /* 34 */
} SPRITE;
extern int D_0c2a523c;              /* mark, -1 to 2 */
extern SPRITE D_0c2a586c;
extern int D_0c12f814[];
extern int D_0c2a651c;              /* frames shown */
extern short D_0c2a6528;            /* angle */
extern int D_0c2a652c;              /* wobbles */
extern float D_0c2a6530, D_0c2a6534;        /* size, scale now */
void nlObjPutSetFadeColor(float r, float g, float b);
void D_0c07d018(SPRITE *s);
void ResetFadeColor(void);
void End_Pass_Judgement(void);
float nlFastSin(int angle);
void hudJudgementWobble(void);

void hudDrawJudgement(void)
{
    if (D_0c2a523c <= -2) return;
    if (!(D_0c2a523c > 2)) { } else return;
    hudJudgementWobble();
    D_0c2a586c.tex = D_0c12f814[D_0c2a523c];
    D_0c2a586c.x = 320.0f;
    D_0c2a586c.y = 360.0f;
    D_0c2a586c.z = 0.2f;
    D_0c2a586c.sx = D_0c2a586c.sy = 1.0f + D_0c2a6534;
    D_0c2a586c.alpha = 1.0f;
    D_0c2a586c.turn = 0;
    D_0c2a586c.mode = 0x200A;
    nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
    D_0c07d018(&D_0c2a586c);
    D_0c2a586c.z = 0.1f;
    D_0c2a586c.x = 318.0f;
    D_0c2a586c.y = 358.0f;
    D_0c2a586c.fade = 2;
    D_0c2a586c.tex = D_0c12f814[D_0c2a523c];
    if (D_0c2a523c == 2) {
        nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
    } else if (D_0c2a523c == 1) {
        nlObjPutSetFadeColor(1.0f, 230.0f / 255.0f, 0.0f);
    } else if (D_0c2a523c != 0 && D_0c2a523c == -1) {
        nlObjPutSetFadeColor(175.0f / 255.0f, 25.0f / 255.0f, 143.0f / 255.0f);
    } else {
        nlObjPutSetFadeColor(252.0f / 255.0f, 0.0f, 0.0f);
    }
    D_0c07d018(&D_0c2a586c);
    ResetFadeColor();
    D_0c2a651c++;
    if (D_0c2a651c > 180) End_Pass_Judgement();
}

void hudJudgementWobble(void)
{
    if (D_0c2a652c == 1) {
        D_0c2a6528 += 0x4000;
        D_0c2a6530 *= 0.9f;
        if (D_0c2a6530 < 0.1f) {
            D_0c2a6534 = 0.0f;
        } else {
            D_0c2a6534 = -(D_0c2a6530 * nlFastSin((unsigned short)D_0c2a6528));
        }
    }
}
