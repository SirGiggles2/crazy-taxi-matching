/* @unit 0C03F9B8-0C03FA58 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C03F9B8-0C03FA58: the top menu
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { int depth, pos[6]; } CURSOR;
extern CURSOR D_0c29eee0[2];
extern int D_0c29f798, D_0c29f79c;
extern SPR D_0c29f75c;
void menuOpenStep(void);
void menuCursor(int no, int num, int off);
void menuPutFrame(void);
void menuPutSprites(void *a, void *b, int x, int y);
void menuPutHelpBar(float x, float y, int no);
void menuEnterStep(void);
extern char D_0c09fb38[], D_0c09ecd4[];
void putLevelCTFontAssist(int color, char *text, int num, int cur, int off);

void menuTopHandler(void)
{

    menuOpenStep();
    menuCursor(0, 7, 0);
    menuPutFrame();
    menuPutSprites(D_0c09fb38, &D_0c29f75c, D_0c29f798 + 8, 24);
    menuPutHelpBar(-D_0c29f798, 416.0f, 0);
    putLevelCTFontAssist(279, D_0c09ecd4, 7, (&D_0c29eee0[0])->pos[(&D_0c29eee0[0])->depth], 0);
    menuEnterStep();
}
