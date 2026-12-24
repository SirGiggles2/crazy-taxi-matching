/* @unit 0C05ACCC-0C05AF20 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05ACCC-0C05AF20: the Ready and Go signs at the start of a Crazy Box game.
 * Put_Ready and Put_Go are our names. The rest of the same source file is the draft in ct1_0c05a9d8.c (it waits for Put_JumpDistance). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { int no, ch, vol, pan, a, b; } VOICE;
extern SPR D_0c2a6da8;
extern int D_0c2a6f3c;
extern int D_0c2a6f48;
extern float D_0c2a6f40;
extern float D_0c2a6f44;
extern float D_0c2a6f4c;
extern float D_0c2a6f50;
extern VOICE D_0c12fed8;
extern VOICE D_0c12fef0;
void nlObjPutSetFadeColor(float r, float g, float b);
void nd_SprPut(SPR *s, int tex, float x, float y);
void ResetFadeColor(void);
void HomingPosX(float rate, float to, float *x);
void Voice_ShutUp(int ch);
void Voice_Request(VOICE *v, int ch, int vol, int pan);
void Put_Ready(void);
void Put_Go(void);

void Put_ReadySetGo(int time)
{
    if (time > 0 && time <= 260) {
        D_0c2a6f3c++;
        D_0c2a6da8.attr = 0x200a;
        if (D_0c2a6f3c == 1) {
            Voice_ShutUp(0);
            Voice_Request(&D_0c12fed8, 0, 127, 0);
        }
        if (D_0c2a6f3c <= 140) {
            Put_Ready();
        } else if (D_0c2a6f3c > 140 && D_0c2a6f3c <= 180) {
            if (D_0c2a6f3c == 141) {
                D_0c2a6f50 = 1.0f;
                Voice_ShutUp(0);
                Voice_Request(&D_0c12fef0, 0, 127, 0);
            }
            Put_Go();
        }
    }
}

void Put_Ready(void)
{
    float alpha;

    alpha = D_0c2a6da8.alpha;
    D_0c2a6da8.alpha = D_0c2a6f50;
    nlObjPutSetFadeColor(1.0f, 0.64313722f, 0.16078431f);
    HomingPosX(0.1f, 0.0f, &D_0c2a6f40);
    D_0c2a6f40 = (float)(int)D_0c2a6f40;
    D_0c2a6da8.w = 1.0f;
    D_0c2a6da8.h = 1.0f;
    if (D_0c2a6f40 >= -6.0f) D_0c2a6da8.alpha = 1.0f;
    else D_0c2a6da8.alpha = 0.5f;
    D_0c2a6da8.turn = 0;
    nd_SprPut(&D_0c2a6da8, 117, D_0c2a6f40 + 320.0f, 240.0f);
    nd_SprPut(&D_0c2a6da8, 117, 320.0f - D_0c2a6f40, 240.0f);
    ResetFadeColor();
    D_0c2a6f50 = D_0c2a6da8.alpha;
    D_0c2a6da8.alpha = alpha;
}

void Put_Go(void)
{
    float alpha, w, h;

    alpha = D_0c2a6da8.alpha;
    w = D_0c2a6da8.w;
    h = D_0c2a6da8.h;
    D_0c2a6da8.w = D_0c2a6f4c;
    D_0c2a6da8.w += 0.1f;
    D_0c2a6da8.alpha = D_0c2a6f50;
    D_0c2a6da8.h = D_0c2a6da8.w;
    D_0c2a6f48 = (D_0c2a6f48 + 1) % 30;
    nlObjPutSetFadeColor(0.99607843f, 0.28627452f, 0.0f);
    D_0c2a6da8.turn = 0;
    if (D_0c2a6da8.alpha > 0.0f) D_0c2a6da8.alpha -= 0.02f;
    nd_SprPut(&D_0c2a6da8, 99, D_0c2a6f44, 240.0f);
    ResetFadeColor();
    D_0c2a6f4c = D_0c2a6da8.w;
    D_0c2a6f50 = D_0c2a6da8.alpha;
    D_0c2a6da8.alpha = alpha;
    D_0c2a6da8.w = w;
    D_0c2a6da8.h = h;
}
