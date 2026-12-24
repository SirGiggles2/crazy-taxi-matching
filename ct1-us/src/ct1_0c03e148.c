/* @unit 0C03E148-0C03E270 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C03E148-0C03E270: menu windows: erasing a player's record
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int depth, pos[4], state, f18; } CURSOR;
typedef struct { int i0[482]; } PLAYER;
typedef struct { char c00[14]; unsigned char num; char c0f; PLAYER player[4]; } SAVE;

extern CURSOR D_0c29eee0[2];
extern int D_0c29eecc;
extern SAVE D_0c2881f0;
extern char D_0c29ef50[], D_0c09d72c[];
int windowOpenStep(int n);
int windowEnterStep(int n);
void NextWindow(int no);
void menuCursor(int a, int num, int off);
void putLevelCTFontAssist(int color, char *text, int num, int cur, int off);
void PutVM_Message(int color, float x, float y, int no, char *p);
void saveBufferInit(PLAYER *p);

int windowNameDelete(void)
{

    windowOpenStep(10);
    menuCursor(1, 2, 0);
    putLevelCTFontAssist(36, D_0c09d72c, 2, (&D_0c29eee0[1])->pos[(&D_0c29eee0[1])->depth], 0);
    PutVM_Message(32, 195.0f, 208.0f, 24, D_0c29ef50);
    return windowEnterStep(20);
}

int windowNameErase(void)
{
    int i;
    SAVE *s;

    windowOpenStep(60);
    PutVM_Message(32, 240.0f, 240.0f, 25, D_0c29ef50);
    if (D_0c29eee0[1].state & 4) {
        D_0c29eee0[1].state |= 8;
        s = &D_0c2881f0;
        i = D_0c29eecc;
        while (++i < s->num) s->player[i - 1] = s->player[i];
        saveBufferInit(&s->player[i - 1]);
        s->num--;
    }
    NextWindow(0);
    return windowEnterStep(0);
}
