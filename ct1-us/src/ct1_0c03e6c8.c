/* Partial, not a build unit yet: 0C03E6C8-0C03E7E0, options -macsave=1 -extra=a=400 -round=zero +r01. */
/* codediff.py, with stand-in bodies in front for the callees Sega defined in the same source file
 * (menuPutSprites 0C03A4CA to PutWindow 0C03C6B4) and over 4 KB of padding: windowBoxAdvice 0.
 * The source file starts at or before 0C03A490, so this links only together with it. */
/* Crazy Taxi 1 US 0C03E6C8-0C03E7E0: menu window: advice for Crazy Box
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int depth, pos[4], state, f18; } CURSOR;

extern CURSOR D_0c29eee0[2];
extern int D_0c29eed4;
extern void *D_0c0ee500[][2];
extern char D_0c0a0ef4[], D_0c0a0efc[], D_0c0a0f0c[], D_0c29f75c[];
int windowOpenStep(int n);
int windowEnterStep(int n);
void NextWindow(int no);
void Init_Window_Sprite(int no);
int PutWindow(int no, float x, float y);
void putString(int color, float x, float y, float size, char *text);
int GetNowLanguage(void);
void menuPutSprites(void *a, void *b, int x, int y);

int windowBoxAdvice(void)
{
    CURSOR *p = &D_0c29eee0[1];

    if (windowOpenStep(1) == 1) Init_Window_Sprite(3);
    if ((p->state & 4) && (D_0c29eed4 & 5)) p->state |= 8;
    NextWindow(0);
    if (PutWindow(3, 8.0f, 264.0f) == 1) {
        putString(35, 428.0f, 272.0f, 1.0f, D_0c0a0ef4);
        putString(32, 520.0f, 272.0f, 1.0f, D_0c0a0efc);
        putString(35, 32.0f, 272.0f, 1.0f, D_0c0a0f0c);
        menuPutSprites(D_0c0ee500[(&D_0c29eee0[0])->pos[(&D_0c29eee0[0])->depth] - 2][GetNowLanguage()], D_0c29f75c, 64, 304);
    }
    return windowEnterStep(20);
}
