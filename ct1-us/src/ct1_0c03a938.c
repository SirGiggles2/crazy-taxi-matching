/* @unit 0C03A938-0C03A9D0 +abs=_nlSprPut=0C07D018,_D_0c29f7a4=0C29F7A4,_D_0c29f6ec=0C29F6EC */
typedef struct { char pad[44]; float opacity; } Screen;
extern Screen D_0c29f6ec;
extern float D_0c29f7a4;
void nlObjPutSetFadeColor(float, float, float);
void nlSprPut(Screen *);
void ResetFadeColor(void);
#define FADE_STEP 0.049999997f

void ExecScreen(void)
{
    if (_builtin_fabsf(D_0c29f7a4 - D_0c29f6ec.opacity) < FADE_STEP) {
        D_0c29f6ec.opacity = D_0c29f7a4;
    } else {
        D_0c29f6ec.opacity += FADE_STEP *
            ((D_0c29f7a4 - D_0c29f6ec.opacity) > 0.0f ? 1 : (D_0c29f7a4 - D_0c29f6ec.opacity) < 0.0f ? -1 : 0);
    }
    if (D_0c29f6ec.opacity != 0.0f) {
        nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
        nlSprPut(&D_0c29f6ec);
        ResetFadeColor();
    }
}

void NextWindow(int window)
{
    *(int *)0x0C29EF20 = window;
}
